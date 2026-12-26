static void bench013(void){
 extern void camera20(float*);
 startMission("tsr1",2);syncScene(0,0);primeIntro20();skipCinema();
 vec3_t cam={923,842,-156};camera20(cam);
 extern int pair013(int);
 int count=getenv("PAIR013")?atoi(getenv("PAIR013")):2;
 for(int k=0;k<20;k++)advance(100,90,0,0,0,0,0,0,0);
 assert(pair013(-1)==2);
 unsigned counts[4];stats013(counts);
 for(int k=0;k<64;k++){
  if(!k)assert(pair013(count)==count);
  advance(50,90,0,0,0,0,0,0,0);syncScene(50,0);
  yaw=90;pitch=14;zoom=1;
  if(getenv("SHADE018")&&k%16==2){
   for(int q=0;q<3;q++){
    shadow018=q;gpuWorld();actors();
    char name[64];sprintf(name,"shade%d-%d.rgba",k,q);capture11(name);
    Com_Printf("SHADE018 %d q=%d recv=%d cast=%d high=%d draw=%d\n",k,q,nf018,nc018,nt018,drawn018);
    assert(!glGetError());
   }
   shadow018=1;
  }
  if(getenv("TRACE027"))shadow018=getenv("LOW027")?1:2;
  gpuWorld();if(k%16!=2)glViewport(0,0,16,9);actors();step013(6);
  screenFX16();combatHUD();captionDraw16();step013(7);
  unsigned*s=render013.stage;
  Com_Printf("B13 %d %u %u %u %u %u %u %u %u %u %u %d %u\n",k,s[0],s[1],s[2],s[3],s[4],s[5],s[6],s[7],render013.count,render013.model,render013.id,render013.peak);
  if(k%16==2){char f[40];sprintf(f,"pair%d-%d.rgba",count,k);capture11(f);}
  glFinish();assert(!glGetError());
 }
 stats013(counts);Com_Printf("CACHE013 %u %u %u %u\n",counts[0],counts[1],counts[2],counts[3]);
 camera20(NULL);
}
