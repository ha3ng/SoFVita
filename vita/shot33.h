#ifdef GLTEST
static void shot33(void){
 extern void equip27(int);
 startMission("tsr1",2);primeIntro20();skipCinema();
 syncScene(17,0);equip27(8);
 int first=-1,shots=0;
 for(int i=0;i<212;i++){
  aiming=!!getenv("ADS33");
  advance(17,90,0,0,0,0,i==125,0,0);
  syncScene(17,0);
  if(i<102)continue;
  if(fired11){first=i;shots++;}
  int n=first<0?i-150:i-first;
  if(first>=0&&n>60)break;
  gpuWorld();actors();glFinish();assert(!glGetError());
  if(i>=123)Com_Printf("TEST33 i=%d n=%d age=%d shot=%d value=%d mask=%x delay=%d reload=%d p=%.2f %.2f %.2f\n",i,n,fx11[0].duration-fx11[0].life,fired11,fx11[0].value,fx11[0].shown,fight.delay,scene.reload18,fx11[0].p[0],fx11[0].p[1],fx11[0].p[2]);
  if(i>=124&&(n<12||n%4==0)){
   char name[80];snprintf(name,sizeof name,"shot-%d.rgba",n);capture11(name);
  }
 }
 assert(shots==1&&scene.gun==8);
 Com_Printf("PASS33 shots=%d\n",shots);
}
#endif
