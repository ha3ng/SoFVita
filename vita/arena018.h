// SPDX-License-Identifier: GPL-2.0-or-later
// Local, single human player. All other participants use the game module's bot clients.
static const char *const fields018[4][16]={
 {"봇 전투","전장","봇 수","목표 점수","제한 시간","경기 시작","개인전","경기 결과","경기 종료","다시 하기","점수","경기 종료?","분","없음","전장 데이터 없음","순위"},
 {"Bot match","Map","Bots","Frag limit","Time limit","Start match","Deathmatch","Results","End match","Play again","Score","End match?","min","Off","Map data missing","Rank"},
 {"Bot-Match","Karte","Bots","Fraglimit","Zeitlimit","Spiel starten","Deathmatch","Ergebnis","Spiel beenden","Noch einmal","Punkte","Spiel beenden?","Min.","Aus","Kartendaten fehlen","Platz"},
 {"Partie avec bots","Carte","Bots","Score limite","Durée","Commencer","Chacun pour soi","Résultats","Quitter la partie","Rejouer","Score","Quitter la partie ?","min","Sans","Carte manquante","Rang"}
};
#define L018(i) fields018[language16==4?1:language16][i]
static const char*const dmMaps018[]={"nycdm1","nycdm2","nycdm3","nycdm4","nycdm5","irqdm1","irqdm2","jpndm2","kosdm1","suddm1","suddm2","suddm3","raven"};
static const char*const dmNames018[4][13]={
 {"뉴욕 창고","뉴욕 지하 통로","전당포 강도","뒷골목 전투","벙커","죽음의 정유소","궁전","최후의 만찬","하수도","죽음의 농장","열차 기지","폐철 공장","레이븐 소프트웨어"},
 {"Warehouse War","Underground Carnage","Pawn Shop Robbery","Back Alley Brawl","The Bunker","Refinery of Death","Palace Grounds","Last Supper","The Sewers","Wisconsin Death Farm","Trainyard Tornado","Rusted Rampage","Raven Software"},
 {"Lagerhaus","Untergrund","Überfall im Pfandhaus","Hintergasse","Der Bunker","Raffinerie des Todes","Palast","Letztes Abendmahl","Kanalisation","Todesfarm","Rangierbahnhof","Schrottplatz","Raven Software"},
 {"Entrepôt","Carnage souterrain","Mont-de-piété","Ruelle","Le bunker","Raffinerie de la mort","Palais","Dernier repas","Les égouts","Ferme de la mort","Gare de triage","Ferraille","Raven Software"}
};
static int dmCfg018[]={0,1,1,1,0};
static const char *const playerLabel020[]={"캐릭터","Character","Figur","Personnage","Character"};
static char roster020[64][16];
static int rosterCount020;
static void loadRoster020(void){
 if(rosterCount020)return;
 void *data=NULL;
 int n=FS_LoadFile("ghoul/pmodels/everybody.gpl",&data);
 if(n>0){
  char *state=NULL;
  for(char *s=strtok_r(data," \t\r\n",&state);s&&rosterCount020<64;s=strtok_r(NULL," \t\r\n",&state)){
   if(strlen(s)>=16||strspn(s,"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_")!=strlen(s))continue;
   char path[64];snprintf(path,sizeof path,"ghoul/pmodels/%s.gpm",s);
   if(FS_LoadFile(path,NULL)<=0)continue;
   if(!strcasecmp(s,"mullins"))dmCfg018[4]=rosterCount020;
   char *dst=roster020[rosterCount020++];strcpy(dst,s);
   if(*dst>='a'&&*dst<='z')*dst-='a'-'A';
  }
 }
 if(data)FS_FreeFile(data);
}
static const int frags018[]={5,10,15,20,30,50},minutes018[]={0,5,10,15,20,30};
static const char *arenaMap018(void){return dmNames018[language16==4?1:language16][dmCfg018[0]];}
#include "stats024.h"
static int launch018(void){
 loadRoster020();if(!rosterCount020)return 0;
 char path[96];const char*name=dmMaps018[dmCfg018[0]];
 snprintf(path,sizeof path,"maps/dm/%s.bsp",name);
 if(FS_LoadFile(path,NULL)<=0)return 0;
 snprintf(path,sizeof path,"bot/wpfiles/%s.wrs",name);
 if(FS_LoadFile(path,NULL)<=0||FS_LoadFile("bot/botlist.txt",NULL)<=0)return 0;
 snprintf(path,sizeof path,"dm/%s",name);
 strcpy(localSkin020,roster020[dmCfg018[4]]);
 finished024=0;
 beginArena18(path,dmCfg018[1]+1);
 poseEpoch++;aiming=0;zoom=1;visualKick=0;enter(PLAY,0);return 1;
}
static void leave018(void){
 arena18=0;scene.path[0]=0;mission15=0;root16=parent=HOME;enter(HOME,ROOT_BOTS);
}
static void arenaKey018(int key){
 failed=0;
 int d=key==UP?-1:key==DOWN?1:0;
 if(page==MATCH018){
  loadRoster020();
  if(key==BACK){if(arena18)leave018();else enter(HOME,ROOT_BOTS);return;}
  if(d){selected=(selected+6+d)%6;return;}
  if(selected==5){
   if(key==OK&&!launch018())failed=1;
  }else if(key==LEFT||key==RIGHT||key==OK){
   int n=((int[]){13,ARENA_MAX_BOTS,6,6,rosterCount020?rosterCount020:1})[selected];
   dmCfg018[selected]=(dmCfg018[selected]+n+(key==LEFT?-1:1))%n;
  }
 }else if(page==END018){
  if(key==BACK||(key==OK&&!selected))enter(BOARD018,2);
  else if(key==OK)leave018();
  else if(d||key==LEFT||key==RIGHT)selected^=1;
 }else if(page==RESULT018){
  if(key==BACK||(key==OK&&selected))leave018();
  else if(key==OK)enter(MATCH018,5);
  else if(d)selected^=1;
 }else{
  if(key==BACK||(key==OK&&!selected))enter(PLAY,0);
  else if(key==OK&&selected==1){root16=BOARD018;enter(SETTINGS,0);}
  else if(key==OK)enter(END018,0);
  else if(d)selected=(selected+3+d)%3;
 }
}
static int matchOver018(void){
 if(!arena18)return 0;
 int time=minutes018[dmCfg018[3]]*60;
 if(time&&matchSeconds018()>=time)return complete024();
 char name[16];for(int i=1;i<=ARENA_SLOTS;i++)if(scores18(i,name)>=frags018[dmCfg018[2]])return complete024();
 return 0;
}
