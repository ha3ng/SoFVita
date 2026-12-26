#ifdef GLTEST
extern void script16(const char*);
extern void probeFX16(const char*,float*,float*,int);
static void pageShot16(const char*path){if(!*scene.path)titleSurface17();menu();gpuOverlay(1,0);capture11(path);}
static void test16(void){
 Layout012 l={0};char longLine[960];memset(longLine,'W',sizeof longLine-1);longLine[959]=0;
 layout012(&l,longLine,0);assert(l.count>3&&l.start[l.count]==959);
 assert(glyph16(&(const char*){"🕹"},0)->code=='?');
 Com_Printf("WRAP012 lines=%d end=%d\n",l.count,l.start[l.count]);
 for(int i=0;i<3;i++){
  assert(intro16[i].data);logo16(i,255);gpuOverlay(1,0);capture11((const char*[]){"act16.rgba","raven16.rgba","sof16.rgba"}[i]);
 }
 enter(HOME,0);pageShot16("home16.rgba");action(OK);assert(page==GAME16);pageShot16("game16.rgba");
 selected=4;action(OK);pageShot16("credits16.rgba");action(BACK);selected=0;action(OK);
 assert(page==PLAY&&!strcmp(scene.path,"maps/tut1.bsp"));
 syncScene(0,0);
 for(int k=0;k<120;k++)advance(17,scene.yaw,scene.pitch,0,0,0,0,0,0);
 syncScene(17,0);gpuWorld();actors();screenFX16();combatHUD();captionDraw16();capture11("tut16.rgba");
 enter(PAUSE,0);pageShot16("pause16.rgba");selected=ROOT_STATS;action(OK);assert(page==STATS16);pageShot16("stats16.rgba");action(BACK);action(BACK);assert(page==PLAY);
 for(int i=0;i<2;i++){
  script16(i?"givemoretutorial":"givesnipertutorial");
  for(int j=0;j<90;j++)advance(17,scene.yaw,scene.pitch,0,0,0,0,0,0);
  Com_Printf("TRAIN16 gun=%d ammo=%d stock=%d\n",scene.gun,scene.ammo,scene.stock);
 }
 script16("disconnect;menu game");advance(17,90,0,0,0,0,0,0,0);assert(mission15==6);
 startMission("tsr1",2);for(int j=0;j<120&&!cinematicActive();j++)advance(17,90,0,0,0,0,0,0,0);
 skipCinema();for(int j=0;j<70;j++)advance(17,90,0,0,0,0,0,0,0);
 syncScene(17,0);gpuWorld();actors();
 const char*names[]={"weapons/world/fthrower","weapons/othermz/mpgbeam1","weapons/world/rocketexplode","weapons/world/mpgburst","weapons/world/tracer","weapons/world/grenadeexplode","weapons/world/c4explode","weapons/world/phosexplode","weapons/world/fballimpact","weapons/world/rockettrail2"};
 for(int i=0;i<10;i++){
  memset(effects16,0,sizeof effects16);
  vec3_t a,b;VectorMA(eye,48,forward,a);VectorMA(a,20,rightVec,a);a[2]-=7;
  VectorMA(eye,117,forward,b);VectorMA(b,-39,rightVec,b);
  int beam=i==1||i==4;if(!beam){VectorSubtract(b,a,b);VectorNormalize(b);}
  probeFX16(names[i],a,b,beam);
  for(int j=0;j<MAX_FX16;j++)effects16[j].age=78;
  gpuWorld();actors();combatHUD();
  Com_Printf("PROBE16 %s draw=%d beams=%d\n",names[i],drawn16,beams16);
  char path[64];snprintf(path,sizeof path,"fx16-%d.rgba",i);capture11(path);
 }
 Com_Printf("TEST16 OK\n");
}
#endif
