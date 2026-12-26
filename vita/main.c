// SPDX-License-Identifier: GPL-2.0-or-later
#include "version.h"
#include "header/common.h"
#include "header/sof_pmove.h"
#include <strings.h>
#include <stdint.h>
#ifdef VITA
#include <psp2/display.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/ctrl.h>
#include <psp2/motion.h>
#include <psp2/touch.h>
#include <psp2/power.h>
unsigned int _newlib_heap_size_user=168*1024*1024;
unsigned int _newlib_stack_size_user=2*1024*1024;
#endif
static FILE *journal;
static int quiet14;
#ifdef VITA
#include "journal43.h"
#endif
static const char *root="ux0:data/sof/base";
void Com_Printf(const char *fmt,...){
 va_list a;va_start(a,fmt);
#ifdef VITA
 if(quiet14){
  char msg[1024];int n=vsnprintf(msg,sizeof msg,fmt,a);va_end(a);
  if(n>0){
   if(n>=(int)sizeof msg){n=sizeof msg-1;msg[n-1]='\n';}
   enqueue43(msg,n);
  }
  return;
 }
#endif
 vfprintf(journal?journal:stderr,fmt,a);va_end(a);if(journal&&!quiet14)fflush(journal);
}
void Com_Error(int code,const char *fmt,...){
 char msg[512];va_list a;va_start(a,fmt);vsnprintf(msg,sizeof msg,fmt,a);va_end(a);Com_Printf("ERROR %s\n",msg);exit(1);
}
static cvar_t zero;
cvar_t *sv_entfile=&zero; void Com_DPrintf(const char *fmt,...){}
#include "campaign.h"
typedef struct {FILE *fp;int n,*next,head[4096];dpackfile_t *files;} Pak;
static Pak packs[5];
#ifdef GLTEST
void resetIO37(void){
 for(int i=0;i<5;i++)if(packs[i].fp){
  FILE*fp=packs[i].fp;
  fseek(fp,0,SEEK_END);rewind(fp);
 }
}
#endif
static unsigned pakHash(const char*path){
 unsigned h=2166136261u;
 while(*path){unsigned c=(unsigned char)*path++;if(c>='A'&&c<='Z')c+=32;h=(h^c)*16777619u;}
 return h&4095;
}
static void mountPaks(void){
 for(int i=0;i<5;i++){
 char path[1024];snprintf(path,sizeof path,"%s/%s.pak",root,(const char*[]){"pak0","pak1","pak2","pak3","gs"}[i]);
 FILE *f=fopen(path,"rb");if(!f)continue;
 dpackheader_t h;fseek(f,0,SEEK_END);long size=ftell(f);rewind(f);
 if(fread(&h,1,12,f)!=12||memcmp(&h,"PACK",4)||h.dirlen<0||h.dirlen%64||h.dirofs<12||h.dirlen>size-h.dirofs)Com_Error(1,"Invalid %s",path);
 Pak *p=packs+i;p->fp=f;p->n=h.dirlen/64;p->files=malloc(h.dirlen);
 fseek(f,h.dirofs,SEEK_SET);
 if(!p->files||fread(p->files,64,p->n,f)!=p->n)Com_Error(1,"Directory");
 for(int j=0;j<p->n;j++){dpackfile_t *d=p->files+j;d->name[55]=0;
 if(d->filepos<0||d->filelen<0||d->filelen>size-d->filepos)Com_Error(1,"PAK range");}
 p->next=calloc((unsigned)h.dirlen/64u,sizeof(int));if(!p->next&&p->n)Com_Error(1,"PAK index");
 for(int j=p->n-1;j>=0;--j){unsigned key=pakHash(p->files[j].name);
 p->next[j]=p->head[key];p->head[key]=j+1;}
 Com_Printf("%s %d\n",path,p->n);
 }}
