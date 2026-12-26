// SPDX-License-Identifier: GPL-2.0-or-later
// Vita batch renderer for openMERC cl_hud.c sections 2.1, 2.4 and 2.5.
typedef struct {float u,v,s,t;int w,h,base;} Glyph15;
static Glyph15 glyph15[224];
static GLuint atlas15;
static int tiles15[29][2];
static char weaponName15[13][48],itemName15[9][48];
static void readNames15(const char*path,char names[][48],const int*index,int n){
 void*data=NULL;if(FS_LoadFile(path,&data)<=0){free(data);return;}
 for(int i=0;i<n;i++){
  char key[32];snprintf(key,sizeof key,"INDEX %d\r",index[i]);
  char*p=strstr(data,key);if(!p){key[strlen(key)-1]='\n';p=strstr(data,key);}
  if(p&&(p=strstr(p,"TEXT_ENGLISH \"")))sscanf(p+14,"%47[^\"]",names[i]);
 }
 free(data);
}
static void loadHUD15(void){
 if(atlas15)return;
 const char*files[]={"frame_top","frame_top2","frame_lip","frame_bottom","frame_health","health","armor","frame_stealth",
 "item_flash","item_c4","item_nightvision","item_claymore","item_medkit","item_h_grenade","item_flag","item_neuro",
 "no_0","no_1","no_2","no_3","no_4","no_5","no_6","no_7","no_8","no_9","no_blank","font1"};
 uint32_t*sheet=calloc(512*512,4);if(!sheet)Com_Error(1,"HUD atlas");
 int x=1,y=1,row=0,ok=0;
 for(int i=0;i<28;i++){
  char path[96];snprintf(path,sizeof path,"pics/%s/%s.m32",i==27?"menus/fonts":"interface2",files[i]);
  void*data=NULL;int bytes=FS_LoadFile(path,&data);
  if(bytes>=968){
   int*p=data,w=p[129],h=p[145],off=p[161];
   if(w>0&&w<=256&&h>0&&h<=128&&off>=968&&off<=bytes-w*h*4){
    if(x+w+1>512){x=1;y+=row+2;row=0;}
    if(y+h>=368)Com_Error(1,"HUD texture overflow");
    tiles15[i][0]=x;tiles15[i][1]=y;
    for(int j=0;j<h;j++)memcpy(sheet+(y+j)*512+x,(byte*)data+off+j*w*4,w*4);
    x+=w+2;if(h>row)row=h;ok++;
   }
  }
  free(data);
 }
 atlas15=upload(512,512,sheet,0);free(sheet);
 void*data=NULL;int n=FS_LoadFile("pics/menus/fonts/font1.fnt",&data);
 if(n>0)memcpy(glyph15,data,n>sizeof glyph15?sizeof glyph15:n);
 free(data);
 readNames15("strip/weapons.sp",weaponName15,(int[]){12,0,2,1,7,5,4,8,3,6,10,11,9},13);
 readNames15("strip/items.sp",itemName15,(int[]){5,1,0,3,4,53,54,57},8);strcpy(itemName15[8],"LM");
 Com_Printf("HUD15 %d/28 font=%d weapon=%s item=%s\n",ok,n,weaponName15[8],itemName15[1]);
}
typedef struct {float x,y,z,u,v;uint32_t c;} HUDVertex15;
static HUDVertex15 hv15[6*144];
static int hn15;
static void part15(int i,int x,int y,float l,float t,float r,float b,uint32_t color){
 if(l==r||t==b||hn15+6>144*6)return;
 float w=fabsf(r-l),h=fabsf(b-t);
 for(int j=0;j<6;j++){
  int a=(int[]){0,1,2,2,1,3}[j];
  hv15[hn15++]=(HUDVertex15){x+((a&1)?w:0),y+((a&2)?h:0),0,
  (tiles15[i][0]+((a&1)?r:l))/512.f,(tiles15[i][1]+((a&2)?b:t))/512.f,color};
 }
}
static void text15(int x,int y,const char*s,uint32_t color){
 int width=0;
 for(const unsigned char*p=(void*)s;*p;p++)width+=*p<=32?5:glyph15[*p-32].w;
 if(x+width>638)x=638-width;
 for(const unsigned char*p=(void*)s;*p;p++){
  if(*p<=32){x+=5;continue;}
  Glyph15*g=glyph15+*p-32;
  if(g->w<=0||g->w>32||g->h<=0||g->h>32)continue;
  part15(27,x,y+8-g->base,g->u*128,g->v*128,g->s*128,g->t*128,color);x+=g->w;
 }
}
#include "hudlang16.h"
static void stock15(void){
 loadHUD15();hn15=0;
 static int last[2],start[2],closed[2];static unsigned epoch[2];
 const uint32_t green=0xff00dc00,white=0xffffffff;
 int tick=fight.tick;
 for(int i=0;i<2;i++){
  int sel=i?scene.hudWeapon:scene.item,x=i?HUD_W15-TRAY_W15:0,y=HUD_H15-TRAY_H15,l=i?0:128,r=128-l;
  if(sel<0||sel>(i?12:8))sel=0;
  if(epoch[i]!=generation15||sel!=last[i]){last[i]=sel;epoch[i]=generation15;start[i]=tick;closed[i]=0;}
  int age=(tick-start[i]+60000)%60000;
  if(closed[i]||age>=3024){closed[i]=1;part15(1,x,y+27,l,0,r,32,0xafffffff);part15(3,x,y+28,l,0,r,64,0xafffffff);}
  else{
   float phase=fminf(1.57079633f,age*.003f)-fmaxf(0,(age-2500)*.003f);
   int o=(int)(cosf(phase)*27);
   part15(2,x,y+27,l,0,r,32,white);part15(0,x,y+o,l,0,r,64,white);
   name16(i,sel,x+(i?49:17),y+o+21);
   part15(3,x,y+28,l,0,r,64,white);
  }
  char buf[16];
  if(!i){if(sel)part15(sel==8?9:7+sel,x+29,y+44,0,0,39,32,green);}
  else{
   snprintf(buf,sizeof buf,"%2d",scene.ammo);int right=x+101;
   for(int j=strlen(buf)-1;j>=0;j--){
    if(buf[j]=='-'){right-=16;continue;}
    right-=18;part15(buf[j]==' '?26:16+buf[j]-'0',right,y+42,0,0,32,32,green);
   }
  }
  int count=i?scene.stock:scene.itemCount;
  snprintf(buf,sizeof buf,"%d",count);
  text15(x+(i?31:76),y+63,buf,i&&count<2&&tick%1024<=512?0xff0000ff:green);
 }
 int x=240,y=311;
 part15(4,x,y+10,3,1,158,28,white);
 part15(5,x+26,y+21,2,3,2+124*bound(scene.hp,100)/100,12,white);
 part15(6,x+16,y+10,57,1,57+141*bound(scene.armor,100)/100,13,white);
 float phase=(tick%800)*.00375f;
 unsigned alpha=phase<=1?255:phase>=2?0:255*sinf((2-phase)*1.57079633f);
 uint32_t blink=0xffffffu|(alpha<<24);
 if(scene.hp<25)part15(4,x+12,y+19,181,10,188,17,blink);
 if(scene.hudFlags&512){
  part15(7,x,y+37,3,0,155,10,white);
  part15(7,x+21,y+40,24,19,24+115*bound(scene.meter,100)/100,23,white);
  if(scene.meter>99)part15(7,x+137,y+40,140,19,152,24,blink);
 }
 glMatrixMode(GL_PROJECTION);glLoadIdentity();glOrtho(0,HUD_W15,HUD_H15,0,-1,1);
 glMatrixMode(GL_MODELVIEW);glLoadIdentity();
 glDisable(GL_ALPHA_TEST);glDisable(GL_DEPTH_TEST);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
 glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE);glBindTexture(GL_TEXTURE_2D,atlas15);
 glEnableClientState(GL_COLOR_ARRAY);glColorPointer(4,GL_UNSIGNED_BYTE,sizeof *hv15,&hv15->c);
 glVertexPointer(3,GL_FLOAT,sizeof *hv15,hv15);glTexCoordPointer(2,GL_FLOAT,sizeof *hv15,&hv15->u);
 glDrawArrays(GL_TRIANGLES,0,hn15);
 glDisableClientState(GL_COLOR_ARRAY);glDisable(GL_BLEND);glColor4f(1,1,1,1);glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_REPLACE);
}
