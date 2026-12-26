// SPDX-License-Identifier: GPL-2.0-or-later
// Decode menu artwork from the mounted PAK into the Vita overlay.
static Image art16(const char*path){
 void*raw=NULL;int n=FS_LoadFile(path,&raw);byte*p=raw;Image out={0};
 if(n>18&&strstr(path,".tga")&&p[2]==2&&p[16]==24){
  int w=p[12]+256*p[13],h=p[14]+256*p[15];
  if(w&&h&&w<=512&&h<=512&&18+p[0]+3*w*h<=n){
   out=(Image){calloc(w*h,4),w,h};
   if(out.data)for(int j=0;j<w*h;j++){
    byte*b=p+18+p[0]+3*((p[17]&32)?j:(h-1-j/w)*w+j%w);
    out.data[j]=0xff000000u|(b[0]<<16)|(b[1]<<8)|b[2];
   }
  }
 }else if(n>=968){
  int*q=raw,w=q[129],h=q[145],off=q[161];
  if(w>0&&h>0&&w<=512&&h<=512&&off>=968&&off<=n-w*h*4){
   out=(Image){malloc(w*h*4),w,h};if(out.data)memcpy(out.data,p+off,w*h*4);
  }
 }
 free(raw);return out;
}
static uint32_t linear19(Image a,int u,int v){
 int x=u>>8,y=v>>8,x1=x+(x+1<a.w),y1=y+(y+1<a.h);
 unsigned fx=u&255,fy=v&255;
 uint32_t *p=a.data+y*a.w,*q=a.data+y1*a.w,c=0;
 for(int k=0;k<32;k+=8){
  unsigned t=((p[x]>>k)&255)*(256-fx)+((p[x1]>>k)&255)*fx;
  unsigned b=((q[x]>>k)&255)*(256-fx)+((q[x1]>>k)&255)*fx;
  c|=((t*(256-fy)+b*fy+32768)>>16)<<k;
 }
 return c;
}
static void blit16(Image a,int x,int y,int w,int h,int opacity){
 if(!a.data||w<=0||h<=0)return;
 x*=2;y*=2;w*=2;h*=2;
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  if((unsigned)(x+i)>=PW19||(unsigned)(y+j)>=PH19)continue;
  int u=bound((2*i+1)*a.w*128/w-128,(a.w-1)*256),v=bound((2*j+1)*a.h*128/h-128,(a.h-1)*256);
  uint32_t s=linear19(a,u,v),*d=panel19+(y+j)*PW19+x+i;
  int alpha=(s>>24)*opacity/255;
  uint32_t c=0xff000000;for(int k=0;k<=16;k+=8)c|=((alpha*((s>>k)&255)+(255-alpha)*((*d>>k)&255))/255)<<k;
  *d=c;
 }
}
static int magazine19(int percent){
 static Image clip,round;static int ready;
 if(!ready){clip=art16("pics/menus/misc/l_clip.m32");round=art16("pics/menus/misc/l_bullet.m32");ready=1;}
 rect(0,0,W,H,0xff000000);
 // m_loading_top.rmf: preserve four title lines even when hiding text.
 // The original picture hbar uses unscaled source pixels, fill before frame.
 if(!clip.data||!round.data)return 0;
 int n=bound(percent,100)*clip.w/(100*round.w),x=(PW19-clip.w)/2,y=4*18;
 for(int i=0;i<n;i++)blit16(round,(x+i*round.w)/2,y/2,round.w/2,round.h/2,255);
 blit16(clip,x/2,y/2,clip.w/2,clip.h/2,255);
 return n;
}
static Image intro16[3],bg16,globe16,icons16[ROOT_COUNT];
static void initArt16(void){
 const char*logos[]={"activision","raven","sof"};
 char p[100];
 for(int i=0;i<3;i++){snprintf(p,sizeof p,"pics/console/logo_%s.m32",logos[i]);intro16[i]=art16(p);}
 for(int i=0;i<ROOT_COUNT;i++){snprintf(p,sizeof p,"ghoul/menus/%s.tga",rootChoices47[i].icon);icons16[i]=art16(p);}
 bg16=art16("pics/menus/backdrop/web_bg.m32");globe16=art16("ghoul/menus/globe.tga");
}
static void logo16(int which,int opacity){
 rect(0,0,W,H,0xff000000);
 int w=which==1?112:256,h=which==1?224:128;
 blit16(intro16[which],(W-w)/2,(H-h)/2,w,h,opacity);
}
static int spin16;
static void backdrop16(void){
 if(!bg16.data){rect(0,0,W,H,0xff10100c);return;}
 for(int y=0;y<PH19;y++){
  uint32_t*d=panel19+y*PW19;
  for(int x=0;x<PW19;x++)d[x]=bg16.data[(y/2%bg16.h)*bg16.w+x/2%bg16.w]|0xff000000;
 }
}
static void planet19(void){
 static struct {unsigned short u,v;unsigned char light;} lut[240*240];
 static int ready;
 if(!globe16.data)return;
 for(int y=0;y<240;y++)for(int x=0;x<240;x++){
  int i=y*240+x;
  if(!ready){
   float a=x-119.5f,b=y-119.5f,d=14400-a*a-b*b;if(d<0)continue;
   float z=sqrtf(d);
   lut[i].u=(atan2f(a,z)/6.2831853f+.5f)*(globe16.w-1)*256;
   lut[i].v=(.5f+asinf(b/120.f)/3.14159265f)*(globe16.h-1)*256;
   lut[i].light=72+183*z/120;
  }
  if(!lut[i].light)continue;
  uint32_t s=linear19(globe16,(lut[i].u+spin16*256)%(globe16.w*256),lut[i].v),c=0xff000000;
  for(int k=0;k<=16;k+=8)c|=(((s>>k)&255)*lut[i].light/255)<<k;
  panel19[(190+y)*PW19+104+x]=c;
 }
 ready=1;
}
static int rowY035(int row){return page==HOME?29+40*row:43+44*row;}
static void row035(int i,int y,int sel){
 const uint32_t gold=0xff58b1ff;
  rect(232,y,219,30,sel?0xff58b1ff:0xff141711);rect(232,y,3,30,sel?gold:0xff4e5944);
  if(sel)for(int a=0;a<16;a++)for(int b=a;b<32-a;b++)panel19[(2*y+14+b)*PW19+436+a]=gold;
  blit16(icons16[i],242,y+2,26,26,255);
  if(i==ROOT_BOTS)textUI16(L018(0),284,y+5,sel?0xff141711:WHITE,0);
  else label(rootChoices47[i].label,284,y+2,sel?0xff141711:WHITE);
}
static void homeBase035(int choice,int globe){
 backdrop16();
 const uint32_t gold=0xff58b1ff;
 rect(13,12,454,1,gold);rect(13,235,454,1,gold);
 blit16(intro16[2],32,16,158,79,255);
 if(globe)planet19();
 for(int i=0,row=0;i<ROOT_COUNT;i++){
  if(hiddenRow019(page,i))continue;
  row035(i,rowY035(row++),choice==i);
 }
 label(page==PAUSE?UI_NAV16:UI_HELP16,19,239,DIM);
 if(page==PAUSE)label(mapLabel15(scene.path),335,239,gold);
 else if(page==HOME){
  const char *version="v" SOF_VITA_VERSION;
  int x=461-width16(version,1);
  textUI16(version,x+1,243,0xff000000,1);
  textUI16(version,x,242,gold,1);
 }
}
static void home16(void){homeBase035(selected,1);}
static void credits16(void){
 static char lines[180][90];static Image atlas;static struct {float u,v,r,b;int w,h,base;} font[224];
 if(!atlas.data){
  atlas=art16("pics/menus/fonts/font1.m32");void*data=NULL;
  if(FS_LoadFile("pics/menus/fonts/font1.fnt",&data)>=sizeof(font) && data)memcpy(font,data,sizeof font);
  free(data);data=NULL;
  if(FS_LoadFile("strip/menu_credits.sp",&data)>0){
   char*p=data;for(int i=0;i<180&&(p=strstr(p,"TEXT_ENGLISH \""));i++){p+=14;sscanf(p,"%89[^\"\r\n]",lines[i]);}
  }
  free(data);
 }
 label(UI_CRED16,28,15,GREEN);number(creditPage16+1,2,413,15);
 if(!atlas.data)return;
 for(int j=0;j<10;j++){
  int x=35;
  for(unsigned char*p=(void*)lines[10*creditPage16+j];*p&&x<438;p++){
   if(*p<=32){x+=5;continue;}
   int k=*p-32,w=font[k].w,h=font[k].h;
   if(w<=0||w>24||h<=0||h>18)continue;
   int u=font[k].u*atlas.w,v=font[k].v*atlas.h;
   if(u<0||v<0||u+w>atlas.w||v+h>atlas.h)continue;
   for(int a=0;a<h;a++)for(int b=0;b<w;b++)if(atlas.data[(v+a)*atlas.w+u+b]>>24>90)rect(x+b,52+17*j+a,1,1,WHITE);
   x+=w;
  }
 }
}
static void drawRack16(void){
 label(UI_RACK16,25,13,GREEN);label(mapLabel15(destination15),290,13,DIM);
 label(tab16?UI_GEAR16:UI_ARMS16,105,13,WHITE);
 int y=43;
 for(int i=tab16?12:0;i<(tab16?18:12);i++)if(rack16[i].available){
  if(i==cur16)rect(24,y,182,15,0xff424738);
  if(rack16[i].on)rect(28,y+5,5,5,GREEN);
  label(UI_B0+i,40,y-6,i==cur16?0xff58b1ff:WHITE);
  for(int j=0;i<rack16[i].cost&&i;j++)rect(165+10*j,y+5,7,5,rack16[i].on?GREEN:0xff6f7169);
  y+=15;
 }
 for(int i=0;i<2;i++){
  label(i?UI_GEAR16:UI_ARMS16,232,43+25*i,DIM);
  int n=used16(i);
  for(int j=0;j<(i?3:5);j++)rect(290+29*j,49+25*i,26,12,j<n?GREEN:0xff444d3f);
 }
 static Image img;static int last=-1;
 if(last!=cur16){free(img.data);last=cur16;char path[96];snprintf(path,sizeof path,"pics/menus/%s.m32",rack16[cur16].pic);img=art16(path);}
 if(img.data){int w=img.w*64/img.h;blit16(img,338-w/2,102,w,64,255);}
 label(UI_B0+cur16,232,164,WHITE);
 label(tab16?UI_QTY16:UI_AMMO16,232,187,DIM);number(tab16?rack16[cur16].qty:rack16[cur16].rounds,3,353,187);
 if(!cur16||failed)label(cur16?UI_FULL16:UI_FIX16,232,205,0xff58b1ff);
 label(UI_RHELP16,24,231,GREEN);
}
#include "statui024.h"
static int drawSpecial16(void){
 if(page==HOME||page==PAUSE){home16();return 1;}
 if(page<GAME16)return 0;
 backdrop16();rect(13,10,454,252,0xff171b12);rect(13,10,454,2,0xff58b1ff);
 if(page==RACK16){drawRack16();return 1;}
 if(page==CRED16)credits16();
 else if(page==STATS16){
  drawStats024();
 }
 else{
  int game=page==GAME16;label(game?UI_GAME16:page==TRAIN16?UI_TRAIN16:UI_SEND16,28,18,GREEN);
  if(!game)label(page==TRAIN16?UI_WARN:UI_CONFIRM16,42,69,WHITE);
  int ids[]={UI_TRAIN16,UI_PLAY16,UI_LOAD,UI_SAVE,UI_CRED16,root16==PAUSE?UI_RETURN:UI_HOME};
  for(int i=0,row=0;i<(game?6:2);i++){
   if(hiddenRow019(page,i))continue;
   int y=(game?49:119)+row++*(game&&root16==HOME?34:28);
   if(i==selected)rect(32,y,187,25,0xff414636);
   label(game?ids[i]:i?UI_YES:UI_CANCEL,43,y,i==selected?0xff58b1ff:WHITE);
  }
  blit16(intro16[2],252,75,176,88,255);
  if(game&&root16==PAUSE)label(mapLabel15(scene.path),259,168,DIM);
 }
 label(failed?UI_DISABLED:UI_HELP16,31,230,DIM);return 1;
}
