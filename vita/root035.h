// SPDX-License-Identifier: GPL-2.0-or-later
// The existing overlay holds the unselected root. The CPU fallback framebuffer
// is scratch while GPU menus are active. No extra textures survive gameplay.
static struct {
 int page,lang,map,spin,y[ROOT_COUNT];
 GLuint item[ROOT_COUNT],globe;
} root035;
// All menu layers map one texel to one display pixel.
static void filter035(GLuint tex,GLint mode){
 glBindTexture(GL_TEXTURE_2D,tex);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,mode);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,mode);
}
static void drop035(void){
 if(root035.page)filter035(overlay,GL_LINEAR);
 for(int i=0;i<ROOT_COUNT;i++)if(root035.item[i])glDeleteTextures(1,&root035.item[i]);
 if(root035.globe)glDeleteTextures(1,&root035.globe);
 memset(&root035,0,sizeof root035);
}
static void copy035(int x,int y,int w,int h){
 for(int i=0;i<h;i++)memcpy(pixels+i*w,panel19+(y+i)*PW19+x,w*4);
}
static void quad035(GLuint tex,int x,int y,int w,int h){
 float v[]={x,y,0,x+w,y,0,x,y+h,0,x+w,y+h,0},uv[]={0,0,1,0,0,1,1,1};
 glBindTexture(GL_TEXTURE_2D,tex);
 glVertexPointer(3,GL_FLOAT,0,v);glTexCoordPointer(2,GL_FLOAT,0,uv);
 glDrawArrays(GL_TRIANGLE_STRIP,0,4);
}
static void drawRoot035(void){
 int map=page==PAUSE?mapLabel15(scene.path):0;
 if(root035.page!=page||root035.lang!=language16||root035.map!=map){
  drop035();
  root035.page=page;root035.lang=language16;root035.map=map;root035.spin=-1;
  homeBase035(-1,0);
  filter035(overlay,GL_NEAREST);
  glTexSubImage2D(GL_TEXTURE_2D,0,0,0,PW19,PH19,GL_RGBA,GL_UNSIGNED_BYTE,panel19);
  badgeFPS=-1;
  for(int i=0,row=0;i<ROOT_COUNT;i++){
   if(hiddenRow019(page,i))continue;
   int y=rowY035(row++);root035.y[i]=2*y;
   row035(i,y,1);
   copy035(432,2*y,512,60);
   root035.item[i]=upload(512,60,pixels,0);
   filter035(root035.item[i],GL_NEAREST);
  }
 }
 if(root035.spin!=spin16 && globe16.data){
  planet19();copy035(104,190,240,240);
  if(!root035.globe){root035.globe=upload(240,240,pixels,0);filter035(root035.globe,GL_NEAREST);}
  else{
   glBindTexture(GL_TEXTURE_2D,root035.globe);
   glTexSubImage2D(GL_TEXTURE_2D,0,0,0,240,240,GL_RGBA,GL_UNSIGNED_BYTE,pixels);
  }
  root035.spin=spin16;
 }
 glMatrixMode(GL_PROJECTION);glLoadIdentity();glOrtho(0,PW19,PH19,0,-1,1);
 glMatrixMode(GL_MODELVIEW);glLoadIdentity();
 glDisable(GL_ALPHA_TEST);
 quad035(overlay,0,0,PW19,PH19);
 if(root035.globe)quad035(root035.globe,104,190,240,240);
 if((unsigned)selected<ROOT_COUNT && root035.item[selected])
  quad035(root035.item[selected],432,root035.y[selected],512,60);
}
