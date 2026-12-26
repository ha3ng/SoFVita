// SPDX-License-Identifier: GPL-2.0-or-later
// Sample controls on every frame. Only integrate elapsed time, never average
// stick or gyro readings. Accumulate a six-frame cycle (100 ms at 60 Hz)
// to avoid feeding the server tick's recurring CPU spike into camera speed.
typedef struct {
 int debt,period,phase,us[6],index,sum,carry,look,filled;
} FrameClock;
static inline int stepClock(FrameClock *c,unsigned us){
 if(us>=100000){*c=(FrameClock){.look=100000};return 100;}
 if(us<1000)us=1000;
 if(!c->period){
  c->period=16667;c->sum=6*16667;
  for(int i=0;i<6;i++)c->us[i]=16667;
 }
 c->sum+=(int)us-c->us[c->index];
 c->us[c->index]=(int)us;c->index=(c->index+1)%6;
 // Hold display cadence near 60. Follow a sustained slowdown or boost.
 int mean=(c->sum+3)/6;
 if(c->filled<6)c->filled++;
 if((c->filled<6 && us<32000) || (mean>=15500 && mean<=17800))
  c->period=16667;
 else c->period+=(mean-c->period)/4;
 int available=(int)us+c->phase;
 int error=available-c->period;
 int target=c->period;
 if(error>15000)target+=(error-15000)/4;
 if(error< -15000)target+=(error+15000)/4;
 // Bound drift after a real stall. Retain sub-ms fractions for ClientThink.
 if(target<available-24000)target=available-24000;
 if(target>available+16000)target=available+16000;
 if(target<1000)target=1000;
 if(target>100000)target=100000;
 c->look=target;c->phase=available-target;
 int ms=(target+c->carry+500)/1000;
 c->carry+=target-ms*1000;c->debt=c->phase+c->carry;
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
