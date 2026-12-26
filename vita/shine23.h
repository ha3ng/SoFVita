// SPDX-License-Identifier: GPL-2.0-or-later
// M32 environment layers. Mapping follows openMERC gl3_detail.c (SPEC-410).
typedef struct {char name[128];GLuint tex;int head,detail;} Env23;
static Env23 env23[64];static int maps23;
typedef struct {vec3_t p;float uv[2],rgba[4];} Card23;
typedef struct {int first,num,next;GLuint tex;float depth;int glass;float opacity31;} Pane23;
static Card23 card23[4096],tri23[4096];
static Pane23 pane23[512];
static int used23,num23,glass23[512],nglass23;
#include "liquid049.h"
static int loadEnv23(const char*name){
 if(!name||!*name)return 0;
 for(int i=1;i<=maps23;i++)if(!strcasecmp(name,env23[i].name))return env23[i].tex?i:0;
 if(maps23>=63)return 0;
 Env23*e=&env23[++maps23];snprintf(e->name,sizeof e->name,"%s",name);
 char file[160];snprintf(file,sizeof file,"textures/%s.m32",name);
 void*raw=NULL;int len=FS_LoadFile(file,&raw);
 if(len>=892){
  int*h=raw,w=h[129],ht=h[145],ofs=h[161];
  e->detail=!(h[0x378/4]&8);
  if(w>0&&ht>0&&w<=512&&ht<=512&&ofs>=892&&ofs<=len-w*ht*4){
   byte*pix=(byte*)raw+ofs;
   if(e->detail)for(int k=0;k<w*ht;k++){
    byte*p=pix+4*k;p[1]=p[2]=p[0];p[3]=255;
   }
   e->tex=upload(w,ht,pix,1);
  }
 }
 free(raw);return e->tex?maps23:0;
}
static void resetEnv23(void){
 for(int i=1;i<=maps23;i++)if(env23[i].tex)glDeleteTextures(1,&env23[i].tex);
 memset(env23,0,sizeof env23);maps23=0;
}
static int details012;
static void beginEnv23(void){
 details012=0;
 nopaque049=0;num23=used23=nglass23=0;
 for(int i=1;i<=maps23;i++)env23[i].head=-1;
}
static void xform23(float*p,const float*f,const float*r,const float*u){
 vec3_t a;VectorCopy(p,a);
 for(int k=0;k<3;k++)p[k]=a[0]*f[k]-a[1]*r[k]+a[2]*u[k];
}
static inline void unit25(vec3_t v){
 float sq=DotProduct(v,v);
 if(sq>0){float inv=1.f/sqrtf(sq);VectorScale(v,inv,v);}
}
static void queueEnv23(int id,Batch*b,const Brush*ent,const float*f,const float*r,const float*u){
 if(num23>=512)return;
 if(!postEnabled&&b->env&&env23[b->env].detail&&!(faces[id].flags31&SURF_ALPHA_SOF))return;
 FaceInfo*q=faces+id;
 if(used23+q->num>4096)return;
 dface46_t*face=(dface46_t*)PTR(6)+id;
 texinfo_t*t=(texinfo_t*)PTR(5)+face->texinfo;
 dplane_t*pl=(dplane_t*)PTR(1)+face->planenum;
 vec3_t n;VectorScale(pl->normal,face->side?-1.f:1.f,n);
 if(ent&&f)xform23(n,f,r,u);
 vec3_t U={n[1],-n[0],0},V;
 int sphere=(t->flags&0x20000)||DotProduct(U,U)<.1f;
 
 int glass31=!!(t->flags&SURF_ALPHA_SOF);
 int detail=b->env&&env23[b->env].detail;
 if(detail&&!glass31&&(!postEnabled||b->cutout||details012>=160||used23>=2048))return;
 int near=0;float depth=1e30f;
 vec3_t base,mid;
 if(glass31&&ent){center049(ent,mid);light049(mid,base);}
 Card23*card=card23+used23;
 for(int j=0;j<q->num;j++){
  int edge=((int*)PTR(12))[face->firstedge+j];
  float*p=((dvertex_t*)PTR(2))[((dedge_t*)PTR(11))[abs(edge)].v[edge<0]].point;
  Card23*c=card+j;VectorCopy(p,c->p);
  if(ent&&f){xform23(c->p,f,r,u);VectorAdd(c->p,ent->p,c->p);}
  vec3_t d;VectorSubtract(c->p,eye,d);float z=DotProduct(d,forward);depth=fminf(depth,DotProduct(d,d));
  if(z<250)near=1;
  if(detail&&!glass31)for(int k=0;k<2;k++){
   float uv=(DotProduct(p,t->vecs[k])+t->vecs[k][3])/(k?b->im.h:b->im.w);
   if(t->flags&SURF_FLOWING)uv-=(short)(k?t->value:t->value>>16)*gameTime*.01f;
   c->uv[k]=uv*b->im.detail[k]+b->im.detail[k+2];
  }
  if(glass31||(t->flags&SURF_WARP))water31(c->p,c->uv,p,t,b->im.w,b->im.h);
  if(glass31)tint049(c,p,t->flags,ent?base:NULL);
 }
 if(t->flags&0x400)near=0;
 if(!near&&!glass31)return;
 if(glass31){
  GLuint variant=damage36(face->texinfo);
  pane23[num23]=(Pane23){used23,q->num,-1,variant?variant:frameTex31(b,ent?ent->frame31:(int)(gameTime*2)),depth,1,1.f};
  if(!ent&&ranges049&&ranges049[id].end)pane23[num23].first=-1-id;
  glass23[nglass23++]=num23++;used23+=q->num;
  if(detail||!near||!b->env||num23>=512||used23+q->num>4096)return;
  memcpy(card23+used23,card,q->num*sizeof *card);card=card23+used23;
 }
 if(detail)details012++;
 if(!sphere){unit25(U);CrossProduct(U,n,V);}
 for(int j=0;!detail&&j<q->num;j++){
  Card23*c=card+j;vec3_t d,ref;VectorSubtract(c->p,eye,d);unit25(d);
  float k=-2*DotProduct(d,n);
  for(int ax=0;ax<3;ax++)ref[ax]=d[ax]+k*n[ax];
  if(sphere){
   float x=DotProduct(ref,rightVec),y=DotProduct(ref,upVec),z=1-DotProduct(ref,forward);
   float m=fmaxf(.0001f,2*sqrtf(x*x+y*y+z*z));c->uv[0]=.5f+x/m;c->uv[1]=.5f+y/m;
  }else{c->uv[0]=.5f+.5f*DotProduct(ref,U);c->uv[1]=.5f+.5f*DotProduct(ref,V);}
 }
 Env23*layer=env23+b->env;
 pane23[num23]=(Pane23){used23,q->num,layer->head,layer->tex,0,glass31};layer->head=num23++;used23+=q->num;
#ifdef GLTEST
 if(getenv("TEX23"))Com_Printf("ENV23 %.32s %s sphere=%d glass=%d uv=%.4f %.4f\n",t->texture,layer->name,!!sphere,glass31,card->uv[0],card->uv[1]);
#endif
}
static void send23(GLuint tex,int count){
 glBindTexture(GL_TEXTURE_2D,tex);
 glVertexPointer(3,GL_FLOAT,sizeof(Card23),tri23[0].p);glTexCoordPointer(2,GL_FLOAT,sizeof(Card23),tri23[0].uv);
 glDrawArrays(GL_TRIANGLES,0,count);gpuDraws++;gpuTris+=count/3;
}
static int sortGlass23(const void*a,const void*b){
 float d=pane23[*(const int*)b].depth-pane23[*(const int*)a].depth;return (d>0)-(d<0);
}
static int append25(const Pane23*p,int count){
 if(p->first<0)return stream049(-1-p->first,p->tex,count);
 const Card23*c=card23+p->first;
 for(int k=2;k<p->num;k++){
  if(count+3>4096){send23(p->tex,count);count=0;}
  tri23[count++]=c[0];tri23[count++]=c[k-1];tri23[count++]=c[k];
 }
 return count;
}
static void layers23(int glass){
 if(!num23||(glass&&!nglass23))return;
#ifdef GLTEST
 if(getenv("NOENV23")&&!glass)return;
#endif
 glDisable(GL_ALPHA_TEST);glEnable(GL_BLEND);glDepthMask(GL_FALSE);
 glColor4f(1,1,1,1);
 if(glass){
  glEnable(GL_ALPHA_TEST);glAlphaFunc(GL_GREATER,.05f);
  colors049();qsort(glass23,nglass23,sizeof(int),sortGlass23);
  glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
  // Merge adjacent equal textures only, preserving back-to-front order.
  for(int i=0;i<nglass23;){
   float opacity=pane23[glass23[i]].opacity31;glColor4f(1,1,1,opacity);
   GLuint tex=pane23[glass23[i]].tex;int count=0;
   do{count=append25(pane23+glass23[i++],count);}
   while(i<nglass23&&pane23[glass23[i]].tex==tex&&pane23[glass23[i]].opacity31==opacity);
   send23(tex,count);
  }
  glDisableClientState(GL_COLOR_ARRAY);glDisable(GL_ALPHA_TEST);
 }else{glEnable(GL_POLYGON_OFFSET_FILL);glPolygonOffset(-1,-1);}
 glColor4f(1,1,1,1);glBlendFunc(GL_DST_COLOR,GL_SRC_COLOR);
 for(int i=1;i<=maps23;i++){
  int count=0;
  for(int j=env23[i].head;j>=0;j=pane23[j].next){
   Pane23*p=pane23+j;if(p->glass!=glass)continue;
   count=append25(p,count);
  }
  if(count)send23(env23[i].tex,count);
 }
 if(!glass)glDisable(GL_POLYGON_OFFSET_FILL);
 glDepthMask(GL_TRUE);glDisable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
}
