// SPDX-License-Identifier: GPL-2.0-or-later
static void matchLine018(char *buf,int size){
 int secs=matchSeconds018(),limit=minutes018[dmCfg018[3]]*60;
 if(limit)secs=secs<limit?limit-secs:0;
 char name[16];int score=scores18(1,name);
 snprintf(buf,size,"%02d:%02d     %d / %d",secs/60,secs%60,score,frags018[dmCfg018[2]]);
}
#include "preview021.h"
static Image portrait021(const char *name){
 static Image face;static char last[16];
 if(*name&&strcmp(last,name)){
  char path[80];snprintf(path,sizeof path,"ghoul/pmodels/portraits/%.15s.m32",name);
  free(face.data);face=art16(path);snprintf(last,sizeof last,"%.15s",name);
 }
 return face;
}
// Cache by participant slot so ranking changes do not reload portraits.
static Image boardFace024(int slot,const char *name){
 static Image faces[ARENA_SLOTS];
 static char keys[ARENA_SLOTS][16];
 if(strcmp(name,keys[slot])){
  char path[80];snprintf(path,sizeof path,"ghoul/pmodels/portraits/%.15s.m32",name);
  free(faces[slot].data);faces[slot]=art16(path);
  snprintf(keys[slot],16,"%.15s",name);
 }
 return faces[slot];
}
static void arenaMenu018(void){
 rect(12,10,456,252,0xff1e1e12);rect(12,10,4,252,GREEN);
 rect(28,44,422,1,0xff434b39);rect(28,226,422,1,0xff434b39);
 textUI16(page==MATCH018?L018(0):page==END018?L018(11):page==RESULT018?L018(7):menus16[language16][UI_PAUSE],30,18,GREEN,0);
 const char*title=page==MATCH018?L018(6):arenaMap018();
 textUI16(title,448-width16(title,0),18,WHITE,0);
 char buf[96];
 if(page==MATCH018){
  loadRoster020();
  rect(286,50,164,94,0xff434b39);
  blit16(mapView021(dmCfg018[0]),288,52,160,90,255);
  const char*skin=roster020[dmCfg018[4]];
  blit16(portrait021(skin),288,158,52,52,255);
  textUI16(skin,350,174,WHITE,1);
  for(int i=0;i<6;i++){
   int y=49+i*29;unsigned color=i==selected?0xff191d11:WHITE;
   if(i==selected)rect(28,y,248,26,GREEN);
   textUI16(i==4?playerLabel020[language16]:L018(i==5?5:i+1),36,y+3,color,1);
   if(i==5)continue;
   if(i==4)snprintf(buf,sizeof buf,"%s",roster020[dmCfg018[4]]);
   if(i==0)snprintf(buf,sizeof buf,"%s",arenaMap018());
   if(i==1)snprintf(buf,sizeof buf,"%d",dmCfg018[1]+1);
   if(i==2)snprintf(buf,sizeof buf,"%d",frags018[dmCfg018[2]]);
   if(i==3){if(dmCfg018[3])snprintf(buf,sizeof buf,"%d %s",minutes018[dmCfg018[3]],L018(12));else snprintf(buf,sizeof buf,"%s",L018(13));}
   int x=250-width16(buf,1);
   textUI16(buf,x,y+3,color,1);
   if(selected==i){textUI16("←",x-7-width16("←",1),y+3,color,1);textUI16("→",257,y+3,color,1);}
  }
  if(selected<5)label(UI_LR,340,231,DIM);
 }else{
  int done=page==RESULT018,confirm=page==END018;
  const char*opts[]={menus16[language16][UI_RETURN],menus16[language16][UI_SET],L018(8)};
  if(done){opts[0]=L018(9);opts[1]=menus16[language16][UI_HOME];}
  if(confirm){opts[0]=menus16[language16][UI_CANCEL];opts[1]=menus16[language16][UI_YES];}
  for(int i=0;i<(done||confirm?2:3);i++){
   int y=66+i*32;if(i==selected)rect(28,y,179,26,GREEN);
   textUI16(opts[i],36,y+3,i==selected?0xff191d11:WHITE,0);
  }
  matchLine018(buf,sizeof buf);textUI16(buf,35,182,DIM,0);
  textUI16(L018(15),227,53,DIM,1);textUI16(L018(10),399,53,DIM,1);
  char names[ARENA_SLOTS][16];int order[ARENA_SLOTS],pts[ARENA_SLOTS],n=0;
  for(int i=0;i<ARENA_SLOTS;i++){
   pts[i]=scores18(i+1,names[i]);if(!names[i][0])continue;
   int p=n++;while(p&&pts[order[p-1]]<pts[i]){order[p]=order[p-1];p--;}order[p]=i;
  }
  for(int j=0;j<n;j++){
   int i=order[j],y=72+j*(n>6?19:24);unsigned c=i?WHITE:GREEN;
   snprintf(buf,sizeof buf,"%d",j+1);textUI16(buf,227,y,c,1);
   Image face=boardFace024(i,names[i]);
#ifdef GLTEST
   assert(face.data);
#endif
   blit16(face,241,y+2,16,16,255);
   textUI16(names[i],262,y,c,1);
   snprintf(buf,sizeof buf,"%d",pts[i]);textUI16(buf,433-width16(buf,1),y,c,1);
  }
 }
 if(failed)textUI16(L018(14),30,232,0xff58b1ff,1);else label(UI_HELP,28,231,DIM);
}
