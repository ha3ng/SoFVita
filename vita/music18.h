// SPDX-License-Identifier: GPL-2.0-or-later
// DMS v11 and transitions from openMERC modules/sound/src/snd_music.c.
// Hold one map of compressed ADP. Only the mixer advances decoder state.
typedef struct {
 byte*data[2];int count,rate,type,trigger,loop,gain;
 int pos,phase,pred[2],idx[2],last[2],done;
 float volume,step;int remain,target;
} Music26;
#ifdef VITA
#include <psp2/kernel/threadmgr.h>
#endif
static Music26 songs26[8];
static int n26,mode26;
static unsigned epoch26;
static atomic_int pause18,track18,gate26;
static void rewind26(Music26*s){
 s->pos=0;s->phase=48000;s->done=0;
 for(int i=0;i<2;i++)s->pred[i]=s->idx[i]=s->last[i]=0;
}
static void load26(const char*name){
 for(int i=0;i<n26;i++)for(int k=0;k<2;k++)free(songs26[i].data[k]);
 memset(songs26,0,sizeof songs26);n26=0;mode26=-1;
 if(!*name||strlen(name)>48||strstr(name,".."))return;
 char path[96];snprintf(path,sizeof path,"sound/music/%s.dms",name);
 void*raw=NULL;int len=FS_LoadFile(path,&raw);byte*b=raw;
 if(len<9||b[0]!=11||b[1]>8){free(raw);return;}
 int offset=9,total=0;
 for(int j=0;j<b[1];j++){
  const char*files[2];
  for(int k=0;k<2;k++){
   byte*end=memchr(b+offset,0,len-offset);
   if(!end||end-b-offset>126)goto finish;
   files[k]=(const char*)b+offset;offset=(int)(end-b)+1;
   if(strncasecmp(files[k],"sound/music/",12)||strstr(files[k],".."))goto finish;
  }
  if(offset>len-12)break;
  byte*p=b+offset;offset+=12+(p[11]<128?p[11]:0);if(offset>len)break;
  int size=FS_LoadFile(files[0],NULL);
  if(size<11||size>1500000||size!=FS_LoadFile(files[1],NULL)||total+2*size>6000000)continue;
  void*l=NULL,*r=NULL;FS_LoadFile(files[0],&l);FS_LoadFile(files[1],&r);
  if(!l||!r||le32(l)!=le32(r)||le32(l)<4000||le32(l)>48000){free(l);free(r);continue;}
  total+=size*2;Music26*s=songs26+n26++;
  *s=(Music26){.data={l,r},.count=2*size-19,.rate=le32(l),.type=p[0],.trigger=p[1],.loop=p[2],.gain=(int)(le32(p+3)&255)};
  rewind26(s);
 }
finish:
 free(raw);Com_Printf("DMS26 %s tracks=%d bytes=%d\n",name,n26,total);
}
void musicMode26(const char*name,int mode,unsigned epoch){
 if(epoch!=epoch26){
  // Prevent release of a bank still in use. The audio thread never waits on I/O.
  while(atomic_exchange(&gate26,1)){
#ifdef VITA
   sceKernelDelayThread(200);
#endif
  }
  epoch26=epoch;load26(name);track18=mode;gate26=0;
 }else track18=mode;
}
static void select26(int next){
 if(next==mode26)return;
 for(int j=0;j<n26;j++){
  Music26*s=songs26+j;
  int on=next==2?s->type==1:next==3?s->type==3:next>=4&&!s->type&&s->trigger==next-3;
  if(s->target==on)continue;
  if(on&&!s->type)rewind26(s);
  s->target=on;
  s->remain=next==1?150:next==2&&mode26==3?100000:on?10000:15000;
  s->step=(on-s->volume)/s->remain;
 }
 mode26=next;
}
static short limit18(int mix,int volume){
 int a=abs(mix/256)*volume/16;
 if(a>22000)a=22000+10000LL*(a-22000)/(a-12000);
 return mix<0?-a:a;
}
static void stereo26(short*out,int left,int right,int volume){
 int sum[2]={left,right};
 for(int j=0;j<n26;j++){
  Music26*s=songs26+j;
  if(s->remain){s->volume+=s->step;if(!--s->remain)s->volume=s->target;}
  if(s->volume<=0||s->done)continue;
  if(s->phase>=48000){
   if(s->pos>=s->count){
    if(!s->type&&!s->loop){s->done=1;continue;}
    rewind26(s);
   }
   for(int k=0;k<2;k++){
    byte code=s->data[k][4+s->pos/2];s->last[k]=s->pred[k];
    adp_step(s->pred+k,s->idx+k,s->pos&1?code&15:code>>4);
   }
   s->phase-=48000;s->pos++;
  }
  float gain=s->volume*s->gain*(142.f/220.f);
  for(int k=0;k<2;k++){
   float sample=s->last[k]+(s->pred[k]-s->last[k])*(s->phase/48000.f);
   sum[k]+=(int)(sample*gain);
  }
  s->phase+=s->rate;
 }
 for(int k=0;k<2;k++)out[k]=limit18(sum[k],volume);
}
