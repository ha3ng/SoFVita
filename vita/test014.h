#ifdef GLTEST
static void lamps014(void){
 extern int fixture014(int);
 const char*maps[]={"tsr1","sud3","ger4"};int styles[]={0,35,34};
 for(int j=0;j<3;j++){
  startMission(maps[j],2);syncScene(17,0);
  int style=styles[j],n=fixture014(style);
  Com_Printf("MAP014 %s %d\n",maps[j],n);assert(n);
  if(!style)continue;
  int on=level32(style,0),base=level32(0,0);
  setenv("HIT014","1",1);assert(fixture014(style));unsetenv("HIT014");
  int off=level32(style,0);
  Com_Printf("STYLE014 %s %d -> %d base=%d\n",maps[j],on,off,level32(0,0));
  assert(on>0&&off==0&&level32(0,0)==base);
  advance(100,90,0,0,0,0,0,0,0);syncScene(17,0);gpuWorld();glFinish();assert(!glGetError());
 }
}
#endif
#ifdef GLTEST
static void reaction014(void){
 extern int pair013(int),blend014(void*,float);
 extern void camera20(float*);
 startMission("tsr1",2);syncScene(0,0);primeIntro20();skipCinema();
 vec3_t cam={923,842,-156};camera20(cam);
 for(int k=0;k<20;k++)advance(100,90,0,0,0,0,0,0,0);
 assert(pair013(-1)==2);advance(100,90,0,0,0,0,0,0,0);
 int count=0;
 for(int i=0;i<liveCount;i++){
  int result=blend014(live[i].inst,gameTime+.3f);
  if(result<0)continue;
  assert(result);count++;
 }
 camera20(NULL);Com_Printf("REACTION014 count=%d\n",count);assert(count>0);
}
#endif
#ifdef GLTEST
static void floor015(void){
 extern int drops015(int);
 startMission("tsr1",2);syncScene(0,0);primeIntro20();skipCinema();
 for(int i=0;i<20;i++)advance(100,90,0,0,0,0,0,0,0);
 assert(drops015(0));
 for(int i=0;i<35;i++)advance(100,90,0,0,0,0,0,0,0);
 assert(drops015(1));
}
#endif
