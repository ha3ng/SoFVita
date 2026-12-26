#ifdef GLTEST
static void switch39(void){
 extern void equip27(int);
 startMission("tsr1",2);primeIntro20();skipCinema();syncScene(0,0);
 if(getenv("DRAW39")){
  enter(PLAY,0);assert(gpu);
  for(int n=0;n<3;n++){
   int fps=(int[]){60,7,47}[n];
   gpuWorld();actors();frameOverlay(1,fps);
   char f[32];snprintf(f,sizeof f,"fps%d.rgba",fps);capture11(f);
   assert(badgeFPS==fps);
  }
 }
 int ms=getenv("MS39")?atoi(getenv("MS39")):17;
 int order[]={3,1,2,8,4,5,6,9,7,10,11,12};
 for(int j=0;j<12;j++){
  int id=order[j];equip27(id);
  for(int t=0;t<1900;t+=ms){advance(ms,90,0,0,0,0,0,0,0);syncScene(ms,0);}
  Com_Printf("EQUIP39 %d %d\n",id,scene.gun);
  for(int pass=0;pass<2;pass++){
   int src=scene.gun,changed=-1,sample=0;
   for(int t=0;t<2200;t+=ms){
    aiming=getenv("ADS39")&&t<1300;
    advance(ms,90,0,0,0,0,0,0,t?0:pass?3:2);syncScene(ms,0);
    if(scene.gun!=src&&changed<0)changed=t;
    if(getenv("DRAW39")&&pass&&(t==0||(changed>=0&&sample<9&&t-changed>=sample*100))){
     gpuWorld();actors();glFinish();assert(!glGetError());
     if(pass&&changed>=0&&sample<9&&t-changed>=sample*100){
      char f[64];snprintf(f,sizeof f,"gun%02d-%d.rgba",id,sample++);capture11(f);
     }
    }
    if(!getenv("ADS39")||t>1800)assert(aimAmount21==0&&zoom==1);
    Com_Printf("SW39 %d %d %d %d %d %d %d %.2f %.3f %.3f\n",id,pass,t,scene.gun,scene.view34.first,scene.view34.count,scene.view34.action,scene.view34.phase,aimAmount21,zoom);
   }
   aiming=0;assert(changed>=0&&(!pass||scene.gun==id));
   Com_Printf("RESULT39 %d %d %d %d %d\n",id,pass,src,scene.gun,changed);
  }
 }
}
#endif
