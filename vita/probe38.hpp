#ifdef GLTEST
// Keep the forked damage experiment isolated from the running script.
struct PropState38 { const char *name; int flags; float freed; };
static PropState38 prev38[8192];
extern "C" int track38(int tick,int requested,float*eye){
 int n=globals.num_edicts; if(n>8192)abort();
 if(tick<0)memset(prev38,0,sizeof prev38);
 int fired=0;
 for(int i=2;i<n;i++){
  auto*e=g_edicts+i;
  auto&old=prev38[i];
  if(!e->inuse||!e->classname||e->ai||e->client){old={};continue;}
  const char*c=e->classname;
  if(tick<0&&!getenv("USES38")&&!strcmp(c,"script_runner"))fprintf(stderr,"RUNNER38 %d %s %d %d\n",i,e->targetname?e->targetname:"-",!!e->use,e->sg_script);
  if(requested==i&&e->use&&!strcmp(c,"script_runner")){
   fprintf(stderr,"START38 %d %s %d\n",i,e->targetname?e->targetname:"-",tick);
   e->use(e,g_edicts+1,g_edicts+1);fired=i;continue;
  }
  int f=(e->takedamage?1:0)|(e->solid?2:0)|((e->svflags&SVF_NOCLIENT)?0:4)|(e->use?8:0)|(e->die?16:0);
  if(old.name==c&&old.flags==f&&old.freed==e->freetime)continue;
  int before=old.name==c&&old.freed==e->freetime?old.flags:0;
  old={c,f,e->freetime};
  if(!((f|before)&1)&&strncmp(c,"misc_",5)&&strncmp(c,"func_",5)&&strncmp(c,"light_",6)&&strncmp(c,"environ_",8))continue;
  if(tick<0){
   if(!getenv("USES38")&&e->use&&e->targetname)fprintf(stderr,"USE38 %d %s %s %d\n",i,c,e->targetname,f);
   continue;
  }
  fprintf(stderr,"CHANGE38 %d %d %s %s %d %d %d %d %d\n",tick,i,c,e->targetname?e->targetname:"-",before,f,e->health,e->material,e->surfacetype);
  if(!(f&1)||!((f&~before)&23))continue;
  fprintf(stderr,"SHOT38 %d\n",i);
  testDamage38(i,n,e,c,eye);
 }
 return fired;
}
#endif
#ifdef GLTEST
extern "C" void advanceUse38(float*);
extern "C" void uses38(float*eye){
 int n=globals.num_edicts;
 for(int i=2;i<n;i++){
  auto*e=g_edicts+i;
  const char*c=e->classname;
  if(!e->inuse||!c||!e->use||e->ai||e->client)continue;
  if(strncmp(c,"misc_",5)&&strncmp(c,"environ_",8)&&strncmp(c,"light_",6)&&strcmp(c,"func_trigger_brush")&&strcmp(c,"func_wall")&&strcmp(c,"func_breakable_brush")&&strcmp(c,"func_explosive")&&strcmp(c,"func_ignite"))continue;
  fprintf(stderr,"ACT38 %d %s %s %d %d %d\n",i,c,e->targetname?e->targetname:"-",e->spawnflags,e->takedamage,e->health);
  fflush(NULL);pid_t pid=fork();if(pid<0)abort();
  if(!pid){
   resetIO37();
   vec3_t p;
   for(int k=0;k<3;k++)eye[k]=p[k]=e->solid?(e->absmin[k]+e->absmax[k])*.5f:e->s.origin[k];
   auto*source=g_edicts;
   for(int j=2;j<n;j++)if(g_edicts[j].inuse&&g_edicts[j].classname&&!strcmp(g_edicts[j].classname,"script_runner")){source=g_edicts+j;break;}
   track38(-1,0,eye);
   e->use(e,source,g_edicts+1);
   track38(0,0,eye);
   for(int tick=1;tick<=35;tick++){advanceUse38(p);track38(tick,0,eye);}
   fprintf(stderr,"FIN38 %d %d %d\n",i,e->inuse,e->takedamage);
   fflush(NULL);_exit(0);
  }
  int st=0;waitpid(pid,&st,0);fprintf(stderr,"EXIT38 %d %d\n",i,st);
 }
}
#endif
#ifdef GLTEST
#include "../src/merc/game/src/effects/fx.h"
extern "C" void send38(int type,float*p){
 if(type==44)fx::LargeExplosion(p,255);
 if(type==26)fx::SmokeBurst(p,50);
 if(type==52)fx::Dust(p,20);
}
#endif
#ifdef GLTEST
extern "C" int utility38(int goggles){
 if(!goggles)g_edicts[1].health=60;
 return goggles?IT_GOGGLES:IT_MEDKIT;
}
#endif
