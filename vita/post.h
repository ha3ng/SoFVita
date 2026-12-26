// SPDX-License-Identifier: GPL-2.0-or-later
// One GPU pass, before the HUD. No readback of the Vita framebuffer.
#ifdef VITA
#define FB(fn) gl##fn
#define POST_V GL_CG_VERTEX_SHADER_EXT
#define POST_F GL_CG_FRAGMENT_SHADER_EXT
#define POST_DEPTH GL_DEPTH_COMPONENT
static const char *postVS=
 "void main(float3 position,float2 texcoord,out float2 uv:TEXCOORD0,out float4 pos:POSITION){"
 "uv=texcoord;pos=float4(position,1.0);}";
#define POST_HEADER "uniform sampler2D src:TEXUNIT0; uniform float3 stepUV; float4 main(float2 uv:TEXCOORD0){"
#define POST_RESULT "return float4(rgb,1.0);}"
#else
#define FB(fn) gl##fn##EXT
#define POST_V GL_VERTEX_SHADER
#define POST_F GL_FRAGMENT_SHADER
#define POST_DEPTH GL_DEPTH_COMPONENT24
static const char *postVS="#version 120\nattribute vec3 position;attribute vec2 texcoord;varying vec2 uv;void main(){uv=texcoord;gl_Position=vec4(position,1.0);}";
#define POST_HEADER "#version 120\n#define float3 vec3\n#define tex2D texture2D\nuniform sampler2D src;uniform vec3 stepUV;varying vec2 uv;void main(){"
#define POST_RESULT "gl_FragColor=vec4(rgb,1.0);}"
#endif
static const char *postFS=POST_HEADER
 "float3 c=tex2D(src,uv).rgb;"
 "float3 n=tex2D(src,uv+stepUV.xz).rgb+tex2D(src,uv-stepUV.xz).rgb;"
 "n+=tex2D(src,uv+stepUV.zy).rgb+tex2D(src,uv-stepUV.zy).rgb;"
 "float3 edge=clamp(c-0.25*n,-0.075,0.075);"
 "float l=dot(c,float3(0.299,0.587,0.114));"
 "float3 rgb=c+edge*0.55+(c-l)*0.10;"
 "rgb=clamp(rgb+rgb*(1.0-rgb)*(0.22+0.26*(l-0.5)),0.0,1.0);"
 POST_RESULT;
