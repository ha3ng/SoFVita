// SPDX-License-Identifier: GPL-2.0-or-later
#include "../src/merc/engine/src/server/header/server.h"
#include "../src/merc/engine/src/ghoul/ghoul_host.h"
#include <strings.h>
#ifdef GLTEST
#include <time.h>
#endif
#include "campaign.h"
unsigned over12_034,over16_034,over25_034;
#ifdef VITA
#include <psp2/kernel/processmgr.h>
extern unsigned tick039[19];
unsigned sums039[19],peak039[19];
unsigned logicTicks,logicUs,logicMax,thinkUs,snapUs;
#define NOW() sceKernelGetProcessTimeLow()
#else
#define NOW() 0u
static unsigned logicTicks,logicUs,logicMax,thinkUs,snapUs;
#endif
extern sof_game_export_t *GetGameAPI(sof_game_import_t*);
extern void *GetPlayerServerAPI(void*,void*);
extern void *GetPlayerClientAPI(void*,void*);
server_t sv;
server_static_t svs;
sof_game_export_t *ge;
int *sv_playercontext;
cvar_t *sv_hostdebug;
static cvar_t vars[1024];static int nvars;
static char nextMap[128],command[160];
#include "motion12.h"
static ViewBob bob12;
static int frame,elapsed;
float tickFraction45(void){return elapsed*.01f;}
static void* gamePlayer(void*a,void*b,void*c,int client){return client?GetPlayerClientAPI(a,b):GetPlayerServerAPI(a,c);}
static void *gh(void){return OMGhoul_GetSystem(0);}
static void logtext(const char *fmt,...){
 va_list va;va_start(va,fmt);char line[1024];vsnprintf(line,sizeof line,fmt,va);va_end(va);
 Com_Printf("%s",line);
}
static void fatal(const char *fmt,...){
 va_list va;va_start(va,fmt);char line[1024];vsnprintf(line,sizeof line,fmt,va);va_end(va);
 Com_Error(1,"Game: %s",line);
}
static void ghFatal(void*c,const char*s){fatal("%s",s);}
static void ghPrint(void*c,const char*s){Com_DPrintf("%s",s);}
static int ghFile(void*c,const char*p,void**d){return FS_LoadFile(p,d);}
static int ghLength(void*c,const char*p){return FS_LoadFile(p,NULL);}
static void ghFree(void*c,void*d){FS_FreeFile(d);}
static int load(const char*p,void**d,int flag){return FS_LoadFile(p,d);}
static int exists(const char*p){return FS_LoadFile(p,NULL)>=0;}
static const char* directory(void){return "ux0:data/sof/base";}
// Stable cvar addresses; only new keys extend the chain.
static unsigned short buckets[2048],links[1024];
static unsigned keyFor(const char*n){
 unsigned h=5381;
 for(;*n;n++){unsigned c=(unsigned char)*n;if(c>='A'&&c<='Z')c+=32;h=h*33+c;}
 return h&2047;
}
static cvar_t* lookup(const char*n,unsigned k){
 for(int i=buckets[k];i;i=links[i-1])if(!strcasecmp(vars[i-1].name,n))return vars+i-1;
 return NULL;
}
static cvar_t* var(const char*n,const char*v,int flags,sof_cvarcallback_t cb){
 unsigned key=keyFor(n);cvar_t*found=lookup(n,key);
 if(found){if(cb)found->changed=cb;return found;}
 if(nvars>=1024)fatal("cvar limit");
 links[nvars]=buckets[key];buckets[key]=nvars+1;
 cvar_t*c=vars+nvars++;c->name=strdup(n);c->string=strdup(v?v:"");c->flags=flags;
 c->value=atof(c->string);c->changed=cb;c->modified=true;return c;
}
cvar_t *Cvar_Get(const char*n,const char*v,int flags){return var(n,v,flags,NULL);}
float Cvar_VariableValue(const char*n){cvar_t*c=lookup(n,keyFor(n));return c?c->value:0;}
static cvar_t* put(const char*n,const char*v){
 cvar_t*c=var(n,v,0,NULL);if(!v||!strcmp(v,c->string))return c;
 char *copy=strdup(v);free(c->string);c->string=copy;c->value=atof(copy);c->modified=true;if(c->changed)c->changed(c);return c;
}
static void putf(const char*n,float v){char s[48];snprintf(s,sizeof s,"%g",v);put(n,s);}
typedef struct Mem {struct Mem *next,*prev;int tag;size_t bytes;} Mem;
static Mem *tags;static size_t used;
static void *allocTag(int size,int tag){
 Mem *m=calloc(1,sizeof *m+size);if(!m)fatal("tag %d size %d",tag,size);
 used+=size;m->bytes=size;m->tag=tag;m->next=tags;if(tags)tags->prev=m;tags=m;return m+1;
}
static void drop(void*p){if(!p)return;Mem*m=(Mem*)p-1;if(m->next)m->next->prev=m->prev;if(m->prev)m->prev->next=m->next;else tags=m->next;used-=m->bytes;free(m);}
static void freeTags(int tag){for(Mem*m=tags,*n;m;m=n){n=m->next;if(m->tag==tag)drop(m+1);}}
void *Z_Malloc(size_t n){return calloc(1,n);}
void Z_Free(void*p){free(p);}
void MSG_WriteByte(sizebuf_t*s,int c){}
void MSG_WriteShort(sizebuf_t*s,int c){}
static void config(int i,const char*v){if(i>=0&&i<OM_MAX_CONFIGSTRINGS)Q_strlcpy(sv.configstrings[i],v?v:"",SOF_CS_LENGTH);}
static int indexFor(int first,int max,const char*n){
 if(!n||!*n)return 0;
 if(first==SOF_CS_SOUNDS&&(*n=='/'||*n==92))n++;
 if(!*n)return 0;
 int vacant=0;
 static unsigned short recent[2048];
 unsigned slot=(keyFor(n)^first)&2047;
 int hit=recent[slot];
 if(hit>0&&hit<max){
  int k=first==SOF_CS_SOUNDS?OM_CS_SOUND(hit):first+hit;
  if(!strncasecmp(sv.configstrings[k],n,SOF_CS_LENGTH-1))return hit;
 }
 for(int i=1;i<max;i++){
  int k=first==SOF_CS_SOUNDS?OM_CS_SOUND(i):first+i;
  if(!*sv.configstrings[k]){
   if(first==SOF_CS_SOUNDS){if(!vacant)vacant=i;continue;}
#ifdef GLTEST
   if(first==SOF_CS_SOUNDS&&getenv("AUDIT033"))Com_Printf("INDEX033 %s\n",n);
#endif
   config(k,n);recent[slot]=i;return i;}
  if(!strncasecmp(sv.configstrings[k],n,SOF_CS_LENGTH-1)){recent[slot]=i;return i;}
 }
 if(vacant){
#ifdef GLTEST
  if(getenv("AUDIT033"))Com_Printf("INDEX033 %s\n",n);
#endif
  config(OM_CS_SOUND(vacant),n);recent[slot]=vacant;
 }
 return vacant;
}
static int mi(const char*s){return indexFor(SOF_CS_MODELS,256,s);}
static int si(const char*s){return indexFor(SOF_CS_SOUNDS,OM_MAX_SOUNDS,s);}
static int ei(const char*s){return indexFor(SOF_CS_EFFECTS,256,s);}
static int ii(const char*s){return indexFor(SOF_CS_IMAGES,256,s);}
static void setmodel(edict_t*e,const char*n){
 e->s.modelindex=mi(n);
 if(n&&*n=='*'){
  cmodel_t*m=CM_InlineModel(n);VectorCopy(m->mins,e->mins);VectorCopy(m->maxs,e->maxs);
  e->s.renderfx|=0x400;SV_LinkEdict(e);
 }
}
static int trace(const float*a,const float*l,const float*h,const float*b,edict_t*e,int mask,sof_trace_t*t){
 SV_TraceSoF(a,l,h,b,e,mask,t);return t->fraction==1;
}
static int filtered(const float*a,const float*l,const float*h,const float*b,edict_t*e,int mask,sof_trace_t*t,sof_tracefilter_t f){
 SV_TraceFiltered(a,l,h,b,e,mask,t,f);return t->fraction==1;
}
static void szinit(sof_sizebuf_t*s,void*p,int n){memset(s,0,sizeof *s);s->data=p;s->maxsize=n;}
static void clear(sof_sizebuf_t*s){s->cursize=s->overflowed=0;}
static void writebuf(sof_sizebuf_t*s,const void*p,int n){if(n<0||n>s->maxsize-s->cursize){s->overflowed=1;return;}memcpy(s->data+s->cursize,p,n);s->cursize+=n;}
static void w1(sof_sizebuf_t*s,int n){writebuf(s,&n,1);}
static void w2(sof_sizebuf_t*s,int n){writebuf(s,&n,2);}
static void w4(sof_sizebuf_t*s,int n){writebuf(s,&n,4);}
static float fr(float a,float b){return a+(b-a)*(rand()/(float)RAND_MAX);}
static int ir(int a,int b){return b<=a?a:a+(int)((rand()/(RAND_MAX+1.0))*(b-a+1));}
static char arg[2][96];
static int argcLocal(void){return *arg[1]?2:*arg[0]?1:0;}
static char *argvLocal(int i){return i>=0&&i<2?arg[i]:"";}
static char *argsLocal(void){return arg[1];}
#include "route15.h"
static void singleCommand15(const char*s){
 if(!s)return;
 if(setCarry15(s))return;
 if(!strcasecmp(sv.name,"tut1")){
  if(!strcasecmp(s,"givesnipertutorial")){training16=1;return;}
  if(!strcasecmp(s,"givemoretutorial")){training16=2;return;}
 }
 if(strncmp(s,"respawn",7))Com_Printf("Game command %s\n",s);
 char op[48]={0},map[96]={0};
 if(sscanf(s,"%47s %95s",op,map)==2&&(!strcasecmp(op,"gamemap")||!strcasecmp(op,"map")||!strcasecmp(op,"changelevel"))){
  char *p=map+strspn(map,"\"*");p[strcspn(p,"\";\r\n")]=0;
  if(!strstr(p,"..")&&strspn(p,"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_/$-")==strlen(p))Q_strlcpy(nextMap,p,sizeof nextMap);
 }else {map[strcspn(map,";\r\n")]=0;menuCommand15(op,map);Q_strlcpy(command,s,sizeof command);}
}
static void queueCommand(const char*s){
 if(!s)return;
 while(*s){
  size_t len=strcspn(s,";\n\r");char line[256];
  if(len&&len<sizeof line){memcpy(line,s,len);line[len]=0;singleCommand15(line+strspn(line," \t"));}
  s+=len;if(*s)s++;
 }
}
static int skipping,trigger13,held026;
#include "events11.h"
#include "ambient27.h"
static void soundAt(const float*pos,int id,float vol,float att,int ent,int channel,float delay,int local){
 if(skipping||sv.state!=ss_game||id<=0||id>=OM_MAX_SOUNDS)return;
#ifdef GLTEST
 if(getenv("STORY38"))Com_Printf("SRC38 %s %d %.3f %.3f %.0f %.0f %.0f\n",sv.configstrings[OM_CS_SOUND(id)],ent,vol,att,pos?pos[0]:0,pos?pos[1]:0,pos?pos[2]:0);
#endif
 int cine=ge->GetCinematicState();
 if(local||ent==1||cine||att<=0)pos=NULL;
 if(pos){
  vec3_t d;VectorSubtract(pos,scene.eye,d);
  vol*=fmaxf(0,1-fmaxf(0,VectorLength(d)-80)*att*(att==ATTN_STATIC?.001f:.0005f));
 }
 if(vol>.01f)spatial012(pos,sv.configstrings[OM_CS_SOUND(id)],vol,(channel&7)?(ent+1)*8+(channel&7):0,0,delay,cine);
}
#include "strings16.h"
#include "msg27.h"
#include "packet27.h"
int pendingShell27;
static int noteCount27;
static struct {int id,bolt;} notes27[12];
void viewFx27(const float*flash,const float*exhaust,const float*dir){
 for(int i=0;i<noteCount27;i++){
  const float*pos=notes27[i].bolt?exhaust:flash;
  if(pos)queueFX16(2048|notes27[i].id,pos,dir,1);
 }
 noteCount27=0;
}
void VitaNote27(const char*note,const void*owner){
 extern void *VitaInventory39(void);
 if(owner!=VitaInventory39())return;
 if(skipping||sv.state!=ss_game||!note)return;
 if(!strncasecmp(note,"weapons/playermz/",17)&&noteCount27<12){
  char n[64],bolt[32];
  if(sscanf(note+17,"%40[a-zA-Z0-9_] %31s",n,bolt)==2&&
    (!strncasecmp(n,"fthrow",6)||!strncasecmp(n,"mpgbuild",8)||!strncasecmp(n,"mpgcharge",9)||
     !strcasecmp(n,"mpgbeam2")||!strcasecmp(n,"exhaust")||!strcasecmp(n,"rocket_alt2"))){
   char path[64];snprintf(path,sizeof path,"weapons/playermz/%s",n);
   int id=ei(path);
   if(id){notes27[noteCount27].id=id;notes27[noteCount27++].bolt=!strcasecmp(bolt,"exhaust_l");}
   return;
  }
 }
 const char*types[]={"shell","shell_s","shell_l","shellbig"};
 for(int j=0;j<4;j++){
  char expected[64];snprintf(expected,sizeof expected,"weapons/playermz/%s shell",types[j]);
  if(!strcasecmp(note,expected)){
   pendingShell27=j+1;
#ifdef GLTEST
   Com_Printf("SHELLNOTE27 %s frame=%d\n",note,frame);
#endif
   return;
  }
 }
}
Feed024 feed024;
unsigned matchKills024,matchDeaths024;
void pushFeed024(const char *attacker,const char *victim){
 if(!arena18||!*victim)return;
 if(feed024.count==FEED_LINES024){
  memmove(feed024.line,feed024.line+1,(FEED_LINES024-1)*sizeof feed024.line[0]);
  feed024.count--;
 }
 char *line=feed024.line[feed024.count++];
 if(*attacker)snprintf(line,sizeof feed024.line[0],"%s  →  %s",attacker,victim);
 else snprintf(line,sizeof feed024.line[0],"%s  ×",victim);
 feed024.revision++;
}
#include "imports.h"
#include "test011.h"
void initGhoul16(void){
 om_ghoul_host_t host={.load_file=ghFile,.free_file=ghFree,.print=ghPrint,.fatal=ghFatal,.file_length=ghLength};
 OMGhoul_Init(&host);OMGhoul_SetBlendTime(.12f);
}
char localSkin020[16]="Mullins";
int arena18,botCount18=2;
static int matchStart018;
int matchSeconds018(void){return (frame-matchStart018)/10;}
static int gameMode18;
static void initGame(void){
 static int ghReady;
 if(!ghReady){initGhoul16();ghReady=1;}
 gameMode18=arena18;
 put("maxclients",arena18?"9":"1");put("maxentities","1024");put("deathmatch",arena18?"1":"0");put("coop","0");put("skill","2");put("sv_violence","0");
 put("bot_configexec","0");put("bot_random","1");put("bot_chat","0");
 put("timelimit","0");put("fraglimit","0");put("dmflags","0");
 svs.numclients=arena18?ARENA_SLOTS:1;sv_hostdebug=Cvar_Get("sv_hostdebug","0",0);
 ge=GetGameAPI(&imports);Com_Printf("Game API %d\n",ge->apiversion);
 ge->Init();Com_Printf("Init complete, %d edicts\n",ge->max_edicts);
}
static void serverMap(const char*name,const char*spot){
 unsigned crc;char path[128];snprintf(path,sizeof path,"maps/%s.bsp",name);
 if(sv.models[1])SV_FreeMapExtras();
 memset(&sv,0,sizeof sv);sv.state=ss_loading;Q_strlcpy(sv.name,name,sizeof sv.name);
 sv.models[1]=CM_LoadMap(path,false,&crc);config(SOF_CS_MODELS+1,path);config(SOF_CS_MAXCLIENTS,arena18?"9":"1");
 loading13(23);SV_ClearWorld();SV_LoadMapExtras(path);
 for(int i=1;i<CM_NumInlineModels()&&i+1<SOF_MAX_MODELS;i++){
  char m[32];snprintf(m,sizeof m,"*%d",i);config(SOF_CS_MODELS+1+i,m);sv.models[i+1]=CM_InlineModel(m);
 }
 bob12.valid=0;frame=elapsed=0;nextMap[0]=0;
 loading13(34);Com_Printf("SpawnEntities %s\n",name);ge->SpawnEntities(name,CM_EntityString(),spot);
 Com_Printf("Spawned %d tags %u\n",ge->num_edicts,(unsigned)used);
 loading13(57);ge->RunFrame(-1);ge->RunFrame(0);sv.state=ss_game;
 edict_t*p=sv_player=EDICT_NUM(1);
 char user[1024]="\\name\\Mullins\\skin\\male/grunt\\fov\\90\\ip\\loopback\\hand\\0";
 if(arena18){
  snprintf(user,sizeof user,"\\name\\%s\\skin\\%s\\fov\\90\\ip\\loopback\\hand\\0",localSkin020,localSkin020);
  // Let the original ten-second waypoint loader finish before admitting players.
  while(frame<98)ge->RunFrame(++frame);
  matchStart018=frame;
  ge->ClientPreConnect(p,user);
 }
 if(!ge->ClientConnect(p,user))fatal("connect %s",user);
 ge->ClientBegin(p);Com_Printf("ClientBegin done\n");
}
Laser28 lasers28[32];int laserCount28;
// Query the world and solid platforms from the interpolated position.
// Animated hull minima can be well below the actual floor during a fall.
int shadowFloor027(int id,const float *pos,float *floorZ){
 vec3_t start,end,zero={0};
 VectorCopy(pos,start);VectorCopy(pos,end);
 start[2]+=8;end[2]-=112;
 sof_trace_t hit;
 trace(start,zero,zero,end,EDICT_NUM(id),MASK_SOLID,&hit);
 if(!hit.startsolid&&!hit.allsolid&&hit.fraction<1&&hit.plane.normal[2]>=.63f)
  {*floorZ=hit.endpos[2];return 1;}
 // Solid props can occupy the ray origin. Try the BSP below them.
 trace_t world=CM_BoxTrace(start,end,zero,zero,0,MASK_SOLID);
 if(!world.startsolid&&!world.allsolid&&world.fraction<1&&world.plane.normal[2]>=.63f)
  {*floorZ=world.endpos[2];return 1;}
 return 0;
}
int caster018[1024];float foot018[1024];
Scene scene;Live live[1024];int liveCount;float gameTime;
// Server cluster lists cover the full linked bounds of moving entities.
static int inViewSet(const edict_t*e,const byte*bits){
 if(!bits||!e->num_clusters)return 1;
 if(e->num_clusters<0)return e->headnode<0||CM_HeadnodeVisible(e->headnode,bits);
 for(int k=0;k<e->num_clusters;k++){
  int c=e->clusternums[k];
  if(c<0||(bits[c>>3]&(1<<(c&7))))return 1;
 }
 return 0;
}
#ifdef GLTEST
static float *probeEye18;
void camera20(float*p){probeEye18=p;}
#endif
extern void clearMarks21(void);
#include "slot31.h"
#include "story32.h"
#include "clock34.h"
#include "orbit021.h"
static void snapshot(void){
 edict_t*p=sv_player;
 sof_player_state_t*s=&p->client->ps;
 scene.remote=s->remote_type>1;scene.fov=s->fov;
 static float last[7],cur[7];static int prev=-1,remote=-1,cam20=-1,type20=-1;
 int fresh=prev!=frame||remote!=scene.remote;
 
 scene.yaw=scene.remote?s->remote_angles[1]:s->viewangles[1];
 scene.pitch=scene.remote?s->remote_angles[0]:s->viewangles[0];
 for(int k=0;k<3;k++){
 scene.eye[k]=scene.remote?s->remote_origin[k]*.125f:p->s.origin[k];
 scene.velocity[k]=s->pmove.velocity[k];}
 if(!scene.remote && s->stats[1]>0)viewBob(&bob12,frame,elapsed,s->viewoffset,scene.eye);
 else {
  bob12.valid=0;
  if(!scene.remote)VectorAdd(scene.eye,s->viewoffset,scene.eye);
 }
 if(scene.remote){
 float a[7]={scene.eye[0],scene.eye[1],scene.eye[2],scene.pitch,scene.yaw,scene.fov,s->remote_angles[2]};
 if(fresh){vec3_t d;VectorSubtract(a,cur,d);
 int cut=cam20!=s->remote_entity||type20!=s->remote_type||remote!=scene.remote||prev+1!=frame||DotProduct(d,d)>96*96||fabsf(remainderf(a[4]-cur[4],360))>40;
 memcpy(last,cut?a:cur,sizeof last);memcpy(cur,a,sizeof cur);}
 for(int k=0;k<7;k++){float delta=cur[k]-last[k];if(k==3||k==4||k==6)delta=remainderf(delta,360);a[k]=last[k]+delta*elapsed*.01f;}
 VectorCopy(a,scene.eye);scene.pitch=a[3];scene.yaw=a[4];scene.fov=a[5];scene.roll20=a[6];cam20=s->remote_entity;type20=s->remote_type;
 }
 prev=frame;remote=scene.remote;
 #ifdef GLTEST
 static int lastmusic=-1;
 if(lastmusic!=s->music){lastmusic=s->music;Com_Printf("MUSIC18 %s state=%d frame=%d remote=%d\n",sv.configstrings[SOF_CS_MUSICSET],s->music,frame,scene.remote);}
#endif
 extern void musicMode26(const char*,int,unsigned);
 musicMode26(sv.configstrings[SOF_CS_MUSICSET],skipping?1:s->music,generation15);
#ifdef GLTEST
 if(probeEye18&&getenv("TRACE37"))VectorCopy(probeEye18,scene.eye);
#endif
 ambient27(s->ambient);
 scene.ground=(s->pmove.pm_flags&4)!=0;
 memcpy(scene.blend,s->blend,sizeof scene.blend);scene.goggles=!!(s->rdflags&4);
 scene.hudWeapon=s->stats[6];scene.hudFlags=s->stats[8];scene.meter=s->stats[11];
 scene.item=s->stats[0];scene.itemCount=s->stats[7];scene.hp=s->stats[1];scene.armor=s->stats[5];scene.ammo=s->stats[2];scene.stock=s->stats[3];
 // In deathmatch gun_type can stay at the spawn pistol while the active
 // inventory and GHOUL instance have changed weapons.
 scene.gun=arena18&&scene.hudWeapon>0?scene.hudWeapon:s->gun_type;
 if(scene.hp<=0){
  scene.gun=scene.hudWeapon=0;
  pendingShell27=noteCount27=fired11=0;
  fx11[0].life=0;clearThrow014();
 }
 extern int weaponPose18(void*,float,int*,int*,float*);
#ifdef GLTEST
 if(getenv("TRACE34")&&s->gun){
  extern const char*seq18(void*,float);
  Com_Printf("POSE34 %s %.3f\n",seq18(s->gun,(frame+2)*.1f+elapsed*.001f),(frame+2)*.1f+elapsed*.001f);
 }
#endif
 viewClock34(scene.hp>0?s->gun:NULL);
 scene.reload18=(scene.gun==8||scene.gun==1)&&!scene.remote?weaponPose18(s->gun,(frame+2)*.1f+elapsed*.001f,&scene.ra18,&scene.rb18,&scene.rw18):0;
 scene.people=scene.doors=liveCount=laserCount28=0;gameTime=(frame+2)*.1f+elapsed*.001f;
#ifdef GLTEST
 if(probeEye18)VectorCopy(probeEye18,scene.eye);
#endif
 int deathCam=arena18&&!scene.remote&&scene.hp<=0;
 orbit021(p,deathCam);
 // Account only for the car displacement. Player movement and firing
 // continue to use the server origin without another tick of input delay.
 extern int ride045(void);
 int rider045=(!arena18&&!scene.remote&&scene.hp>0)?ride045():0;
 int cluster=CM_LeafCluster(CM_PointLeafnum(scene.eye));
 const byte*bits=cluster<0?NULL:CM_ClusterPVS(cluster);
 for(int i=deathCam?1:2;i<ge->num_edicts;i++){
  edict_t*e=EDICT_NUM(i);if(!e->inuse||(e->svflags&SOF_SVF_NOCLIENT))continue;
  if(i!=1&&i!=rider045&&!inViewSet(e,bits))continue;
  // Mirror CL_SoF_MineLaser. An armed mine has a persistent render flag.
  if((e->s.renderfx&0x00800000)&&laserCount28<32&&e->ghoulInst){
   Laser28*l=&lasers28[laserCount28++];
   vec3_t f,r,u,zero={0};AngleVectors(e->s.angles,f,r,u);
   float len=e->s.skinnum;if(len<16||len>32767)len=32767;
   for(int j=0;j<3;j++)l->lens[j]=e->s.origin[j]+1.75f*(2.17f*f[j]-.07f*r[j]+.90f*u[j]);
   VectorMA(l->lens,len,f,l->tip);
   trace_t tr=CM_BoxTrace(l->lens,l->tip,zero,zero,0,MASK_SOLID);
   if(tr.fraction<1)VectorCopy(tr.endpos,l->tip);
  }
  if(fresh&&!(e->s.effects&1))for(int slot=0;slot<12;slot+=3){
   slot31(e,i,slot);
  }
  if(e->ghoulInst&&liveCount<1024&&i<1024){
   static Live old[1024],now[1024];
   static byte spawned021[1024];
   static int tick014[1024];static unsigned epoch014[1024];
   Live*from=old+i,*to=now+i;
   // Do not interpolate from an old visibility set or a previous level.
   if(tick014[i]!=frame||epoch014[i]!=generation15||to->inst!=e->ghoulInst){
    int reset=epoch014[i]!=generation15||tick014[i]+1!=frame||to->inst!=e->ghoulInst;
    // A respawn can reuse the same address and a nearby spawn point.
    int spawn=arena18&&i<=svs.numclients&&!!(e->s.effects&0x4000);
    if(spawn&&!spawned021[i])reset=1;
    spawned021[i]=spawn;
    tick014[i]=frame;epoch014[i]=generation15;
    *from=*to;to->inst=e->ghoulInst;VectorCopy(e->s.origin,to->pos);VectorCopy(e->s.angles,to->angles);
    vec3_t d;VectorSubtract(from->pos,to->pos,d);
    if(reset||DotProduct(d,d)>128*128||!frame)*from=*to;
   }
   Live*l=live+liveCount++;l->inst=e->ghoulInst;l->id=i;
   caster018[i]=(e->svflags&2)?2:((e->svflags&4)||(arena18&&i<=svs.numclients&&e->client))?1:0;
   foot018[i]=e->mins[2];
   int knife=e->s.sound>0&&e->s.sound<OM_MAX_SOUNDS&&!strcasecmp(sv.configstrings[OM_CS_SOUND(e->s.sound)],"weapons/knife/throwloop.wav");
   float maxsize=fmaxf(e->size[0],fmaxf(e->size[1],e->size[2]));
   l->radius=fmaxf(96,maxsize);
   for(int k=0;k<3;k++){
   l->pos[k]=from->pos[k]+(to->pos[k]-from->pos[k])*elapsed*.01f;
   float da=to->angles[k]-from->angles[k];
   // The spinning knife travels -216 degrees per server tick. Shortest
   // arc interpolation would turn that into a backwards +144 degree step.
   if(da!=0&&!(knife&&k==0&&da<0&&da>=-240))da=remainderf(da,360);
   l->angles[k]=from->angles[k]+da*elapsed*.01f;}
#ifdef GLTEST
   float raw028=l->pos[2];
#endif
   if(i==rider045)for(int k=0;k<2;k++)scene.eye[k]+=l->pos[k]-e->s.origin[k];
   if(i==1||(arena18&&i<=svs.numclients+8&&(e->svflags&2))){
    l->angles[0]=l->angles[2]=0;
    extern float base022(void*,float,int,unsigned);
    float low=base022(l->inst,gameTime,i,generation15);
    int dead029=arena18&&(e->svflags&2);
    if(low>(dead029?-160:-96)&&low<96){
     vec3_t end,zero={0};VectorCopy(l->pos,end);end[2]-=48;
     sof_trace_t ground;trace(l->pos,zero,zero,end,e,MASK_SOLID,&ground);
     // The server can lower the animated origin inside a stair or floor.
     // Retry from above the last contact, only for the same nearby corpse.
     typedef struct {void*inst;unsigned epoch;float time,x,y,z;} Contact029;
     static Contact029 contacts[ARENA_SLOTS+9];
     Contact029 *anchor=contacts+i;
     if(dead029&&(ground.startsolid||ground.allsolid||ground.fraction>=1||ground.plane.normal[2]<.63f)){
      vec3_t start;VectorCopy(l->pos,start);
      int recent=anchor->inst==l->inst&&anchor->epoch==generation15&&
       gameTime>=anchor->time&&gameTime-anchor->time<.21f&&
       fabsf(start[0]-anchor->x)<3&&fabsf(start[1]-anchor->y)<3&&fabsf(start[2]-anchor->z)<72;
      if(recent&&end[2]>anchor->z-4)end[2]=anchor->z-4;
      start[2]=recent?anchor->z+4:start[2]+24;
      trace(start,zero,zero,end,e,MASK_SOLID,&ground);
#ifdef GLTEST
      if(getenv("REST028")&&!ground.startsolid&&ground.fraction<1&&ground.plane.normal[2]>=.63f)
       Com_Printf("RETRY029 %d %.3f %.2f %.2f\n",i,gameTime,l->pos[2],ground.endpos[2]);
#endif
     }
     if(!ground.startsolid&&!ground.allsolid&&ground.fraction<1&&(!dead029||ground.plane.normal[2]>=.63f)){
      if(dead029)*anchor=(Contact029){l->inst,generation15,gameTime,l->pos[0],l->pos[1],ground.endpos[2]};
      l->pos[2]=ground.endpos[2]-low+.3f;
#ifdef GLTEST
      if(getenv("CORPSE021"))Com_Printf("FLOOR022 %d %.4f %.4f\n",i,ground.endpos[2],l->pos[2]+low);
#endif
     }
    }
   }
#ifdef GLTEST
   if(caster018[i]==2&&getenv("REST028")){
    extern void audit028(void*,float,int,int,const float*,float);
    audit028(l->inst,gameTime,i,arena18,l->pos,raw028);
   }
#endif
  }
  if(i==1)continue;
  int m=e->s.modelindex-1;
  if(m>0&&m<CM_NumInlineModels()&&scene.doors<512){
   Brush*b=&scene.brush[scene.doors++];b->model=m;b->frame31=e->s.frame;VectorCopy(e->s.origin,b->p);VectorCopy(e->s.angles,b->angles);
   // Sample brush motion at the same render time as the camera and actors.
   if(i<1024){
    static struct BrushHistory20 { Brush a,b; int tick; unsigned generation; } hist[1024];
    struct BrushHistory20*h=hist+i;
    if(h->generation!=generation15||h->b.model!=m||frame<h->tick||frame>h->tick+1){
     h->generation=generation15;h->tick=frame;h->a=h->b=*b;
    }else if(frame!=h->tick){
     h->tick=frame;h->a=h->b;h->b=*b;
     vec3_t delta;VectorSubtract(h->b.p,h->a.p,delta);
     if(DotProduct(delta,delta)>128*128)h->a=h->b;
    }
    if(memcmp(&h->a,&h->b,sizeof(Brush))){
     for(int k=0;k<3;k++){
      b->p[k]=h->a.p[k]+(h->b.p[k]-h->a.p[k])*elapsed*.01f;
      b->angles[k]=h->a.angles[k]+remainderf(h->b.angles[k]-h->a.angles[k],360)*elapsed*.01f;
     }
    }
   }
  }
  if(!(e->svflags&6))continue;
  vec3_t d;VectorSubtract(e->s.origin,scene.eye,d);float dist=DotProduct(d,d);
  if(dist>1800*1800)continue;
  int j=scene.people;while(j&&scene.npc[j-1].dist>dist)--j;
  if(j>=4)continue;
  if(scene.people<4)scene.people++;
  for(int k=scene.people-1;k>j;k--)scene.npc[k]=scene.npc[k-1];
  Person*a=&scene.npc[j];a->id=i;a->dist=dist;a->dead=!!(e->svflags&2);
  VectorCopy(e->s.origin,a->p);a->p[2]+=e->mins[2];a->yaw=e->s.angles[1];
 }
}
void warmScene15(void){
 extern unsigned skinBytes15;
 extern void warmModel15(void*,float);
 // Begin with the local death model and bot skins, regardless of spawn distance.
 const unsigned budget029=(arena18?10u:8u)*1024*1024;
 if(arena18)for(int i=1;i<=svs.numclients&&skinBytes15<budget029;i++){
  edict_t*e=EDICT_NUM(i);
  if(e->inuse&&e->ghoulInst)warmModel15(e->ghoulInst,gameTime);
 }
 for(int pass=0;pass<2;pass++){
 loading13(87+pass*6);
 for(int i=2;i<ge->num_edicts&&skinBytes15<budget029;i++){
 edict_t*e=EDICT_NUM(i);if(!e->inuse||!e->ghoulInst||(e->svflags&SOF_SVF_NOCLIENT))continue;
 vec3_t d;VectorSubtract(e->s.origin,scene.eye,d);float dd=DotProduct(d,d);
 if(dd>3500*3500||(dd>1400*1400)!=pass)continue;
 warmModel15(e->ghoulInst,gameTime);
 }}
 extern void variants35(void*,float);
 for(int i=2;i<ge->num_edicts;i++){
  edict_t*e=EDICT_NUM(i);
  if(e->inuse&&e->ghoulInst){variants35(e->ghoulInst,gameTime);break;}
 }
}
void startMission(const char*name,int difficulty){
 memset(credit16,0,sizeof credit16);captionLife16=life27=0;memset(lines27,0,sizeof lines27);memset(trails27,0,sizeof trails27);memset(&msg27,0,sizeof msg27);package16(!strcasecmp(name,"tut1")?"tut":!strcasecmp(name,"tsr2")?"tsr1":name);
 matchKills024=matchDeaths024=0;feed024.count=0;feed024.revision++;
 clearMarks21();generation15++;mission15=page15=0;
 if(!strcasecmp(name,"tsr1")||!strcasecmp(name,"tut1")){carryCount15=0;put("om_levelkit","0");}
 training16=0;nrestart16=carryCount15;memcpy(restart16,carry15,sizeof carry15);
 put("menu_nextmap","");
 arena18=!strncmp(name,"dm/",3);
 loading13(3);
 if(ge&&(arena18||gameMode18)){ge->Shutdown();ge=NULL;}
 if(!ge)initGame();
 if(arena18){
  for(int i=0;i<32;i++){char slot[32];snprintf(slot,sizeof slot,"bot_name%d",i);put(slot,"??????");}
  putf("om_botquota",botCount18);carryCount15=nrestart16=0;}
 loading13(12);
 putf("skill",difficulty);
 char tmp[128];Q_strlcpy(tmp,name,sizeof tmp);
 char*spot=strchr(tmp,'$');if(spot)*spot++=0;
 snprintf(scene.path,sizeof scene.path,"maps/%.110s.bsp",tmp);
 power32=0;memset(effects16,0,sizeof effects16);
 memset(&vending36,0,sizeof vending36);
 memset(&impact38,0,sizeof impact38);memset(storyFx38,0,sizeof storyFx38);memset(breaks14,0,sizeof breaks14);memset(fx11,0,sizeof fx11);clearThrow014();fired11=pendingShell27=noteCount27=0;skipping=0;trigger13=held026=0;command[0]=0;serverMap(tmp,spot?spot:"");snapshot();loading13(65);
}
// TSR1 installs the intro camera on its first server tick. Keep the loading
// frame visible until then. Never advance a running game or an ordinary save.
int primeIntro20(void){
 if(frame!=0||scene.remote||strcasecmp(scene.path,"maps/tsr1.bsp"))return 0;
 advance(100,scene.yaw,scene.pitch,0,0,0,0,0,0);
 Com_Printf("INTRO20 frame=%d remote=%d\n",frame,scene.remote);
 return 1;
}
int cinematicActive(void){return ge&&ge->GetCinematicState()!=0;}
int skipCinema(void){
 if(!cinematicActive())return 0;
 // Run scripts and triggers in order, suppress intermediate rendering/audio.
 memset(fx11,0,sizeof fx11);fired11=pendingShell27=noteCount27=0;power32=0;memset(effects16,0,sizeof effects16);skipping=1;ge->SetCinematicState(2);
 int n=0;
 while(n<1500 && !page15 && cinematicActive() && !*nextMap){ge->RunFrame(++frame);endTick32();n++;}
 memset(credit16,0,sizeof credit16);captionLife16=life27=0;memset(lines27,0,sizeof lines27);memset(trails27,0,sizeof trails27);memset(&msg27,0,sizeof msg27);skipping=0;elapsed=0;bob12.valid=0;
 Com_Printf("SKIP ticks=%d active=%d mapchange=%d\n",n,cinematicActive(),!!*nextMap);
 if(arena18){page15=0;nextMap[0]=0;}else resolve15();
 if(*nextMap){char path[160];snprintf(path,sizeof path,"maps/%.*s.bsp",(int)strcspn(nextMap,"$"),nextMap);
 if(exists(path))startMission(nextMap,Cvar_VariableValue("skill"));else nextMap[0]=0;}
 snapshot();return n;
}
void advance(int ms,float y,float x,int forward,int side,int up,int attack,int use,int weapon){
 edict_t*p=sv_player;sof_player_state_t*s=&p->client->ps;
 for(int i=0;i<4;i++)credit16[i].age+=ms*.001f;
 if(captionLife16>0)captionLife16-=ms;
 power32=fmaxf(0,power32-ms*.001f*decay32);tickLines27(ms);if(life27>0)life27-=ms;
 for(int i=0;i<32;i++)if(trails27[i].life>0)trails27[i].life-=ms;
 fired11=0;
 if(scene.remote||skipping||scene.hp<=0||ge->GetCinematicState()||(pending014&&pending014!=scene.item))clearThrow014();
 if(!pending014&&scene.throwMs18&&(scene.throwMs18+=ms)>=END014)scene.throwMs18=0;
 for(int i=0;i<MAX_FX16;i++)if(effects16[i].id&&(effects16[i].age+=ms)>effects16[i].limit)effects16[i].id=0;
 for(int i=0;i<12;i++){
  Story38*e=storyFx38+i;
  if(e->type&&(skipping||(e->age+=ms)>=(e->type==44?2400:e->type==26?800:1000)))e->type=0;
 }
 for(int i=0;i<MAX_BREAK14;i++)if(breaks14[i].life>0)breaks14[i].life-=ms;
 for(int i=0;i<FX_CAP;i++)fx11[i].life=fx11[i].life>ms?fx11[i].life-ms:0;
 vendingTick36(ms);
 if(use&&ge->GetCinematicState()){memset(fx11,0,sizeof fx11);power32=0;memset(effects16,0,sizeof effects16);skipping=1;ge->SetCinematicState(2);}
 // Align the fifth THROWHAND key with the closest 100 ms server tick.
 if(weapon==5&&!scene.remote&&!skipping&&!ge->GetCinematicState()&&scene.hp>0&&scene.itemCount>0&&
    (scene.item==1||scene.item==2||scene.item==6)){
  if(!pending014&&!scene.throwMs18){
   pending014=scene.item;duration014=delay014=RELEASE014-elapsed+(elapsed>50?100:0);wait014=0;
  }
  weapon=0;
 }
 if(pending014){
  if(weapon==4||weapon==5)weapon=0;
  if(!wait014){
   delay014-=ms;
   scene.throwMs18=delay014>0?RELEASE014-delay014*RELEASE014/duration014:RELEASE014;
   if(delay014<=0){wait014=1;sendPlayer15("itemuse");}
  }else if((wait014+=ms)>600)clearThrow014();
 }
 if(weapon&&!scene.remote){
  sendPlayer15(weapon==1?"reload":weapon==2?"weapnext":weapon==3?"weapprev":weapon==4?"itemnext":"itemuse");
 }
 // Inventory queues fire times across 100 ms server ticks. Submit one request
 // per press; only sustained automatic primaries may enqueue further shots.
 int edge=attack && attack!=trigger13;
 if(edge||!attack)held026=0;
 else if(held026<160)held026+=ms;
 trigger13=attack;
 int alt=attack==2 && edge;
 int automatic=scene.gun==4||scene.gun==5||scene.gun==7||scene.gun==9||scene.gun==11;
 // Flame loops need the real button state, but no stale fire time.
 int continuous=scene.gun==12;
 int request=attack==1 && (edge||(automatic&&held026>=160));
 attack=request||(continuous&&attack==1);
 sof_usercmd_t cmd={.msec=ms,.altfiretime=alt?(frame+2)*.1f:0,.buttons=32|(alt?4:0)|(attack?1:0)|(use?2:0),.forwardmove=forward,.sidemove=side,.upmove=up,.lightlevel=160,.firetime=request?(frame+2)*.1f:0};
 if(arena18&&scene.hp<=0){y=p->s.angles[1];x=0;}
 if(!scene.remote){cmd.angles[0]=ANGLE2SHORT(x)-s->pmove.delta_angles[0];cmd.angles[1]=ANGLE2SHORT(y)-s->pmove.delta_angles[1];}
 unsigned start=NOW();
 ge->ClientThink(p,&cmd);
 thinkUs+=NOW()-start;
 elapsed+=ms;
 while(elapsed>=100){
  elapsed-=100;unsigned before=NOW();ge->RunFrame(++frame);endTick32();
  unsigned dt=NOW()-before;logicUs+=dt;logicTicks++;if(dt>logicMax)logicMax=dt;
  over12_034+=dt>12000;over16_034+=dt>16666;over25_034+=dt>25000;
#ifdef VITA
  for(int k=0;k<19;k++)if(k<11||k>13)sums039[k]+=tick039[k];
  if(tick039[11]>=sums039[11])memcpy(sums039+11,tick039+11,3*sizeof(unsigned));
  if(dt>=logicMax)memcpy(peak039,tick039,sizeof peak039);
#endif
 }
 if(skipping){for(int i=0;i<16&&!page15&&ge->GetCinematicState()&&!*nextMap;i++){ge->RunFrame(++frame);endTick32();}
 if(!ge->GetCinematicState())skipping=0;}
 if(arena18){page15=0;nextMap[0]=0;}else resolve15();
 if(*nextMap){char path[160];snprintf(path,sizeof path,"maps/%.*s.bsp",(int)strcspn(nextMap,"$"),nextMap);
 if(exists(path))startMission(nextMap,Cvar_VariableValue("skill"));else{Com_Printf("Missing %s\n",path);nextMap[0]=0;}}
 start=NOW();snapshot();snapUs+=NOW()-start;
}
typedef struct {unsigned version;char name[64];int time,difficulty,portal[MAX_MAP_AREAPORTALS];} Header;
int storeMission(FILE*f){return storeCampaign044(f,0);}
int storeCampaign044(FILE*f,uint64_t run){
 if(!ge||arena18||scene.remote||scene.hp<=0)return 0;
 Header h={.version=0x394d4f,.time=frame,.difficulty=Cvar_VariableValue("skill")};
 Q_strlcpy(h.name,sv.name,sizeof h.name);CM_GetPortalStates(h.portal,MAX_MAP_AREAPORTALS);
 stream=f;ioError=0;checksum=2166136261u;
 // The optional campaign prefix participates in the mission checksum.
 if(run){unsigned tag=CAMPAIGN_TAG044;emit(&tag,sizeof tag);emit(&run,sizeof run);}
 emit(&h,sizeof h);emit(sv.configstrings,sizeof sv.configstrings);
 int count36=0;
 for(int i=0;i<sv.numsurfaces;i++)count36+=sv.surfacestage[i]>0;
 emit(&count36,sizeof count36);
 for(int i=0;i<sv.numsurfaces;i++)if(sv.surfacestage[i]>0){
  int record[]={i,sv.surfacestage[i],sv.surfacedamage[i]};emit(record,sizeof record);
 }
 ge->WriteGame(0);ge->WriteLevel();stream=NULL;
 return !ioError&&fwrite(&checksum,4,1,f)==1;
}
int restoreMission(FILE*f){
 long pos=ftell(f);fseek(f,0,SEEK_END);long len=ftell(f)-pos-4;fseek(f,pos,SEEK_SET);
 if(len<(long)(sizeof(Header)+sizeof sv.configstrings)||len>32*1024*1024)return 0;
 checksum=2166136261u;byte block[4096];
 for(long left=len;left>0;){int n=left>4096?4096:left;if(fread(block,1,n,f)!=n)return 0;hashBytes(block,n);left-=n;}
 unsigned sum;if(fread(&sum,4,1,f)!=1||sum!=checksum)return 0;
 fseek(f,pos,SEEK_SET);
 unsigned tag;if(fread(&tag,sizeof tag,1,f)!=1)return 0;
 if(tag==CAMPAIGN_TAG044){
  uint64_t run;
  if(len<(long)(sizeof tag+sizeof run+sizeof(Header)+sizeof sv.configstrings)||fread(&run,sizeof run,1,f)!=1||!run)return 0;
 }else if(fseek(f,pos,SEEK_SET))return 0;
 Header h;if(fread(&h,sizeof h,1,f)!=1||(h.version!=0x384d4f&&h.version!=0x394d4f)||h.name[63]||strstr(h.name,".."))return 0;
 startMission(h.name,h.difficulty);
 if(fread(sv.configstrings,sizeof sv.configstrings,1,f)!=1)return 0;
 if(h.version==0x394d4f){
  extern int SV_Restore36(int,int,int);
  int n,r[3];
  if(fread(&n,sizeof n,1,f)!=1||n<0||n>sv.numsurfaces)return 0;
  for(int j=0;j<n;j++)if(fread(r,sizeof r,1,f)!=1||!SV_Restore36(r[0],r[1],r[2]))return 0;
 }
 CM_SetPortalStates(h.portal,MAX_MAP_AREAPORTALS);
 stream=f;ge->ReadGame(0);ge->ReadLevel();stream=NULL;
 sv_player=EDICT_NUM(1);ge->ClientBegin(sv_player);bob12.valid=0;frame=h.time;elapsed=0;clearThrow014();clearMarks21();snapshot();return 1;
}

