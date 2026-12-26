// SPDX-License-Identifier: GPL-2.0-or-later
// Host-only test. Drive actual entity callbacks without requiring scripted traversal.
#include "../src/merc/game/src/g_local.h"
#include <cstring>
extern "C" int resolve020(const char *skin){
 char model[64],team[64];
 return PModel_Resolve(skin,model,sizeof model,team,sizeof team)&&!strcasecmp(model,skin);
}
extern "C" int model020(const char*skin){
 return g_edicts[1].ghoulInst && !strcasecmp(g_edicts[1].client->modelname,skin);
}
extern "C" int hitProp14(const char*name,float*eye){
 for(int i=2;i<globals.num_edicts;i++){
  edict_t *e=g_edicts+i;
  if(!e->inuse||!e->classname||strcmp(name,e->classname)||!e->die)continue;
  if(!strcmp(name,"func_breakable_brush")&&e->material!=7)continue;
  vec3_t p;
  for(int k=0;k<3;k++)eye[k]=p[k]=(e->absmin[k]+e->absmax[k])*.5f;
  e->health=-1;
  e->die(e,g_edicts+1,g_edicts+1,500,p);
  return i;
 }
 return -1;
}
extern "C" void probeFX16(const char*name,float*p,float*d,int beam){
 int id=gi.effectindex(name);
 if(beam)FX_EffectBeam(id,p,d,MULTICAST_PVS);else FX_EffectDir(id,p,d,MULTICAST_PVS);
}
extern "C" void equip18(int id){
 auto*inv=g_edicts[1].client->inv;
 if(id==1)inv->SwitchToWeapon(WP_KNIFE);
 else inv->AddItems(IT_GRENADE,2,5);
}
extern "C" int flight18(int type,float*pos,float*angle){
 for(int i=2;i<globals.num_edicts;i++){
  auto*e=g_edicts+i;if(!e->inuse||!e->classname||!e->ghoulInst)continue;
  const char*names[]={"flashpack","thrown_knife","grenade","C4","claymore","tripmine"};
  if(type<0||type>5)return 0;
  if(strcmp(names[type],e->classname))continue;
  VectorCopy(e->s.origin,pos);VectorCopy(e->s.angles,angle);return i;
 }return 0;
}
extern "C" void door20(int which){
 for(int i=2;i<globals.num_edicts;i++){
  auto*e=g_edicts+i;
  if(e->inuse&&e->targetname&&!strcmp(e->targetname,which==87?"t54":which==86?"t64":"tdoor")&&e->use){
   e->use(e,g_edicts+1,g_edicts+1);return;
  }
 }
}
extern "C" void pistol20(int k){
 auto*inv=g_edicts[1].client->inv;
 auto w=k?WP_PISTOL2:WP_PISTOL1;
 if(k)inv->GiveWeapon(w,9);
 inv->SwitchToWeapon(w);
}

