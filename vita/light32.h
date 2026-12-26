// SPDX-License-Identifier: GPL-2.0-or-later
// Each BSP surface has up to four consecutive RGB lightmaps. Only styles
// whose intensity changed on this server tick need a new atlas rectangle.
static int levels32[256],tick32=-1,nstyles32,*styled32,revision32=1;
static int styledFace32(const dface46_t*f){
 return f->styles[0]!=255&&(f->styles[0]!=0||f->styles[1]!=255);
}
static int channel32(const dface46_t*f,const byte*p){
 if(!styledFace32(f))return *p;
 int step=3*f->lm_width*f->lm_height,sum=0;
 for(int j=0;j<4&&f->styles[j]!=255;j++){
  if(f->lightofs>map->lumps[7].filelen-step*(j+1))break;
  sum+=p[j*step]*levels32[f->styles[j]];
 }
 return (sum+6)/12;
}
static void lightRect32(const dface46_t*f,unsigned*dst,int pitch32){
 int w=f->lm_width,h=f->lm_height;
 byte*l=(byte*)PTR(7)+f->lightofs;
 for(int j=-1;j<=h;j++)for(int i=-1;i<=w;i++){
  byte*p=l+3*(bound(j,h-1)*w+bound(i,w-1));
  unsigned c=0xff000000u;
  for(int k=0;k<3;k++)c|=(unsigned)bound(2*channel32(f,p+k)+22,255)<<(8*k);
  dst[(j+1)*pitch32+i+1]=c;
 }
}
// Pack changing surfaces first so one bounded upload replaces thousands of
// glTexSubImage2D calls. Keep the border and any static neighbours intact.
static unsigned*strip32;
static void packLight32(const unsigned*atlas){
 free(strip32);strip32=NULL;
 int rows=0;
 for(int j=0;j<nstyles32;j++){
  int id=styled32[j];
  int end=faces[id].y31+((dface46_t*)PTR(6))[id].lm_height+2;
  if(rows<end)rows=end;
 }
 if(rows){
  size_t bytes=rows*ATLAS*sizeof(unsigned);
  strip32=malloc(bytes);if(strip32)memcpy(strip32,atlas,bytes);
 }
}
#include "flicker045.h"
extern int level32(int,int);
static void updateLight32(int init){
 int tick=(int)(gameTime*10+.001f);
 if(!init&&(tick==tick32||!nstyles32))return;
 tick32=tick;
 byte changed[256]={0};int dirty=0;
 for(int i=0;i<255;i++){
  int v=level32(i,tick);
  if(v!=levels32[i]){levels32[i]=v;changed[i]=1;dirty++;}
 }
 if(init){free(styled32);styled32=malloc(COUNT(6,dface46_t)*sizeof(int));nstyles32=0;revision32++;return;}
 if(!dirty||select045(changed))return;
 static unsigned block[257*257];int updates=0,top=65535,bottom=0;
 for(int a=0;a<nstyles32;a++){
  int id=styled32[a];dface46_t*f=(dface46_t*)PTR(6)+id;
  int j=0;while(j<4&&f->styles[j]!=255&&!changed[f->styles[j]])j++;
  if(j==4||f->styles[j]==255)continue;
  if(!updates++){uploads045++;glActiveTexture(GL_TEXTURE0);glBindTexture(GL_TEXTURE_2D,lightTex);revision32++;}
  if(strip32){
   int y=faces[id].y31,end=y+f->lm_height+2;
   if(y<top)top=y;if(end>bottom)bottom=end;
   lightRect32(f,strip32+y*ATLAS+faces[id].x31,ATLAS);
   continue;
  }
  lightRect32(f,block,f->lm_width+2);
  glTexSubImage2D(GL_TEXTURE_2D,0,faces[id].x31,faces[id].y31,f->lm_width+2,f->lm_height+2,GL_RGBA,GL_UNSIGNED_BYTE,block);
 }
 if(strip32&&bottom>top)glTexSubImage2D(GL_TEXTURE_2D,0,0,top,ATLAS,bottom-top,GL_RGBA,GL_UNSIGNED_BYTE,strip32+top*ATLAS);
#ifdef GLTEST
 if(updates&&getenv("TRACE32"))Com_Printf("LIGHT32 tick=%d updated=%d total=%d\n",tick,updates,nstyles32);
#endif
}
