#ifdef GLTEST
static void visuals19(void){
 for(int i=0;i<=16;i++){
  int n=magazine19((100*i+15)/16);assert(n==i);
  titleSurface17();gpuOverlay(1,0);
  char p[40];snprintf(p,sizeof p,"clip19-%d.rgba",i);capture11(p);
 }
 enter(HOME,ROOT_SETTINGS);fastMode=1;pageShot16("fast19.rgba");fastMode=0;pageShot16("native19.rgba");
 Com_Printf("UI19 native and reduced, magazine 0..16 OK\n");
}
static void weapons19(void){
 int ids[]={3,1,2,8,4,5,6,9,7,10,11,12},att[]={3,1,4,11,5,6,7,12,9,14,16,18};
 scene.remote=scene.reload18=scene.throwMs18=fight.knife=fight.reload=aiming=0;zoom=1;
 for(int w=0;w<12;w++){
  if(w==BLADE)continue;
  memset(effects16,0,sizeof effects16);aimAmount21=0;scene.gun=ids[w];equipped15=w;fight.delay=visualKick=0;
  memset(fx11,0,sizeof fx11);
  for(int j=0;j<12;j++){fight.tick+=17;actors();}
  if(w==GLOCK||w==SPAS||w==HK53||w==SIG||w==EAGLE){
   fight.hp=100;aiming=1;
   for(int j=0;j<28;j++){
    if(j==16)aiming=0;
    aim21(w,17,90);fight.tick+=17;
    Com_Printf("AIM21 gun=%d frame=%d lift=%.3f zoom=%.3f\n",w,j,aimAmount21,zoom);
    if(j==0||j==5||j==15||j==27){
     gpuWorld();actors();combatHUD();char file[48];snprintf(file,sizeof file,"aim21-%d-%d.rgba",w,j);capture11(file);
    }
   }
   assert(zoom==1&&aimAmount21==0);
  }
  VitaEffect(VFX_PLAYER,eye,forward,att[w]);
  for(int j=0;j<4;j++){
   fight.tick+=17;fight.delay=guns[w].period-17*j;visualKick=bound(guns[w].period,125)-17*j;
   if(!j)gpuWorld();actors();
   extern int muzzleBolt13(float*);vec3_t pt;
   int valid=muzzleBolt13(pt);
   Com_Printf("BOLT19 %d %d valid=%d xyz=%.2f %.2f %.2f\n",w,j,valid,pt[0],pt[1],pt[2]);
   if(!j){char file[64];snprintf(file,sizeof file,"weapon19-%d.rgba",w);capture11(file);}
  }
 }
 memset(fx11,0,sizeof fx11);vec3_t a;VectorMA(eye,70,forward,a);
 VitaEffect(VFX_FLESH,a,forward,1);
 for(int i=4;i<8;i++)if(fx11[i].life)fx11[i].life-=70;
 gpuWorld();actors();capture11("blood19.rgba");
}
#endif
