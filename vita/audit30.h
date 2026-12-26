#ifdef GLTEST
extern void inject16(const char*,const float*,const float*,int);
static void snap30(const char*name){
 char file[96];snprintf(file,sizeof file,"%s-%s.rgba",getenv("OUT30")?"after30":"before30",name);
 capture11(file);
}
static void audit30(void){
 enter(HOME,0);titleSurface17();menu();gpuOverlay(1,0);snap30("title");
 startMission("tsr1",2);primeIntro20();skipCinema();enter(PLAY,0);
 for(int j=0;j<70;j++)advance(17,90,0,0,0,0,0,0,0);
 syncScene(17,0);gpuWorld();actors();snap30("world");
 vec3_t a,b={0,0,1};VectorMA(eye,94,forward,a);
 const char*names[]={"blood","mark","flash","muzzle","smoke","flame","blast","night","white","hud","fast","post","fastpost"};
 for(int i=0;i<13;i++){
  memset(fx11,0,sizeof fx11);memset(effects16,0,sizeof effects16);memset(breaks14,0,sizeof breaks14);
  scene.goggles=i==7;for(int k=0;k<4;k++)scene.blend[k]=i==8?(k==3?.5f:1):0;
  fastMode=i==10||i==12;postEnabled=i>=11;
  if(i<4)VitaEffect((int[]){VFX_FLESH,VFX_SPLAT,VFX_FLASH18,VFX_MUZZLE}[i],a,b,i==3?5:1);
  if(i>=4&&i<=6)inject16((const char*[]){"weapons/world/rocketexplode","weapons/world/fthrower","weapons/world/airexplode"}[i-4],a,b,0);
  for(int j=0;j<FX_CAP;j++)if(fx11[j].life>100)fx11[j].life-=80;
  for(int j=0;j<MAX_FX16;j++)if(effects16[j].id)effects16[j].age=i==4?850:80;
  beginPost();assert(postActive==(i>=10));gpuWorld();actors();endPost();screenFX16();
  if(i==9)combatHUD();
  snap30(names[i]);
 }
}
#endif
