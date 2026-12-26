// SPDX-License-Identifier: GPL-2.0-or-later
static struct {char name[160];GLuint id;} liveSkins[768];
unsigned skinBytes15;
static unsigned short skinHead35[4096],skinNext35[768];
static int skinCount,surfaces,painted;
static vec3_t modelLight18,localEye23,wrap23;
static int spec23;
void highlight23(float*v,int count,const float*spec,float exponent,float level){
 if(!spec23||level<=.051f||count<3||spec[0]+spec[1]+spec[2]<.001f)return;
 // Approximate the dominant light with a broad overhead source, in actor space.
 static LightV out[1536];int n=0;
 for(int i=0;i+2<count&&n<1536;i+=3,v+=15){
  vec3_t a,b,normal,view;
  VectorSubtract((v+5),v,a);VectorSubtract((v+10),v,b);CrossProduct(a,b,normal);
  if(VectorNormalize(normal)<.0001f)continue;
  float dot=DotProduct(normal,wrap23);
  if(fabsf(dot)<.04f)continue;
  vec3_t refl;VectorScale(normal,2*dot,refl);VectorSubtract(refl,wrap23,refl);
  float amount[3],peak=0;
  for(int j=0;j<3;j++){
   VectorSubtract(localEye23,(v+j*5),view);unit25(view);
   float d=DotProduct(view,refl);
   amount[j]=0;
   if(d>.25f&&DotProduct(normal,view)*dot>0){
    d=fminf(d,1);
    if(exponent==16.f){d*=d;d*=d;d*=d;d*=d;amount[j]=level*d;}
    else amount[j]=level*powf(d,exponent);
   }
   peak=fmaxf(peak,amount[j]);
  }
  if(peak<.006f)continue;
  for(int j=0;j<3;j++){
   LightV*q=out+n++;VectorCopy((v+j*5),q->p);
   for(int k=0;k<3;k++)q->rgba[k]=amount[j]*spec[k]*fminf(1,modelLight18[k]);
   q->rgba[3]=1;
  }
 }
 if(!n)return;
 glDisable(GL_ALPHA_TEST);glEnable(GL_BLEND);glDepthMask(GL_FALSE);
 glBlendFunc(GL_ONE,GL_ONE);glDisable(GL_TEXTURE_2D);glDisableClientState(GL_TEXTURE_COORD_ARRAY);
 glEnableClientState(GL_COLOR_ARRAY);glColorPointer(4,GL_FLOAT,sizeof(LightV),out[0].rgba);
 glVertexPointer(3,GL_FLOAT,sizeof(LightV),out[0].p);
 glDrawArrays(GL_TRIANGLES,0,n);
 glDisableClientState(GL_COLOR_ARRAY);glEnableClientState(GL_TEXTURE_COORD_ARRAY);glEnable(GL_TEXTURE_2D);
 glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glDepthMask(GL_TRUE);glDisable(GL_BLEND);glEnable(GL_ALPHA_TEST);
#ifdef GLTEST
 if(getenv("TEX23"))Com_Printf("GLOSS23 triangles=%d exp=%.2f level=%.2f\n",n/3,exponent,level);
#endif
}
void drawSurface(const char*name,int w,int h,const void*data,float*v,int count,const float*c,int blend){
 unsigned key=pakHash(name);
 int i=skinHead35[key]-1;
 while(i>=0&&strcmp(name,liveSkins[i].name))i=skinNext35[i]-1;
 if(i<0)i=skinCount;
 if(i==skinCount){
 if(i==768)return;
 skinNext35[i]=skinHead35[key];skinHead35[key]=i+1;
 static unsigned white=~0u;
 // GZ skins use nearly black reds (typically 10-16/255) under a soft alpha mask.
 // Lift only the wound pigment before applying scene lighting. Keep transparent texels clear.
 int wound=!strncasecmp(name,"GHOUL/COMSKIN/GZ_",17)&&strcasecmp(name,"GHOUL/COMSKIN/GZ_ARMOR");
 byte*adjusted=NULL;
 if(wound&&data&&w>0&&h>0&&w<=256&&h<=256){
  adjusted=malloc(w*h*4);
  if(adjusted){
   memcpy(adjusted,data,w*h*4);
   for(int j=0;j<w*h;j++){
    byte*c=adjusted+4*j;
    if(!c[3])continue;
    c[0]=(byte)fminf(175,28+17*sqrtf(c[0]));
    c[1]=(byte)fminf(32,c[1]+4);c[2]=(byte)fminf(30,c[2]+3);
   }
#ifdef GLTEST
   int red=0,raw=0;
   for(int j=0;j<w*h;j++){red+=adjusted[4*j];raw+=((byte*)data)[4*j];assert(adjusted[4*j+3]==((byte*)data)[4*j+3]);}
   Com_Printf("TINT20 %s red=%d->%d alpha=unchanged\n",name,raw,red);
#endif
   data=adjusted;
  }
 }
 #ifdef GLTEST
 if(getenv("TEX23"))Com_Printf("SKIN23 %s\n",name);
#endif
 liveSkins[i].id=upload(w,h,data?data:&white,1);free(adjusted);snprintf(liveSkins[i].name,160,"%s",name);skinCount++;skinBytes15+=w*h*4;
 }
 if(!count)return;
 glBindTexture(GL_TEXTURE_2D,liveSkins[i].id);glVertexPointer(3,GL_FLOAT,20,v);glTexCoordPointer(2,GL_FLOAT,20,v+3);
 if(blend){
  glDisable(GL_ALPHA_TEST);glEnable(GL_BLEND);glDepthMask(GL_FALSE);
  glBlendFunc(blend==2?GL_ONE:GL_SRC_ALPHA,blend==2?GL_ONE:GL_ONE_MINUS_SRC_ALPHA);
 }
 float k=blend==2?c[3]:1;
 glColor4f(k*c[0]*fminf(1,modelLight18[0]+c[4]),k*c[1]*fminf(1,modelLight18[1]+c[4]),k*c[2]*fminf(1,modelLight18[2]+c[4]),c[3]);
 glDrawArrays(GL_TRIANGLES,0,count);
 if(blend){glDepthMask(GL_TRUE);glDisable(GL_BLEND);glEnable(GL_ALPHA_TEST);}
 surfaces++;painted+=!!data;
}
void drawMarks21(float*verts,int count){
 glDisable(GL_ALPHA_TEST);glEnable(GL_BLEND);glDepthMask(GL_FALSE);
 glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
 glBindTexture(GL_TEXTURE_2D,blood11);
 vec3_t tint;
 for(int k=0;k<3;k++)tint[k]=fminf(1,fmaxf(0,modelLight18[k]));
 // Match the alpha-weighted GZ_MASS1 pigment after the GZ skin correction.
 // blood11 is also used by spray and floor fallbacks. Tint only this pass.
 glColor4f(tint[0]*(88.f/134.f),tint[1]*(4.f/9.f),tint[2]*(3.f/8.f),.88f);
#ifdef GLTEST
 float stamp24[4];glGetFloatv(GL_CURRENT_COLOR,stamp24);
 Com_Printf("COLOR24 rgb=%.3f %.3f %.3f alpha=%.3f\n",134*stamp24[0],9*stamp24[1],8*stamp24[2],stamp24[3]);
#endif
#ifdef GLTEST
 Com_Printf("LIT23 %.3f %.3f %.3f\n",tint[0],tint[1],tint[2]);
#endif
 glVertexPointer(3,GL_FLOAT,20,verts);glTexCoordPointer(2,GL_FLOAT,20,verts+3);
 glDrawArrays(GL_TRIANGLES,0,count);
 glDepthMask(GL_TRUE);glDisable(GL_BLEND);glEnable(GL_ALPHA_TEST);
#ifdef GLTEST
 Com_Printf("STAMP21 triangles=%d\n",count/3);
#endif
}
#include "cast018.h"
int spawnPlayer021;
void spawnDepth021(const float*v,int count){
 glColorMask(GL_FALSE,GL_FALSE,GL_FALSE,GL_FALSE);
 glDisable(GL_ALPHA_TEST);
 glVertexPointer(3,GL_FLOAT,20,v);glTexCoordPointer(2,GL_FLOAT,20,v+3);
 glDrawArrays(GL_TRIANGLES,0,count);
 glEnable(GL_ALPHA_TEST);
 glColorMask(GL_TRUE,GL_TRUE,GL_TRUE,GL_FALSE);
}
#include "warm041.h"
static void liveActors(void){
 begin018();
 surfaces=painted=0;
 glEnable(GL_ALPHA_TEST);glAlphaFunc(GL_GREATER,.4f);
 for(int i=0;i<liveCount;i++){
 Live*a=&live[i];vec3_t d;VectorSubtract(a->pos,eye,d);
 float dist=DotProduct(d,d),along=DotProduct(d,forward);
 if(dist>2300*2300||!visibleSphere(d,a->radius))continue;
 vec3_t angles={-a->angles[0],a->angles[1],-a->angles[2]},f,r,u;
 AngleVectors(angles,f,r,u);
 float mat[]={f[0],f[1],f[2],0,-r[0],-r[1],-r[2],0,u[0],u[1],u[2],0,a->pos[0],a->pos[1],a->pos[2],1};
 DisplayPose pose={0};float glow=flashAmount(a->pos);shade(&pose,a->pos,-1,glow);
 modelLight18[0]=pose.rgb[0]+glow;modelLight18[1]=pose.rgb[1]+glow*.72f;modelLight18[2]=pose.rgb[2]+glow*.35f;
 spec23=dist<560*560;
 if(spec23){
  vec3_t key={.36f,-.48f,.8f};
  VectorSet(localEye23,-DotProduct(d,f),DotProduct(d,r),-DotProduct(d,u));
  VectorSet(wrap23,DotProduct(key,f),-DotProduct(key,r),DotProduct(key,u));
 }
 glPushMatrix();glMultMatrixf(mat);
 int shot=0;
 for(int j=1;j<4;j++)if(fx11[j].life&&fx11[j].kind==VFX_MUZZLE&&fx11[j].shooter21==a->id)shot=1;
 unsigned start013=now013(),base041=buildTime013;int old041=skinCount;
 extern int corpse037;corpse037=caster018[a->id]==2;
 spawnPlayer021=arena18&&a->id<=ARENA_SLOTS;
 int fog048=modelFog048(a->pos,along);
 if(!shot)liveModel(a->inst,gameTime);
 else{
  extern int liveShot21(void*,float,float*);
  vec3_t local;
  if(liveShot21(a->inst,gameTime,local)){
   for(int j=1;j<4;j++){
    Effect11*e=fx11+j;
    if(!e->life||e->kind!=VFX_MUZZLE||e->shooter21!=a->id)continue;
    for(int k=0;k<3;k++)e->p[k]=a->pos[k]+local[0]*f[k]-local[1]*r[k]+local[2]*u[k];
#ifdef GLTEST
    Com_Printf("BIND21 actor=%d gun=%d xyz=%.2f %.2f %.2f\n",a->id,e->value,e->p[0],e->p[1],e->p[2]);
#endif
   }
  }
 }
 if(fog048)glDisable(GL_FOG);
 spawnPlayer021=0;corpse037=0;
#ifdef GLTEST
 if(getenv("BODY032")&&caster018[a->id])Com_Printf("BODY032 %.3f %d %d %d\n",gameTime,a->id,casterOn032(a->inst),bodyVisible032());
#endif
 unsigned end041=now013();
 pose018(a,mat);
 unsigned cost013=now013()-start013;
 render013.model+=cost013;render013.count++;
 if(cost013>render013.peak){render013.peak=cost013;render013.id=a->id;
  render013.mesh041=buildTime013-base041;
  render013.submit041=end041-start013-render013.mesh041;
  render013.shadow041=cost013-(end041-start013);
  render013.uploads041=skinCount-old041;}
 glPopMatrix();spec23=0;
 }
 glDisable(GL_ALPHA_TEST);end018();
}
int room35(void){return skinCount<512&&skinBytes15<8u*1024*1024;}
