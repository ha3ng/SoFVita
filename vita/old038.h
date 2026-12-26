// SPDX-License-Identifier: GPL-2.0-or-later
// Keep fractional milliseconds and spread isolated timing spikes over nearby frames.
typedef struct { int debt,period; } FrameClock;
static inline int stepClock(FrameClock *c,unsigned us){
 if(us>=100000){*c=(FrameClock){0};return 100;}
 if(us<1000)us=1000;
 if(!c->period)c->period=us;
 c->period+=((int)us-c->period)/4;
 int available=(int)us+c->debt;
 int target=c->period+(available-c->period)/4;
 if(target<available-24000)target=available-24000;
 if(target>available+8000)target=available+8000;
 int ms=(target+500)/1000;
 if(ms<1)ms=1;
 if(ms>100)ms=100;
 c->debt=available-ms*1000;
 return ms;
}
typedef struct {float from[3],to[3];int frame,valid,stamp,start;float z,base;} ViewBob;
static inline void viewBob(ViewBob *b,int frame,int elapsed,const float *offset,float *eye){
 int now=frame*100+elapsed;
 int resetZ=!b->valid||now<b->stamp||now-b->stamp>150;
 if(resetZ){b->z=offset[2];b->start=now-250;}
 else if(offset[2]-b->to[2]>8||offset[2]-b->to[2]<-8){
  b->base=b->z;b->start=now;
 }
 b->stamp=now;
 if(!b->valid||b->frame!=frame){
  int reset=!b->valid||frame!=b->frame+1;
  for(int i=0;i<3;i++){
   float d=offset[i]-b->to[i];
   b->from[i]=(reset||d>8||d< -8)?offset[i]:b->to[i];
   b->to[i]=offset[i];
  }
  b->frame=frame;b->valid=1;
 }
 for(int i=0;i<3;i++){
  float v=b->from[i]+(b->to[i]-b->from[i])*(elapsed*.01f);
  if(i==2){
   float t=(now-b->start)/230.f;
   if(t<1)v=b->base+(v-b->base)*t*t*(3-2*t);
   b->z=v;
  }
  eye[i]+=v;
 }
}