#include "cues32.h"
#include "io35.h"
#include "raw42.h"
static unsigned readCount15,readTime15,readMax15;
int FS_LoadFile(const char *name,void **buf){
 char clean[512];if(!name)return -1;
 snprintf(clean,sizeof clean,"%s",name);
 for(char *q=clean;*q;q++)if(*q=='\\')*q='/';
 name=clean;while(*name=='/')name++;
 if(buf)*buf=NULL;
 unsigned key=pakHash(name);
 if(buf){int hit=from42(key,name,buf);if(hit)return hit;}
 for(int i=4;i>=0;i--){Pak *p=packs+i;
 for(int j=p->head[key]-1;j>=0;j=p->next[j]-1){dpackfile_t *d=p->files+j;if(strcasecmp(name,d->name))continue;
 int n=d->filelen;if(buf){
#ifdef GLTEST
 if(getenv("IO35"))Com_Printf("READ35 %s %d\n",name,n);
#endif
#ifdef VITA
 unsigned before=sceKernelGetProcessTimeLow();
#endif
 *buf=calloc(1,n+1);if(!*buf||fseek(p->fp,d->filepos,SEEK_SET)||fread(*buf,1,n,p->fp)!=n)Com_Error(1,"Read %s",name);
 if(!strncasecmp(name,"ds/",3))cuesFrom32(*buf,n);
#ifdef VITA
 unsigned dt=sceKernelGetProcessTimeLow()-before;read35(name,dt);readCount15++;readTime15+=dt;if(dt>readMax15)readMax15=dt;
#endif
 }
 return n;}}
 return -1;
}
void FS_FreeFile(void *p){free(p);}
static sofpm_t pm;
static float eye[3],yaw,pitch;
static void traceWorld(void *ctx,sofpm_trace_t *o,const float *a,const float *lo,const float *hi,const float *b,int mask){
 trace_t t=CM_BoxTrace(a,b,lo,hi,0,mask);
 o->allsolid=t.allsolid;o->startsolid=t.startsolid;o->fraction=t.fraction;
 memcpy(o->endpos,t.endpos,12);memcpy(o->normal,t.plane.normal,12);
 o->surfflags=t.surface?t.surface->flags:0;o->contents=t.contents;o->ent=t.fraction<1?&pm:NULL;
}
static int contents(void *ctx,const float *p){return CM_PointContents(p,0);}
static int client(void *ctx,void *ent){return 0;}
static void spawn(void){
 char *base=CM_EntityString(),*s=strstr(base,"\"info_player_start\"");if(!s)Com_Error(1,"Spawn");
 while(s>base&&*s!='{')s--;
 char *o=strstr(s,"\"origin\""),*a=strstr(s,"\"angle\"");
 if(!o||sscanf(o+10,"%f %f %f",eye,eye+1,eye+2)!=3)Com_Error(1,"Origin");
 yaw=a?atof(a+9):0;pitch=0;
 memset(&pm,0,sizeof pm);pm.trace=traceWorld;pm.pointcontents=contents;pm.groundisclient=client;
 pm.mask=SOFPM_MASK_PLAYERSOLID;pm.s.gravity=800;pm.sizematters=1;
 for(int i=0;i<3;i++)pm.s.origin[i]=eye[i]*8;
 Com_Printf("Spawn %.0f %.0f %.0f yaw %.0f\n",eye[0],eye[1],eye[2],yaw);
}
static void movePlayer(float f,float r,int jump,int ms){
 sof_usercmd_t c={0};c.msec=ms;c.forwardmove=f*300;c.sidemove=r*250;c.upmove=jump*200;
 c.angles[1]=(short)(int)(yaw*65536/360);c.angles[0]=(short)(int)(pitch*65536/360);
 SoFPM_RunCommand(&pm,&c,0,255);
 for(int i=0;i<3;i++)eye[i]=pm.s.origin[i]*0.125f;
 eye[2]+=pm.viewheight;
}
static char MAP[128]="maps/tsr1.bsp";
enum { DEFAULT_SHADOW036=1 }; // Low: circular contact shadow.
static int postEnabled,shadow018=DEFAULT_SHADOW036;
#include "render.h"
#include "battle.h"
#if defined(VITA) || defined(GLTEST)
#include "gpu.h"
#include "actors.h"
#endif
#if !defined(VITA) && !defined(GLTEST)
static int gpu=1,fastMode,swapPending;
#endif
#include "ui.h"
#ifndef VITA
#include <unistd.h>
#include "checks.h"
#ifdef GLTEST
#include "gltest.h"
#include "overlay11.h"
#include "testfixture14.h"
#include "test16.h"
#include "testlang16.h"
#include "test043.h"
#include "test044.h"
#include "train045.h"
#include "subway046.h"
#include "gate047.h"
#include "audit048.h"
#include "test049.h"
#include "test035.h"
#include "test017.h"
#include "test19.h"
#include "test20.h"
#include "perf25.h"
#include "musiccheck26.h"
#include "test27.h"
#include "fire27.h"
#include "shot33.h"
#include "test34.h"
#include "press026.h"
#include "test35.h"
#include "test36.h"
#include "test014.h"
#include "test37.h"
#include "test38.h"
#include "switch39.h"
#include "head40.h"
#include "bench013.h"
#include "turn037.h"
#include "test018.h"
#include "brass013.h"
#include "intro41.h"
#include "check28.h"
#include "audit30.h"
#include "map31.h"
#include "tv45.h"
#include "cachetest32.h"
#include "focus31.h"
void view42(int n){
 if(n<0){syncScene(0,0);Com_Printf("PLAY42\n");return;}
 static int previous;
 if(scene.remote && (!previous || n%220==0)){
  syncScene(100,0);gpuWorld();actors();
  if(getenv("SHOT048")){
   static unsigned raw[960*544];int dark=0;glReadPixels(0,0,960,544,GL_RGBA,GL_UNSIGNED_BYTE,raw);
   for(int y=543;y>=0;y-=4)for(int x=0;x<960;x+=4)dark+=!(raw[y*960+x]&0xf8f8f8);
   Com_Printf("RAW048 tick=%d dark=%d fade=%.4f\n",n,dark,scene.blend[3]);
  }
  screenFX16();captionDraw16();glFinish();assert(!glGetError());
  Com_Printf("VIEW42 %d\n",n);
  if(getenv("SHOT048")){
   static unsigned px[960*544];char path[1024];
   glReadPixels(0,0,960,544,GL_RGBA,GL_UNSIGNED_BYTE,px);assert(!glGetError());
   snprintf(path,sizeof path,"%s-%d.ppm",getenv("SHOT048"),n);
   FILE*f=fopen(path,"wb");assert(f);fprintf(f,"P6\n240 136\n255\n");
   int dark=0;
   for(int y=543;y>=0;y-=4)for(int x=0;x<960;x+=4){
    unsigned c=px[y*960+x];dark+=!(c&0xf8f8f8);fwrite(&c,1,3,f);
   }
   assert(!fclose(f));Com_Printf("SHOT048 tick=%d dark=%d draws=%d fog=%d overflow=%d\n",n,dark,gpuDraws,drawn048,fogOverflow048);
  }
 }
 previous=scene.remote;
 short block[1024];for(int i=0;i<10;i++)mixBlock(block);
}
void sample26(int n){
 if(getenv("REEL32")){
  static unsigned px[960*544],small[240*136];
  short block[1024];for(int i=0;i<10;i++)mixBlock(block);
  syncScene(100,0);
  if(n<0)return;
  gpuWorld();actors();screenFX16();captionDraw16();
  glReadPixels(0,0,960,544,GL_RGBA,GL_UNSIGNED_BYTE,px);assert(!glGetError());
  int bad=0,beams=0;
  for(int i=0;i<960*544;i++)bad+=(px[i]>>24)!=255;
  for(int i=48;i<MAX_FX16;i++)beams+=!!effects16[i].id;
  for(int y=0;y<136;y++)for(int x=0;x<240;x++)small[y*240+x]=px[(543-4*y)*960+x*4];
  char path[220];snprintf(path,sizeof path,"%s-%04d.rgba",getenv("REEL32"),n);
  FILE*f=fopen(path,"wb");assert(f);assert(fwrite(small,1,sizeof small,f)==sizeof small);fclose(f);
  Com_Printf("REEL32 %d remote=%d alpha=%d fx=%d beams=%d fade=%.3f shake=%.2f caption=%d\n",n,scene.remote,bad,drawn16,beams,scene.blend[3],shake32(),captionLife16);
  return;
 }
 short block[1024];for(int i=0;i<10;i++)mixBlock(block);syncScene(100,0);gpuWorld();actors();captionDraw16();glFinish();assert(glGetError()==GL_NO_ERROR);
 Com_Printf("VIEW26 %d %s remote=%d models=%d caption=%d\n",n,scene.path,scene.remote,liveCount,captionLife16);
}
void shot18(int i){
 #define STEP28(x) do{x;unsigned err=glGetError();if(err)Com_Printf("ERR28 %d %s %x\n",i,#x,err);assert(!err);}while(0)
 STEP28(syncScene(17,0));STEP28(gpuWorld());STEP28(actors());STEP28(screenFX16());if(!scene.remote)STEP28(combatHUD());
 #undef STEP28
 Com_Printf("SHOT18 %d parts=%d\n",i,parts18);
 char path[48];snprintf(path,sizeof path,"probe18-%d.rgba",i);capture11(path);assert(!glGetError());
}
void renderRoute15(int confirm){
 if(confirm){enter(BRIEF15,0);menu();gpuOverlay(1,0);action(OK);
 if(page==RACK16){
  assert(!toggle16(0));
  assert(toggle16(1)&&toggle16(3)&&toggle16(4)&&used16(0)==5&&!toggle16(2));
  assert(toggle16(1)&&toggle16(3)&&toggle16(4)&&!used16(0));
  assert(toggle16(12)&&toggle16(13)&&toggle16(14)&&used16(1)==3&&!toggle16(15));
  assert(toggle16(12)&&toggle16(13)&&toggle16(14)&&!used16(1));
  Com_Printf("RACK16 %s slots, removal, unlocks OK\n",destination15);
 
  action(OK);action(DOWN);action(DOWN);action(OK);action(RIGHT);action(OK);
  menu();gpuOverlay(1,0);capture11("rack16.rgba");
  action(DELETE_KEY);action(BACK);assert(page==RACK16);action(DELETE_KEY);action(DOWN);action(OK);
 }
 if(mission15||failed)Com_Error(1,"mission confirm");}
 else{
  syncScene(0,0);gpuWorld();actors();combatHUD();
  if(!strcmp(MAP,"maps/tsr1.bsp")){
   for(int w=10;w<=12;w++){
    scene.gun=w;scene.remote=0;syncScene(17,0);gpuWorld();actors();combatHUD();
    if(equipped15!=w-1)Com_Error(1,"gun mismatch");
   }
  }
 }
 glFinish();if(glGetError())Com_Error(1,"route render failed");
 short block[1024];cutAudio13=1;mixBlock(block);
}

