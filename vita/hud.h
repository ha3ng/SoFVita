// SPDX-License-Identifier: GPL-2.0-or-later
#include "stock15.h"
#include "feed024.h"
static void combatHUD(void){
 static GLuint tex;
 static unsigned last[3];
 char nick018[16];
 unsigned state[]={!!fight.hp,arena18,language16};
 if(!tex||memcmp(last,state,sizeof state)){
  memcpy(last,state,sizeof state);
  memset(panel19,0,PW19*128*4);
  if(!fight.hp){rect(159,0,162,26,0xff201912);if(arena18){
   const char*s=((const char*[]){"×  부활","×  Respawn","×  Wiedereinstieg","×  Réapparaître","×  Respawn"})[language16];
   textUI16(s,240-width16(s,0)/2,3,GREEN,0);
  }else label(UI_DEAD,175,0,GREEN);}
  for(int j=0;j<3;j++){
   int off=j*24;
   uint32_t c=j==1?0xff4444ff:j==2?0xff4499ff:WHITE;
   rect(off+2,46,6,2,c);rect(off+14,46,6,2,c);rect(off+10,38,2,6,c);rect(off+10,50,2,6,c);
  }
  if(!tex)tex=upload(PW19,128,NULL,0);
  glBindTexture(GL_TEXTURE_2D,tex);glTexSubImage2D(GL_TEXTURE_2D,0,0,0,PW19,128,GL_RGBA,GL_UNSIGNED_BYTE,panel19);
 }
 glBindTexture(GL_TEXTURE_2D,tex);
 glMatrixMode(GL_PROJECTION);glLoadIdentity();glOrtho(0,W,H,0,-1,1);
 glMatrixMode(GL_MODELVIEW);glLoadIdentity();
 if(arena18){
  static GLuint clockTex;
  static int previous[5];
  int key[]={matchSeconds018(),scores18(1,nick018),dmCfg018[2],dmCfg018[3],language16};
  if(!clockTex||memcmp(key,previous,sizeof key)){
   memcpy(previous,key,sizeof key);
   char buf[64];matchLine018(buf,sizeof buf);
   rect(0,0,130,20,0xff201912);textUI16(buf,5,0,WHITE,1);
   for(int y=1;y<40;y++)memmove(panel19+y*260,panel19+y*PW19,260*4);
   if(!clockTex)clockTex=upload(260,40,panel19,0);
   else{glBindTexture(GL_TEXTURE_2D,clockTex);glTexSubImage2D(GL_TEXTURE_2D,0,0,0,260,40,GL_RGBA,GL_UNSIGNED_BYTE,panel19);}
  }
  glBindTexture(GL_TEXTURE_2D,clockTex);
  float p[]={4,4,0,134,4,0,4,24,0,134,24,0},uv[]={0,0,1,0,0,1,1,1};
  glVertexPointer(3,GL_FLOAT,0,p);glTexCoordPointer(2,GL_FLOAT,0,uv);glDrawArrays(GL_TRIANGLE_STRIP,0,4);
  glBindTexture(GL_TEXTURE_2D,tex);
 }
 if(zoom>2){
  static GLuint scope;
  if(!scope){
   uint32_t *p=calloc(512*512,4);if(!p)Com_Error(1,"Scope");
   for(int j=0;j<512;j++)for(int i=0;i<512;i++){
    float x=(i-255.5f)*480/512,y=(j-255.5f)*272/512,d=x*x+y*y;
    if(d>125*125||fabsf(x)<.55f||fabsf(y)<.48f||(fabsf(x)<5&&((int)fabsf(y))%16==0))p[j*512+i]=0xff080808;
   }
   scope=upload(512,512,p,0);free(p);
  }
  float xyz[]={0,0,0,W,0,0,0,H,0,W,H,0},uv[]={0,0,1,0,0,1,1,1};
  glBindTexture(GL_TEXTURE_2D,scope);glEnable(GL_ALPHA_TEST);glAlphaFunc(GL_GREATER,.45f);
  glVertexPointer(3,GL_FLOAT,0,xyz);glTexCoordPointer(2,GL_FLOAT,0,uv);glDrawArrays(GL_TRIANGLE_STRIP,0,4);
  glBindTexture(GL_TEXTURE_2D,tex);
 }
 glEnable(GL_ALPHA_TEST);glAlphaFunc(GL_GREATER,.5f);
 for(int i=!!fight.hp;i<(!fight.hp||zoom>2?1:2);i++){
  float x=i?229:arena18?159:6,y=i?125:239,w=i?22:arena18?162:468,h=i?22:26;
  float left=!i&&arena18?159.f/W:0,r=(i?22:arena18?321:480)/(float)W,t=i?36/64.f:0,d=t+h/64.f;
  if(i){float delta=(fight.hit?24.f:fight.hurt?48.f:0)/W;left+=delta;r+=delta;}
  float xyz[]={x,y,0,x+w,y,0,x,y+h,0,x+w,y+h,0},uv[]={left,t,r,t,left,d,r,d};
  glVertexPointer(3,GL_FLOAT,0,xyz);glTexCoordPointer(2,GL_FLOAT,0,uv);glDrawArrays(GL_TRIANGLE_STRIP,0,4);
 }
 glDisable(GL_ALPHA_TEST);drawFeed024();if(fight.hp)stock15();
}
