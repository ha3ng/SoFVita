// SPDX-License-Identifier: GPL-2.0-or-later
// Fixed function OpenGL 1.x via vitaGL. The host test uses a CGL framebuffer.
#ifdef VITA
#include <vitaGL.h>
#include <psp2/io/stat.h>
#else
#define GL_SILENCE_DEPRECATION
#include <OpenGL/OpenGL.h>
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>
#endif
#define ATLAS 1024
typedef struct { float pos[3], uv[2], lm[2]; } Vertex;
typedef struct { int batch,first,num,flags31;unsigned short x31,y31;vec3_t center,half; } FaceInfo;
typedef struct {
 Image im;
 GLuint texture;
 int env,cutout,base,capacity,used,count,indexBase;
 int length31,rate31,needed31,dynamic31,chain31[32],*info31;
 Vertex*moving31;
} Batch;
static FaceInfo *faces;
static Batch *batches;
static int batchCount,atlas31;
static GLuint lightTex,worldBuffer,overlay;
static GLushort *indices;
static int gpu,fastMode;
static int *visibleLeaves,leafCount,lastCluster=-999;
static int badgeFPS=-1;
static int gpuDraws,gpuTris;
static GLuint upload(int w,int h,const void *data,int repeat){
 GLuint id;
 glGenTextures(1,&id);glBindTexture(GL_TEXTURE_2D,id);
 glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,w,h,0,GL_RGBA,GL_UNSIGNED_BYTE,data);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,repeat?GL_REPEAT:GL_CLAMP_TO_EDGE);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,repeat?GL_REPEAT:GL_CLAMP_TO_EDGE);
 return id;
}
#include "light32.h"
#include "sky31.h"
#include "terrain045.h"
#include "cull25.h"
#include "surface31.h"
#include "damage36.h"
#include "shine23.h"
#include "fog048.h"
static int lightOrder(const void *a,const void *b){
 dface46_t *fs=PTR(6);
 int ac=styledFace32(fs+*(const int*)a),bc=styledFace32(fs+*(const int*)b);
 if(ac!=bc)return bc-ac;
 return (int)fs[*(const int*)b].lm_height-(int)fs[*(const int*)a].lm_height;
}
static void buildMesh(void){
 resetEnv23();updateLight32(1);
 int n=COUNT(6,dface46_t),m=COUNT(5,texinfo_t);
 dface46_t *fs=PTR(6);texinfo_t *ts=PTR(5);
 int *order=malloc(n*sizeof(int)), *material=malloc(m*sizeof(int));
 faces=calloc(n,sizeof *faces);batches=calloc(m,sizeof *batches);
 if(!faces||!batches||!order||!material)Com_Error(1,"Mesh memory");
 for(int i=0;i<m;i++){
  int owner=images[i].owner012;
  int j=owner<i?material[owner]:batchCount;
  if(j==batchCount){
   Batch*b=batches+batchCount++;b->im=images[i];
   if(b->im.data&&names23)b->env=loadEnv23(names23[i]);
  }
  material[i]=j;
 }
 for(int i=0;i<n;i++){
  order[i]=i;
  dface46_t *f=fs+i;
  if(f->texinfo<0||f->texinfo>=m||f->numedges<3||f->numedges>96)continue;
  faces[i].flags31=ts[f->texinfo].flags;
  if(faces[i].flags31&HIDDEN_MESH047)continue;
  int k=material[f->texinfo];
  #ifdef GLTEST
 if(getenv("TEX23"))Com_Printf("TEX23 %d %.32s flags=%x\n",k,ts[f->texinfo].texture,ts[f->texinfo].flags);
#endif
  faces[i].batch=k;faces[i].num=f->numedges;
  batches[k].capacity+=f->numedges;
  Batch*b=batches+k;
  if(ts[f->texinfo].flags&(SURF_WARP|SURF_FLOWING))b->dynamic31=1;
  if(!b->length31&&ts[f->texinfo].nexttexinfo>0){
   int a=f->texinfo;
   b->rate31=(ts[a].flags&0x1000)?b->im.rate31:0;
   do{
    int idx=material[a];b->chain31[b->length31++]=idx;batches[idx].needed31=1;
    a=ts[a].nexttexinfo;
   }while(a>0&&a<m&&a!=f->texinfo&&b->length31<32&&images[a].data);
  }
 }
 int total=0;
 for(int j=0;j<batchCount;j++){
  Batch *b=batches+j;
  if(!b->capacity&&!b->needed31)continue;
  if(b->dynamic31){
   b->moving31=malloc(2*b->capacity*sizeof(Vertex));
   b->info31=malloc(b->capacity*sizeof(int));
   if(!b->moving31||!b->info31)Com_Error(1,"Liquid memory");
  }
  if(b->capacity>65535)Com_Error(1,"Index range");
  b->base=total;b->indexBase=total*3;total+=b->capacity;
  static uint32_t grey=0xff707070;
  if(!b->im.data)b->im=(Image){&grey,1,1};
  for(int t=0;t<b->im.w*b->im.h;t++)
   if((b->im.data[t]>>24)!=255){b->cutout=1;break;}
  b->texture=upload(b->im.w,b->im.h,b->im.data,1);
 }
 free(names23);names23=NULL;free(material);initFog048();initWater049();
 Vertex *v=calloc(total,sizeof(Vertex));
 qsort(order,n,sizeof(int),lightOrder);
 int atlasHeight=ATLAS,px=0,py=1,ph=0;
 for(int a=0;a<n;a++){
  int id=order[a];if(!faces[id].num)continue;
  dface46_t *f=fs+id;int w=f->lm_width,h=f->lm_height;
  if(!w||!h||f->lightofs<0||f->lightofs>map->lumps[7].filelen-3*w*h)continue;
  if(px+w+2>ATLAS){px=0;py+=ph;ph=0;}
  if(ph<h+2)ph=h+2;
  px+=w+2;
 }
 if(py+ph>ATLAS)atlasHeight*=2;else if(py+ph<=512)atlasHeight=512;
 if(py+ph>atlasHeight)Com_Error(1,"Lightmap overflow");
 uint32_t *atlas=malloc(ATLAS*atlasHeight*4);
 indices=malloc(total*3*sizeof(GLushort));
 if(!atlas||!v||!indices)Com_Error(1,"Vertex memory");
 memset(atlas,255,ATLAS*atlasHeight*4);
 int x=0,y=1,row=0;
 for(int a=0;a<n;a++){
  int id=order[a];FaceInfo *q=faces+id;if(!q->num)continue;
  dface46_t *f=fs+id;texinfo_t *t=ts+f->texinfo;Batch *b=batches+q->batch;
  int w=f->lm_width,h=f->lm_height;
  int litFace=w&&h&&f->lightofs>=0&&f->lightofs<=map->lumps[7].filelen-3*w*h;
  if(litFace){
   if(x+w+2>ATLAS){x=0;y+=row;row=0;}
   if(y+h+2>atlasHeight)Com_Error(1,"Light atlas");
   if(row<h+2)row=h+2;
   // Duplicate a one-pixel border so filtering never leaks adjacent lightmaps.
   if(styled32&&styledFace32(f))styled32[nstyles32++]=id;
   lightRect32(f,atlas+y*ATLAS+x,ATLAS);
  }
  q->first=b->used;q->x31=litFace?x:65535;q->y31=y;
  vec3_t lo={1e9f,1e9f,1e9f},hi={-1e9f,-1e9f,-1e9f};
  for(int j=0;j<q->num;j++){
   int e=((int*)PTR(12))[f->firstedge+j];
   float *p=((dvertex_t*)PTR(2))[((dedge_t*)PTR(11))[abs(e)].v[e<0]].point;
   Vertex *dst=v+b->base+b->used++;
   if(b->info31)b->info31[b->used-1]=f->texinfo;
   memcpy(dst->pos,p,12);
   for(int k=0;k<3;k++){if(p[k]<lo[k])lo[k]=p[k];if(p[k]>hi[k])hi[k]=p[k];}
   for(int k=0;k<2;k++){
    float uv=DotProduct(p,t->vecs[k])+t->vecs[k][3];
    dst->uv[k]=uv/(k?b->im.h:b->im.w);
    float scale=f->lm_scale[k]?f->lm_scale[k]:1;
    float lm=(uv-f->lm_mins[k])/(16*scale);
    dst->lm[k]=litFace?((k?y:x)+1.5f+fmaxf(0,fminf(lm,(k?h:w)-1)))/(k?atlasHeight:ATLAS):0.5f/(k?atlasHeight:ATLAS);
   }
  }
  for(int k=0;k<3;k++){q->center[k]=(lo[k]+hi[k])*.5f;q->half[k]=(hi[k]-lo[k])*.5f;}
  if(litFace)x+=w+2;
 }
 free(order);
 packLight32(atlas);atlas31=atlasHeight;lightTex=upload(ATLAS,atlasHeight,atlas,0);prime045(atlas,atlasHeight);free(atlas);
 glGenBuffers(1,&worldBuffer);
 glBindBuffer(GL_ARRAY_BUFFER,worldBuffer);
 for(int i=0;i<batchCount;i++){
  Batch*b=batches+i;
  if(b->moving31)memcpy(b->moving31,v+b->base,b->capacity*sizeof(Vertex));
 }
 glBufferData(GL_ARRAY_BUFFER,total*sizeof(Vertex),v,GL_STATIC_DRAW);
 glBindBuffer(GL_ARRAY_BUFFER,0);free(v);
 visibleLeaves=malloc(COUNT(8,dleaf46_t)*sizeof(int));
 if(!visibleLeaves)Com_Error(1,"Leaf cache");
 badgeFPS=-1;if(!overlay)overlay=upload(PW19,PH19,NULL,0);
 Com_Printf("GL static mesh: %d vertices, %d textures, atlas rows %d, error %x\n",total,batchCount,y+row,glGetError());
}
static int visibleSphere(const float*d,float radius){
 float z=DotProduct(d,forward);
 if(z+radius<2)return 0;
 float x=480.f/(245.f*zoom),y=272.f/(245.f*zoom);
 return fabsf(DotProduct(d,rightVec))<=z*x+radius*sqrtf(1+x*x)&&
        fabsf(DotProduct(d,upVec))<=z*y+radius*sqrtf(1+y*y);
}
static int transformed(const Brush*b){
 return b->p[0]||b->p[1]||b->p[2]||b->angles[0]||b->angles[1]||b->angles[2];
}
typedef struct {int id,frame;} Custom31;
static Custom31 custom31[512];static int customCount31;
#include "close31.h"
#include "shadow018.h"
static void appendFace(int id,int frame31,const Brush*ent){
 if(seen[id])return;
 seen[id]=1;
   FaceInfo *q=faces+id;if((q->flags31&(SURF_SKY|SOFSURF_FOGBOUNDARY))==SURF_SKY)skyVisible31=1;
   if(!q->num&&!(q->flags31&(SURF_SKY|SOFSURF_FOGBOUNDARY)))return;
   dface46_t *f=(dface46_t*)PTR(6)+id;dplane_t *p=(dplane_t*)PTR(1)+f->planenum;
   float side=DotProduct(eye,p->normal)-p->dist;
   if(f->side?side>0.01f:side< -0.01f)return;
   if(!q->num){fogFace048(id);return;}
   Batch *b=batches+q->batch;
   if(outside25(&world25,q->center,q->half)){seen[id]=3;return;}
   if(volumeCount048){if(ent)fogBrush049(id,ent);else fogFace048(id);}
   if(b->env||(q->flags31&SURF_ALPHA_SOF))queueEnv23(id,b,ent,NULL,NULL,NULL);
   if(q->flags31&SURF_ALPHA_SOF)return;
   if(!ent&&ranges049&&ranges049[id].end&&nopaque049<1024){opaque049[nopaque049++]=id;return;}
   collect018(id,f,p,NULL);
   if(clipNear31(q,f,b,frame31))return;
   if(damage36(f->texinfo)||(b->length31>1&&frameTex31(b,frame31)!=frameTex31(b,(int)(gameTime*2)))){
    if(customCount31<512){custom31[customCount31++]=(Custom31){id,frame31};return;}
   }
   GLushort *out=indices+b->indexBase+b->count;
   for(int k=2;k<q->num;k++){*out++=q->first;*out++=q->first+k-1;*out++=q->first+k;}
   b->count+=3*(q->num-2);
}
static void collectFaces(void){
 nf018=0;
 memset(seen,0,COUNT(6,dface46_t));
 for(int j=0;j<batchCount;j++)batches[j].count=0;
 int leaf048=CM_PointLeafnum(eye);startFog048(leaf048);int cluster=CM_LeafCluster(leaf048);
 dleaf46_t *leaves=PTR(8);unsigned short *refs=PTR(9);
 if(cluster!=lastCluster){
  byte *vis=CM_ClusterPVS(cluster);
  leafCount=0;
  for(int i=0;i<COUNT(8,dleaf46_t);i++){
   int c=leaves[i].cluster;
   if(c>=0&&((vis[c>>3]&(1<<(c&7)))))visibleLeaves[leafCount++]=i;
  }
  lastCluster=cluster;
 }
 float invZoom20=scene.remote?1.f/zoom:1.f;
 float tx20=240.f/245*invZoom20,ty20=136.f/245*invZoom20;
 float rx20=sqrtf(1+tx20*tx20),ry20=sqrtf(1+ty20*ty20);
 for(int i=0;i<leafCount;i++){
  dleaf46_t *l=leaves+visibleLeaves[i];
  float delta[3],r2=0;
  for(int k=0;k<3;k++){
   delta[k]=0.5f*(l->mins[k]+l->maxs[k])-eye[k];
   float extent=0.5f*(l->maxs[k]-l->mins[k]);r2+=extent*extent;
  }
  float r=sqrtf(r2),z=DotProduct(delta,forward);
  if(z+r<2||fabsf(DotProduct(delta,rightVec))>z*tx20+rx20*r||
     fabsf(DotProduct(delta,upVec))>z*ty20+ry20*r)continue;
  for(int j=0;j<l->numleaffaces;j++){
   int id=refs[l->firstleafface+j];
   if(id<((dmodel_t*)PTR(13))->numfaces)appendFace(id,(int)(gameTime*2),NULL);
  }
 }
 // Unmoved submodels use the same vertex space and texture batches as the world.
 for(int n=0;n<scene.doors;n++){
  Brush*ent=scene.brush+n;
  if(transformed(ent)||ent->model>=COUNT(13,dmodel_t))continue;
  dmodel_t*m=(dmodel_t*)PTR(13)+ent->model;
  vec3_t d,size;VectorSubtract(m->maxs,m->mins,size);
  for(int k=0;k<3;k++)d[k]=(m->mins[k]+m->maxs[k])*.5f-eye[k];
  if(!visibleSphere(d,.5f*sqrtf(DotProduct(size,size))))continue;
  for(int j=0;j<m->numfaces;j++)appendFace(m->firstface+j,ent->frame31,ent);
 }
}
// The scene is a complete display frame. Keep its alpha opaque even when
// translucent textures or unblended cutouts write to the color target.
static void clearOpaque30(void){
 glColorMask(GL_TRUE,GL_TRUE,GL_TRUE,GL_TRUE);
 glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
 glColorMask(GL_TRUE,GL_TRUE,GL_TRUE,GL_FALSE);
}
static void gpuWorld(void){
 updateLight32(0);
 vec3_t angles={pitch,yaw,scene.remote?scene.roll20:0};
 float power=shake32();
 if(power>.02f){
  angles[0]+=power*.019f*sinf(gameTime*71);
  angles[1]+=power*.019f*sinf(gameTime*97);
 }
 AngleVectors(angles,forward,rightVec,upVec);
 setup25(&world25,eye,NULL,NULL,NULL);beginEnv23();skyVisible31=customCount31=closeCount31=closeUsed31=0;collectFaces();
 glViewport(0,0,fastMode?720:960,fastMode?408:544);
 glClearColor(.086f,.086f,.086f,1);
 clearOpaque30();
 glEnable(GL_DEPTH_TEST);glDepthFunc(GL_LEQUAL);
 glMatrixMode(GL_PROJECTION);glLoadIdentity();
 glFrustum(-480.0/245/zoom,480.0/245/zoom,-272.0/245/zoom,272.0/245/zoom,2,8192);
 glMatrixMode(GL_MODELVIEW);
 float view[16]={rightVec[0],upVec[0],-forward[0],0,rightVec[1],upVec[1],-forward[1],0,
  rightVec[2],upVec[2],-forward[2],0,-DotProduct(rightVec,eye),-DotProduct(upVec,eye),DotProduct(forward,eye),1};
 glLoadMatrixf(view);
 if(skyVisible31){
  glBindBuffer(GL_ARRAY_BUFFER,0);glDisable(GL_ALPHA_TEST);
  glActiveTexture(GL_TEXTURE0);glClientActiveTexture(GL_TEXTURE0);
  glEnable(GL_TEXTURE_2D);glEnableClientState(GL_VERTEX_ARRAY);glEnableClientState(GL_TEXTURE_COORD_ARRAY);
  sky31();
 }
 drawLand045();
 glEnableClientState(GL_VERTEX_ARRAY);
 glBindBuffer(GL_ARRAY_BUFFER,worldBuffer);
 glActiveTexture(GL_TEXTURE1);glClientActiveTexture(GL_TEXTURE1);
 glEnable(GL_TEXTURE_2D);glBindTexture(GL_TEXTURE_2D,lightTex);
 glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE);
 glEnableClientState(GL_TEXTURE_COORD_ARRAY);
 glActiveTexture(GL_TEXTURE0);glClientActiveTexture(GL_TEXTURE0);
 glEnable(GL_TEXTURE_2D);glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_REPLACE);
 glEnableClientState(GL_TEXTURE_COORD_ARRAY);
 glDisable(GL_ALPHA_TEST);
 gpuDraws=gpuTris=0;
 for(int pass=0;pass<2;pass++){
 if(pass){glEnable(GL_ALPHA_TEST);glAlphaFunc(GL_GREATER,.05f);}
 for(int i=0;i<batchCount;i++){
  Batch *b=batches+i;if(!b->count||b->cutout!=pass)continue;
  uintptr_t off=b->base*sizeof(Vertex);
  if(b->moving31){
   move31(b);glBindBuffer(GL_ARRAY_BUFFER,0);off=(uintptr_t)(b->moving31+b->capacity);
  }
  glBindTexture(GL_TEXTURE_2D,frameTex31(b,(int)(gameTime*2)));
  glVertexPointer(3,GL_FLOAT,sizeof(Vertex),(void*)off);
  glTexCoordPointer(2,GL_FLOAT,sizeof(Vertex),(void*)(off+12));
  glClientActiveTexture(GL_TEXTURE1);
  glTexCoordPointer(2,GL_FLOAT,sizeof(Vertex),(void*)(off+20));
  glClientActiveTexture(GL_TEXTURE0);
  glDrawElements(GL_TRIANGLES,b->count,GL_UNSIGNED_SHORT,indices+b->indexBase);
  if(b->moving31)glBindBuffer(GL_ARRAY_BUFFER,worldBuffer);
  gpuDraws++;gpuTris+=b->count/3;
 }
 }
 nearPass31();
 for(int i=0;i<customCount31;i++){
  FaceInfo*q=faces+custom31[i].id;Batch*b=batches+q->batch;
  if(b->cutout)glEnable(GL_ALPHA_TEST);else glDisable(GL_ALPHA_TEST);
  uintptr_t off=(b->base+q->first)*sizeof(Vertex);
  glBindTexture(GL_TEXTURE_2D,faceTex36(b,custom31[i].frame,((dface46_t*)PTR(6))[custom31[i].id].texinfo));
  glVertexPointer(3,GL_FLOAT,sizeof(Vertex),(void*)off);glTexCoordPointer(2,GL_FLOAT,sizeof(Vertex),(void*)(off+12));
  glClientActiveTexture(GL_TEXTURE1);glTexCoordPointer(2,GL_FLOAT,sizeof(Vertex),(void*)(off+20));glClientActiveTexture(GL_TEXTURE0);
  glDrawArrays(GL_TRIANGLE_FAN,0,q->num);gpuDraws++;
 }
 for(int n=0;n<scene.doors;n++){
  Brush*ent=scene.brush+n;if(!transformed(ent)||ent->model>=COUNT(13,dmodel_t))continue;
  dmodel_t*model=(dmodel_t*)PTR(13)+ent->model;
  vec3_t delta;for(int k=0;k<3;k++)delta[k]=(model->mins[k]+model->maxs[k])*.5f+ent->p[k]-eye[k];
  if(DotProduct(delta,delta)>3000*3000)continue;
  // Test planes in the same local coordinates as the brush vertices.
  vec3_t a20={-ent->angles[0],ent->angles[1],ent->angles[2]},f20,r20,u20,view20;
  AngleVectors(a20,f20,r20,u20);VectorSubtract(eye,ent->p,view20);
  vec3_t local20={DotProduct(view20,f20),-DotProduct(view20,r20),DotProduct(view20,u20)};
  Clip25 clip;setup25(&clip,local20,f20,r20,u20);
  vec3_t center,half;
  for(int k=0;k<3;k++){center[k]=(model->maxs[k]+model->mins[k])*.5f;half[k]=(model->maxs[k]-model->mins[k])*.5f;}
  if(outside25(&clip,center,half))continue;
  glPushMatrix();glTranslatef(ent->p[0],ent->p[1],ent->p[2]);
  glRotatef(ent->angles[1],0,0,1);glRotatef(-ent->angles[0],0,1,0);glRotatef(ent->angles[2],1,0,0);
  for(int j=0;j<model->numfaces;j++){
   FaceInfo*q=faces+model->firstface+j;if(q->num<3||outside25(&clip,q->center,q->half))continue;
   dface46_t *face=(dface46_t*)PTR(6)+model->firstface+j;
   dplane_t *plane=(dplane_t*)PTR(1)+face->planenum;
   float side=DotProduct(local20,plane->normal)-plane->dist;
   if(face->side?side>.01f:side<-.01f)continue;
   Batch*b=batches+q->batch;
   if(volumeCount048)fogBrush049(model->firstface+j,ent);
   if(b->env||(q->flags31&SURF_ALPHA_SOF))queueEnv23(model->firstface+j,b,ent,f20,r20,u20);
   if(q->flags31&SURF_ALPHA_SOF)continue;
   collect018(model->firstface+j,face,plane,ent);
   if(b->cutout)glEnable(GL_ALPHA_TEST);else glDisable(GL_ALPHA_TEST);
#ifdef GLTEST
   if(ent->model==87||ent->model==86)Com_Printf("DOOR20 model=%d face=%d plane=%d side=%d dist=%.1f cutout=%d tex=%d\n",ent->model,j,face->planenum,face->side,plane->dist,b->cutout,q->batch);
#endif
   uintptr_t off=(b->base+q->first)*sizeof(Vertex);
   glBindTexture(GL_TEXTURE_2D,faceTex36(b,ent->frame31,face->texinfo));glVertexPointer(3,GL_FLOAT,sizeof(Vertex),(void*)off);
   glTexCoordPointer(2,GL_FLOAT,sizeof(Vertex),(void*)(off+12));
   glClientActiveTexture(GL_TEXTURE1);glTexCoordPointer(2,GL_FLOAT,sizeof(Vertex),(void*)(off+20));glClientActiveTexture(GL_TEXTURE0);
   glDrawArrays(GL_TRIANGLE_FAN,0,q->num);gpuDraws++;
  }
  glPopMatrix();
 }
 glBindBuffer(GL_ARRAY_BUFFER,0);
 glDisable(GL_ALPHA_TEST);
 glActiveTexture(GL_TEXTURE1);glClientActiveTexture(GL_TEXTURE1);
 glDisableClientState(GL_TEXTURE_COORD_ARRAY);glDisable(GL_TEXTURE_2D);
 glActiveTexture(GL_TEXTURE0);glClientActiveTexture(GL_TEXTURE0);
 drawWater049();layers23(0);drawFog048();glDisable(GL_DEPTH_TEST);
}
static void gpuOverlay(int full,int fps){
 int x=full?0:444,y=full?0:4,w=full?W:36,h=full?H:24;
 static uint32_t badge[72*48];
 static GLuint digits42;
 if(!full&&!digits42)digits42=upload(72,48,NULL,0);
 glViewport(0,0,PW19,PH19);
 glBindTexture(GL_TEXTURE_2D,full?overlay:digits42);
 if(full||fps!=badgeFPS){
 if(!full)for(int i=0;i<2*h;i++)memcpy(badge+i*2*w,panel19+(2*y+i)*PW19+2*x,w*8);
 glTexSubImage2D(GL_TEXTURE_2D,0,0,0,2*w,2*h,GL_RGBA,GL_UNSIGNED_BYTE,full?panel19:badge);
 badgeFPS=full?-1:fps;
 }
 glMatrixMode(GL_PROJECTION);glLoadIdentity();glOrtho(0,W,H,0,-1,1);
 glMatrixMode(GL_MODELVIEW);glLoadIdentity();
 float u=1,t=1;
 float xyz[]={x,y,0,x+w,y,0,x,y+h,0,x+w,y+h,0},uv[]={0,0,u,0,0,t,u,t};
 glEnable(GL_ALPHA_TEST);glAlphaFunc(GL_GREATER,.5f);
 glVertexPointer(3,GL_FLOAT,0,xyz);glTexCoordPointer(2,GL_FLOAT,0,uv);
 glDrawArrays(GL_TRIANGLE_STRIP,0,4);glDisable(GL_ALPHA_TEST);
}
#ifdef VITA
static void initGpu(void){
 SceCtrlData pad={0};sceCtrlPeekBufferPositive(0,&pad,1);

 SceIoStat stat;
 if(sceIoGetstat("ur0:data/libshacccg.suprx",&stat)<0&&sceIoGetstat("ur0:data/external/libshacccg.suprx",&stat)<0){
  Com_Printf("CPU fallback: missing libshacccg.suprx\n");return;
 }
 fastMode=0;
 Com_Printf("Initializing vitaGL %dx%d\n",fastMode?720:960,fastMode?408:544);
 vglInitWithCustomSizes(4<<20,960,544,32<<20,48<<20,0,0,SCE_GXM_MULTISAMPLE_NONE);
 // The SDK package exposes vitaGL's runtime shader compiler state.
 extern GLboolean is_shark_online;
 if(!is_shark_online){Com_Printf("CPU fallback: shader compiler initialization failed\n");return;}
 vglWaitVblankStart(GL_TRUE);
 buildMesh();gpu=1;
}
#endif
