// SPDX-License-Identifier: GPL-2.0-or-later
static struct {char path[72];GLuint tex;int w,h;} creditCache41[24];
static int creditTexture41(const char *path){
 static int count;
 for(int j=0;j<count;j++)if(!strcmp(creditCache41[j].path,path))return j;
 if(count>=24||strlen(path)>=sizeof creditCache41[0].path)return -1;
 Image img=art16(path);if(!img.data)return -1;
 GLuint tex=upload(img.w,img.h,img.data,0);free(img.data);
 if(!tex)return -1;
 strcpy(creditCache41[count].path,path);creditCache41[count].w=img.w;creditCache41[count].h=img.h;
 creditCache41[count].tex=tex;return count++;
}
static void creditsFX16(void){
 for(int i=0;i<4;i++){
  Credit16*c=credit16+i;if(!c->path[0]||c->age>=c->duration)continue;
  int j=creditTexture41(c->path);if(j<0){c->path[0]=0;continue;}
  float a=fminf(1,fminf(c->age/fmaxf(.01f,c->in),(c->duration-c->age)/fmaxf(.01f,c->out)));
  float w=creditCache41[j].w,h=creditCache41[j].h,x=8.48f*c->x-w*.5f,y=4.8f*c->y-h*.5f;
  float pos[]={x,y,0,x+w,y,0,x,y+h,0,x+w,y+h,0},uv[]={0,0,1,0,0,1,1,1};
  glMatrixMode(GL_PROJECTION);glLoadIdentity();glOrtho(0,848,480,0,-1,1);glMatrixMode(GL_MODELVIEW);glLoadIdentity();
  glDisable(GL_DEPTH_TEST);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
  glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE);glColor4f(c->r/255.f,c->g/255.f,c->b/255.f,a);
  glBindTexture(GL_TEXTURE_2D,creditCache41[j].tex);glVertexPointer(3,GL_FLOAT,0,pos);glTexCoordPointer(2,GL_FLOAT,0,uv);glDrawArrays(GL_TRIANGLE_STRIP,0,4);
  glDisable(GL_BLEND);glColor4f(1,1,1,1);glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_REPLACE);
 }
}
