// SPDX-License-Identifier: GPL-2.0-or-later
// Vita adaptation of modules/sound/src/snd_ambient.c. Run once per server tick.
typedef struct {float min,max,radius;short loop;int count,lo,hi;const byte *ids;} Set27;
static struct {
 byte *raw;const char*name[1024];Set27 sets[3][256];
 int count[3],waves,cur,prev,changed,next,point[1024],tick;
 unsigned generation,seed;
} env27;
static unsigned u27(const byte*p){return p[0]+256u*p[1];}
static unsigned word27(const byte*p){return u27(p)|(u27(p+2)<<16);}
static float real27(const byte*p){float f;memcpy(&f,p,4);return isfinite(f)?f:0;}
static int parse27(byte*p,int n){
 if(n<17||!p||*p!=11)return 0;
 byte*end=p+n;
 unsigned nw=word27(p+1);if(nw>1024)return 0;
 env27.waves=nw;
 for(int i=0;i<3;i++){
  unsigned c=word27(p+5+i*4);if(c>256)return 0;
  env27.count[i]=c==255?0:c;
 }
 p+=17;
 for(int i=0;i<nw;i++){
  byte*z=memchr(p,0,end-p);if(!z||z-p>=64)return 0;
  env27.name[i]=(char*)p;p=z+1;
 }
 for(int g=0;g<3;g++)for(int i=0;i<env27.count[g];i++){
  byte*z=memchr(p,0,end-p);if(!z||end-z<21)return 0;
  p=z+1;Set27*s=&env27.sets[g][i];
  s->min=real27(p+2);s->max=real27(p+6);s->loop=(short)u27(p+10);s->count=u27(p+12);
  if(s->count>255||end-p<20+2*s->count)return 0;
  s->ids=p+14;p+=14+2*s->count;
  s->radius=real27(p);s->lo=p[4];s->hi=p[5];p+=6;
 }
 return 1;
}
static int rand27(int n){env27.seed=1664525u*env27.seed+1013904223u;return n>0?(env27.seed>>8)%n:0;}
static int due27(int now,Set27*s){
 float dt=s->min*1000+rand27(1000)*(s->max-s->min);
 return now+(int)fminf(3600000,fmaxf(0,dt));
}
static void wave27(int w,float v,int key,const float*pos){
 if(w>=0&&w<env27.waves&&v>0)spatial012(pos,env27.name[w],v/255,0,key,0,0);
}
static void one27(Set27*s,float scale,int now,int*timer,const float*pos){
 if(s->count&&now>*timer){
  int w=u27(s->ids+rand27(s->count)*2);
  wave27(w,(s->lo+rand27(s->hi-s->lo+1))*scale,0,pos);
  *timer=due27(now,s);
 }
}
static void general27(int index,float scale){
 if(index<=0||index>=env27.count[0])return;
 Set27*s=&env27.sets[0][index];
 if((s->loop&255)!=255)wave27(s->loop,(s->lo+.4f*((s->hi-s->lo)/2))*scale,2048+index,NULL);
}
static void ambient27(int index){
 if(skipping||sv.state!=ss_game)return;
 if(env27.generation!=generation15||frame<env27.tick){
  free(env27.raw);memset(&env27,0,sizeof env27);
  env27.generation=generation15;env27.tick=-1;
  void*raw=NULL;const char*name=sv.configstrings[SOF_CS_AMBSET];
  int n=FS_LoadFile(*name?name:"sound/sound.ams",&raw);
  if(!parse27(raw,n)){free(raw);memset(&env27,0,sizeof env27);env27.generation=generation15;}
  else env27.raw=raw;
  Com_Printf("AMS27 %s waves=%d groups=%d/%d/%d\n",sv.name,env27.waves,env27.count[0],env27.count[1],env27.count[2]);
 }
 if(env27.tick==frame)return;
 env27.tick=frame;
 int now=frame*100;index&=255;
 if(index!=env27.cur){
  env27.prev=env27.cur;env27.cur=index;env27.changed=now;
  env27.next=due27(now,&env27.sets[0][index]);
 }
 if(index>0&&index<env27.count[0]){
  Set27*s=&env27.sets[0][index];
  if((s->loop&255)!=255){
   float k=fminf(1,(now-env27.changed)*.0005f);
   general27(env27.prev,1-k);general27(index,k);
  }
  one27(s,1,now,&env27.next,NULL);
 }
 static const float falloff[]={.003,.003,.003,.0005,.00025,1e9,0,1e9};
 for(int j=1;j<ge->num_edicts&&j<1024;j++){
  edict_t*e=EDICT_NUM(j);if(!e->inuse||(e->svflags&SOF_SVF_NOCLIENT))continue;
  int a=e->s.sound,b=e->s.sound_data;
  if(a<0||(!a&&!(e->s.effects&256)))continue;
  vec3_t d;VectorSubtract(e->s.origin,scene.eye,d);
  float dist=VectorLength(d);
  if(e->s.effects&256){
   if(a>=env27.count[1])continue;
   Set27*s=&env27.sets[1][a];if(s->radius<=dist)continue;
   float f=1-dist/s->radius;
   if(s->loop>=0&&s->loop<env27.waves&&(s->loop&255)!=255){
    float blend=fminf(1,fmaxf(0,2*(s->radius-dist+80)/s->radius));
    int gain=(int)((s->lo+(s->hi-s->lo)/2)*f);
    if(gain>0)ambientPan049(e->s.origin,env27.name[s->loop],gain/255.f,j,blend);
   }
   one27(s,f,now,&env27.point[j],NULL);
  }else if(a<OM_MAX_SOUNDS){
   float v=(b&248)/255.f*(1-fmaxf(0,dist-80)*falloff[b&7]);
   if(v>.005f)spatial012(falloff[b&7]?e->s.origin:NULL,sv.configstrings[OM_CS_SOUND(a)],v,0,j,0,0);
  }
 }
}
