// SPDX-License-Identifier: GPL-2.0-or-later
extern float openFront16(int);
extern void renderFront16(float,float,int),releaseFront16(void),initGhoul16(void);
static struct {char name[128];GLuint tex;} frontTex16[96];
static int frontCount16;
void frontFace16(const char*name,int w,int h,const void*data,const float*v,int count,float r,float g,float b,float a,int add){
 int i=0;while(i<frontCount16&&strcmp(frontTex16[i].name,name))i++;
 if(i==frontCount16){
  if(i==96)return;
  static uint32_t white=~0u;
  frontTex16[i].tex=upload(w,h,data?data:&white,1);snprintf(frontTex16[i].name,128,"%s",name);frontCount16++;
 }
 glBindTexture(GL_TEXTURE_2D,frontTex16[i].tex);
 glBlendFunc(GL_SRC_ALPHA,add?GL_ONE:GL_ONE_MINUS_SRC_ALPHA);
 glDepthMask(add||a<.95f?GL_FALSE:GL_TRUE);
 glColor4f(data?1:r,data?1:g,data?1:b,a);
 glVertexPointer(3,GL_FLOAT,20,v);glTexCoordPointer(2,GL_FLOAT,20,v+3);glDrawArrays(GL_TRIANGLES,0,count);
}
static void frontFrame16(int mode,float t,float prev,int sound){
 glDisable(GL_CULL_FACE);glDepthMask(GL_TRUE);glClearColor(0,0,0,1);clearOpaque30();
 if(mode){backdrop16();gpuOverlay(1,0);}
 glMatrixMode(GL_PROJECTION);glLoadIdentity();glOrtho(-104,744,480,0,9999,-9999);
 glMatrixMode(GL_MODELVIEW);glLoadIdentity();glTranslatef(320,mode?224:240,0);
 if(mode)glScalef(1.32f,1.32f,1.32f);
 glEnable(GL_TEXTURE_2D);glEnableClientState(GL_VERTEX_ARRAY);glEnableClientState(GL_TEXTURE_COORD_ARRAY);
 glEnable(GL_BLEND);glEnable(GL_ALPHA_TEST);glAlphaFunc(GL_GREATER,.015f);
 glEnable(GL_DEPTH_TEST);glDepthFunc(GL_LEQUAL);glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE);
 renderFront16(t,prev,sound);
 glDepthMask(GL_TRUE);glDisable(GL_DEPTH_TEST);glDisable(GL_BLEND);glDisable(GL_ALPHA_TEST);
 glColor4f(1,1,1,1);glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_REPLACE);
}
static void closeFront16(void){
 glFinish();releaseFront16();
 for(int i=0;i<frontCount16;i++)glDeleteTextures(1,&frontTex16[i].tex);
 frontCount16=0;memset(pixels,0,sizeof pixels);
}
