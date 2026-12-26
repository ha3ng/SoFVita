// SPDX-License-Identifier: GPL-2.0-or-later
#ifdef GLTEST
#include <unistd.h>
#include <sys/wait.h>
#include <cstdio>
extern "C" void resetIO37();
extern "C" void chain38(float*);
static void testDamage38(int i,int n,edict_t*e,const char*c,float*eye){
 if(getenv("PROBE46")){probe46(i,e);return;}
  fflush(NULL);pid_t pid=fork();if(pid<0)abort();
  if(!pid){
   resetIO37();
   vec3_t p,d={1,0,0},a;
   for(int k=0;k<3;k++)eye[k]=p[k]=(e->absmin[k]+e->absmax[k])*.5f;
   VectorMA(p,-48,d,a);
   auto*sh=g_edicts+1;
   for(int j=0;j<2&&e->inuse&&e->takedamage;j++){
    int dmg=j?std::max(1000,e->health+50):10;
    T_Damage(e,sh,sh,d,p,a,dmg,0,DAMAGE_BULLET,MOD_SHOTGUN);
    fprintf(stderr,"DMG37 %d %d %d %d\n",j,e->inuse,e->health,(int)e->takedamage);
   }
   if(getenv("STORY38")){
    chain38(p);
    fflush(NULL);_exit(0);
   }
   for(int tick=1;tick<=15;tick++){
    if(tick==3&&e->inuse&&e->takedamage&&!strcmp(c,"misc_generic_fire_extinguisher")){
     fprintf(stderr,"LEAK37 %d %d\n",e->s.sound,e->health);
     T_Damage(e,sh,sh,d,p,a,1000,0,DAMAGE_BULLET,MOD_SHOTGUN);
    }
    level.time+=FRAMETIME;level.framenum++;
    for(int k=i;k<globals.num_edicts;k++){
     if(k!=i&&k<n)continue;
     auto*t=g_edicts+k;
     if(t->inuse&&t->think&&t->nextthink>0&&t->nextthink<=level.time+.001f){
      auto cb=t->think;t->nextthink=0;cb(t);
     }
    }
   }
   fflush(NULL);_exit(0);
  }
  int st=0;waitpid(pid,&st,0);fprintf(stderr,"END37 %d %d\n",i,st);
}
extern "C" void sweep37(float*eye){
 int n=globals.num_edicts;
 for(int i=2;i<n;i++){
  auto*e=g_edicts+i;const char*c=e->classname;
  if(!e->inuse||!c||e->ai||e->client)continue;
  bool prop=!strncmp(c,"misc_",5)||!strncmp(c,"light_",6)||!strncmp(c,"func_",5)||!strncmp(c,"environ_",8);
  if(!prop&&!e->takedamage)continue;
  fprintf(stderr,"OBJ37 %d %s %d %d %d %d %d %d %d %d\n",i,c,e->spawnflags,e->health,e->material,e->surfacetype,(int)e->takedamage,!!e->die,!!e->pain,!!e->ghoulInst);
  if(!e->takedamage)continue;
  testDamage38(i,n,e,c,eye);
 }
}
#endif
#ifdef GLTEST
extern "C" int hitProp37(const char*name,float*eye){
 for(int i=2;i<globals.num_edicts;i++){
  auto*e=g_edicts+i;
  if(!e->inuse||!e->takedamage||!e->classname||strcmp(e->classname,name))continue;
  if(!strcmp(name,"misc_generic_barrel_chemical")&&i!=403)continue;
  vec3_t p,a,d={1,0,0};
  for(int k=0;k<3;k++)p[k]=(e->absmin[k]+e->absmax[k])*.5f;
  VectorMA(p,-48,d,a);VectorCopy(a,eye);
  auto*sh=g_edicts+1;
  T_Damage(e,sh,sh,d,p,a,10,0,DAMAGE_BULLET,MOD_SHOTGUN);
  if(e->inuse&&e->takedamage)T_Damage(e,sh,sh,d,p,a,1000,0,DAMAGE_BULLET,MOD_SHOTGUN);
  return i;
 }
 return 0;
}
#endif

#include "probe38.hpp"
