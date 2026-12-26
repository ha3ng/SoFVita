#ifdef GLTEST
static void head40(int corpse){
 extern int probeBody19(int,int);
 startMission("irq3a",2);
 for(int i=0;i<120&&!cinematicActive();i++)advance(17,90,0,0,0,0,0,0,0);
 skipCinema();
 for(int i=0;i<120;i++)advance(17,90,0,0,0,0,0,0,0);
 syncScene(17,0);
 int id=corpse?probeBody19(2,0):0;
 if(corpse){
  assert(id>0);
  for(int i=0;i<(getenv("ZONE44")?100:45);i++)advance(100,90,0,0,0,0,0,0,0);
  syncScene(17,0);
 }
 extern unsigned checks44,rests44,wakes44;
 unsigned prev=wakes44;
 extern unsigned idleCount036[1024];
 if(corpse)Com_Printf("SLEEP036 target=%d idle=%u\n",id,idleCount036[id]);
 int target=probeBody19(getenv("ZONE44")?44:1,id);
 Com_Printf("SHOT44 checks=%u rests=%u wakes=%u\n",checks44,rests44,wakes44-prev);
 if(getenv("ATTACK41")){
  for(int tick=0;tick<24;tick++){
   int seen=0;
   for(int j=0;j<MAX_BREAK14;j++)seen+=breaks14[j].life>0&&breaks14[j].mat==32;
   if(seen==2)break;
   advance(17,90,0,0,0,0,0,0,0);syncScene(17,0);
  }
 }
 Com_Printf("TARGET40 %d %d\n",corpse,target);
 if(getenv("ZONE44")){
  if(target<=0)return;
  assert(id==target && rests44 && wakes44>prev);
  unsigned old=rests44;
  for(int i=0;i<5;i++)advance(100,90,0,0,0,0,0,0,0);
  Com_Printf("RECHECK44 rests_delta=%u\n",rests44-old);
  return;
 }
 vec3_t center={0};int n=0;
 for(int j=0;j<MAX_BREAK14;j++)if(breaks14[j].life>0&&breaks14[j].mat==32){VectorCopy(breaks14[j].p,center);n++;}
 Com_Printf("GROUP40 %d\n",n);
 assert(n==2);
 if(getenv("STRESS40")){
  for(int j=0;j<12;j++){
   vec3_t p;VectorCopy(center,p);p[0]+=24;p[1]+=j*3-18;
   VitaEffect(VFX_CHIPS,p,NULL,8|(4<<8)|(1<<16));
  }
  int kept=0;for(int j=0;j<MAX_BREAK14;j++)kept+=breaks14[j].mat==32&&breaks14[j].life>0;
  Com_Printf("STRESS40 kept=%d\n",kept);assert(kept==2);
 }
 extern void camera20(float*);
 vec3_t cam;VectorCopy(center,cam);cam[0]-=corpse?48:96;cam[2]+=corpse?76:4;camera20(cam);
 for(int k=0;k<38;k++){
  advance(17,90,0,0,0,0,0,0,0);syncScene(17,0);
  if(!k){int present=0;for(int j=0;j<liveCount;j++)present|=live[j].id==target;Com_Printf("VISIBLE40 %d\n",present);}
  yaw=0;pitch=corpse?58:2;zoom=1;
  for(int off=0;off<2;off++){
   if(off)for(int j=0;j<MAX_BREAK14;j++)if(breaks14[j].mat==32)breaks14[j].life*=-1;
   gpuWorld();actors();
   if(k==2||k==7||k==14||k==24||k==37){
    char f[64];snprintf(f,sizeof f,"h%d-%02d-%d.rgba",corpse,k,off);capture11(f);
    Com_Printf("FRAME40 %d %d %d parts=%d gl=%d\n",corpse,k,off,parts18,glGetError());
   }
   if(off)for(int j=0;j<MAX_BREAK14;j++)if(breaks14[j].mat==32)breaks14[j].life*=-1;
   if(k!=2&&k!=7&&k!=14&&k!=24&&k!=37)break;
  }
 }
 camera20(NULL);
}
#endif
