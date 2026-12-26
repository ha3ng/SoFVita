// SPDX-License-Identifier: GPL-2.0-or-later
static void readTotal024(void);
static int root16=HOME,tab16,cur16,creditPage16;
static int mapLabel15(const char*);
static void finish16(void){remaining=quotas[active[0]];poseEpoch++;enter(PLAY,0);}
static void moveRack16(int d){
 int low=tab16?12:0,n=tab16?6:12;
 for(int j=0;j<n;j++){cur16=low+(cur16-low+n+d)%n;if(rack16[cur16].available)return;}
}
static int hiddenRow019(int menu,int id){
 return (menu==PAUSE&&id==ROOT_BOTS)||(menu==GAME16&&root16==HOME&&id==3);
}
static void moveRow019(int key,int count){
 int step=(key==UP||key==LEFT)?count-1:1;
 do{selected=(selected+step)%count;}while(hiddenRow019(page,selected));
}
static int special16(int key){
 if(page==HOME||page==PAUSE){
  if(key==BACK&&page==PAUSE)enter(PLAY,0);
  else if(key==UP||key==DOWN||key==LEFT||key==RIGHT)moveRow019(key,ROOT_COUNT);
  else if(key==OK){
   root16=parent=page;
   if(selected==ROOT_GAME)enter(GAME16,0);
   else if(page==HOME&&selected==ROOT_BOTS)enter(MATCH018,0);
   else if(selected==ROOT_SETTINGS)enter(SETTINGS,0);
   else if(selected==ROOT_STATS){readStats16();readTotal024();enter(STATS16,0);}
   else if(selected==ROOT_EXIT)ask(QUIT);
  }
  return 1;
 }
 if(page==GAME16){
  if(key==BACK)enter(root16,0);
  else if(key==UP||key==DOWN)moveRow019(key,6);
  else if(key==OK){
   parent=GAME16;
   if(selected==0){if(root16==PAUSE)ask(TRAIN16);else{newCampaign044();startMission("tut1",0);finish16();}}
   else if(selected==1)enter(NEW,2);
   else if(selected==2){refresh();enter(LOAD,0);}
   else if(selected==3){if(root16!=PAUSE||scene.remote||!fight.hp)failed=2;else{refresh();enter(SAVE,0);}}
   else if(selected==4){creditPage16=0;enter(CRED16,0);}
   else enter(root16==PAUSE?PLAY:HOME,0);
  }
  return 1;
 }
 if(page==TRAIN16||page==SEND16){
  if(key==BACK||(key==OK&&!selected))enter(page==TRAIN16?GAME16:RACK16,0);
  else if(key==UP||key==DOWN||key==LEFT||key==RIGHT)selected^=1;
  else if(key==OK){
   if(page==TRAIN16){newCampaign044();startMission("tut1",0);finish16();}
   else if(deploy16())finish16();else failed=1;
  }
  return 1;
 }
 if(page==RACK16){
  failed=0;
  if(key==BACK)enter(BRIEF15,0);
  else if(key==LEFT||key==RIGHT){tab16^=1;cur16=tab16?11:-1;moveRack16(1);}
  else if(key==UP||key==DOWN)moveRack16(key==UP?-1:1);
  else if(key==OK&&!toggle16(cur16))failed=1;
  else if(key==DELETE_KEY)enter(SEND16,0);
  return 1;
 }
 if(page==STATS16||page==CRED16){
  if(page==CRED16&&(key==DOWN||key==UP||key==RIGHT||key==LEFT))creditPage16=(creditPage16+(key==DOWN||key==RIGHT?1:17))%18;
  else if(key==BACK||key==OK)enter(page==CRED16?GAME16:root16,page==CRED16?4:ROOT_STATS);
  return 1;
 }
 return 0;
}
