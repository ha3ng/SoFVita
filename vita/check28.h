#ifdef GLTEST
static void check28(void){
 extern void inject16(const char*,const float*,const float*,int);
 startMission("tsr1",2);primeIntro20();skipCinema();
 for(int j=0;j<70;j++)advance(17,90,0,0,0,0,0,0,0);
 syncScene(17,0);gpuWorld();actors();
 static const char*name[]={"weapons/world/rocketexplode","weapons/world/grenadeexplode","weapons/world/c4explode","weapons/world/rocketexplode_alt","weapons/world/slughit","environ/bloodrain","environ/prespawn","environ/gb_waterripple","weapons/world/autogundeath","weapons/world/startrail","weapons/world/gb_dek2","weapons/world/mpgburst","weapons/world/airexplode"};
 for(int j=0;j<13;j++)for(int t=0;t<4;t++){
  memset(effects16,0,sizeof effects16);memset(fx11,0,sizeof fx11);memset(breaks14,0,sizeof breaks14);
  vec3_t a,b={0,0,1};VectorMA(eye,134,forward,a);
  inject16(name[j],a,b,0);
  if(t==3){gpuWorld();actors();}
  int ms=(int[]){100,430,850,2100}[t];
  for(int k=0;k<MAX_FX16;k++)if(effects16[k].id){
   if(ms>=effects16[k].limit)effects16[k].id=0;else effects16[k].age=ms;
  }
  gpuWorld();actors();glFinish();assert(!glGetError());
  Com_Printf("TEST28 %s %d draw=%d\n",name[j],ms,drawn16);
  if(j<5&&t<3){char f[96];snprintf(f,sizeof f,"%s-%d-%d.rgba",getenv("OUT29")?"new29":getenv("OUT28")?"new28":"old28",j,t);capture11(f);}
 }
}
#endif
