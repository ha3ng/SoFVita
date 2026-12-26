// SPDX-License-Identifier: GPL-2.0-or-later
// Only read known data fields from the supplied game. Never execute menu scripts.
Rack16 rack16[18];
static int gate16;
static const char*names16[]={"knife","pistol1","pistol2","shotgun","sniper","assault","mpistol","machinegun","slugger","flamegun","rocket","mpg","armor","grenade","fpak","goggles","c4","medkit"};
static int info16(char*cfg,const char*key,char*image,int*value,char*ammo,int*cells){
 char match[64];snprintf(match,sizeof match,"set %s_info \"",key);
 char*s=strstr(cfg,match);
 return s&&sscanf(s+strlen(match),"%47[a-zA-Z0-9_/],%d,%19[a-zA-Z0-9_],%d",image,value,ammo,cells)==4;
}
int openRack16(void){
 if(mission15!=4||!validLevel15(destination15))return 0;
 char path[100];snprintf(path,sizeof path,"menus/maps/mail_%s.rmf",destination15);
 void *cfg=NULL,*mail=NULL;int ok=FS_LoadFile("menus/reset.cfg",&cfg)>0&&FS_LoadFile(path,&mail)>0;
 memset(rack16,0,sizeof rack16);
 for(int i=0;ok&&i<18;i++){
  Rack16*r=rack16+i;char key[64];snprintf(key,sizeof key,"<set base_%s 1>",names16[i]);
  r->available=strstr(mail,key)!=NULL;
  if(!r->available)continue;
  ok=info16(cfg,names16[i],r->pic,&r->qty,r->ammo,&r->cost)&&r->cost>=1&&r->cost<=3;
  if(ok&&strcmp(r->ammo,"none")){
   char tmp[48],none[20];int c;ok=info16(cfg,r->ammo,tmp,&r->rounds,none,&c);
  }
 }
 free(cfg);free(mail);rack16[0].on=1;return ok&&rack16[0].available;
}
int used16(int items){
 int n=0;for(int i=1;i<18;i++)if((i>=12)==items&&rack16[i].on)n+=rack16[i].cost;return n;
}
int toggle16(int i){
 if(i<=0||i>=18||!rack16[i].available)return 0;
 Rack16*r=rack16+i;if(!r->on&&used16(i>=12)+r->cost>(i>=12?3:5))return 0;
 r->on=!r->on;return 1;
}
static void equip16(const char*name,int qty,char type){
 char cmd[96];snprintf(cmd,sizeof cmd,"set %s %d %c",name,qty,type);setCarry15(cmd);
}
static Carry15 restart16[64];static int nrestart16;
int deploy16(void){
 if(mission15!=4||!validLevel15(destination15)||!rack16[0].on||used16(0)>5||used16(1)>3)return 0;
 carryCount15=0;put("om_levelkit","0");
 for(int i=0;i<18;i++)if(rack16[i].on&&rack16[i].available){
  equip16(names16[i],rack16[i].qty,i<12?'w':'i');
  if(rack16[i].rounds)equip16(rack16[i].ammo,rack16[i].rounds,'a');
 }
 equip16("health",100,'m');
 Com_Printf("DEPLOY16 %s %s\n",destination15,carryInfo15(0xf00));
 startMission(destination15,(int)Cvar_VariableValue("skill"));return 1;
}
void retry16(int difficulty){
 carryCount15=nrestart16;memcpy(carry15,restart16,sizeof carry15);
 char level[64];Q_strlcpy(level,sv.name,sizeof level);startMission(level,difficulty);
}
int stats16[9];
void readStats16(void){
 const char*keys[]={"stat_guyskilled","stat_friendlieskilled","stat_throatshots","stat_nutshots","stat_headshots","stat_gibs","stat_savesused","stat_playedtime_base","stat_cashearned"};
 if(ge&&ge->GameStats&&!Cvar_VariableValue("deathmatch"))ge->GameStats();
 for(int i=0;i<9;i++)stats16[i]=(int)Cvar_VariableValue(keys[i]);
}