#endif
#endif
extern void loadModel(void);
#if defined(VITA)||defined(GLTEST)
float VitaAim21(int weapon){
 return scene.gun==weapon&&!scene.remote&&scene.hp>0?aimAmount21:0;
}
#endif
#ifdef GLTEST
void aimTest21(int held){
 aiming=held;
 fight.hp=100;fight.reload=0;
 int w=scene.gun==8?SPAS:scene.gun==5?HK53:scene.gun==6?SIG:GLOCK;
 for(int k=0;k<16;k++)aim21(w,17,95);
}
#endif
static void fixedSounds033(void){
 loadSound(3,"sound/weapons/gpistol/fire.wav");loadSound(4,"sound/weapons/knife/swing1.wav");loadSound(5,"sound/weapons/gpistol/reloadin.wav");loadSound(6,"sound/weapons/ipistol/fire.wav");
 const char *effects[]={"weapons/dpistol/fire","weapons/shotgun/fire","weapons/assault/fire","weapons/sniper/fire","weapons/mgun/fire","weapons/autoshot/fire","weapons/gpistol/cock","dm/healthpu","dm/armorpu","weapons/knife/impact","weapons/fx/rics/ric1","weapons/shotgun/putin","weapons/sniper/reload","weapons/mgun/reload","weapons/gpistol/empty"};
 for(int k=0;k<15;k++){char name[96];snprintf(name,sizeof name,"sound/%s.wav",effects[k]);loadSound(7+k,name);}
 loadSound(0,"sound/menu/small/click.wav");loadSound(1,"sound/player/foot/stone/stone1.wav");loadSound(2,"sound/player/foot/stone/stone2.wav");
}
int main(int argc,char **argv){
#ifdef VITA
 journal=fopen("ux0:data/sof/boot.log","w");
 initDisplay();
 int before=scePowerGetArmClockFrequency();

 Com_Printf("CPU MHz %d (unchanged)\n",before);
#else
 root=argv[1];
#endif
 Com_Printf("openMERC Vita " SOF_VITA_VERSION "\n");
 Swap_Init();
 if(LittleLong(0x12345678)!=0x12345678 || LittleShort(0x1234)!=0x1234 || LittleFloat(1.25f)!=1.25f)
     Com_Error(1,"Endian self-test failed");
 Com_Printf("Endian OK, mounting PAKs\n");
 mountPaks();initArt16();
#ifdef VITA
 if(packs[0].fp)languageConfig16(0);
#endif
#ifdef VITA
 if(!packs[0].fp){memset(panel19,0,sizeof panel19);label(10,146,99,0xffffffff);label(11,146,129,0xffffffff);display(0);sceKernelDelayThread(6000000);Com_Error(1,"Missing pak0.pak");}
#endif
#ifndef VITA
 if(argc>4&&!strcmp(argv[3],"sweep"))snprintf(MAP,sizeof MAP,"maps/%.64s.bsp",argv[4]);
 if(argc>2&&strcmp(argv[2],"movie")){
 if(getenv("AUDIO32")){
 warming32=1;
 loadSound(entries++,"sound/ambient/gen/wtrfx/spraybig.wav");
 loadSound(entries++,"sound/impact/break/ceramic.wav");
 loadSound(entries++,"sound/impact/glassbreak/gbsmall.wav");
 loadSound(entries++,"sound/impact/break/metal.wav");
 loadSound(entries++,"sound/impact/break/wood.wav");
 loadSound(entries++,"sound/impact/break/stone.wav");
 loadSound(entries++,"sound/weapons/rocket/fire.wav");
 loadSound(entries++,"sound/weapons/mpg/fire.wav");
 loadSound(entries++,"sound/weapons/flamegun/fire3.wav");
 warming32=0;
#ifdef GLTEST
 if(getenv("FIXED033")){fixedSounds033();loadSound(entries++,"sound/misc/bumper.wav");}
#endif
 }
 campaignTest(argc>3?argv[3]:"tsr1");return 0;}
#endif
 Com_Printf("Loading %s\n",MAP);
 unsigned sum;CM_LoadMap(MAP,0,&sum);Com_Printf("CRC %08x\n",sum);spawn();
 for(int i=0;i<60;i++)movePlayer(0,0,0,16);
 Com_Printf("Eye %.2f %.2f %.2f cluster %d\n",eye[0],eye[1],eye[2],CM_LeafCluster(CM_PointLeafnum(eye)));
 Com_Printf("Loading world\n");
 loadWorld();
#ifdef VITA
 initGpu();
#else
 render();
#endif
 Com_Printf("World prepared\n");
 loadModel();
 warming32=1;
 loadSound(entries++,"sound/ambient/gen/wtrfx/spraybig.wav");
 loadSound(entries++,"sound/impact/break/ceramic.wav");
 loadSound(entries++,"sound/impact/glassbreak/gbsmall.wav");
 loadSound(entries++,"sound/impact/break/metal.wav");
 loadSound(entries++,"sound/impact/break/wood.wav");
 loadSound(entries++,"sound/impact/break/stone.wav");
 loadSound(entries++,"sound/weapons/rocket/fire.wav");
 loadSound(entries++,"sound/weapons/mpg/fire.wav");
 loadSound(entries++,"sound/weapons/flamegun/fire3.wav");
 warming32=0;
#ifdef GLTEST
 if(getenv("FIXED033")){fixedSounds033();loadSound(entries++,"sound/misc/bumper.wav");}
#endif
 encounter(2,2);
#ifdef VITA
 read17();preferences(0);if(gpu){initActors();prepareFX();loadHUD15();}
#endif
#ifdef GLTEST
 if(argc>2){
 setupGL();initActors();prepareFX();touchTest15();read17();
 if(argc>3&&!strcmp(argv[3],"league018")){league018();return 0;}
 if(argc>3&&!strcmp(argv[3],"match018")){matchTest018();return 0;}
 if(argc>3&&!strcmp(argv[3],"bot018")){
  beginArena18(argc>4?argv[4]:"dm/nycdm1",3);syncScene(0,0);
  for(int t=0;t<400;t++){
   advance(100,90,0,0,0,0,0,0,0);
   if(t%25==0){
    extern void botDump18(int);botDump18(t);char n[16];for(int j=1;j<=ARENA_SLOTS;j++){int sc=scores18(j,n);Com_Printf("BOT018 t=%d slot=%d name=%s score=%d hp=%d live=%d gun=%d\n",t,j,n,sc,scene.hp,liveCount,scene.gun);}
   }
  }
  startMission("tsr1",2);syncScene(0,0);Com_Printf("RETURN018 hp=%d\n",scene.hp);return 0;
 }
 if(argc>3&&!strcmp(argv[3],"bind017")){test017();return 0;}
 if(argc>4&&!strcmp(argv[3],"tv45")){tv45(atoi(argv[4]));return 0;}
 if(argc>4&&!strcmp(argv[3],"map31")){map31(argv[4]);return 0;}
 if(argc>3&&!strcmp(argv[3],"audit30")){audit30();return 0;}
 if(argc>3&&!strcmp(argv[3],"check28")){check28();return 0;}
 if(argc>4&&!strcmp(argv[3],"legacy36")){
  FILE*in=fopen(argv[4],"rb");assert(in&&restoreMission(in));fclose(in);
  syncScene(0,0);gpuWorld();actors();glFinish();assert(!glGetError());
  Com_Printf("LEGACY36 %s hp=%d\n",scene.path,scene.hp);return 0;
 }
 if(argc>4&&!strcmp(argv[3],"map36")){mapTest36(argv[4]);return 0;}
 if(argc>3&&!strcmp(argv[3],"rays041")){
  extern void testRays041(void);
  startMission("tsr1",2);syncScene(0,0);testRays041();
  for(int j=0;j<50;j++)advance(100,90,0,0,0,0,0,0,0);
  testRays041();return 0;
 }
 if(argc>3&&!strcmp(argv[3],"intro41")){intro41();return 0;}
 if(argc>4&&!strcmp(argv[3],"brass013")){brass013(atoi(argv[4]));return 0;}
 if(argc>3&&!strcmp(argv[3],"turn037")){turn037();return 0;}
 if(argc>3&&!strcmp(argv[3],"bench013")){bench013();return 0;}
 if(argc>4&&!strcmp(argv[3],"head40")){head40(atoi(argv[4]));return 0;}
 if(argc>3&&!strcmp(argv[3],"switch39")){switch39();return 0;}
 if(argc>3&&!strcmp(argv[3],"impact38")){impactTest38();return 0;}
 if(argc>3&&!strcmp(argv[3],"supply38")){supply38();return 0;}
 if(argc>3&&!strcmp(argv[3],"render38")){render38();return 0;}
 if(argc>3&&!strcmp(argv[3],"render37")){render37();return 0;}
 if(argc>3&&!strcmp(argv[3],"cycle012")){
  int counts[3]={0};
  for(int pass=0;pass<9;pass++){
   int k=pass%3;const char*m=((const char*[]){"tsr1","sud3","ger4"})[k];
   startMission(m,2);syncScene(17,0);postEnabled=1;gpuWorld();actors();glFinish();
   assert(!glGetError()&&textures13<160&&maps23<63);
   if(pass>=3)assert(counts[k]==textures13);
   counts[k]=textures13;
   Com_Printf("CYCLE012 %d %s sprites=%d env=%d pcm=%d skins=%u\n",pass,m,textures13,maps23,totalSamples,skinBytes15);
  }
  return 0;
 }
 if(argc>3&&!strcmp(argv[3],"test011")){extern void testStrings011(void);startMission("sud3",2);syncScene(17,0);testStrings011();return 0;}
 if(argc>3&&!strcmp(argv[3],"reaction014")){reaction014();return 0;}
 if(argc>4&&!strcmp(argv[3],"audit048")){audit048(argv[4]);return 0;}
 if(argc>3&&!strcmp(argv[3],"test049")){test049();return 0;}
 if(argc>3&&!strcmp(argv[3],"gate047")){gate047();return 0;}
 if(argc>3&&!strcmp(argv[3],"subway046")){check046();return 0;}
 if(argc>4&&!strcmp(argv[3],"train045")){train045(argv[4]);return 0;}
 if(argc>3&&!strcmp(argv[3],"campaign044")){test044();return 0;}
 if(argc>3&&!strcmp(argv[3],"retry043")){testRetry043();return 0;}
 if(argc>3&&!strcmp(argv[3],"stage016")){stageNames016();return 0;}
 if(argc>3&&!strcmp(argv[3],"floor015")){floor015();return 0;}
 if(argc>3&&!strcmp(argv[3],"lamps014")){lamps014();return 0;}
 if(argc>3&&!strcmp(argv[3],"soda36")){soda36();return 0;}
 if(argc>4&&!strcmp(argv[3],"tour35")){tour35(argv[4]);return 0;}
 if(argc>5&&!strcmp(argv[3],"press026")){press026(atoi(argv[4]),atoi(argv[5]));return 0;}
 if(argc>5&&!strcmp(argv[3],"test34")){test34(atoi(argv[4]),atoi(argv[5]));return 0;}
 if(argc>3&&!strcmp(argv[3],"shot33")){shot33();return 0;}
 if(argc>3&&!strcmp(argv[3],"fire27")){fire27();return 0;}
 if(argc>3&&!strcmp(argv[3],"test27")){check27();return 0;}
 if(argc>3&&!strcmp(argv[3],"music26")){testMusic26();return 0;}
 if(argc>3&&!strcmp(argv[3],"chain26")){campaignTest(argv[3]);return 0;}
 if(argc>3&&!strncmp(argv[3],"check26-",8)){campaignTest(argv[3]);return 0;}
 if(argc>3&&!strncmp(argv[3],"body19",6)){campaignTest(argv[3]);return 0;}
 if(argc>3&&!strcmp(argv[3],"perf25")){perf25();return 0;}
 if(argc>3&&!strcmp(argv[3],"test20")){test20();return 0;}
 if(argc>3&&!strcmp(argv[3],"items28")){campaignTest("items28");return 0;}
 if(argc>3&&!strcmp(argv[3],"flight18")){campaignTest("flight18");return 0;}
 if(argc>3&&!strcmp(argv[3],"mpg18")){campaignTest("mpg18");return 0;}
 if(argc>3&&!strcmp(argv[3],"probe18")){campaignTest("probe18");return 0;}
 if(argc>3&&!strcmp(argv[3],"front16")){
  initGhoul16();
  for(int m=0;m<1;m++){
   float duration=openFront16(m);for(int i=0;i<9;i++){
    frontFrame16(m,duration*(i+.1f)/9,i==0?-1:duration*(i-.9f)/9,1);
    char path[64];snprintf(path,sizeof path,"front%d-%d.rgba",m,i);capture11(path);
   }
   assert(frontCount16>=8&&entries>31&&bank[31].n>0);
   Com_Printf("FRONT textures %d bumper %d\n",frontCount16,bank[31].n);closeFront16();
   enter(HOME,0);pageShot16("home16.rgba");startMission("tut1",0);syncScene(0,0);gpuWorld();actors();assert(!glGetError());
  }return 0;}
 if(argc>3&&!strcmp(argv[3],"root035")){test035();return 0;}
 if(argc>3&&!strcmp(argv[3],"test16")){visuals19();testLanguages16();test16();weapons19();return 0;}
 if(argc>3&&!strcmp(argv[3],"cache32")){cacheTest32();return 0;}
 if(argc>3&&!strcmp(argv[3],"audio15")){
 short block[1024];int n=entries;
 if(n!=FIXED15)Com_Error(1,"sample base");
 for(int i=0;i<550;i++){
  int slot=entries<512?entries++:evict15(-1);
  if(slot<0||pins15[slot])Com_Error(1,"pinned sample");
  loadSound(slot,"sound/weapons/mpg/fire.wav");
  if(!bank[slot].n)Com_Error(1,"sample load");
  playSound(slot,1);
  if(i%3==0)mixBlock(block);
 }
 cutAudio13=1;mixBlock(block);
 for(int i=0;i<entries;i++)if(pins15[i])Com_Error(1,"leaked sample");
 Com_Printf("AUDIO15 OK 550 loads, %d samples, no pending voices\n",totalSamples);return 0;
 }
 if(argc>3&&!strcmp(argv[3],"render15")){campaignTest("render15");return 0;}
 if(argc>4&&!strcmp(argv[3],"sweep")){
 startMission(argv[4],2);syncScene(17,0);gpuWorld();actors();glFinish();
 int err=glGetError(),ok=-1;
 if(!scene.remote&&scene.hp>0){FILE*f=tmpfile();ok=f&&storeMission(f);if(ok){rewind(f);ok=restoreMission(f);}if(f)fclose(f);}
 Com_Printf("READY15 %s hp=%d gun=%d err=%d save=%d\n",MAP,scene.hp,scene.gun,err,ok);return err||!ok;}
 if(argc>3&&!strcmp(argv[3],"fixture14")){fixtureTest14();return 0;}menu11();startMission("tsr1",2);
 int peak=0,stereo=0;short block[1024];
 for(int i=0;i<745;i++){
 advance(100,90,0,i>687?200:0,0,0,i>=706&&(i-706)%7==0,0,i==730);
 for(int t=0;t<10;t++){mixBlock(block);for(int k=0;k<1024;k+=2)stereo+=block[k]!=block[k+1];for(int k=0;k<1024;k++)if(abs(block[k])>peak)peak=abs(block[k]);}
 if(i==690){Com_Printf("MIX18 stereo=%d active=%u\n",stereo,track18);assert(stereo>20000&&track18==2);}
 if(i%50&&i!=710&&i!=744){
  if(fired11||fx11[4].life==700){
   syncScene(100,0);gpuWorld();actors();
   Com_Printf("FIRE frame %d weapon %d lit %d blood %d\n",i,fired11,lightFaces11,stats11[3]);
   if(i==706)capture11("shot11.rgba");
   if(i==349)capture11("hit11.rgba");
  }
  continue;
 }
 syncScene(100,0);gpuWorld();actors();screenFX16();if(!scene.remote)combatHUD();captionDraw16();
 if(scene.remote){
  float framed=atanf((136.f/245.f)/zoom/.75f)*114.59156f;
  Com_Printf("FOV20 frame=%d authored=%.2f rendered43=%.2f roll=%.2f\n",i,scene.fov,framed,scene.roll20);
  assert(fabsf(framed-scene.fov)<.02f);
 }
 Com_Printf("DRAWS %d %d %d\n",i,gpuDraws,surfaces);Com_Printf("SHOT %d cine %d live %d surfaces %d textured %d skins %d sounds %d peak %d err %x y %.1f p %.1f\n",i,scene.remote,liveCount,surfaces,painted,skinCount,entries,peak,glGetError(),yaw,pitch);
 char path[64];snprintf(path,64,"cine%d.rgba",i);FILE*fp=fopen(path,"wb");
 static unsigned rgba[960*544];glReadPixels(0,0,960,544,GL_RGBA,GL_UNSIGNED_BYTE,rgba);fwrite(rgba,4,960*544,fp);fclose(fp);
 if(i==350||i==700)show11(i);
 if(i==700){
  int old=fight.tick;fight.tick=(old+700)%60000;
  gpuWorld();actors();combatHUD();capture11("open15.rgba");
  fight.tick=(old+3500)%60000;gpuWorld();actors();combatHUD();capture11("closed15.rgba");fight.tick=old;
 }
 }
 Com_Printf("FX events %d %d %d %d %d %d\n",stats11[1],stats11[2],stats11[3],stats11[4],stats11[5],stats11[6]);
 for(int k=22;k<entries;k++)Com_Printf("PCM %s %d\n",bank[k].name,bank[k].n);
 return 0;
 }
 startGLTest();
#endif
 fixedSounds033();
#ifdef VITA
 Com_Printf("Starting controls and audio\n");
 startJournal43();quiet14=1;atexit(finishJournal43);runVita();finishJournal43();
#endif
#ifndef VITA
 testBattle();
 FILE *fp=fopen("view.rgba","wb");fwrite(pixels,4,W*H,fp);fclose(fp);
 for(int j=0;j<90;j++)movePlayer(1,0,0,16);
 Com_Printf("Walk %.2f %.2f %.2f\n",eye[0],eye[1],eye[2]);
 testMenu();
#endif
 return 0;
}
