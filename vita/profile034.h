// Host-only timer and sampled call chains for the late subway encounter.
#ifdef __APPLE__
#include <signal.h>
#include <sys/time.h>
#include <mach-o/dyld.h>
#include <execinfo.h>
static void *stacks034[6000][42];
static volatile sig_atomic_t used034;
static int len034[6000];
static void sample034(int sig){
 int n=used034;if(n>=6000)return;
 len034[n]=backtrace(stacks034[n],42);used034=n+1;
}
static void capture034(int enable){
 if(!getenv("PROFILE034"))return;
 if(enable){
  sample034(0);used034=0;signal(SIGALRM,sample034);
  struct itimerval tm={{0,300},{0,300}};setitimer(ITIMER_REAL,&tm,NULL);
 }else{
  struct itimerval tm={0};setitimer(ITIMER_REAL,&tm,NULL);
  for(int i=0;i<used034;i++){
   printf("STACK034");
   for(int k=2;k<len034[i];k++)printf(" %lx",(unsigned long)stacks034[i][k]-_dyld_get_image_vmaddr_slide(0));
   printf("\n");
  }
 }
}
#else
static void capture034(int enable){}
#endif
static void route034(void){
 extern void visit034(float*,int);
 extern unsigned checks44,rests44,wakes44;
 FILE*f=fopen(getenv("ROUTE034"),"r");if(!f)Com_Error(1,"route");
 startMission("tsr1",2);primeIntro20();skipCinema();
 vec3_t pos;int n=0;
 while(fscanf(f,"%f,%f,%f",pos,pos+1,pos+2)==3){
  if(n==43)capture034(1);
  visit034(pos,0);
  extern unsigned idleFar036,idleHidden036,near036;
  idleFar036=idleHidden036=near036=0;
  checks44=rests44=wakes44=0;clock_t start=clock();
  for(int j=0;j<20;j++){
   if(j==10&&!getenv("NOKILL034"))visit034(pos,1);
   advance(100,90,0,0,0,0,0,0,0);
   if(getenv("STAGE039")){
    extern unsigned tick039[19];
    printf("STAGE039 %d %d",n,j);
    for(int k=0;k<19;k++)printf(" %u",tick039[k]);
    puts("");
   }
  }
  printf("ROUTE034 %d %d %d %d %u %u %.3f\n",n++,(int)pos[0],(int)pos[1],scene.hp,checks44,rests44,1e6*(clock()-start)/CLOCKS_PER_SEC/20);
  printf("IDLE036 %d %u %u %u\n",n-1,idleFar036,idleHidden036,near036);
 }
 capture034(0);fclose(f);
}