#include "bench.h"
#include "play45.h"
#include "fixture14.h"
#include "test15.h"
#include "run26.h"
#include "chain26.h"
#include "events27.h"
#ifdef GLTEST
void script16(const char*s){queueCommand(s);}
#endif
#ifdef GLTEST
#include "probe18.h"
#include "knife38.h"
#include "items28.h"
#include "profile034.h"
#endif
void campaignTest(const char*name){
#if defined(__APPLE__) && defined(__aarch64__)
 if(!strncmp(name,"alltv45-",8)){
  extern void allTV45(int);
  startMission(name+8,2);allTV45(0);allTV45(1);
  for(int i=0;i<12;i++)advance(100,0,0,0,0,0,0,0,0);
  allTV45(2);return;
 }
 if(!strcmp(name,"play45")){play45();return;}
 if(!strcmp(name,"bench")){bench();return;}
#endif
#ifdef GLTEST
 if(!strcmp(name,"chain26")){chain26();return;}
 if(!strncmp(name,"check26-",8)){test26(name+8);return;}
 if(!strcmp(name,"route15")||!strcmp(name,"render15")){routeTest15(!strcmp(name,"render15"));return;}
 if(!strcmp(name,"items28")){items28();return;}
 if(!strcmp(name,"knife38")){knife38();return;}
 if(!strcmp(name,"flight18")){checkThrows18();return;}
 if(!strncmp(name,"soda19",6)){
  extern void soda19(int,int);
  startMission("tsr1",2);
  for(int i=0;i<120&&!cinematicActive();i++)advance(17,90,0,0,0,0,0,0,0);
  skipCinema();
  for(int i=0;i<100;i++){soda19(i,atoi(name+6));advance(100,90,0,0,0,0,0,0,0);}
  return;
 }
 if(!strcmp(name,"route034")){route034();return;}
 if(!strcmp(name,"battle42")){
  extern void battle42(int);
  startMission("tsr1",2);primeIntro20();skipCinema();
  for(int i=0;i<20;i++)advance(100,90,0,0,0,0,0,0,0);
  int count=getenv("KILL42")?atoi(getenv("KILL42")):10;
  if(count)battle42(count);
  for(int j=0;j<5;j++){
   clock_t start=clock();
   for(int i=0;i<60;i++)advance(100,90,0,0,0,0,0,0,0);
   Com_Printf("BENCH42 %d %.2f\n",j,1e6*(clock()-start)/CLOCKS_PER_SEC/60);
   extern unsigned checks44,rests44,wakes44;
   Com_Printf("REST44 checks=%u rests=%u wakes=%u\n",checks44,rests44,wakes44);
   battle42(0);
  }
  return;
 }
 if(!strncmp(name,"body19",6)){
  extern int probeBody19(int,int);
  startMission("irq3a",2);
  for(int i=0;i<120&&!cinematicActive();i++)advance(17,90,0,0,0,0,0,0,0);
  skipCinema();
  for(int i=0;i<120;i++)advance(17,90,0,0,0,0,0,0,0);
  int mode=atoi(name+6),id=probeBody19(mode,0);
  if(getenv("ATTACK41")&&id>0){
   extern int hp41(int),countPieces18(void);
   if(mode==2){
    for(int j=0;j<45;j++)advance(100,90,0,0,0,0,0,0,0);
    if(probeBody19(1,id)!=id)return;
   }
   int peak=0,hp=hp41(id);
   for(int j=0;j<42;j++){
    advance(100,90,0,0,0,0,0,0,0);
    int n=countPieces18();if(n>peak)peak=n;
   }
   Com_Printf("RESULT41 %d %s hp=%d final=%d pieces=%d\n",mode,getenv("ATTACK41"),hp,hp41(id),peak);
   return;
  }
  if(mode==1&&id>0&&getenv("SOF_GL_HEAD22")){extern void checkHead22(void);checkHead22();}
  if(mode>=6&&id>0){
   extern void wound20(void*,float);
   for(int k=0;k<30;k++){
    wound20(EDICT_NUM(id)->ghoulInst,gameTime);
    advance(100,90,0,0,0,0,0,0,0);
   }
  }
  if(mode==2&&id>0&&getenv("PUSH23")){
   edict_t *body=EDICT_NUM(id),*player=EDICT_NUM(1);
   vec3_t a,b;
   VectorCopy(body->s.origin,a);VectorCopy(a,b);b[0]-=40;
   VectorCopy(a,player->s.origin);player->s.origin[0]-=23;SV_LinkEdict(player);
   sof_trace_t hit;
   trace(a,NULL,NULL,b,body,MASK_MONSTERSOLID,&hit);
   Com_Printf("PUSH23 solid=%d svflags=%x touched=%d frac=%.2f\n",body->solid,body->svflags,hit.ent==player,hit.fraction);
   trace(a,NULL,NULL,b,body,MASK_SHOT,&hit);
   Com_Printf("SHOT23 touched=%d frac=%.2f\n",hit.ent==player,hit.fraction);
   return;
  }
  if(mode==2&&id>0){
   for(int i=0;i<45;i++)advance(100,90,0,0,0,0,0,0,0);
   probeBody19(3,id);probeBody19(4,id);
  }
  return;
 }
 if(!strcmp(name,"mpg18")){mpg18();return;}
 if(!strcmp(name,"probe18")){test18();return;}
 if(!strcmp(name,"items15")){
  startMission("tsr1",2);
  for(int i=0;i<120&&!cinematicActive();i++)advance(17,90,0,0,0,0,0,0,0);
  skipCinema();
  for(int i=0;i<100;i++)advance(17,90,0,0,0,0,0,0,0);
  for(int k=0;k<3;k++){
   Com_Printf("ITEM15 before %d count=%d\n",scene.item,scene.itemCount);
   for(int i=0;i<70;i++)advance(17,90,0,0,0,0,0,0,i?0:k==1?5:4);
   Com_Printf("ITEM15 after %d count=%d\n",scene.item,scene.itemCount);
  }
  put("menu_nextmap","tsr2");queueCommand("intermission acc2");resolve15();
  if(!continue15())Com_Error(1,"item transfer");
  for(int k=0;k<120&&!cinematicActive();k++)advance(17,90,0,0,0,0,0,0,0);
  skipCinema();
  for(int k=0;k<120;k++)advance(17,90,0,0,0,0,0,0,0);
  for(int k=0;k<70;k++)advance(17,90,0,0,0,0,0,0,k?0:4);
  carryCount15=0;sendPlayer15("updateinvfinal");Com_Printf("CHECK15 %s\n",carryInfo15(0xf00));
  Com_Printf("CARRY15 %s item=%d count=%d\n",sv.name,scene.item,scene.itemCount);
  return;
 }
 if(!strncmp(name,"uses38-",7)){
  extern void uses38(float*);
  startMission(name+7,2);uses38(scene.eye);Com_Printf("DONE38 %s\n",name+7);return;
 }
 if(!strncmp(name,"sweep37-",8)){
  extern void sweep37(float*);
  startMission(name+8,2);
  if(getenv("AUDIT033")){extern void audioCheck32(int);audioCheck32(1);}
  sweep37(scene.eye);Com_Printf("DONE37 %s\n",name+8);return;
 }
 if(!strcmp(name,"props14")){
  extern int hitProp14(const char*,float*);
  const char *cases[]={"misc_generic_bench","misc_newyork_trashcan","misc_generic_tv_ceiling","misc_generic_tv_wall","misc_generic_comp_monitor","misc_generic_comp_keyboard","misc_generic_desk_phone","misc_generic_fire_extinguisher","misc_generic_fire_hydrant","misc_generic_chair_office","misc_generic_security_camera","misc_newyork_gumball","misc_generic_barrel_burning","misc_generic_trash_ashtray","misc_generic_phone_booth","misc_generic_car_american","misc_generic_train","func_breakable_brush",NULL};
  for(int j=0;cases[j];j++){
   startMission("tsr1",2);
   Com_Printf("CASE14 %s\n",cases[j]);
   unsigned a=serial14;int blast=stats11[6];
   int id=hitProp14(cases[j],scene.eye);
   for(int tick=0;tick<4;tick++)ge->RunFrame(++frame);
   Com_Printf("AUDIT14 %s entity=%d effects=%u blasts=%d\n",cases[j],id,serial14-a,stats11[6]-blast);
  }
  return;
 }
#endif
#ifdef GLTEST
 if(!strcmp(name,"spread21")){
  extern void aimTest21(int),rifle21(void);
  startMission("tsr1",2);
  for(int i=0;i<120&&!cinematicActive();i++)advance(17,90,0,0,0,0,0,0,0);
  skipCinema();
  for(int j=0;j<2;j++){
   if(j)rifle21();
   for(int i=0;i<150;i++)advance(17,90,0,0,0,0,0,0,0);
   for(int a=0;a<2;a++){
    aimTest21(a);
    for(int i=0;i<126;i++)advance(17,90,0,0,0,0,i<(j?50:1),0,0);
   }
  }
  return;
 }
 if(!strcmp(name,"pistol20")){
  extern void pistol20(int);
  startMission("tsr1",2);
  for(int i=0;i<120&&!cinematicActive();i++)advance(17,90,0,0,0,0,0,0,0);
  skipCinema();
  for(int k=0;k<2;k++){
   for(int i=0;i<120;i++)advance(17,90,0,0,0,0,0,0,0);
   pistol20(k);
   for(int i=0;i<140;i++)advance(17,90,0,0,0,0,0,0,0);
   for(int j=0;j<3;j++){
    int n=(int[]){1,6,70}[j],before=stats11[1],ammo=scene.ammo;
    for(int i=0;i<130;i++)advance(17,90,0,0,0,0,i<n,0,0);
    Com_Printf("PISTOL20 gun=%d held=%d events=%d ammo=%d->%d\n",scene.gun,n,stats11[1]-before,ammo,scene.ammo);
   }
  }
  return;
 }
#endif
 if(!strcmp(name,"trigger13")){
  startMission("tsr1",2);
  for(int i=0;i<120&&!cinematicActive();i++)advance(17,90,0,0,0,0,0,0,0);
  skipCinema();
  for(int i=0;i<120;i++)advance(17,90,0,0,0,0,0,0,0);
  for(int k=0;k<2;k++){
   float start=scene.eye[2],prev=start,peak=0;
   for(int i=0;i<36;i++){
    advance(17,90,0,0,0,k?0:-300,0,0,0);
    peak=fmaxf(peak,fabsf(scene.eye[2]-prev));prev=scene.eye[2];
   }
   Com_Printf("STANCE %d z=%.2f->%.2f maxstep=%.2f\n",k,start,prev,peak);
   if(peak>8||fabsf(start-prev)<20)fatal("stance mismatch");
  }
  for(int k=0;k<2;k++){
   int before=stats11[1],ammo=scene.ammo;
   for(int i=0;i<115;i++)advance(17,90,0,0,0,0,i<(k?70:5),0,0);
   Com_Printf("TRIGGER gun=%d held=%d events=%d ammo=%d->%d\n",scene.gun,k?70:5,stats11[1]-before,ammo,scene.ammo);
   if(scene.gun!=8||stats11[1]-before!=1||scene.ammo!=ammo-1)fatal("trigger mismatch");
  }
  return;
 }
 if(!strcmp(name,"skip13")){
  startMission("tsr1",2);
  for(int i=0;i<120&&!cinematicActive();i++)advance(17,90,0,0,0,0,0,0,0);
  if(!skipCinema()||cinematicActive()||scene.remote||skipCinema())fatal("skip failed");
  for(int i=0;i<60;i++)advance(17,90,0,300,0,0,0,0,0);
  Com_Printf("SKIP returned hp=%d remote=%d\n",scene.hp,scene.remote);return;
 }
 startMission(name,2);
 for(int i=0;i<450;i++){
 advance(20,90,0,i<140?300:0,0,0,i==150||i==175||i==200||i==225,i==6||i==142,i==245?1:i==350?2:0);
 if(!(i%25))Com_Printf("frame %d remote %d view %.1f %.1f %.1f hp %d gun %d ammo %d/%d people %d brushes %d\n",frame,scene.remote,scene.eye[0],scene.eye[1],scene.eye[2],scene.hp,scene.gun,scene.ammo,scene.stock,scene.people,scene.doors);
 }
 FILE*save=fopen("check08.save","wb");if(!save||!storeMission(save))fatal("save failed");fclose(save);
 float y=scene.eye[1];int hp=scene.hp,gun=scene.gun;
 Com_Printf("Wrote save %.1f hp %d gun %d\n",y,hp,gun);
 save=fopen("check08.save","rb");if(!save||!restoreMission(save))fatal("load failed");fclose(save);
 for(int i=0;i<10;i++)advance(20,90,0,0,0,0,0,0,0);
 Com_Printf("Restored %.1f hp %d gun %d\n",scene.eye[1],scene.hp,scene.gun);
 Com_Printf("FX events %d %d %d %d %d %d\n",stats11[1],stats11[2],stats11[3],stats11[4],stats11[5],stats11[6]);
 queueCommand("gamemap tsr2");advance(20,90,0,0,0,0,0,0,0);Com_Printf("transition %s\n",scene.path);
}
edict_t *sv_player;
static byte *tempFile;static int tempLen,tempOff;
int FS_FOpenFile(const char*name,fileHandle_t*f,qboolean only){
 tempOff=0;tempLen=FS_LoadFile(name,(void**)&tempFile);*f=tempLen>0?1:0;return tempLen;
}
int FS_Read(void*b,int n,fileHandle_t f){if(n>tempLen-tempOff)n=tempLen-tempOff;if(n>0)memcpy(b,tempFile+tempOff,n);tempOff+=n;return n;}
void FS_FCloseFile(fileHandle_t f){free(tempFile);tempFile=NULL;}

