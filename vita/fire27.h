#ifdef GLTEST
static void fire27(void){
 extern void equip27(int);
 int ids[]={3,2,4,5,6,8,9,7,10,11,12};
 for(int k=getenv("FLAME27")?10:0;k<11;k++){
  int id=ids[k];startMission("tsr1",2);primeIntro20();skipCinema();
  syncScene(17,0);equip27(id);
  int shots=0,brass=0,first=-1;
  for(int i=0;i<235;i++){
   advance(17,90,0,0,0,0,i==125||(id==12&&i>125&&i<184),0,0);
   syncScene(17,0);
   if(fired11){first=i;shots++;}
   int show=pendingShell27||i==124||fired11||(first>=0&&i-first<13);
   if(!show)continue;
   if(pendingShell27)brass++;
   gpuWorld();actors();glFinish();assert(glGetError()==GL_NO_ERROR);
   if(first>=0&&(!getenv("FLAME27")||shots==8)&&(first==i||i-first==5)){
    char name[80];snprintf(name,sizeof name,"fire27-%02d-%d.rgba",id,i-first);capture11(name);
   }
  }
  Com_Printf("PLAYER27 id=%d equipped=%d shots=%d cases=%d\n",id,scene.gun,shots,brass);
 }
}
#endif
