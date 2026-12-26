// SPDX-License-Identifier: GPL-2.0-or-later
#include "credit16.h"
#include "wrap012.h"
#include "ink040.h"
typedef struct { GLuint tex; int page,lines,lang; char text[1024]; } Page040;
static unsigned hits040,miss040;
#ifdef VITA
static unsigned inkUs040,uploadUs040;
#endif
static void layer27(int notice){
 static Page040 cache[2][2];
 static int slot[2],ids[2]={-1,-1},langs[2];
 static Layout012 layouts[2];
 Layout012*l=layouts+notice;
 int remaining=notice?life27:captionLife16;
 if(remaining<=0)return;
 const char*s=notice?notice27:captionText011;
 int id=notice?seqNotice27:(int)captionSeq011;
 if(!cache[notice][slot[notice]].tex||ids[notice]!=id||langs[notice]!=language16){
  ids[notice]=id;langs[notice]=language16;
  layout012(l,s,0);l->duration=remaining;l->page=-1;
 }
 int pages=(l->count+2)/3;
 int page=bound((l->duration-remaining)*pages/l->duration,pages?pages-1:0);
 if(page!=l->page){
  l->page=page;
  int hit=-1;
  for(int i=0;i<2;i++){
   Page040 *a=&cache[notice][i];
   if(a->tex&&a->lang==language16&&a->page==page&&!strcmp(a->text,s)){hit=i;break;}
  }
  if(hit>=0){slot[notice]=hit;hits040++;}
  else{
#ifdef VITA
   unsigned start=sceKernelGetProcessTimeLow();
#endif
   miss040++;
   int lines=bound(l->count-page*3,3);
   if(!lines)return;
   // Include the bilinear sampling edge at the bottom of the final line.
   int rows=lines*40+2;
   memset(panel19+PW19*180,0,rows*PW19*4);
   for(int i=0;i<lines;i++){
    int j=page*3+i;
    char line[1024];int n=bound(l->end[j]-l->start[j],1023);
    memcpy(line,s+l->start[j],n);line[n]=0;
    line040(line,(W-width16(line,l->small))/2,90+i*20,l->small);
   }
#ifdef VITA
   unsigned middle=sceKernelGetProcessTimeLow();
   if(middle-start>inkUs040)inkUs040=middle-start;
#endif
   Page040 *dst=&cache[notice][slot[notice]^1];
   if(!dst->tex)dst->tex=upload(PW19,128,NULL,0);
   if(dst->tex)slot[notice]^=1;
   else dst=&cache[notice][slot[notice]];
   if(!dst->tex){l->page=-1;return;}
   glBindTexture(GL_TEXTURE_2D,dst->tex);
   glTexSubImage2D(GL_TEXTURE_2D,0,0,0,PW19,rows,GL_RGBA,GL_UNSIGNED_BYTE,panel19+PW19*180);
   dst->lines=lines;dst->lang=language16;dst->page=page;
   memcpy(dst->text,s,strlen(s)+1);
#ifdef VITA
   unsigned elapsed=sceKernelGetProcessTimeLow()-middle;
   if(elapsed>uploadUs040)uploadUs040=elapsed;
#endif
  }
 }
 if(!l->count)return;
 Page040 *current=&cache[notice][slot[notice]];
 int lines=current->lines;
 GLuint tex=current->tex;
 if(!lines)return;
 float y=notice?94:scene.remote?249:186,h=lines*20;
 float v[]={0,y-h,0,W,y-h,0,0,y,0,W,y,0},uv[]={0,0,1,0,0,h/64,1,h/64};
 glMatrixMode(GL_PROJECTION);glLoadIdentity();glOrtho(0,W,H,0,-1,1);glMatrixMode(GL_MODELVIEW);glLoadIdentity();
 glBindTexture(GL_TEXTURE_2D,tex);glDisable(GL_DEPTH_TEST);glEnable(GL_ALPHA_TEST);glAlphaFunc(GL_GREATER,.5f);
 glVertexPointer(3,GL_FLOAT,0,v);glTexCoordPointer(2,GL_FLOAT,0,uv);glDrawArrays(GL_TRIANGLE_STRIP,0,4);glDisable(GL_ALPHA_TEST);
}

static void captionDraw16(void){creditsFX16();layer27(0);layer27(1);}
