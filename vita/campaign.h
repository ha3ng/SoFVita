#pragma once
#include "view34.h"
// The knife inventory buffers altfiretime. Send exactly one pulse across both bindings.
static inline int attack38(int gun,int up,int left,int right,int wasUpOrLeft){
 if(gun==1&&(up||left))return wasUpOrLeft?0:2;
 return up?2:!!right;
}
extern unsigned generation15;
extern int mission15,missionKills15,missionHeads15;
extern char destination15[64];
int continue15(void);
void warmScene15(void);
#include "prop14.h"
int primeIntro20(void);
int cinematicActive(void);
int skipCinema(void);
#ifdef VITA
void loading13(int percent);
#else
#define loading13(x) ((void)0)
#endif
void campaignTest(const char*);
typedef struct {int id,dead;float p[3],yaw,dist;} Person;
typedef struct {int model,frame31;float p[3],angles[3];} Brush;
typedef struct {
 Clip34 view34;
 int throwMs18,reload18,ra18,rb18;float rw18;float eye[3],pitch,yaw,fov,roll20;float blend[4];int goggles;int hudWeapon,hudFlags,meter,item,itemCount,hp,armor,gun,ammo,stock,remote,people,doors,velocity[3],ground;
 Person npc[4];Brush brush[512];char path[128];
} Scene;
extern Scene scene;
void startMission(const char*,int);
void advance(int,float,float,int,int,int,int,int,int);
void shotSound21(int,const float*);
void voice27(const char*,float,int,int,float,int);
void ambientPan049(const float*,const char*,float,int,float);
void spatial012(const float*,const char*,float,int,int,float,int);
static inline void point012(const float*p,const char*n,float gain){spatial012(p,n,gain,0,0,0,0);}
void runtimeSound(const char*,float);
typedef struct {void*inst;int id;float radius,pos[3],angles[3];} Live;
int shadowFloor027(int id,const float *pos,float *floorZ);
extern int caster018[1024];extern float foot018[1024];
extern Live live[1024];
extern int liveCount;
typedef struct {float lens[3],tip[3];} Laser28;
extern Laser28 lasers28[32];
extern int laserCount28;
extern float gameTime;
void liveModel(void*,float);
#define CAMPAIGN_TAG044 0x3a4d4fu
int storeMission(FILE*);
int storeCampaign044(FILE*,uint64_t);
int restoreMission(FILE*);
#include "../src/merc/game/src/vita_events.h"
#define FX_CAP 36
typedef struct {int kind,life,duration,value,shown,lit,shooter21;unsigned seed27;float p[3],dir[3],rgb[3],depth32;} Effect11;
extern Effect11 fx11[FX_CAP];
typedef struct {float a[3],b[3];int life,bolt,seg;unsigned seed;} Trail27;
extern Trail27 trails27[32];
extern int pendingShell27;
enum { FEED_LINES024=5 };
typedef struct { char line[FEED_LINES024][48]; int count; unsigned revision; } Feed024;
extern Feed024 feed024;
extern unsigned matchKills024,matchDeaths024;
void pushFeed024(const char *attacker,const char *victim);
extern char notice27[512];
extern int life27,seqNotice27;
extern int fired11,stats11[7];
typedef struct {int available,on,qty,cost,rounds;char pic[48],ammo[20];} Rack16;
extern Rack16 rack16[18];
extern int stats16[9];
void readStats16(void);
int openRack16(void),used16(int),toggle16(int),deploy16(void);
void retry16(int);
#define MAX_FX16 64
typedef struct {int id,age,limit,beam,loop,played;unsigned seed;float p[3],dir[3],end[3],scale,right20[3],up20[3];int oriented20,source31;} Burst16;
float shake32(void);
void kick32(float,float);
extern Burst16 effects16[MAX_FX16];
const char* effectName16(int);
extern char captionText011[1024];
extern unsigned captionSeq011;
extern int language16,captionLife16,captionId16;
const char*string16(int id);
void package16(const char*);
void speech16(const char*,int,int,int);
typedef struct {int x,y,r,g,b;float age,duration,in,out;char path[72];} Credit16;
extern Credit16 credit16[4];
int matchSeconds018(void);
extern int arena18,botCount18;
#define ARENA_MAX_BOTS 7
// OpenMERC leaves a slot between humans and the first bot.
#define ARENA_SLOTS (ARENA_MAX_BOTS+2)
extern char localSkin020[16];
void beginArena18(const char*,int);
int scores18(int,char*);
