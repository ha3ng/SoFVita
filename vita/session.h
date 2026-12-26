#include <stddef.h>
// SPDX-License-Identifier: GPL-2.0-or-later
#ifdef VITA
#include <psp2/rtc.h>
#define PREFIX "ux0:data/sof/"
#else
#include <time.h>
#define PREFIX "testslots/"
#endif
static void setResolution(int fast,int save){
 if(!gpu)return;
 fastMode=fast;
 if(save){
  FILE *fp=fopen(PREFIX "resolution.cfg","wb");
  if(fp){fputc('0'+fastMode,fp);fclose(fp);}
 }
}
static void readResolution(void){
 FILE *fp=fopen(PREFIX "resolution.cfg","rb");
 int fast=0;if(fp){fast=fgetc(fp)=='1';fclose(fp);}
#ifdef VITA
 SceCtrlData pad={0};sceCtrlPeekBufferPositive(0,&pad,1);

#endif
 if(fast!=fastMode)setResolution(fast,0);
}
enum Page {PLAY,HOME,PAUSE,SAVE,LOAD,NEW,CUSTOM,SETTINGS,OVER,DELETE_SLOT,BEGIN,QUIT,RESTORE,BRIEF15,GAME16,STATS16,CRED16,RACK16,SEND16,TRAIN16,BIND17,MATCH018,BOARD018,RESULT018,END018};
enum RootChoice47 {ROOT_GAME,ROOT_BOTS,ROOT_SETTINGS,ROOT_STATS,ROOT_EXIT,ROOT_COUNT};
static const struct {int label;const char *icon;} rootChoices47[ROOT_COUNT]={
 [ROOT_GAME]={UI_GAME16,"button5_game"},
 [ROOT_BOTS]={-1,"button7_multi"},
 [ROOT_SETTINGS]={UI_SET,"button2_options"},
 [ROOT_STATS]={UI_STATS16,"button4_stats"},
 [ROOT_EXIT]={UI_EXIT,"button3_quit"}
};
enum Key {UP,DOWN,LEFT,RIGHT,OK,BACK,DELETE_KEY};
static int gyro,rear=1,selected,page=HOME,parent=HOME,previous,oldrow,skill=2,pending,remaining=5;

static void languageConfig16(int save){
 FILE*f=fopen(PREFIX "language.cfg",save?"wb":"rb");if(!f)return;
 if(save)fputc(language16,f);else{int i=fgetc(f);if(i>=0&&i<5)language16=i;}
 fclose(f);
}
static const char*const shadowText018[4][4]={
 {"캐릭터 그림자","없음","낮음","높음"},{"Shadows","Off","Low","High"},
 {"Schatten","Aus","Niedrig","Hoch"},{"Ombres","Aucune","Faible","Haute"}};
