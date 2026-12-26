// SPDX-License-Identifier: GPL-2.0-or-later
#include "proof06.h"
static void setupGL(void){
 CGLPixelFormatAttribute attributes[]={kCGLPFAAllowOfflineRenderers,kCGLPFAColorSize,24,kCGLPFADepthSize,24,0};
 CGLPixelFormatObj format;GLint n;CGLContextObj ctx;
 if(CGLChoosePixelFormat(attributes,&format,&n)||!n||CGLCreateContext(format,0,&ctx)||CGLSetCurrentContext(ctx))
  Com_Error(1,"CGL context");
 GLuint target,rgba,z;
 glGenFramebuffersEXT(1,&target);glBindFramebufferEXT(GL_FRAMEBUFFER_EXT,target);
 glGenRenderbuffersEXT(1,&rgba);glBindRenderbufferEXT(GL_RENDERBUFFER_EXT,rgba);
 glRenderbufferStorageEXT(GL_RENDERBUFFER_EXT,GL_RGBA8,960,544);
 glFramebufferRenderbufferEXT(GL_FRAMEBUFFER_EXT,GL_COLOR_ATTACHMENT0_EXT,GL_RENDERBUFFER_EXT,rgba);
 glGenRenderbuffersEXT(1,&z);glBindRenderbufferEXT(GL_RENDERBUFFER_EXT,z);
 glRenderbufferStorageEXT(GL_RENDERBUFFER_EXT,GL_DEPTH_COMPONENT24,960,544);
 glFramebufferRenderbufferEXT(GL_FRAMEBUFFER_EXT,GL_DEPTH_ATTACHMENT_EXT,GL_RENDERBUFFER_EXT,z);
 if(glCheckFramebufferStatusEXT(GL_FRAMEBUFFER_EXT)!=GL_FRAMEBUFFER_COMPLETE_EXT)Com_Error(1,"FBO");
 Com_Printf("Host renderer %s\n",glGetString(GL_RENDERER));
 buildMesh();gpu=1;gpuWorld();
}
static void startGLTest(void){setupGL();
 initActors();Com_Printf("Guard count %d\n",fight.n);for(int k=0;k<fight.n;k++)Com_Printf("At %.0f %.0f %.0f\n",fight.enemy[k].p[0],fight.enemy[k].p[1],fight.enemy[k].p[2]);actors();combatHUD();
 unsigned *frame=malloc(960*544*4);
 glReadPixels(0,0,960,544,GL_RGBA,GL_UNSIGNED_BYTE,frame);
 FILE *fp=fopen("gl.rgba","wb");
 for(int i=543;i>=0;i--)fwrite(frame+i*960,4,960,fp);
 fclose(fp);
 Com_Printf("Initial draws %d triangles %d error %x\n",gpuDraws,gpuTris,glGetError());
 for(int i=0;i<fight.n;i++){
  vec3_t rgb;float *p=fight.enemy[i].p;
  int hit=lightBelow(0,p[0],p[1],p[2]+8,p[2]-256,rgb,96);
  Com_Printf("Probe %d hit %d rgb %.3f %.3f %.3f\n",i,hit,rgb[0],rgb[1],rgb[2]);
 }
 fight.knife=1;fight.tick=201;gpuWorld();actors();combatHUD();
 glReadPixels(0,0,960,544,GL_RGBA,GL_UNSIGNED_BYTE,frame);
 fp=fopen("knife.rgba","wb");for(int i=543;i>=0;i--)fwrite(frame+i*960,4,960,fp);fclose(fp);
 fight.knife=0;fight.tick=405;fight.enemy[0].hp=-10;fight.enemy[0].wait=-1000;
 pitch=13;
 for(int j=1;j<=8;j++){
  fight.tick+=168;fight.enemy[0].fall=j*168;gpuWorld();actors();combatHUD();
  if(j==8||j==4){
   glReadPixels(0,0,960,544,GL_RGBA,GL_UNSIGNED_BYTE,frame);
   fp=fopen(j==8?"fallen.rgba":"falling.rgba","wb");for(int i=543;i>=0;i--)fwrite(frame+i*960,4,960,fp);fclose(fp);
  }
 }
 pitch=0;encounter(2,2);
 memset(pixels,0,sizeof pixels);enter(SETTINGS,2);menu();enter(HOME,0);gpuOverlay(1,0);
 glReadPixels(0,0,960,544,GL_RGBA,GL_UNSIGNED_BYTE,frame);
 fp=fopen("glmenu.rgba","wb");for(int i=543;i>=0;i--)fwrite(frame+i*960,4,960,fp);
 fclose(fp);lightTest(frame);poseTest();
 for(int w=0;w<GUNS;w++){
  encounter(2,2);changeGun(w);fight.delay=0;
  gpuWorld();actors();combatHUD();
  glReadPixels(0,0,960,544,GL_RGBA,GL_UNSIGNED_BYTE,frame);
  char out[60];snprintf(out,sizeof out,"gun%02d.rgba",w);
  fp=fopen(out,"wb");for(int i=543;i>=0;i--)fwrite(frame+i*960,4,960,fp);fclose(fp);
  if(w==SIG){
   zoom=3.6f;gpuWorld();actors();combatHUD();glReadPixels(0,0,960,544,GL_RGBA,GL_UNSIGNED_BYTE,frame);
   fp=fopen("scope.rgba","wb");for(int i=543;i>=0;i--)fwrite(frame+i*960,4,960,fp);fclose(fp);zoom=1;
  }
  battleStep(16,1,0,0);gpuWorld();actors();combatHUD();
  assert(!glGetError());
  if(w!=BLADE){
   fight.delay=0;fight.reload=guns[w].reloadTime/2;visualKick=0;
   gpuWorld();actors();combatHUD();assert(!glGetError());
  }
 }
 Com_Printf("Nine weapon views, firing and reload rendering passed\n");
 encounter(2,2);free(frame);
 for(fastMode=0;fastMode<=1;fastMode++){
 for(int i=0;i<120;i++){
  yaw=90+3*i;pitch=30*sinf(i*.1f);gpuWorld();
  fight.tick=i*55;fight.knife=i%2;fight.delay=(i*17)%(fight.knife?461:246);
  fight.reload=(!fight.knife&&i%4==0)?i*8:0;
  fight.enemy[0].walk=i%2;fight.enemy[1].flash=i%3?0:140;
  actors();combatHUD();
  if(glGetError()!=GL_NO_ERROR)Com_Error(1,"GL error");
  if(!gpuTris)Com_Error(1,"No geometry");
  if(i%3==0)gpuOverlay(0,60);
 }
 glFinish();Com_Printf("120 GL views OK (fastMode=%d)\n",fastMode);
 }
 fastMode=0;yaw=90;pitch=0;encounter(2,2);render();
}