#ifdef GLTEST
void census31(void){
 for(int i=1;i<ge->num_edicts;i++){
  edict_t*e=EDICT_NUM(i);if(!e->inuse||(e->s.effects&1))continue;
  for(int j=0;j<12;j+=3){
   int id=e->s.effect_slots[j];if(id<1||id>=256)continue;
   Com_Printf("SLOT31 %s %d %d %d %.0f %.0f %.0f %.0f %.0f\n",effectName16(id),i,e->s.effect_slots[j+1],e->s.effect_slots[j+2],e->s.origin[0],e->s.origin[1],e->s.origin[2],e->s.angles[0],e->s.angles[1]);
  }
 }
}
#endif

#include "focus31.c.inc"
const char*skyName31(void){return sv.configstrings[SOF_CS_SKY];}
#ifdef GLTEST
int damageTest36(int index){
 return index>=0&&index<sv.numsurfaces&&SV_DamageTexture(sv.surfaces+index,25);
}
#endif

#ifdef GLTEST
void chain38(float*p){
 for(int j=0;j<100&&!*nextMap;j++){
  VectorCopy(p,scene.eye);
  ge->RunFrame(++frame);endTick32();
 }
}
void advanceUse38(float*p){
 VectorCopy(p,scene.eye);
 ge->RunFrame(++frame);endTick32();
}
#endif