#define SHADOW018(i) shadowText018[language16==4?1:language16][i]
static void preferences(int save){
 unsigned char data[]={gyro,rear,sensitivity,gyroGain,volume,reverseY,postEnabled,shadow018};
 FILE *fp=fopen(PREFIX "controls.cfg",save?"wb":"rb");
 if(!fp){if(!save)shadow018=DEFAULT_SHADOW036;return;}
 if(save)fwrite(data,1,sizeof data,fp);
 else {
  size_t got=fread(data,1,sizeof data,fp);
  if(got<6){shadow018=DEFAULT_SHADOW036;fclose(fp);return;}
  postEnabled=got>=7&&data[6]==1;
  shadow018=got>=8&&data[7]<=2?data[7]:DEFAULT_SHADOW036;
  gyro=!!data[0];rear=!!data[1];sensitivity=bound(data[2],10);gyroGain=bound(data[3],10);volume=bound(data[4],10);reverseY=!!data[5];
 }
 fclose(fp);
}
static int draft[5]={2,2,2,2,0},active[5]={2,2,2,2,1},failed;
static const int quotas[]={0,2,5,8,-1};
#define SLOTS 6
typedef struct {
 unsigned magic;
 int skill,remaining,options[5],date[5];
 sof_pmove_state_t state;
 float yaw,pitch;
 uint32_t shot[120*68];
 Battle battle;
 Inventory bag;
 unsigned checksum;
} Slot;
static Slot slots[SLOTS],candidate;
static int mapLabel15(const char*);
static int slotStage016[SLOTS],sameStage043[SLOTS];
// Zero is a fresh run with no saves. Stage transitions never reset this.
static uint64_t campaign044,slotRun044[SLOTS];
static void newCampaign044(void){campaign044=0;}
static int ids[SLOTS],count,freeSlot,target;
static unsigned digest(Slot *s){
 unsigned h=2166136261u;
 for(size_t i=0;i<sizeof(Slot)-4;i++)h=(h^((byte*)s)[i])*16777619u;
 return h;
}
static void fileName(char *path,int i,const char *ext){snprintf(path,96,PREFIX "campaign08-%d.%s",i+1,ext);}
static void refresh(void){
 count=0;freeSlot=-1;
 for(int i=0;i<SLOTS;i++){
 slotRun044[i]=0;sameStage043[i]=0;slotStage016[i]=0;
 char path[96],backup[96];fileName(path,i,"omv");fileName(backup,i,"bak");
 FILE *fp=fopen(path,"rb");
 if(!fp){if(rename(backup,path)==0)fp=fopen(path,"rb");}
 if(!fp){if(freeSlot<0)freeSlot=i;continue;}
 Slot *s=slots+i;size_t got=fread(s,1,sizeof *s,fp);
 // Peek only at the version and map in the appended campaign header.
 // Old slots without a mission keep their previous preview.
 unsigned version;char stage[64];
 uint64_t run=0;
 int header=got==sizeof *s&&fread(&version,sizeof version,1,fp)==1;
 if(header&&version==CAMPAIGN_TAG044)
  header=fread(&run,sizeof run,1,fp)==1&&run&&fread(&version,sizeof version,1,fp)==1;
 if(header&&(version==0x384d4f||version==0x394d4f)&&fread(stage,1,sizeof stage,fp)==sizeof stage&&
    !stage[63]&&stage[0]){
  // Legacy slots cannot be grouped by map or difficulty. Give each one
  // a stable identity without writing to the file, even on manual load.
  slotRun044[i]=run?run:((1ULL<<63)|((uint64_t)i<<32)|s->checksum);
  slotStage016[i]=mapLabel15(stage);
  char map043[80];snprintf(map043,sizeof map043,"maps/%s.bsp",stage);
  sameStage043[i]=!strcasecmp(map043,scene.path);
 }
 fclose(fp);
 int valid=got==sizeof *s;
 if(got==offsetof(Slot,bag)+4&&s->magic==0x32564d4f){
  unsigned old,h=2166136261u;memcpy(&old,&s->bag,4);
  for(size_t k=0;k<got-4;k++)h=(h^((byte*)s)[k])*16777619u;
  if(old==h){
   inventoryStart(&s->bag);s->bag.weapon=s->battle.knife?BLADE:GLOCK;
   if(s->battle.knife){s->bag.mag[0]=s->battle.ammo;s->bag.reserve[ammoType(0)]=s->battle.stock;}
   s->magic=0x33564d4f;s->checksum=digest(s);valid=1;
  }
 }
 if(got==offsetof(Slot,battle)+4&&s->magic==0x31564d4f){
  unsigned old,h=2166136261u;memcpy(&old,&s->battle,4);
  for(size_t k=0;k<got-4;k++)h=(h^((byte*)s)[k])*16777619u;
  if(old==h){Battle keep=fight;Inventory saved=inv;encounter(s->options[1],s->options[2]);s->battle=fight;s->bag=inv;fight=keep;inv=saved;
   s->magic=0x33564d4f;s->checksum=digest(s);valid=1;}
 }
 if(valid&&s->battle.n>=0&&s->battle.n<=4&&s->bag.weapon>=0&&s->bag.weapon<GUNS&&s->bag.previous>=0&&s->bag.previous<GUNS&&s->magic==0x33564d4f&&s->checksum==digest(s)&&s->skill>=0&&s->skill<=5)ids[count++]=i;
 }
}
#include "retry043.h"
static int writeSlot(int id){
 Slot *s=&candidate;memset(s,0,sizeof *s);s->magic=0x33564d4f;s->state=pm.s;s->battle=fight;s->bag=inv;
 s->skill=skill;s->yaw=yaw;s->pitch=pitch;s->remaining=remaining>0?remaining-1:remaining;
 memcpy(s->options,active,sizeof active);
#ifdef VITA
 SceDateTime dt={0};sceRtcGetCurrentClockLocalTime(&dt);
 int date[]={dt.year,dt.month,dt.day,dt.hour,dt.minute};
#else
 time_t now=time(NULL);struct tm *dt=localtime(&now);
 int date[]={dt->tm_year+1900,dt->tm_mon+1,dt->tm_mday,dt->tm_hour,dt->tm_min};
#endif
 memcpy(s->date,date,sizeof date);
 render();
 for(int y=0;y<68;y++)for(int x=0;x<120;x++)s->shot[y*120+x]=pixels[y*4*W+x*4];
 s->checksum=digest(s);
 char path[96],tmp[96],bak[96];fileName(path,id,"omv");fileName(tmp,id,"tmp");fileName(bak,id,"bak");
 FILE *fp=fopen(tmp,"wb");if(!fp)return 0;
 int ok=fwrite(s,sizeof *s,1,fp)==1;
 uint64_t run=campaign044;
 if(*scene.path&&ok){
  if(!run){
   // Allocate only on the first save. Include existing slots after relaunch,
   // even when the clock was reset or two runs started in the same minute.
   refresh();
   run=1;
   for(int k=0;k<5;k++)run=run*100+(unsigned)date[k];
   run*=10000;
   for(int k=0;k<SLOTS;k++)if(!(slotRun044[k]>>63)&&slotRun044[k]>=run)run=slotRun044[k]+1;
  }
  ok=storeCampaign044(fp,run);
 }
 if(fclose(fp)||!ok){remove(tmp);return 0;}
 remove(bak);int had=rename(path,bak)==0;
 if(rename(tmp,path)){if(had)rename(bak,path);return 0;}
 if(had)remove(bak);
 campaign044=run;
#if defined(VITA) || defined(GLTEST)
 saves043[id]=++serial043;
#endif
 remaining=s->remaining;return 1;
}
static void enter(int p,int row){page=p;selected=row;failed=0;}
#include "bindings017.h"
static void ask(int p){previous=page;oldrow=selected;enter(p,0);}
static int rows(void){
 switch(page){
 case SETTINGS:return 11;
 case HOME:return ROOT_COUNT;case PAUSE:return ROOT_COUNT-1;
 case NEW:case CUSTOM:return 6;
 case SAVE:return remaining?count+(freeSlot>=0):0;
 case LOAD:return count;
 default:return 2;
 }}
