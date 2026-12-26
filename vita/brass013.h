// Host-only controlled shot tests, with the real BSP, FireShotgun/FireBullet and EFT shells.
static void brass013(int test){
 extern void fire36(float*,float*,int),camera20(float*);
 extern int c_brush_traces,c_traces;
 startMission("tsr1",2);syncScene(0,0);primeIntro20();skipCinema();syncScene(0,0);
 vec3_t cam={1308,1254,-158},dir={0,-1,0};
 if(test==1)cam[0]=1342;
 if(test==2)VectorSet(cam,923,842,-156);
 camera20(cam);prepareFX();syncScene(17,0);gpuWorld();actors();glFinish();
 for(int j=0;j<4;j++){
  fx_eft_particle_t*p=&casings27[j].shell;
  Com_Printf("CASE013 %d type=%d flags=%x life=%.2f %s\n",j+1,p->ptype,p->flags,mid13(p->life),p->graphic);
 }
 unsigned total=0,peak=0,brush=0,traces=0,parts=0,shots=0;
 for(int i=0;i<70;i++){
  advance(17,270,0,0,0,0,0,0,0);syncScene(17,0);
  VectorCopy(cam,eye);yaw=270;pitch=3;zoom=1;
  if(!i){gpuWorld();}
  glViewport(0,0,16,9);glFinish();
  if(!i||(test==2&&i%10==0)){
   fire36(cam,dir,test!=2);shots++;
   vec3_t pos;VectorMA(cam,12,dir,pos);pos[2]-=6;
   ejectPlayer27(test==2?1:4,pos);
  }
  unsigned prev=c_brush_traces,tc=c_traces;
  actors();unsigned delta=c_brush_traces-prev;
  brush+=delta;traces+=c_traces-tc;parts+=parts18;
  unsigned cost=render013.stage[3]+render013.stage[4]+render013.stage[5];
  total+=cost;if(cost>peak)peak=cost;
  if(i<5||i%10==1)Com_Printf("TRACE013 %d brush=%u calls=%u hits=%u debris=%u eft=%u parts=%d\n",i,delta,c_traces-tc,render013.stage[3],render013.stage[4],render013.stage[5],parts18);
  glFinish();assert(!glGetError());
 }
 Com_Printf("SHOT013 case=%d shots=%u brush=%u traces=%u parts=%u us=%u peak=%u\n",test,shots,brush,traces,parts,total,peak);
 assert(brush<10000&&traces>0&&parts>=70);
 if(test==2)assert(shots==7&&parts>=250);
 if(test==0)assert(parts>140);
 camera20(NULL);
}
