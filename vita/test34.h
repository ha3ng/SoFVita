#ifdef GLTEST
static void test34(int id,int mode){
 extern void equip27(int);
 startMission("tsr1",2);primeIntro20();skipCinema();syncScene(17,0);equip27(id);
 int count=0,first=-1,frames=0;
 for(int i=0;i<310;i++){
  int hold=mode==3||id==12||id==11?54:mode==2?9:1;
  aiming=!!getenv("ADS34");
  advance(17,90,0,0,0,0,i>=125&&i<125+hold?(mode==2?2:1):0,0,0);
  syncScene(17,0);
  if(fired11){if(first<0)first=i;count++;}
  int age=first<0?-1:i-first;
  if(i>=110&&getenv("DRAW34")&&(i==110||i==120||i==124||fired11||age==1||age==3||age==7||age==14||age==24||age==36||age==55||age==80||age==110||(!count&&i%12==0))){
   gpuWorld();actors();glFinish();assert(!glGetError());
   Com_Printf("VIEW34 %d age=%d shot=%d depth=%.1f mask=%x\n",i,age,fired11,fx11[0].depth32,fx11[0].shown);
   if(first==i||age==3||age==14||age==36||(!count&&i==144)){
    char path[100];snprintf(path,sizeof path,"%02d-%d-%d.rgba",id,mode,age);capture11(path);
   }
   frames++;
  }
  if(i>=121)Com_Printf("T34 %d %d %d %d %d\n",i,scene.gun,scene.ammo,fired11,scene.reload18);
 }
 Com_Printf("DONE34 id=%d mode=%d shots=%d first=%d frames=%d\n",id,mode,count,first,frames);
}
#endif
