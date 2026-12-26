// SPDX-License-Identifier: GPL-2.0-or-later
// Bound the cost even when several shotgun pellets arrive in a single tick.
static GLuint glow11,blood11;
#include "sprites13.h"
static int lightFaces11;
static void load14(void);
static void prepareFX(void){
 if(!markTex)initFX();
 if(glow11)return;
 uint32_t soft[4096],stain[4096];unsigned rng=17;
 for(int i=0;i<4096;i++){
  float x=((i%64)-31.5f)/31,y=(i/64-31.5f)/31,d=x*x+y*y;
  float r=fmaxf(0,1-d);unsigned a=(unsigned)(255*r*r*r);
  soft[i]=0xffffffu|(a<<24);
  rng=rng*1664525+1013904223;
  float noise=(rng>>24)/255.f;
  float rim=.34f+.105f*sinf(x*17+y*4)+.06f*cosf(y*32+x*7)+noise*.18f;
  unsigned alpha=d<rim?185+((rng>>16)&63):d<.94f&&noise>.93f?168:0;
  stain[i]=0x00080986u|(alpha<<24);
 }
 loadSprites13();load14();pinned012=textures13;glow11=upload(64,64,soft,0);blood11=upload(64,64,stain,0);
}
static float flashAmount(const float*p){
 float add=0;
 for(int i=0;i<4;i++){
  const Effect11*e=fx11+i;if(!e->life)continue;
  vec3_t d;VectorSubtract(p,e->p,d);float r=radius13(e);
  float d2=DotProduct(d,d);if(d2<r*r)add+=(1-sqrtf(d2)/r)*light13(e);
 }
 return fminf(.68f,add*.49f);
}
static void axes11(const float*n,float*r,float*u){
 vec3_t axis={0,0,1};if(fabsf(n[2])>.9f){axis[0]=1;axis[2]=0;}
 CrossProduct(n,axis,r);VectorNormalize(r);CrossProduct(n,r,u);
}
// Project a radial falloff onto the actual visible BSP faces, depth-tested.
typedef struct {float p[3],uv[2],rgba[4];} LightV;
static void illuminate(const Effect11*e){
 static LightV out[3072];int count=0;
 float radius=radius13(e);
 int leaves[128],top;vec3_t lo,hi;
 for(int i=0;i<3;i++){lo[i]=e->p[i]-radius;hi[i]=e->p[i]+radius;}
 int num=CM_BoxLeafnums(lo,hi,leaves,128,&top);
 dleaf46_t*ls=PTR(8);unsigned short*refs=PTR(9);
 int used[256],nused=0;
 for(int i=0;i<num&&nused<256;i++){
  dleaf46_t*l=ls+leaves[i];
  for(int j=0;j<l->numleaffaces&&nused<256;j++){
   int id=refs[l->firstleafface+j];
   if(seen[id]!=1||faces[id].num<3)continue;
   seen[id]=2;used[nused++]=id;
   dface46_t*f=(dface46_t*)PTR(6)+id;dplane_t*pl=(dplane_t*)PTR(1)+f->planenum;
   float d=(DotProduct(pl->normal,e->p)-pl->dist)*(f->side?-1:1);
   if(d<=.5f||d>=radius||count+3*(f->numedges-2)>3072)continue;
   vec3_t r,u;axes11(pl->normal,r,u);
   float a=(1-d/radius)*light13(e)*(e->kind==VFX_BLAST?.86f:.52f);
   float minU=10,minV=10,maxU=-10,maxV=-10;LightV poly[96];if(f->numedges>96)continue;
   for(int k=0;k<f->numedges;k++){
    int edge=((int*)PTR(12))[f->firstedge+k];
    float*p=((dvertex_t*)PTR(2))[((dedge_t*)PTR(11))[abs(edge)].v[edge<0]].point;
    vec3_t delta;VectorSubtract(p,e->p,delta);
    VectorMA(p,f->side?-.08f:.08f,pl->normal,poly[k].p);
    poly[k].uv[0]=.5f+DotProduct(delta,r)/radius*.5f;
    poly[k].uv[1]=.5f+DotProduct(delta,u)/radius*.5f;
    minU=fminf(minU,poly[k].uv[0]);maxU=fmaxf(maxU,poly[k].uv[0]);
    minV=fminf(minV,poly[k].uv[1]);maxV=fmaxf(maxV,poly[k].uv[1]);
    poly[k].rgba[0]=.93f;poly[k].rgba[1]=.53f;poly[k].rgba[2]=.19f;poly[k].rgba[3]=a;
    if(e->kind==VFX_BLAST&&e->value==-411){
     poly[k].rgba[0]=.5f;poly[k].rgba[1]=.5f;poly[k].rgba[2]=.625f;
    }
    if(e->kind==VFX_FLASH18)for(int ch=0;ch<3;ch++)poly[k].rgba[ch]=.902f;
   }
   if(minU>1||maxU<0||minV>1||maxV<0)continue;
   for(int k=2;k<f->numedges;k++){out[count++]=poly[0];out[count++]=poly[k-1];out[count++]=poly[k];}
  }
 }
 for(int j=0;j<nused;j++)seen[used[j]]=1;
 if(!count)return;
 lightFaces11+=count/3;
 glBindTexture(GL_TEXTURE_2D,glow11);
 glVertexPointer(3,GL_FLOAT,sizeof(LightV),out[0].p);
 glTexCoordPointer(2,GL_FLOAT,sizeof(LightV),out[0].uv);
 glEnableClientState(GL_COLOR_ARRAY);glColorPointer(4,GL_FLOAT,sizeof(LightV),out[0].rgba);
 glDrawArrays(GL_TRIANGLES,0,count);glDisableClientState(GL_COLOR_ARRAY);
}
// Match the hit plane and refresh the atlas sample on lighting changes, including vertical walls.
static void decalLight13(Effect11 *e,const float *pos,float a){
 if(e->lit!=revision32){
  e->lit=revision32;e->rgb[0]=e->rgb[1]=e->rgb[2]=.55f;
  int leaf=CM_PointLeafnum(pos),found=0;
  if(leaf>=0&&leaf<COUNT(8,dleaf46_t)){
   dleaf46_t *l=(dleaf46_t*)PTR(8)+leaf;
   for(int j=0;j<l->numleaffaces;j++){
    int id=((unsigned short*)PTR(9))[l->firstleafface+j];
    dface46_t *f=(dface46_t*)PTR(6)+id;
    dplane_t *pl=(dplane_t*)PTR(1)+f->planenum;
    if(fabsf(DotProduct(e->p,pl->normal)-pl->dist)>1||fabsf(DotProduct(e->dir,pl->normal))<.96f)continue;
    int w=f->lm_width,h=f->lm_height;
    if(w<=0||h<=0||f->lightofs<0||f->lightofs>map->lumps[7].filelen-3*w*h||f->texinfo<0||f->texinfo>=COUNT(5,texinfo_t))continue;
    texinfo_t *tex=(texinfo_t*)PTR(5)+f->texinfo;int uv[2];
    if(tex->flags&SOFSURF_FOGBOUNDARY)continue;
    for(int k=0;k<2;k++)uv[k]=(int)floorf(.5f+(DotProduct(e->p,tex->vecs[k])+tex->vecs[k][3]-f->lm_mins[k])/(16.f*(f->lm_scale[k]?f->lm_scale[k]:1)));
    if((unsigned)uv[0]>=w||(unsigned)uv[1]>=h)continue;
    byte *p=(byte*)PTR(7)+f->lightofs+3*(uv[0]+uv[1]*w);
    for(int k=0;k<3;k++)e->rgb[k]=fminf(1,.17f+2*channel32(f,p+k)/255.f);
    found=1;break;
   }
  }
  if(!found)lightBelow(0,pos[0],pos[1],pos[2]+4,pos[2]-256,e->rgb,96);
 }
 float f=flashAmount(pos);
 glColor4f(fminf(1,e->rgb[0]+f),fminf(1,e->rgb[1]+.72f*f),fminf(1,e->rgb[2]+.35f*f),a);
}
// Quads within a spray share a texture, lighting and blend state.
static void sprayAxes28(float centers[][3],float *sizes,int count,GLuint texture,const float*right28,const float*up28){
 float verts[9*6][5];int order[]={0,1,2,2,1,3};
 for(int j=0;j<count;j++)for(int k=0;k<6;k++){
  int q=order[k];float *v=verts[j*6+k];
  for(int axis=0;axis<3;axis++)
   v[axis]=centers[j][axis]+sizes[j]*((q&1?1:-1)*right28[axis]+(q&2?1:-1)*up28[axis]);
  v[3]=q&1;v[4]=q>>1;
 }
 glBindTexture(GL_TEXTURE_2D,texture);
 glVertexPointer(3,GL_FLOAT,20,verts);glTexCoordPointer(2,GL_FLOAT,20,verts[0]+3);
 glDrawArrays(GL_TRIANGLES,0,6*count);
}
static void sprayBatch13(float centers[][3],float*sizes,int count,GLuint texture){
 sprayAxes28(centers,sizes,count,texture,rightVec,upVec);
}
#include "draw14.h"
#include "soft30.h"
#include "draw16.h"
#include "draw38.h"
#include "draw27.h"
#include "frees33.h"
static void combatFX(void){
 step013(2);
 prepareFX();lightFaces11=0;budget18=36;parts18=0;
 glEnable(GL_BLEND);glDepthMask(GL_FALSE);glBlendFunc(GL_SRC_ALPHA,GL_ONE);
 shells27();glBlendFunc(GL_SRC_ALPHA,GL_ONE);drawTrails27();
 int lights=0;
 for(int i=0;i<4;i++){
  Effect11*e=fx11+i;if(!e->life)continue;
  vec3_t d;VectorSubtract(e->p,eye,d);
  if(!visibleSphere(d,230))continue;
  if(light13(e)>0&&lights<2&&DotProduct(d,d)<620*620){illuminate(e);lights++;}
  if(e->kind==VFX_FLASH18){
   float t=(e->duration-e->life)*.001f;
   glColor4f(.98f,.98f,.98f,.98f);
   float r=halo30(e->p,fmaxf(0,180-320*t));vec3_t x={1,0,0},y={0,1,0};
   patchQuad(e->p,rightVec,upVec,r,glow11);patchQuad(e->p,x,y,r,glow11);
   for(int j=0;j<15&&t<.5f;j++){
    float z=(j-7)/7.5f,xy=sqrtf(1-z*z),phi=j*2.399963f;
    vec3_t dir={xy*cosf(phi),xy*sinf(phi),z},p;
    VectorMA(e->p,t*200,dir,p);patchQuad(p,rightVec,upVec,16-32*t,glow11);
   }
   continue;
  }
  if(e->kind==VFX_BLAST&&e->value<=-371){
   float t=(e->duration-e->life)*.001f;
   if(e->value==-373){
    glColor4f(.57f,.39f,.39f,1-.523f*t);patchQuad(e->p,rightVec,upVec,10+600*t,boom37?boom37:glow11);
   }else{
    if(e->value==-371)glColor4f(.57f,.69f,.92f,1-2*t);else glColor4f(.88f,.88f,.88f,1-2*t);
    patchQuad(e->p,rightVec,upVec,20-40*t,glow11);
   }
   continue;
  }
  if(e->kind==VFX_BLAST&&e->value>=256){
   float scale=(e->value&255)*.01f,t=(e->duration-e->life)*.001f;
   unsigned seed=e->seed27;
   if(t<.3f){glColor4f(.98f,.98f,.98f,(100-333*t)/255);patchQuad(e->p,rightVec,upVec,(30-33.33f*t)*scale,glow11);}
   vec3_t p[8];float sizes[8];
   for(int j=0;j<8;j++){
    sizes[j]=(20-33.33f*t)*scale;
    for(int k=0;k<3;k++)p[j][k]=e->p[k]+(100*rand14(&seed)-50)*scale*t;
   }
   glColor4f(.98f,.98f,.98f,(150-300*t)/255);sprayBatch13(p,sizes,8,explode37?explode37:glow11);continue;
  }
  // The EFT supplies the visible explosion. Keep only the local light here.
  if(e->kind==VFX_PLAYER||(e->kind==VFX_BLAST&&e->value==-28))continue;
  if(e->kind==VFX_MUZZLE){if(!e->shown)eject27(e);muzzleDraw13(e,e->p,rightVec,upVec,1);continue;}
  float a=(float)e->life/e->duration;
  glColor4f(1,.84f,.53f,a);patchQuad(e->p,rightVec,upVec,e->kind==VFX_BLAST?45:11,flashTex);
  patchQuad(e->p,rightVec,upVec,e->kind==VFX_BLAST?62:20,glow11);
 }
 glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
 for(int i=4;i<FX_CAP;i++){
  Effect11*e=fx11+i;if(!e->life)continue;
  vec3_t d;VectorSubtract(e->p,eye,d);
  if(!visibleSphere(d,45)||DotProduct(d,d)>1200*1200)continue;
  float a=(float)e->life/e->duration;
  if(e->kind==VFX_FLESH){
   float t=(e->duration-e->life)*.001f;
   vec3_t centers[9];float sizes[9];
   if(!e->lit){
    e->lit=1;e->rgb[0]=e->rgb[1]=e->rgb[2]=.6f;
    lightBelow(0,e->p[0],e->p[1],e->p[2]+8,e->p[2]-256,e->rgb,96);
   }
   float flash=flashAmount(e->p);
   if(cloud13.tex){
    for(int j=0;j<2;j++){
     vec3_t q;VectorMA(e->p,-(2+t*(18+j*8)),e->dir,q);
     VectorMA(q,(j-.5f)*t*15,rightVec,q);q[2]=e->p[2]-t*(12+6*j)-100*t*t;
     VectorCopy(q,centers[j]);sizes[j]=fminf(9,.48f*(cloud13.size*a+cloud13.end*(1-a)));
    }
    glColor4f(cloud13.rgba[0]*fminf(1,e->rgb[0]+flash),0,0,.55f*a*a*cloud13.rgba[3]);
    sprayBatch13(centers,sizes,2,cloud13.tex);
   }
   if(t>.36f)continue;
   glColor4f(fminf(1,e->rgb[0]+flash),e->rgb[1],e->rgb[2],a);
   for(int j=0;j<9;j++){
    vec3_t p;VectorMA(e->p,-(4+t*(48+7*j)),e->dir,p);
    VectorMA(p,t*(j*37%113-56),rightVec,p);
    p[2]=e->p[2]-t*(j*71%57+9)-310*t*t;
    VectorCopy(p,centers[j]);sizes[j]=1.2f+(j%3)*.7f;
   }
   sprayBatch13(centers,sizes,9,drop13?drop13:blood11);
  }else{
   vec3_t r,u,pos;axes11(e->dir,r,u);VectorMA(e->p,.26f,e->dir,pos);
   decalLight13(e,pos,fminf(1,e->life*.002f));
   if(e->kind==VFX_IMPACT&&e->value==384){
    GLuint tex=sprite13("textures/sprites/slash");
    if(tex)patchQuad(pos,r,u,1.2f,tex);
    continue;
   }
   if(e->kind==27){
    GLuint tex=sprite13(e->value==15?"textures/sprites/scorch":e->value==28?"textures/sprites/pipeleft":"textures/sprites/puddle");
    float size=e->value==15?(e->shown>0?e->shown:6):2;
    if(e->value==53){
     float t=fminf(1,(e->duration-e->life)/3000.f);
     size+=23*(1-(1-t)*(1-t));
     glColor4f(.67f*e->rgb[0],.75f*e->rgb[1],.98f*e->rgb[2],.78f*fminf(1,e->life*.002f));
    }
    if(tex)patchQuad(pos,r,u,size,tex);
    continue;
   }
   patchQuad(pos,r,u,e->kind==VFX_SPLAT?9:2.1f,e->kind==VFX_SPLAT?(drop13?drop13:blood11):markTex);
   if(e->kind==VFX_IMPACT&&e->duration-e->life<75){
    glColor4f(1,.73f,.4f,.68f);glBlendFunc(GL_SRC_ALPHA,GL_ONE);
    if(streak13)patchQuad(pos,rightVec,upVec,1.15f,streak13);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
   }
  }
 }
 step013(3);props14();draw38();step013(4);drawEffects16();
 drawBursts34();step013(5);
 glColor4f(1,1,1,1);glDepthMask(GL_TRUE);glDisable(GL_BLEND);
}