static GLuint postProgram,postTarget,postDepth,postTex;
static GLint postStep,postOutput;
static int postWidth,postActive;
static GLuint postShader(GLenum type,const char*text){
 GLuint shader=glCreateShader(type);if(!shader)return 0;
 GLint len=strlen(text),ok=0;
 glShaderSource(shader,1,&text,&len);glCompileShader(shader);
 glGetShaderiv(shader,GL_COMPILE_STATUS,&ok);
 if(!ok){glDeleteShader(shader);return 0;}
 return shader;
}
static int postInit(void){
 GLuint vs=postShader(POST_V,postVS),fs=postShader(POST_F,postFS);
 if(!vs||!fs){if(vs)glDeleteShader(vs);if(fs)glDeleteShader(fs);return 0;}
 postProgram=glCreateProgram();glAttachShader(postProgram,vs);glAttachShader(postProgram,fs);
 glBindAttribLocation(postProgram,0,"position");glBindAttribLocation(postProgram,1,"texcoord");
 glLinkProgram(postProgram);
 GLint ok=0;glGetProgramiv(postProgram,GL_LINK_STATUS,&ok);
 glDeleteShader(vs);glDeleteShader(fs);
 if(ok){postStep=glGetUniformLocation(postProgram,"stepUV");if(postStep!=-1)return 1;}
 glDeleteProgram(postProgram);postProgram=0;return 0;
}
static void releaseTarget(void){
 if(postTarget)FB(DeleteFramebuffers)(1,&postTarget);
 if(postDepth)FB(DeleteRenderbuffers)(1,&postDepth);
 if(postTex)glDeleteTextures(1,&postTex);
 postTarget=postDepth=postTex=postWidth=0;
}
static void beginPost(void){
 postActive=0;
 if((!postEnabled&&!fastMode)||!gpu||page!=PLAY)return;
 int w=fastMode?720:960,h=fastMode?408:544;
#ifndef VITA
 glGetIntegerv(GL_FRAMEBUFFER_BINDING_EXT,&postOutput);
#endif
 if(postEnabled&&!postProgram&&!postInit())postEnabled=0;
 if(!postEnabled&&!fastMode)return;
 if(postWidth!=w){
  if(postTarget){glFinish();releaseTarget();}
  postTex=upload(w,h,NULL,0);
  if(!postTex||glGetError()!=GL_NO_ERROR)goto fail;
  FB(GenFramebuffers)(1,&postTarget);
  FB(GenRenderbuffers)(1,&postDepth);
  if(!postTarget||!postDepth)goto fail;
  FB(BindFramebuffer)(GL_FRAMEBUFFER,postTarget);
  FB(FramebufferTexture2D)(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,postTex,0);
  FB(BindRenderbuffer)(GL_RENDERBUFFER,postDepth);
  FB(RenderbufferStorage)(GL_RENDERBUFFER,POST_DEPTH,w,h);
  FB(FramebufferRenderbuffer)(GL_FRAMEBUFFER,GL_DEPTH_ATTACHMENT,GL_RENDERBUFFER,postDepth);
  FB(BindRenderbuffer)(GL_RENDERBUFFER,0);
  if(FB(CheckFramebufferStatus)(GL_FRAMEBUFFER)!=GL_FRAMEBUFFER_COMPLETE||glGetError()!=GL_NO_ERROR)goto fail;
  postWidth=w;
 }else FB(BindFramebuffer)(GL_FRAMEBUFFER,postTarget);
 postActive=1;return;
fail:
 FB(BindFramebuffer)(GL_FRAMEBUFFER,postOutput);releaseTarget();
 fastMode=postEnabled=0;preferences(1);Com_Printf("Post processing unavailable, reverting to direct rendering\n");
}
static void endPost(void){
 if(!postActive)return;
 FB(BindFramebuffer)(GL_FRAMEBUFFER,postOutput);
 // The fullscreen pass also initializes a fresh swapchain target.
 glColorMask(GL_TRUE,GL_TRUE,GL_TRUE,GL_TRUE);
 int h=fastMode?408:544;glViewport(0,0,PW19,PH19);
 glDisable(GL_ALPHA_TEST);glDisable(GL_DEPTH_TEST);glDisable(GL_BLEND);
 if(!postEnabled){
  glMatrixMode(GL_PROJECTION);glLoadIdentity();glMatrixMode(GL_MODELVIEW);glLoadIdentity();
  glActiveTexture(GL_TEXTURE0);glBindTexture(GL_TEXTURE_2D,postTex);
  glEnable(GL_TEXTURE_2D);glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_REPLACE);
  const float xyz[]={-1,-1,0,1,-1,0,-1,1,0,1,1,0},uv[]={0,0,1,0,0,1,1,1};
  glVertexPointer(3,GL_FLOAT,0,xyz);glTexCoordPointer(2,GL_FLOAT,0,uv);glDrawArrays(GL_TRIANGLE_STRIP,0,4);
  glColorMask(GL_TRUE,GL_TRUE,GL_TRUE,GL_FALSE);
  postActive=0;return;
 }
 glDisableClientState(GL_TEXTURE_COORD_ARRAY);glDisableClientState(GL_VERTEX_ARRAY);
 glUseProgram(postProgram);glActiveTexture(GL_TEXTURE0);glBindTexture(GL_TEXTURE_2D,postTex);
 glUniform3f(postStep,1.f/postWidth,1.f/h,0);
 const float xyz[]={-1,-1,0,1,-1,0,-1,1,0,1,1,0},uv[]={0,0,1,0,0,1,1,1};
 glEnableVertexAttribArray(0);glEnableVertexAttribArray(1);
 glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,0,xyz);glVertexAttribPointer(1,2,GL_FLOAT,GL_FALSE,0,uv);
 glDrawArrays(GL_TRIANGLE_STRIP,0,4);
 glColorMask(GL_TRUE,GL_TRUE,GL_TRUE,GL_FALSE);
 glDisableVertexAttribArray(0);glDisableVertexAttribArray(1);glUseProgram(0);
 glEnableClientState(GL_VERTEX_ARRAY);glEnableClientState(GL_TEXTURE_COORD_ARRAY);
 postActive=0;
}