void beginArena18(const char*map,int bots){
 botCount18=bots;
 startMission(map,2);
}
#ifdef GLTEST
void botDump18(int t){
 for(int i=1;i<=svs.numclients;i++){
 edict_t*e=EDICT_NUM(i);if(!e->inuse||!e->client)continue;
 Com_Printf("DMBODY t=%d i=%d pos=%.1f %.1f %.1f flags=%x inst=%d solid=%d hp=%d gun=%d\n",t,i,e->s.origin[0],e->s.origin[1],e->s.origin[2],e->svflags,!!e->ghoulInst,e->solid,e->client->ps.stats[1],e->client->ps.gun_type);
 }
}
#endif
const char*terrainSet045(void){return sv.configstrings[14];}
#ifdef GLTEST
const char*style045(int i){return sv.configstrings[SOF_CS_LIGHTS+i];}
#endif
#ifdef GLTEST
void checkRide045(void){
 extern int mount045(int);
 float start=0,err=0;
 for(int step=0;step<10;step++){
  int id=mount045(step);assert(id>1);frame++;
  for(int i=0;i<6;i++){
   elapsed=i*100/6;snapshot();
   float car=-995+60*(step?step-1+elapsed*.01f:0);
   if(!i&&!step)start=scene.eye[1]-car;
   int j=0;while(j<liveCount&&live[j].id!=id)j++;
   assert(j<liveCount&&fabsf(live[j].pos[1]-car)<.002f);
   err=fmaxf(err,fabsf(scene.eye[1]-car-start));
  }
 }
 mount045(-1);snapshot();assert(fabsf(scene.eye[1]-sv_player->s.origin[1]-start)<.002f);
 Com_Printf("RIDE045 samples=60 max_error=%.5f dismount=ok\n",err);assert(err<.002f);
}
#endif
#ifdef GLTEST
void checkRecipient046(void){
 unsigned seq=captionSeq011;
 int notice=seqNotice27;
 local_cprintf(EDICT_NUM(2),2,"NPC");local_centerprintf(EDICT_NUM(2),"NPC");
 local_clprintf(EDICT_NUM(2),sv_player,2,"NPC");
 local_SP_Print(EDICT_NUM(2),0x604,7);
 assert(seqNotice27==notice&&captionSeq011==seq);
 local_SP_Print(EDICT_NUM(2),0x60b,2);local_SP_Print(EDICT_NUM(2),0x60b,1);local_SP_Print(EDICT_NUM(2),0x60c);
 assert(seq==captionSeq011);
 local_SP_Print(sv_player,0x60b,2);assert(seq!=captionSeq011&&strstr(captionText011,"2"));
 seq=captionSeq011;local_SP_Print(NULL,0x60c);assert(seq!=captionSeq011);
 Com_Printf("CAP046 NPC filtered, player and broadcast shown\n");
}
#endif
#ifdef GLTEST
int registration049(void){
 int a=si("/check049/a.wav"),b=si("check049/b.wav");
 if(!a||!b||a==b)return 0;
 local_soundremove("/CHECK049/A.wav");
 local_soundremove("check049/a.wav");
 return !*sv.configstrings[OM_CS_SOUND(a)]&&si("CHECK049/B.wav")==b&&
  si("check049/c.wav")==a&&si("check049/a.wav")!=a;
}
#endif
