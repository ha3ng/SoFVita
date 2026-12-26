// SPDX-License-Identifier: GPL-2.0-or-later
// The stock player module sends inventory changes through typed set commands.
// Keep this state separate from the script and engine cvars.
typedef struct {char key[48];int value,mask;} Carry15;
static Carry15 carry15[64];
static int carryCount15;
static char *carryInfo15(int mask){
 static char buf[4096];int n=0;buf[0]=0;
 for(int i=0;i<carryCount15;i++){
  Carry15 *c=carry15+i;
  if(c->value&&(c->mask&mask))n+=snprintf(buf+n,sizeof buf-n,"\\%s\\%d",c->key,c->value);
 }
 return buf;
}
static int setCarry15(const char *text){
 char name[48],type=0;int value;
 if(sscanf(text,"set %47[A-Za-z0-9_] %d %c",name,&value,&type)!=3)return 0;
 const char *types="wiam",*m=strchr(types,type);
 if(!m||!type)return 0;
 int i=0;while(i<carryCount15&&strcasecmp(name,carry15[i].key))i++;
 if(i==64)return 0;
 if(i==carryCount15)carryCount15++;
 Carry15 *c=carry15+i;strcpy(c->key,name);c->value=value;c->mask=256<<(m-types);
 return 1;
}
unsigned generation15;
int mission15,missionKills15,missionHeads15;
char destination15[64];
static int page15;static int training16;
static void menuCommand15(const char*op,const char*page){
 if(strcasecmp(op,"menu")&&strcasecmp(op,"intermission"))return;
 if(!strcasecmp(page,"game")&&!strcasecmp(sv.name,"tut1"))page15=6;
 else if(!strcasecmp(page,"endgame"))page15=5;
 else if(!strcasecmp(page,"blankscreen_nostats"))page15=1;
 else if(!strcasecmp(page,"blankscreen"))page15=2;
 else if(!strcasecmp(page,"acc2"))page15=3;
 else if(!strcasecmp(page,"login")||!strcasecmp(page,"acc")||!strcasecmp(page,"f_login"))page15=4;
}
static void sendPlayer15(const char *name){
 Q_strlcpy(arg[0],name,sizeof arg[0]);arg[1][0]=0;
 ge->ClientCommand(sv_player);arg[0][0]=0;
}
static int validLevel15(const char *s){
 if(!s||!*s||strlen(s)>=63||strspn(s,"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")!=strlen(s))return 0;
 char path[96];snprintf(path,sizeof path,"maps/%s.bsp",s);return exists(path);
}
#include "rack16.h"
static void resolve15(void){
 if(training16){int id=training16;training16=0;sendPlayer15(id==1?"givesnipertutorial":"givemoretutorial");}
 if(page15==6){mission15=6;page15=0;return;}
 if(!page15)return;
 int p=page15;page15=0;
 if(*nextMap||mission15)return;
 cvar_t *v=lookup("menu_nextmap",keyFor("menu_nextmap"));
 const char *target=v?v->string:"";
 if(p==1&&!strcasecmp(sv.name,"tsr2")&&(!*target||!strcasecmp(target,"tsr2")))target="trn1";
 if(p!=5&&(!validLevel15(target)||!strcasecmp(target,sv.name))){
  Com_Printf("ROUTE rejected from %s to %.64s page %d\n",sv.name,target,p);return;
 }
 Q_strlcpy(destination15,p==5?"":target,sizeof destination15);
 if(p!=1){
  carryCount15=0;sendPlayer15("updateinvfinal");
  missionKills15=(int)Cvar_VariableValue("stat_guyskilled");
  missionHeads15=(int)Cvar_VariableValue("stat_headshots");
 }
 Com_Printf("ROUTE %s -> %s page=%d inventory=%s\n",sv.name,destination15,p,carryInfo15(0xf00));
 if(p<=2)Q_strlcpy(nextMap,destination15,sizeof nextMap);
 else mission15=p;
}
int continue15(void){
 if(!mission15||mission15==5||!validLevel15(destination15))return 0;
 if(mission15>=4)return 0;
 startMission(destination15,(int)Cvar_VariableValue("skill"));return 1;
}