#include "menu16.h"
#include "arena018.h"
static void action(int key){
 if(page>=MATCH018){arenaKey018(key);return;}
 if(page==BIND17){edit17(key);return;}
 if(special16(key))return;
 if(page==BRIEF15){
  if(key==OK){
   if(mission15==5){mission15=0;scene.path[0]=0;enter(HOME,0);}
   else if(mission15==4){if(openRack16()){tab16=0;cur16=1;enter(RACK16,0);}else failed=1;}
   else if(continue15()){poseEpoch++;remaining=quotas[active[0]];enter(PLAY,0);}
   else failed=1;
  }
  return;
 }
 failed=0;int n=rows();
 if(key==BACK){
 if(page>=OVER)enter(previous,oldrow);
 else if(page==CUSTOM)enter(NEW,5);
 else if(page==SETTINGS)enter(root16,root16==BOARD018?1:ROOT_SETTINGS);
 else if(page==PAUSE)enter(PLAY,0);
 else if(page!=HOME)enter(parent,0);
 return;}
 if(!n)return;
 if(key==UP||key==DOWN){selected=(selected+n+(key==UP?-1:1))%n;return;}
 int i=selected;
 if(page==SETTINGS&&(key==LEFT||key==RIGHT||key==OK)){
  if(i==9){shadow018=(shadow018+(key==LEFT?2:1))%3;preferences(1);return;}
  if(i==10){pick17=-1;error17=reset17=0;enter(BIND17,0);return;}
  if(i==8){language16=(language16+(key==LEFT?4:1))%5;languageConfig16(1);return;}
  if(i==2){setResolution(!fastMode,1);return;}
  if(i==7)postEnabled=!postEnabled;else if(i==0)gyro=!gyro;else if(i==1)rear=!rear;else if(i==6)reverseY=!reverseY;
  else{int *v=i==3?&sensitivity:i==4?&gyroGain:&volume;*v=(*v+(key==LEFT?10:1))%11;}
  preferences(1);return;
 }
 if(page==CUSTOM&&i<5&&(key==LEFT||key==RIGHT||key==OK)){
 int m=i==4?2:5;draft[i]=(draft[i]+m+(key==LEFT?-1:1))%m;return;}
 if(page==LOAD&&key==DELETE_KEY){target=ids[i];ask(DELETE_SLOT);return;}
 if(key!=OK)return;
 switch(page){
 case NEW:if(i==5)enter(CUSTOM,0);else{pending=i;ask(BEGIN);}break;
 case CUSTOM:pending=5;ask(BEGIN);break;
 case SAVE:
 if(freeSlot>=0&&!i){if(writeSlot(freeSlot))enter(PLAY,0);else failed=1;}
 else{target=ids[i-(freeSlot>=0)];ask(OVER);}break;
 case LOAD:target=ids[i];ask(RESTORE);break;
 default:
 if(!i){enter(previous,oldrow);return;}
 if(page==QUIT){page=-1;return;}
 if(page==DELETE_SLOT){char path[96];fileName(path,target,"omv");if(remove(path)){failed=1;return;}refresh();enter(LOAD,0);return;}
 if(page==OVER&&!writeSlot(target)){failed=1;return;}
 if(page==BEGIN){
 newCampaign044();
 static const int preset[5][5]={{4,0,0,0,1},{3,1,1,1,1},{2,2,2,2,1},{1,3,4,3,0},{0,4,3,4,0}};
 skill=pending;memcpy(active,skill==5?draft:preset[skill],sizeof active);
 remaining=quotas[active[0]];
#if defined(VITA) || defined(GLTEST)
 startMission("tsr1",active[2]);poseEpoch++;
#else
 encounter(active[1],active[2]);spawn();movePlayer(0,0,0,16);
#endif
 }
 if(page==RESTORE){
 Slot *s=slots+target;
#if defined(VITA) || defined(GLTEST)
 if(!restoreSlot043(target)){failed=1;return;}
#else
 spawn();pm.s=s->state;movePlayer(0,0,0,1);
#endif
 campaign044=slotRun044[target];
 applySlot043(s);
 }
 enter(PLAY,0);
 }
}
#define GREEN 0xff78f1c8
#define WHITE 0xffedf4f0
#define DIM 0xffb5beaf
static void number(int v,int digits,int x,int y){
 for(int i=digits-1;i>=0;i--){label(13+abs(v%10),x+i*8,y,WHITE);v/=10;}
}
static void card(int id){
 Slot *s=slots+id;
 if(slotStage016[id]&&(!(page==SAVE||page==OVER)||slotStage016[id]!=mapLabel15(scene.path)))
  label(slotStage016[id],303,39,WHITE);
 for(int y=0;y<68;y++)for(int x=0;x<120;x++)rect(303+x,63+y,1,1,s->shot[y*120+x]|0xff000000);
 label(UI_EASY0+s->skill,303,133,GREEN);
 int x=285;for(int i=0;i<5;i++){
 number(s->date[i],i?2:4,x,157);x+=i?17:33;
 if(i!=4){if(i!=2)label(i==3?UI_COLON:UI_DASH,x,157,DIM);x+=8;}
 }}