extern "C" void rifle21(){
 auto*inv=g_edicts[1].client->inv;
 inv->GiveWeapon(WP_ASSAULT,-1);inv->SwitchToWeapon(WP_ASSAULT);
}
extern "C" int use26(const char*target){
 int fired=0;
 for(int j=2;j<globals.num_edicts;j++){
  edict_t*e=g_edicts+j;
  if(e->inuse&&e->targetname&&!strcasecmp(e->targetname,target)&&e->use&&e->classname&&!strcasecmp(e->classname,"script_runner")){
   gi.dprintf("RUN26 id=%d target=%s\n",j,target);
   e->use(e,g_edicts+1,g_edicts+1);fired=j;
  }
 }
 return fired;
}
extern "C" void stageSam26(){
 for(int j=2;j<globals.num_edicts;j++){
  edict_t*e=g_edicts+j;
  if(!e->inuse||!e->targetname||strcasecmp(e->targetname,"hudsam"))continue;
  if(e->use)e->use(e,g_edicts+1,g_edicts+1);
  VectorSet(e->s.origin,952,-320,128);gi.linkentity(e);
 }
}
#include "../src/merc/game/src/ai/ai_api.h"
#include "../src/merc/game/src/damage/g3_local.h"
extern "C" void diagnostic33(){G3_Printf("Couldn't find left leg death!\n");}
#include "../src/merc/game/src/script/script_host.h"
extern "C" int ai27(){
 int crouch=0,wake=0;
 for(int j=2;j<globals.num_edicts;j++){
  auto*e=g_edicts+j;
  if(!e->inuse||!e->ai||e->health<=0)continue;
  if(!wake&&(e->spawnflags&om_ai::SF_DORMANT)){
   om_script::AiCommand cmd;cmd.command=186;cmd.duration=.3f;
   om_ai::ScriptCommand(e,cmd);
   wake=e->ai->awake&&!(e->spawnflags&om_ai::SF_DORMANT);
  }
  auto*b=e->g3body;
  if(!b||crouch)continue;
  const G3Anim*a=Anim_Human("cch_a_fwd_ms_2");if(!a||!b->HasAnim(a))continue;
  const G3Anim*prev=b->cur;b->cur=a;
  G3MoveInput in={};in.posture=POSTURE_CROUCH;in.target=g_edicts+1;in.aiming=true;
  VectorCopy(in.target->s.origin,in.aimPoint);
  const G3Anim*r=b->ChooseStand(in);
  if(r)gi.dprintf("AIM27 ent=%d record=%s posture=%d\n",j,r->name,r->posture);
  crouch=r&&r->posture==POSTURE_CROUCH;
  b->cur=prev;
 }
 gi.dprintf("AI27 crouch=%d wake=%d\n",crouch,wake);
 return crouch+2*wake;
}
extern "C" void heli27(float*p){
 vec3_t zero={0};
 for(int type:{0,10,14}){G3FX_Sparks(type,p,zero);p[0]+=8;}
}
extern "C" void protect026(void){
 g_edicts[1].flags|=FL_GODMODE;
 g_edicts[1].health=100;
}
extern "C" void equip27(int weapon){
 auto*inv=g_edicts[1].client->inv;
 inv->GiveWeapon(weapon,-1);inv->SwitchToWeapon(weapon);
}

