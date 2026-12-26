// SPDX-License-Identifier: GPL-2.0-or-later
static void list17(int x,int y,int step,int focus){
 for(int i=0;i<NB17;i++){
  int top=y+i*step;
  if(focus==i)rect(x-5,top,207,step,GREEN);
  textUI16(key17[i],x,top,focus==i?0xff191d11:GREEN,1);
  textUI16(B17(binds17[i]),x+53,top,focus==i?0xff191d11:WHITE,1);
 }
}
static void bindingsMenu17(void){
 rect(12,10,456,252,0xff1e1e12);rect(12,10,4,252,GREEN);
 textUI16(B17(NA17),30,14,GREEN,0);
 list17(31,38,17,selected);
 rect(240,36,1,192,0xff434b39);
 char line[96];
 if(pick17>=0){
  textUI16(B17(NA17+2),255,14,GREEN,0);
  for(int i=0;i<NA17;i++){
   int y=34+15*i,other=owner17(i);
   if(i==pick17)rect(250,y+2,206,15,0xff414636);
   textUI16(B17(i),256,y,i==pick17?0xff58b1ff:WHITE,1);
   if(other>=0)textUI16(key17[other],405,y,DIM,1);
  }
 }else if(reset17){
  snprintf(line,sizeof line,"%s?",B17(NA17+1));
  textUI16(line,255,78,WHITE,0);
  snprintf(line,sizeof line,"×  %s     ○  %s",menus16[language16][UI_YES],menus16[language16][UI_CANCEL]);
  textUI16(line,255,110,GREEN,1);
 }else{
  snprintf(line,sizeof line,"×   %s",B17(NA17+2));textUI16(line,256,48,GREEN,0);
  snprintf(line,sizeof line,"□   %s",B17(NA17+1));textUI16(line,256,75,WHITE,0);
  int a=owner17(AIM17),b=owner17(ITEM17);
  if(a>=0&&b>=0){
   snprintf(line,sizeof line,"%s + %s    %s",key17[a],key17[b],B17(CYCLE17));
   textUI16(line,256,126,DIM,1);
  }
  if(error17)textUI16(B17(NA17+3),256,188,0xff58b1ff,0);
 }
 rect(27,232,423,1,0xff434b39);label(UI_HELP,28,232,DIM);
 if(pick17>=0){
  int other=owner17(pick17);
  if(other>=0&&other!=selected){
   snprintf(line,sizeof line,"%s   %s / %s",B17(NA17+4),key17[selected],key17[other]);
   textUI16(line,289,235,GREEN,1);
  }
 }
}