static int mapLabel15(const char*path){
 const char*names[]={"tsr1","tsr2","trn1","arm1","kos1","kos2","kos3","sib1","sib2","sib3","irq1a","irq2a","irq3a","arm2","nyc1","nyc2","nyc3","sud1","sud2","sud3","arm3","jpn1","jpn2","jpn3","irq1b","irq2b","irq3b","ger1","ger2","ger3","ger4","tut1"};
 if(!strncasecmp(path,"maps/",5))path+=5;
 if(*path=='*')path++;
 for(unsigned i=0;i<sizeof names/sizeof *names;i++){
  int n=strlen(names[i]);if(!strncasecmp(names[i],path,n)&&(!path[n]||path[n]=='.'||path[n]=='$'))return UI_MAP15_0+i;
 }
 return UI_TITLE16;
}
#include "art16.h"
#include "bindingmenu017.h"
#include "board018.h"
static void menu(void){
 memset(panel19,0,sizeof panel19);
 if(page>=MATCH018){arenaMenu018();return;}
 if(page==BIND17){bindingsMenu17();return;}
 if(drawSpecial16())return;
 if(page==BRIEF15){
 rect(34,25,412,220,0xff1e1e12);rect(34,25,4,220,GREEN);
 label(mission15==5?UI_FIN15:mission15==4?UI_NEXT15:UI_DONE15,58,41,GREEN);
 label(mapLabel15(scene.path),270,41,WHITE);
 rect(58,75,362,1,0xff434b39);
 label(UI_KILLS15,58,86,DIM);number(missionKills15,3,146,86);
 label(UI_HEADS15,270,86,DIM);number(missionHeads15,3,380,86);
 if(mission15!=5){label(UI_NEXT15,58,128,DIM);label(mapLabel15(destination15),150,128,WHITE);}
 if(mission15==4)label(UI_SELECT16,58,153,DIM);
 label(failed?UI_FAIL:mission15==5?UI_EXIT15:UI_GO15,58,198,GREEN);
 return;
 }
 int title[]={0,UI_HOME,UI_PAUSE,UI_SAVE,UI_LOAD,UI_NEW,UI_CUSTOM,UI_SET,UI_QOVER,UI_QDEL,UI_QNEW,UI_QEXIT,UI_QLOAD};
 rect(12,10,456,252,0xff1e1e12);rect(12,10,4,252,GREEN);
 label(title[page],29,17,GREEN);
 if(page==SETTINGS&&arena18)textUI16(arenaMap018(),262,20,DIM,1);
 else if(page!=LOAD&&page!=RESTORE&&page!=DELETE_SLOT)label(*scene.path?mapLabel15(scene.path):UI_TITLE16,262,17,DIM);
 int n=rows(),slot=-1;
 for(int i=0;i<n;i++){
 int y=page==SETTINGS?38+i*17:49+i*25,id=0,val=-1;
 switch(page){

 case NEW:id=UI_EASY0+i;break;
 case SETTINGS:if(i==9){id=-2;break;}if(i==10){id=-1;break;}if(i==8){id=UI_LANG16;val=UI_KO16+language16;break;}if(i==7){id=UI_POST;val=postEnabled?UI_ON:UI_OFF;break;}if(i>=3){id=UI_AIM+i-3;if(i==6)val=reverseY?UI_ON:UI_OFF;break;}id=i==2?(!gpu?UI_SOFT:fastMode?UI_PERF:UI_NATIVE):i?(rear?5:6):(gyro?3:4);break;
 case CUSTOM:
 id=UI_LIMIT+i;
 if(i<5){int values[5][5]={{UI_ZERO,UI_TWO,UI_FIVE,UI_EIGHT,UI_INF},{UI_LV1,UI_LV2,UI_LV3,UI_LV4,UI_LV5},{UI_LV1,UI_LV2,UI_LV3,UI_LV4,UI_LV5},{UI_INF,UI_TEN,UI_SEVEN,UI_FIV,UI_FIV},{UI_OFF,UI_ON}};
 val=values[i][draft[i]];}break;
 case LOAD:case SAVE:{
 int j=i-(page==SAVE&&freeSlot>=0);
 if(j<0)id=UI_NEWSLOT;
 else{id=UI_SLOT;val=14+ids[j];if(i==selected)slot=ids[j];}break;}
 default:id=i?UI_YES:UI_CANCEL;
 }
 if(i==selected)rect(26,y,225,page==SETTINGS?17:24,GREEN);
 unsigned color=i==selected?0xff191d11:WHITE;
 if(page==SETTINGS){
  const char *name=id==-2?SHADOW018(0):id==-1?B17(NA17):menus16[language16][id];
  const char *value=id==-2?SHADOW018(1+shadow018):val>=0?menus16[language16][val]:NULL;
  // Older translations include the current value in the label itself.
  char option[96];
  if(i<3){
   const char *split=i==2?strpbrk(name,"0123456789"):strstr(name,"  ");
   if(split&&split>name&&split-name<(int)sizeof option){
    value=split+strspn(split," ");
    while(split>name&&split[-1]==' ')split--;
    memcpy(option,name,split-name);option[split-name]=0;name=option;
   }
  }
  textUI16(name,33,y-1,color,1);
  if(value)textUI16(value,238-width16(value,1),y-1,color,1);
 }else label(id,33,y-1,color);
 if(page==SETTINGS&&i>=3&&i<=5){
  int v=i==3?sensitivity:i==4?gyroGain:volume;
  for(int j=0;j<10;j++)rect(160+j*8,y+6,6,6,j<v?color:0xff625d4d);
 }
 if(page!=SETTINGS&&val>=0)label(val,179,y-1,color);
 }
 if(page==SETTINGS){
  if(selected!=7)list17(263,37,17,-1);
  if(selected==7){textUI16(menus16[language16][UI_POST_A],273,177,GREEN,1);textUI16(menus16[language16][UI_POST_B],273,199,DIM,1);}
 }
 if(page==OVER||page==RESTORE||page==DELETE_SLOT)slot=target;
 if(slot>=0)card(slot);
 if(!n)label(page==LOAD?UI_EMPTY:remaining?UI_FULL:UI_NOSAVE,30,62,WHITE);
 if(page==SAVE){label(UI_LEFT,282,190,DIM);if(remaining<0)label(UI_INF,394,190,GREEN);else number(remaining,1,400,190);}
 if(page==NEW||page==CUSTOM)label(UI_NOTE,269,113,DIM);
 if(page==BEGIN)label(UI_EASY0+pending,290,72,GREEN);
 if(page==BEGIN||page==QUIT||page==RESTORE)label(UI_WARN,29,191,DIM);
 if(page==HOME||page==PAUSE){label(page==HOME?0:mapLabel15(scene.path),278,97,WHITE);if(page==PAUSE){label(UI_ARMOR,278,159,DIM);number(inv.armor,3,330,159);}}
 rect(27,228,423,1,0xff434b39);
 label(failed==2?UI_DISABLED:failed?UI_FAIL:UI_HELP,28,231,DIM);
 if(page==LOAD&&count)label(UI_DELETE,351,231,DIM);
 if(page==CUSTOM||(page==SETTINGS&&selected!=10))label(UI_LR,340,231,DIM);
}