extern "C" int inventory28(int item,int give){
 auto*inv=g_edicts[1].client->inv;
 if(give)inv->AddItems(item,give,-1);
 return inv->ItemCount(item);
}
#include "probe46.hpp"
#include "probe37.hpp"
#ifdef GLTEST
#include "visit034.hpp"
extern "C" void battle42(int kill){
 int n=0;
 for(int i=2;i<globals.num_edicts;i++){
  auto*e=g_edicts+i;
  if(!e->inuse||!e->classname||strncmp(e->classname,"m_nyc_",6)||!e->ghoulInst||!e->g3body)continue;
  if(kill){
   if(e->health<=0||!e->takedamage||e->solid==SOLID_NOT||(e->svflags&SVF_NOCLIENT))continue;
   vec3_t d={1,0,0},s;VectorMA(e->s.origin,-37,d,s);
   T_Damage(e,g_edicts+1,g_edicts+1,d,e->s.origin,s,e->health+5,0,0,MOD_SHOTGUN);
   if(++n==kill)break;
  }else if(e->health<=0){
   gi.dprintf("STATE44 %d solid=%d ground=%d vel=%s av=%s hp=%d\n",i,e->solid,e->groundentity?int(e->groundentity-g_edicts):-1,vtos(e->velocity),vtos(e->avelocity),e->health);
   gi.dprintf("HULL42 %d %s %s %s %s\n",i,e->classname,vtos(e->s.origin),vtos(e->mins),vtos(e->maxs));
  }
 }
 if(kill)gi.dprintf("DEAD42 n=%d\n",n);
}
#endif
extern "C" int hp45(int i){return g_edicts[i].health;}
#ifdef GLTEST
extern "C" void allTV45(int phase){
 for(int i=2;i<globals.num_edicts;i++){
  auto*e=g_edicts+i;
  if(!e->inuse||!e->classname||strncmp(e->classname,"misc_generic_tv_",16))continue;
  vec3_t d,s;AngleVectors(e->s.angles,d,NULL,NULL);VectorMA(e->s.origin,80,d,s);VectorNegate(d,d);
  if(phase==1&&e->takedamage){
   for(int j=0;j<13&&e->inuse;j++)T_Damage(e,g_edicts+1,g_edicts+1,d,e->s.origin,s,j?12:40,j?100:40,0x20000,MOD_SHOTGUN);
  }
  trace_t tr=gi.trace(e->s.origin,e->mins,e->maxs,e->s.origin,e,MASK_SOLID);
  gi.dprintf("CHECK45 %d %d %s hp=%d solid=%d type=%d p=%s\n",phase,i,e->classname,e->health,tr.startsolid,int(e->movetype),vtos(e->s.origin));
 }
}
#endif
#ifdef GLTEST
extern "C" int pair013(int kill){
 static edict_t *targets[2];int n=0;
 if(kill<0){
  for(int i=2;i<globals.num_edicts&&n<2;i++){
   edict_t*e=g_edicts+i;
   if(!e->inuse||!e->classname||strncmp(e->classname,"m_nyc_mskinhead",15)||!e->g3body||!e->ghoulInst||e->health<=0||!e->takedamage||e->solid==SOLID_NOT||(e->svflags&SVF_NOCLIENT))continue;
   targets[n]=e;
   VectorSet(e->s.origin,926-n*60,913+n*56,-209);
   e->s.angles[1]=-90;gi.linkentity(e);
   gi.dprintf("PAIR013 target %d %s\n",i,e->classname);n++;
  }
  return n;
 }
 for(int i=0;i<kill;i++){
  edict_t*e=targets[i];vec3_t d={0,1,0},s;VectorMA(e->s.origin,-37,d,s);
  T_Damage(e,g_edicts+1,g_edicts+1,d,e->s.origin,s,e->health+5,0,0,MOD_SHOTGUN);
  if(e->health<=0)n++;
 }
 return n;
}
#endif
#ifdef GLTEST
extern "C" void fire36(float*,float*,int);
extern "C" int fixture014(int style){
 int hanging=0,caged=0,found=0;
 for(int i=2;i<globals.num_edicts;i++){
  edict_t*e=g_edicts+i;
  if(!e->inuse||!e->classname||strncmp(e->classname,"light_generic_",14))continue;
  if(!style){
   if(!strcmp(e->classname,"light_generic_caged")&&!e->takedamage)caged++;
   if(!strcmp(e->classname,"light_generic_hanging")&&e->takedamage&&e->health>900000&&e->pain)hanging++;
   continue;
  }
  if(e->style!=style||!e->die||!e->takedamage)continue;
  if(e->spawnflags&1) e->use(e,g_edicts+1,g_edicts+1);
  gi.dprintf("LIGHT014 %s style=%d hp=%d flags=%d\n",e->classname,style,e->health,e->spawnflags);
  if(!getenv("HIT014"))return 1;
  vec3_t p,s,d={0,0,1};VectorCopy(e->s.origin,p);VectorMA(p,-40,d,s);
  if(getenv("FIRE014")){
   int shot=0;
   for(;e->inuse&&shot<16;shot++)fire36(s,d,1);
   gi.dprintf("FIRE014 style=%d shots=%d hp=%d alive=%d\n",style,shot,e->health,e->inuse);
  }else T_Damage(e,g_edicts+1,g_edicts+1,d,p,s,e->health+20,0,0,MOD_SHOTGUN);
  if(!e->inuse)found++;
 }
 gi.dprintf("FIXTURE014 caged=%d hanging=%d broken=%d\n",caged,hanging,found);
 return style?found:caged==14&&hanging==10;
}
#endif
#ifdef GLTEST
#include "../src/merc/game/src/damage/g3_local.h"
extern "C" float bottom015(void*,float,const float*);
static edict_t* samples015[16];
extern "C" int drops015(int stage){
 const int zones[]={11,12,9,10,20,21,16,18};
 if(!stage){
  edict_t*ch=nullptr;
  for(int i=2;i<globals.num_edicts;i++){
   edict_t*e=g_edicts+i;
   if(e->inuse&&e->classname&&!strncmp(e->classname,"m_nyc_mskinhead",15)&&e->g3body&&e->g3body->gore&&e->ghoulInst&&e->health>0){ch=e;break;}
  }
  if(!ch)return 0;
  auto*inst=ch->g3body->Inst();inst->Play(G3G_Sequence(inst,G3G_ModelDirOfInst(inst),"std_istand_n_a_n"),level.time,0,true,ghoul::kPlayLoop,false,false);
  for(int i=0;i<16;i++){
   edict_t*e=i<8?ch->g3body->gore->Sever(zones[i],-1,false,vec3_origin,false):DropWeaponItem(ch,2+i-8,0);
   samples015[i]=e;if(!e)continue;
   VectorSet(e->s.origin,892+(i%4)*20,820+i/4*22,-157);VectorClear(e->velocity);
   if(getenv("STEP015")){
    bool found=false;
    for(int x=530;x<930&&!found;x+=4)for(int y=680;y<1000;y+=4){
     vec3_t a={(float)x,(float)y,-88},b={(float)x,(float)y,-245},mn={-2,-2,-3},mx={2,2,3};
     auto tr=gi.trace(a,mn,mx,b,e,MASK_SOLID);
     if(tr.startsolid||tr.fraction==1||tr.endpos[2]>-130||tr.plane.normal[2]<.999)continue;
     vec3_t wide={-12,-12,-3},wide2={12,12,3};
     auto step=gi.trace(a,wide,wide2,b,e,MASK_SOLID);
     float rise=step.endpos[2]-tr.endpos[2];
     if(step.startsolid||rise<5||rise>16||step.plane.normal[2]<.999)continue;
     VectorCopy(a,e->s.origin);found=true;break;
    }
    assert(found);
   }
   if(getenv("WALL015")){
    bool found=false;
    for(int x=800;x<=1050&&!found;x+=4)for(int y=700;y<=1020;y+=4){
     vec3_t a={(float)x,(float)y,-157},b={(float)x,(float)y,-240},mn={-2,-2,-3},mx={2,2,3};
     auto tr=gi.trace(a,mn,mx,b,e,MASK_SOLID);
     if(tr.startsolid||fabs(tr.endpos[2]+213)>1)continue;
     vec3_t wide={-12,-12,-3},wide2={12,12,3};
     if(!gi.trace(a,wide,wide2,a,e,MASK_SOLID).startsolid)continue;
     VectorCopy(a,e->s.origin);found=true;break;
    }
    assert(found);
   }
   e->groundentity=NULL;gi.linkentity(e);
  }
  return 1;
 }
 int n=0;
 for(int i=0;i<16;i++){
  edict_t*e=samples015[i];if(!e||!e->inuse||!e->ghoulInst)continue;
  vec3_t f,l,u,z,up,end;G3_EntityAxes(e,f,l,u);VectorSet(z,f[2],l[2],u[2]);
  gi.dprintf("STATE015 flags=%x count=%d mov=%d vel=%s avel=%s\n",e->g3flags,e->count,e->movetype,vtos(e->velocity),vtos(e->avelocity));
  float lo=bottom015(e->ghoulInst,level.time,z);
  VectorCopy(e->s.origin,up);up[2]+=16;VectorCopy(up,end);end[2]-=150;
  trace_t tr=gi.trace(up,NULL,NULL,end,e,MASK_SOLID);
  gi.dprintf("DROP015 %d %s pos=%.2f floor=%.2f mins=%.2f mesh=%.2f gap=%.2f ground=%d pitch=%.0f pickup=%d\n",i,e->classname,e->s.origin[2],tr.endpos[2],e->mins[2],lo,e->s.origin[2]+lo-tr.endpos[2],e->groundentity?int(e->groundentity-g_edicts):-1,e->s.angles[0],int(WeaponItemAvailable(e)));
  if(e->groundentity&&fabs(e->s.origin[2]+lo-tr.endpos[2])<1)n++;
 }
 int took=WeaponItemTake(samples015[12],g_edicts+1);
 gi.dprintf("CONTACT015 %d take=%d\n",n,took);
 assert(took&&n==16);
 return n;
}
#endif
#ifdef GLTEST
extern "C" int breakCorpse032(int id){
 edict_t*e=g_edicts+id;
 if(!e->ghoulInst||!e->g3body||!e->g3body->gore||e->health>0)return 0;
 G3Hit h={};h.targ=e;h.attacker=h.inflictor=g_edicts+game.maxclients;
 h.dir[2]=1;h.damage=250;h.dflags=DMGF_EXPLOSIVE;
 VectorCopy(e->s.origin,h.point);VectorCopy(e->s.origin,h.origin);
 e->g3body->gore->Gib(h);
 return e->g3body->gibbed;
}
extern "C" void testKill018(int target,int killer){
 edict_t*e=g_edicts+target,*att=g_edicts+killer;
 vec3_t d={1,0,0};
 e->client->spawnprotect_time=0;
 T_Damage(e,att,att,d,e->s.origin,d,300,0,DAMAGE_NO_PROTECTION,MOD_SHOTGUN);
}
extern "C" void nearBot018(float*cam){
 edict_t*e=g_edicts+game.maxclients;
 VectorCopy(e->s.origin,cam);cam[2]+=27;
 vec3_t end;VectorCopy(cam,end);end[1]-=105;
 auto tr=gi.trace(cam,NULL,NULL,end,e,MASK_SOLID);
 VectorCopy(tr.endpos,cam);
}
#endif

