// SPDX-License-Identifier: GPL-2.0-or-later
#include <stdatomic.h>
#include "adp.h"
typedef struct {short*data;int n;char name[128];int rate32,stored32,adpFrames;} Sample;
static int warming32;
static Sample bank[512];static int totalSamples,entries=22;
// A queued or playing sample stays pinned until its last mixer reference ends.
enum { FIXED15=31 };
static atomic_uint pins15[512];
static unsigned stamp15[512],serialSound15;
static int evict15(int except){
 int best=-1;
 for(int i=FIXED15;i<entries;i++)if(i!=except&&bank[i].name[0]&&!pins15[i]&&(best<0||stamp15[i]<stamp15[best]))best=i;
 if(best>=0){totalSamples-=bank[best].stored32;free(bank[best].data);bank[best]=(Sample){0};}
 return best;
}
static unsigned le16(byte*p){return p[0]+256u*p[1];}
static unsigned le32(byte*p){return le16(p)+(le16(p+2)<<16);}
static int pcm(byte*p,int channels,int bytes){
 int a=0;for(int i=0;i<channels;i++,p+=bytes)a+=bytes==1?(p[0]-128)*256:(short)le16(p);return a/channels;
}
static void loadSound(int id,const char*path){
 void*raw=NULL;int n=FS_LoadFile(path,&raw);byte*d=raw,*fmt=NULL,*src=NULL;unsigned len=0;
 Sample*s=bank+id;snprintf(s->name,128,"%s",path);
 short*decoded=NULL;byte format[16]={1,0,1,0,0,0,0,0,0,0,0,0,2,0,16,0};
 if(n>4&&n<4000000&&strlen(path)>4&&!strcasecmp(path+strlen(path)-4,".adp")){
 // Keep the original ADP nibbles in the same capped cache. Each active
 // channel maintains its own IMA cursor, so overlapping lines never share state.
 if(warming32&&!arena18&&le32(d)==22050){
  int units=(n-4+1)/2,frames=2*(n-4);
  long long output=(long long)frames*48000/22050;
  if(units>7200000-totalSamples||output>8000000)goto done;
  s->data=malloc(units*2);if(!s->data)goto done;
  memcpy(s->data,d+4,n-4);
  s->stored32=units;s->n=(int)output;s->rate32=22050;s->adpFrames=frames;
  totalSamples+=units;goto done;
 }
 decoded=malloc((n-4)*4);if(!decoded)goto done;
 ADP_DecodeTo(d+4,n-4,decoded,(n-4)*2);memcpy(format+4,d,4);fmt=format;src=(byte*)decoded;len=(n-4)*4;
 }else{
 if(n<12||memcmp(d,"RIFF",4)||memcmp(d+8,"WAVE",4))goto done;
 for(unsigned k=12;k<=n-8;){
 unsigned z=le32(d+k+4);if(z>n-k-8)break;
 if(z>=16&&!memcmp(d+k,"fmt ",4))fmt=d+k+8;
 if(!memcmp(d+k,"data",4)){src=d+k+8;len=z;}
 k+=8+z+(z&1);}
 }
 if(!fmt||!src||le16(fmt)!=1)goto done;
 int ch=le16(fmt+2),bits=le16(fmt+14),rate=le32(fmt+4);
 if((ch!=1&&ch!=2)||(bits!=8&&bits!=16)||rate<4000||rate>96000)goto done;
 int step=ch*bits/8,frames=len/step;
 long long out=(long long)frames*48000/rate;
 if(!out||out>8000000)goto done;
 int native32=warming32&&rate<48000;
 int stored=native32?frames:(int)out;
 if(warming32&&stored>7200000-totalSamples)goto done;
 while(stored>8000000-totalSamples)if(evict15(id)<0)goto done;
 s->data=malloc(stored*2);if(!s->data)goto done;
 s->stored32=stored;s->n=out;totalSamples+=stored;
 if(native32){
  s->rate32=rate;
  for(int j=0;j<frames;j++)s->data[j]=pcm(src+j*step,ch,bits/8);
  goto done;
 }
 int k=0,r=0;
 for(int i=0;i<s->n;i++){
 int a=pcm(src+k*step,ch,bits/8),b=k+1<frames?pcm(src+(k+1)*step,ch,bits/8):a;
 int v=(a*(48000-r)+b*r)/48000;
 if(i<64)v=v*i/64;if(s->n-i<240)v=v*(s->n-i)/240;s->data[i]=v;
 r+=rate;k+=r/48000;r%=48000;
 }
done: free(decoded);free(raw);
}
typedef struct {short*p;int n,gain,id,channel,loop,delay,ttl,priority,length;short*base;int phase32,rate32,stored32,pan;
 int frames033,cursor033,pred033,index033,a033,b033;
} Voice;
static inline int next033(Voice*v){
 if(v->cursor033>=v->frames033)return v->pred033;
 int n=v->cursor033++,packed=((const byte*)v->base)[n>>1];
 return adp_step(&v->pred033,&v->index033,(n&1)?packed&15:packed>>4);
}
static inline int native033(Voice*v){
 int r=v->phase32,a,b;
 if(v->frames033){
  if(!v->cursor033){v->a033=next033(v);v->b033=next033(v);}
  a=v->a033;b=v->b033;
 }else{
  a=*v->p;b=v->p+1<v->base+v->stored32?v->p[1]:a;
 }
 int value=(a*(48000-r)+b*r)/48000,pos=v->length-v->n;
 if(pos<64)value=value*pos/64;
 if(v->n<240)value=value*v->n/240;
 r+=v->rate32;
 if(r>=48000){
  r-=48000;
  if(v->frames033){v->a033=v->b033;v->b033=next033(v);}
  else v->p++;
 }
 v->phase32=r;
 return value;
}
static Voice queue[64],voices[24];
static atomic_uint head,tail;
static atomic_int cutAudio13;
static atomic_int levelVolume=8,stopAudio;
static void enqueue27(int id,float gain,int ch,int loop,float delay,int priority,int pan){
 unsigned h=head;if(id<0||id>=entries||!bank[id].n||h-tail>=64||gain<=0)return;
 stamp15[id]=++serialSound15;pins15[id]++;
 queue[h%64]=(Voice){bank[id].data,bank[id].n,(int)(fminf(1,gain)*256),id,ch,loop,(int)(fminf(30,fmaxf(0,delay))*48000),14400,priority,bank[id].n,bank[id].data,0,bank[id].rate32,bank[id].stored32,pan,bank[id].adpFrames};head=h+1;
}
static void playSound(int id,float gain){enqueue27(id,gain,0,0,0,0,0);}
#include "warm32.h"
// SPEC-040 default backend. Fold near-field blend into mono gain and pan.
static void stereo049(float dot,float blend,float*gain,int*pan){
 *gain*=.5f*(1+blend);
 *pan=(int)(256*fmaxf(-1,fminf(1,dot))*(1-blend)/(1+blend));
}
static void source049(const float*origin,const char*name,float gain,int ch,int loop,float delay,int priority,float blend){
 // Weapon notes can be rooted with either separator.
 if(!name)return;
 while(*name=='/'||*name=='\\')name++;
 if(!*name||*name=='*'||*name=='#')return;
 char path[128];snprintf(path,128,"sound/%s%s",name,strchr(name,'.')?"":".wav");
 for(char*p=path;*p;p++)if(*p=='\\')*p='/';
 int i=findSound32(path);
#ifdef VITA
 int speech35=!strncasecmp(path,"sound/enemy/",12)||!strncasecmp(path,"sound/speech/",13)||!strncasecmp(path,"sound/cin/",10);
 unsigned voiceStart35=0;
 if(speech35){voiceStart35=sceKernelGetProcessTimeLow();frame35.voices++;frame35.miss+=i<0||!bank[i].n;}
#endif
#ifdef GLTEST
 if(getenv("TRACE32")&&(!strncasecmp(name,"enemy/",6)||!strncasecmp(name,"speech/",7)||!strncasecmp(name,"cin/",4)))Com_Printf("VOICE32 %d %s\n",i>=0&&bank[i].n>0,path);
#endif
 if(i<0){
  for(i=FIXED15;i<entries&&bank[i].name[0];i++){}
  if(i==entries)i=entries<512?entries++:evict15(-1);
  if(i<0)return;
  loadSound(i,path);
#ifdef GLTEST
  if(getenv("MISS030")&&bank[i].n)Com_Printf("MISS030 %s %s\n",scene.path,path);
#endif
 }
#ifdef GLTEST
 if(getenv("TRACE37")&&(!getenv("STORY38")||!loop||!bank[i].n))Com_Printf("SND37 %d %s\n",bank[i].n,path);
#endif
 if(!loop&&(!strncasecmp(name,"cin/",4)||!strncasecmp(name,"speech/",7))){
  priority=2;speech16(name,bank[i].n,(int)(1000*fminf(30,fmaxf(0,delay))),ch);
 }
 // Give nearby destruction cues precedence over incidental sounds in a full mix.
 if(!priority&&!loop&&gain>.12f&&(!strncasecmp(name,"impact/explosion/",17)||
    !strncasecmp(name,"impact/glassbreak/",18)||!strncasecmp(name,"impact/break/",13)||
    !strcasecmp(name,"weapons/c4/c4exp.wav")||!strcasecmp(name,"weapons/rocket/bigexplode.wav")))priority=1;
 int pan=0;
 if(origin&&bank[i].n){
  vec3_t d;VectorSubtract(origin,scene.eye,d);
  if(VectorNormalize(d)>.01f){
   float angle=scene.yaw*.01745329252f;
   stereo049(d[0]*sinf(angle)-d[1]*cosf(angle),blend,&gain,&pan);
  }
 }
 enqueue27(i,gain,ch,loop,delay,priority,pan);
#ifdef VITA
 if(speech35)frame35.voiceUs+=sceKernelGetProcessTimeLow()-voiceStart35;
#endif
#ifdef GLTEST
 if(strstr(name,"fire"))Com_Printf("VOICE21 %s samples=%d pinned=%d\n",name,bank[i].n,(int)pins15[i]);
#endif
}
void ambientPan049(const float*p,const char*name,float gain,int loop,float blend){
 source049(p,name,gain,0,loop,0,0,blend);
}
void spatial012(const float*origin,const char*name,float gain,int ch,int loop,float delay,int priority){
 source049(origin,name,gain,ch,loop,delay,priority,0);
}
void voice27(const char*name,float gain,int ch,int loop,float delay,int priority){
 spatial012(NULL,name,gain,ch,loop,delay,priority);
}
void runtimeSound(const char*name,float gain){voice27(name,gain,0,0,0,0);}
#include "music18.h"
static void mixBlock(short*block){
 if(atomic_exchange(&cutAudio13,0)){
  for(int j=0;j<24;j++)if(voices[j].n){pins15[voices[j].id]--;voices[j].n=0;}
  unsigned limit=head;while(tail!=limit){pins15[queue[tail%64].id]--;tail++;}
 }
 while(tail!=head){
 Voice v=queue[tail%64];tail++;
 int slot=-1,replace=-1;
 for(int j=v.loop?16:0;j<(v.loop?24:16);j++){
  Voice*old=voices+j;
  if(!old->n){if(slot<0)slot=j;continue;}
  if(v.loop&&old->loop==v.loop&&old->id==v.id){
   old->ttl=v.ttl;old->gain=v.gain;old->pan=v.pan;slot=-2;break;
  }
  if((v.loop&&old->loop==v.loop)||(v.channel&&v.channel==old->channel)){
   slot=j;break;
  }
  if((v.priority>old->priority||(v.priority==old->priority&&v.gain>old->gain))&&
     (replace<0||old->priority<voices[replace].priority||
      (old->priority==voices[replace].priority&&old->gain<voices[replace].gain)))replace=j;
 }
 if(slot==-1)slot=replace;
 if(slot<0)pins15[v.id]--;
 else {if(voices[slot].n)pins15[voices[slot].id]--;voices[slot]=v;}
 }
 int vol=levelVolume;int paused=pause18,muted=paused||atomic_exchange(&gate26,1);
 if(!muted)select26(track18);
 for(int i=0;i<512;i++){
 int left=0,right=0;
 for(int j=0;j<24;j++){
  Voice*v=voices+j;if(!v->n||(paused&&(v->loop||v->priority)))continue;
  if(v->delay){v->delay--;continue;}
  int gain=v->gain;
  if(v->loop&&v->ttl<2400)gain=gain*v->ttl/2400;
  int sample32;
  sample32=v->rate32?native033(v):*v->p++;
  // Fixed-point stereo balance, computed only for positional effects.
  int mono=sample32*gain;
  int side=v->pan?(mono/256)*v->pan:0;
  left+=mono-side;right+=mono+side;
  if(v->loop&&!--v->ttl){v->n=0;pins15[v->id]--;continue;}
  if(!--v->n){
   if(v->loop){v->p=v->base;v->n=v->length;v->phase32=0;v->cursor033=v->pred033=v->index033=0;}
   else pins15[v->id]--;
  }
 }
 if(muted){block[i*2]=limit18(left,vol);block[i*2+1]=limit18(right,vol);}
 else stereo26(block+2*i,left,right,vol);
 }
 if(!muted)gate26=0;
}
#ifdef VITA
#include <psp2/audioout.h>
#include <psp2/kernel/threadmgr.h>
static int audioLoop(SceSize size,void *args){
 int port=sceAudioOutOpenPort(SCE_AUDIO_OUT_PORT_TYPE_MAIN,512,48000,SCE_AUDIO_OUT_MODE_STEREO);
 if(port<0)return 1;
 short block[2][1024];int i=0;
 while(!stopAudio){mixBlock(block[i]);if(sceAudioOutOutput(port,block[i])<0)break;i^=1;}
 sceAudioOutReleasePort(port);return 0;
}
#endif
