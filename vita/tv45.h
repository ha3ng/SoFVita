#ifdef GLTEST
static void tv45(int id){
 extern int target45(int,int,float*);
 startMission("tsr1",2);primeIntro20();skipCinema();enter(PLAY,0);
 for(int i=0;i<12;i++)advance(100,0,0,0,0,0,0,0,0);
 float cam[5]={0};
 target45(id,-1,cam);extern void camera20(float*);camera20(cam);advance(100,0,0,0,0,0,0,0,0);
 for(int i=0;i<=26;i++){
  if(i==1||i==12||i==25)target45(id,getenv("SG45")?11:3,cam);
  if(i)advance(100,0,0,0,0,0,0,0,0);
  syncScene(100,0);
  if(i==0||i==1||i==4||i==10||i==13||i==23||i==26){
   target45(id,0,cam);
   VectorCopy(cam,eye);yaw=cam[3];pitch=cam[4];gpuWorld();if(getenv("LOW45"))actors();else liveActors();
   char name[50];snprintf(name,sizeof name,"tv%d",id);shot31(name,i);
  }
 }
}
#endif