extern "C" const char*seq18(void*,float);
extern "C" void pieceBounds015(void*,float,float*,float*);
extern "C" void motion023(int tick){
 for(int i=3;i<=game.maxclients;i++){
  auto &e=g_edicts[i];if(!e.inuse||!e.client||!e.ghoulInst||e.deadflag||e.health<=0)continue;
  fprintf(stderr,"MOVE023 %d %d %.3f %.3f %.3f %.3f %.3f %s %s %s %d %d\n",tick,i,e.s.origin[0],e.s.origin[1],e.s.origin[2],e.velocity[0],e.velocity[1],seq18(e.ghoulInst,level.time),e.client->pm_anim,e.client->modelname,!!e.groundentity,e.health);
 }
}
extern "C" void corpseAudit021(int tick){
 for(int i=1;i<=game.maxclients;i++){
  auto &e=g_edicts[i];if(!e.inuse||!e.client)continue;
  auto name=e.client->pers.netname;
  if(tick==395)fprintf(stderr,"NAME022 %d %s %s\n",i,name,e.client->modelname);
  assert(*name&&!strcasecmp(name,e.client->modelname));
  for(int j=1;j<i;j++)if(g_edicts[j].inuse&&g_edicts[j].client)
   assert(strcasecmp(name,g_edicts[j].client->pers.netname));
 }
 for(int i=1;i<globals.num_edicts;i++){
  edict_t*e=g_edicts+i;
  if(!e->inuse||!e->ghoulInst||!e->classname)continue;
  const char *seq=seq18(e->ghoulInst,level.time);
  if(!e->client&&strcmp(e->classname,"bodyque"))continue;
  if(e->client&&!e->deadflag&&e->health>0&&e->velocity[0]==0&&e->velocity[1]==0&&strstr(seq,"WAIM"))
   fprintf(stderr,"STILL021 %d %d %s %s\n",tick,i,e->client->modelname,seq);
  float mn[]={9999,9999,9999},mx[]={-9999,-9999,-9999};
  pieceBounds015(e->ghoulInst,level.time,mn,mx);
  fprintf(stderr,"BODY021 %d %d %s %s hp=%d dead=%d flags=%x %.1f %.1f %.1f z=%.1f\n",tick,i,e->classname,seq18(e->ghoulInst,level.time),e->health,e->deadflag,e->svflags,mx[0]-mn[0],mx[1]-mn[1],mx[2]-mn[2],mn[2]);
 }
}
#ifdef GLTEST
extern "C" void fire36(float*,float*,int);
int ExactShot19(edict_t*,const vec3_t,const vec3_t,float,vec3_t);
extern "C" int blastBot021(int corpse,float *eye){
 for(int i=2;i<globals.num_edicts;i++){
  edict_t*e=g_edicts+i;
  if(!e->inuse||!e->ghoulInst||!e->g3body||!e->classname)continue;
  if(corpse?strcmp(e->classname,"bodyque")!=0:!e->client||e->deadflag)continue;
  gi.dprintf("TARGET021 id=%d solid=%d damage=%d hp=%d\n",i,e->solid,e->takedamage,e->health);
  vec3_t dir={1,0,0},start,hit,end;
  if(corpse){dir[0]=0;dir[2]=-1;}
  for(int y=-14;y<=14;y+=2)for(int z=corpse?-15:34;corpse?z<=15:z>4;z+=corpse?2:-2){
   VectorCopy(e->s.origin,start);start[1]+=y;
   if(corpse){start[0]+=z;start[2]+=36;}else{start[0]-=34;start[2]+=z;}
   VectorMA(start,90,dir,end);
   if(gi.trace(start,NULL,NULL,end,g_edicts+1,MASK_SHOT).ent!=e)continue;
   int zone=ExactShot19(e,start,dir,90,hit);Dmg_ShotClear();
   if(zone<0||zone>=26||(!corpse&&zone>1))continue;
   if(!corpse){e->health=25;e->client->spawnprotect_time=0;}
   auto*g=e->g3body->gore;
   auto&z21=g->zones[zone];
   gi.dprintf("ZONE021 owner=%d shown=%d wound=%d cap=%d dmg=%d seg=%d bolt=%d\n",z21.owner,g->OwnerShown(zone),z21.woundMesh,z21.bodyCap,z21.damage,z21.segment,z21.goreBolt);
   gi.dprintf("BLAST021 corpse=%d zone=%d\n",corpse,zone);
   VectorCopy(start,eye);fire36(start,dir,1);
   gi.dprintf("AFTER021 shown=%d dmg=%d level=%d hp=%d\n",g->OwnerShown(zone),z21.damage,z21.level,e->health);
   return e->takedamage&&e->health<=0&&!g->OwnerShown(zone)&&z21.damage>0;
  }
 }
 return 0;
}
#endif
#ifdef GLTEST
#include <ctime>
extern "C" unsigned rays041[5];
extern "C" void checkFile042(void*,float);
extern "C" void testRays041(){
 if(getenv("CHUNK042")){
  for(int i=1;i<globals.num_edicts;i++)if(g_edicts[i].inuse&&g_edicts[i].ghoulInst)checkFile042(g_edicts[i].ghoulInst,level.time);
  checkFile042(nullptr,0);
 }
 int actors=0,total=0,hits=0;
 unsigned hash=1;
 memset(rays041,0,sizeof rays041);
 auto start=clock();
 for(int i=2;i<globals.num_edicts;i++){
  edict_t*e=g_edicts+i;
  if(i==381)fprintf(stderr,"ENTITY041 381 %s\n",e->classname?e->classname:"-");
  if(!e->inuse||!e->ghoulInst||!e->g3body)continue;
  actors++;
  for(int side=0;side<3;side++)for(int y=-18;y<=18;y+=6)for(int z=-36;z<=44;z+=4){
   float origin[3]={-100.f,(float)y,(float)z},dir[3]={1,0,0};
   if(side){std::swap(origin[0],origin[side]);std::swap(dir[0],dir[side]);}
   ghoul::HitRecord out[64];
   int n=e->ghoulInst->TraceRay(level.time,origin,dir,out,64);
   total++;hits+=n;
   for(int h=0;h<n;h++)hash=hash*33u+out[h].part;
  }
 }
 fprintf(stderr,"TEST041 models=%d rays=%d hits=%d parts=%u reuse=%u fresh=%u us=%d\n",actors,total,hits,hash,rays041[1],rays041[2],int((clock()-start)*1000000./CLOCKS_PER_SEC));
 assert(actors&&total&&hits);
}
#endif
#ifdef GLTEST
extern "C" void killPlayer043(void){
 edict_t *p=g_edicts+1;
 vec3_t dir={0,0,1};
 T_Damage(p,g_edicts,g_edicts,dir,p->s.origin,p->s.origin,1000,0,DAMAGE_NO_PROTECTION,MOD_SHOTGUN);
 assert(p->health<=0);
}
#endif
#ifdef GLTEST
extern "C" void origin043(float *point){VectorCopy(g_edicts[1].s.origin,point);}
#endif
extern "C" int mount045(int step){
 edict_t*p=g_edicts+1;
 for(int i=2;i<globals.num_edicts;i++){
  edict_t*g=g_edicts+i;
  if(!g->inuse||!g->classname||strcmp(g->classname,"misc_generic_train")||!g->targetname||strcmp(g->targetname,"train2"))continue;
  if(step<0){p->groundentity=NULL;return i;}
  g->s.origin[1]=-995+60*step;gi.linkentity(g);
  VectorCopy(g->s.origin,p->s.origin);p->s.origin[2]+=g->maxs[2]-p->mins[2];
  p->groundentity=g;p->client->ps.remote_type=0;p->client->ps.stats[1]=100;
  return i;
 }
 return 0;
}
extern "C" void subway046(int n){
 for(int i=2;i<globals.num_edicts;i++){
  edict_t*g=g_edicts+i;
  if(!g->inuse||!g->classname||strcmp(g->classname,"misc_generic_train")||!g->targetname)continue;
  const char*t=g->targetname;
  int begin=!strcmp(t,"leadertrain")?0:!strcmp(t,"t44")?36:!strcmp(t,"skintrain")?48:-1;
  if(begin<0)continue;
  if(n==begin&&g->use)g->use(g,g_edicts+1,g_edicts+1);
  if(n==60)assert(g->s.sound);
  if(n==300)assert(!g->s.sound);
  if(!strcmp(t,"leadertrain")){
   if(n==301){g->s.origin[1]+=120;gi.linkentity(g);}
   if(n==303){assert(g->s.sound);gi.dprintf("RESUME046 motion restored loop=%d\n",g->s.sound);}
   if(n==340)assert(!g->s.sound);
  }
  if(n>=begin&&n%20==0)gi.dprintf("SUB046 %d %d %s y=%.2f speed=%.2f loop=%d\n",n,i,t,g->s.origin[1],g->velocity[1],g->s.sound);
 }
}
