// Host-only, each impulse starts from the same entity state in a forked game.
#ifdef GLTEST
#include <unistd.h>
#include <sys/wait.h>
#include <cstdio>
static void impulse46(int id,edict_t *e,int shot){
 auto *sh=g_edicts+1;
 const char *c=e->classname;
 vec3_t p,d={0},a;
 bool rays=getenv("RAYS46");
 int axis=shot%6;
 d[axis/2]=axis%2?-1:1;
 if(shot==12||shot==13){
  AngleVectors(e->s.angles,d,NULL,NULL);VectorNegate(d,d);
  d[2]=shot==12?.45f:-.45f;VectorNormalize(d);
 }
 if(rays){
  float ang=shot*0.785398163f;
  VectorSet(d,cosf(ang),sinf(ang),shot<8?-.35f:.35f);
  if(getenv("PICK46")){
   if(shot<6){VectorClear(d);d[axis/2]=axis%2?-1:1;}
   else if(shot<14)d[2]=shot<10?-3.f:3.f;
   else d[2]=0;
  }
  VectorNormalize(d);
 }
 for(int k=0;k<3;k++)p[k]=(e->absmin[k]+e->absmax[k])*.5f;
 VectorMA(p,-80,d,a);
 if(rays){
  auto tr=gi.trace(a,NULL,NULL,p,sh,0x6000081);
  if(tr.startsolid||tr.ent!=e){
   fprintf(stderr,"BLOCK46 %d %d\n",id,shot);return;
  }
 }
 int original=e->movetype;

 int moved=0,cross=0,floor=0,embedded=0;
 auto trial=[&](int rounds){
  for(int j=0;j<rounds&&e->inuse&&e->takedamage&&e->classname==c;j++)
   T_Damage(e,sh,sh,d,p,a,rounds==1?45:j?12:40,rounds==1?45:j?100:40,rounds==1?DAMAGE_BULLET:j?0x20000:0x20200,rounds==1?MOD_PISTOL1:MOD_SHOTGUN);
 };
 if(rays){
  extern void runRay46(float*,float*,int);
  int hp=e->health;
  runRay46(a,d,getenv("PICK46")?0:shot&1);
  fprintf(stderr,"RAY46 %d %d %d\n",id,shot,!e->inuse||hp!=e->health);
 }else trial(shot<6?1:13);
 int start=e->movetype;
 for(int tick=0;tick<30&&e->inuse&&e->classname==c;tick++){
  if(!rays&&tick==12&&shot==13)trial(1);
  if(!e->inuse||e->classname!=c)break;
  vec3_t from;VectorCopy(e->s.origin,from);
  level.framenum++;level.time+=FRAMETIME;
  G_RunEntity(e);
  if(!e->inuse||e->classname!=c)break;
  if(VectorCompare(from,e->s.origin))continue;
  moved++;
  if(e->solid==SOLID_NOT||e->solid==SOLID_TRIGGER||e->solid==SOLID_BSP)continue;
  vec3_t delta;VectorSubtract(e->s.origin,from,delta);
  auto tr=gi.trace(from,NULL,NULL,e->s.origin,e,CONTENTS_SOLID);
  auto to=gi.trace(e->s.origin,NULL,NULL,e->s.origin,e,CONTENTS_SOLID);
  int hit=(!tr.startsolid&&tr.fraction<1 && (1-tr.fraction)*VectorLength(delta)>.125f);
  if(hit||(!tr.startsolid&&to.startsolid)){
   if(!cross)fprintf(stderr,"CROSS46 %d %s %d %d %d %s %s n=%s\n",id,c,shot,tick,int(e->movetype),vtos(from),vtos(e->s.origin),vtos(tr.plane.normal));
   cross++;if(tr.plane.normal[2]>.65f)floor++;
  }
  embedded+=to.startsolid;
 }
 int alive=e->inuse&&e->classname==c;
 fprintf(stderr,"SIM46 %d %s %d %d %d %d %d %d %d %d\n",id,c,shot,original,start,alive,moved,cross,floor,embedded);
}
static void probe46(int i,edict_t *e){
 if(const char*pick=getenv("PICK46")){
  char key[32];snprintf(key,sizeof key,",%d,",i);
  if(!strstr(pick,key))return;
 }
 for(int shot=0;shot<(getenv("RAYS46")?16:14);shot++){
  fflush(NULL);pid_t pid=fork();if(pid<0)abort();
  if(!pid){impulse46(i,e,shot);fflush(NULL);_exit(0);}
  int st=0;if(waitpid(pid,&st,0)!=pid||st)fprintf(stderr,"FAIL46 %d %d %d\n",i,shot,st);
 }
}
#endif
