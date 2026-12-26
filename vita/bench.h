#if defined(__APPLE__) && defined(__aarch64__)
#include <signal.h>
#include <dlfcn.h>
static volatile uintptr_t native[50000];
#include <sys/time.h>
#include <mach-o/dyld.h>
#include <time.h>
static volatile unsigned pcbuf[50000],pcn;
static void samplepc(int n,siginfo_t*sig,void*ctx){
 if(pcn<50000)native[pcn]=((ucontext_t*)ctx)->uc_mcontext->__ss.__pc;
 if(pcn<50000)pcbuf[pcn++]=(unsigned)(((ucontext_t*)ctx)->uc_mcontext->__ss.__pc-_dyld_get_image_vmaddr_slide(0));
}
static void bench(void){
 startMission("tsr1",2);
 for(int i=0;i<55;i++)advance(20,90,0,0,0,0,0,i==6,0);
 put("cheats","1");strcpy(arg[0],"heretic");ge->ClientCommand(sv_player);arg[0][0]=0;
 struct sigaction act={0};act.sa_sigaction=samplepc;act.sa_flags=SA_SIGINFO;sigaction(SIGPROF,&act,NULL);
 struct itimerval t={{0,1000},{0,1000}};setitimer(ITIMER_PROF,&t,NULL);
 int spots[][3]={{-576,1520,-92},{-8,1329,-92},{339,1041,-150},{930,1174,-200},{1264,1432,-200},{1413,1282,-200}};
 for(int r=0;r<6;r++){
  edict_t*p=sv_player;for(int k=0;k<3;k++){p->s.origin[k]=spots[r][k];p->client->ps.pmove.origin[k]=spots[r][k]*8;}
  SV_LinkEdict(p);clock_t st=clock();
  for(int i=0;i<600;i++)advance(i%3?17:16,0,0,0,0,0,i%100<20,0,0);
  Com_Printf("BENCH %d %.2f ms player %.0f %.0f %.0f hp %d\n",r,(clock()-st)*1000./CLOCKS_PER_SEC,scene.eye[0],scene.eye[1],scene.eye[2],scene.hp);
 }
 t=(struct itimerval){0};setitimer(ITIMER_PROF,&t,NULL);
 extern unsigned worldQueries,worldHits;Com_Printf("BENCH cache %u/%u\n",worldHits,worldQueries);
 FILE*ext=fopen("external10.log","w");for(int j=0;j<pcn;j++){Dl_info d;if(dladdr((void*)native[j],&d)&&d.dli_sname)fprintf(ext,"%s\n",d.dli_sname);}fclose(ext);
 FILE*o=fopen("pc10.bin","wb");fwrite((const void*)pcbuf,4,pcn,o);fclose(o);
}
#endif
