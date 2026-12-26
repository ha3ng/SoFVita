// SPDX-License-Identifier: GPL-2.0-or-later
// Copyright (C) 2026 OpenMerc contributors
// BSP46 volume overlays, adapted from openMERC gl3_fog.c and SPEC-410.
// Boundary faces participate here only, never in depth or collision geometry.
typedef struct {
 int kind;float density,amp,start,range,unused;byte color[4];int flags;
 float speed,wall;byte pad[36];
} Volume048;
typedef struct {int edge,n;} Poly048;
_Static_assert(sizeof(Volume048)==76,"BSP fog volume layout");
typedef struct {
 int planes[5],n,marked;float bottom,top,wave[10];
} Region048;
static Region048 zones048[256];
static int volumeCount048,zoneEye048,queued048,drawn048,fogOverflow048;
typedef struct {int id,zone;const Brush*model;} Entry049;
static Entry049 queue048[1024];
static void fogBrush049(int id,const Brush*ent){
 vec3_t p;center049(ent,p);int leaf=CM_PointLeafnum(p);
 if((unsigned)leaf>=COUNT(8,dleaf46_t))return;
 int zone=((dleaf46_t*)PTR(8))[leaf].volume;
 if((unsigned)zone>=volumeCount048)return;
 if(queued048<1024)queue048[queued048++]=(Entry049){id,zone,ent};else fogOverflow048++;
}
static const float*point048(int j){
 int e=((int*)PTR(12))[j];
 unsigned k=e<0?0u-(unsigned)e:(unsigned)e;
 if(k>=COUNT(11,dedge_t))return NULL;
 unsigned idx=((dedge_t*)PTR(11))[k].v[e<0];
 return idx<COUNT(2,dvertex_t)?((dvertex_t*)PTR(2))[idx].point:NULL;
}
static int validPoly048(const Poly048*p){
 return p->n>=3&&p->n<=64&&p->edge>=0&&(unsigned)p->edge+p->n<=COUNT(12,int);
}
static int validFog048(const dface46_t*f){
 return f->volume>=0&&f->volume<volumeCount048&&f->firstpoly>=0&&f->numpolys&&
  (unsigned)f->firstpoly+f->numpolys<=COUNT(19,Poly048);
}
static void initFog048(void){
 volumeCount048=COUNT(21,Volume048);if(volumeCount048>256)volumeCount048=0;
 memset(zones048,0,sizeof zones048);
 for(int i=0;i<volumeCount048;i++){zones048[i].bottom=1e20f;zones048[i].top=-1e20f;}
 if(!volumeCount048)return;
 for(int i=0;i<COUNT(6,dface46_t);i++){
  const dface46_t*f=(dface46_t*)PTR(6)+i;
  if(f->volume<0||f->volume>=volumeCount048)continue;
  Region048*r=zones048+f->volume;
  if((faces[i].flags31&SOFSURF_FOGBOUNDARY)&&r->n<5&&f->planenum<COUNT(1,dplane_t)){
   int j=0;while(j<r->n&&r->planes[j]!=f->planenum)j++;
   if(j==r->n)r->planes[r->n++]=f->planenum;
  }
  if(!validFog048(f))continue;
  for(int j=0;j<f->numpolys;j++){
   Poly048*p=(Poly048*)PTR(19)+f->firstpoly+j;if(!validPoly048(p))continue;
   for(int k=0;k<p->n;k++){
    const float*v=point048(p->edge+k);if(!v)continue;
    if(v[2]<r->bottom)r->bottom=v[2];if(v[2]>r->top)r->top=v[2];
   }
  }
 }
}
static void startFog048(int leaf){
 queued048=drawn048=fogOverflow048=0;zoneEye048=-1;
 if(!volumeCount048)return;
 if((unsigned)leaf<COUNT(8,dleaf46_t))zoneEye048=((dleaf46_t*)PTR(8))[leaf].volume;
 if(zoneEye048>=volumeCount048)zoneEye048=-1;
 for(int j=0;j<volumeCount048;j++){
  Region048*r=zones048+j;r->marked=0;
  const Volume048*v=(Volume048*)PTR(21)+j;
  if(v->flags&1)for(int i=0;i<10;i++){
   float c=cosf((i*7+j*3)%20+gameTime*(3+((i*11+j)%16))*v->speed)*v->amp;
   r->wave[i]=c*fabsf(c);
  }
 }
}
static void fogFace048(int id){
 const dface46_t*f=(dface46_t*)PTR(6)+id;
 if(!validFog048(f))return;
 if(faces[id].flags31&SOFSURF_FOGBOUNDARY){
  Region048*r=zones048+f->volume;
  for(int i=0;i<r->n;i++)if(r->planes[i]==f->planenum)r->marked|=1<<i;
 }
 if(queued048<1024)queue048[queued048++]=(Entry049){id,f->volume,NULL};else fogOverflow048++;
}
typedef struct {vec3_t p;float rgba[4];} FogVertex048;
static FogVertex048 fogVerts048[1536];
static void flushFog048(int n){
 if(!n)return;
 glVertexPointer(3,GL_FLOAT,sizeof(FogVertex048),fogVerts048);
 glColorPointer(4,GL_FLOAT,sizeof(FogVertex048),fogVerts048[0].rgba);
 glDrawArrays(GL_TRIANGLES,0,n);gpuDraws++;gpuTris+=n/3;drawn048+=n/3;
}
static float distance048(const float*p,int zone){
 vec3_t d;VectorSubtract(p,eye,d);
 float orig=DotProduct(d,d),dist=orig;
 Region048*r=zones048+zone;
 if(zone!=zoneEye048)for(int i=0;i<r->n;i++){
  if(r->marked&(1<<i))continue;
  dplane_t*pl=(dplane_t*)PTR(1)+r->planes[i];
  float a=DotProduct(pl->normal,eye)-pl->dist,b=pl->dist-DotProduct(pl->normal,p);
  if(a*b<0){r->marked|=1<<i;continue;}
  float sum=a*a+b*b;if(sum>0)dist=fminf(dist,orig*b*b/sum);
 }
 return dist;
}
static void drawFog048(void){
 if(!queued048)return;
 glDisable(GL_TEXTURE_2D);glDisableClientState(GL_TEXTURE_COORD_ARRAY);
 glEnableClientState(GL_COLOR_ARRAY);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
 glDepthMask(GL_FALSE);glEnable(GL_POLYGON_OFFSET_FILL);glPolygonOffset(-1,-1);
 const Volume048*vol=PTR(21);
 int used=0,wall=zoneEye048>=0&&vol[zoneEye048].wall?zoneEye048:-1;
 float closest=wall>=0?-1:1e30f;
 for(int i=0;i<queued048;i++){
  Entry049 entry=queue048[i];const Brush*ent=entry.model;
  dface46_t*f=(dface46_t*)PTR(6)+entry.id;Region048*r=zones048+entry.zone;
  const Volume048*v=vol+entry.zone;
  vec3_t fw,rt,up;
  if(ent){vec3_t a={-ent->angles[0],ent->angles[1],ent->angles[2]};AngleVectors(a,fw,rt,up);}
  float max=fminf(255,255*v->density),scale=v->range>0?1/v->range:1;
  float height=r->top-r->bottom;
  if(max<=0&&!v->wall)continue;
  Poly048 inlineFace={f->firstedge,f->numedges};
  for(int j=0;j<(ent?1:f->numpolys);j++){
   const Poly048*p=ent?&inlineFace:(Poly048*)PTR(19)+f->firstpoly+j;
   if(ent?(p->n<3||p->n>96||p->edge<0||(unsigned)p->edge+p->n>COUNT(12,int)):!validPoly048(p))continue;
   FogVertex048 fan[96];int show=0;
   for(int k=0;k<p->n;k++){
    const float*x=point048(p->edge+k);if(!x){show=0;break;}
    vec3_t pos;
    if(ent){VectorCopy(x,pos);xform23(pos,fw,rt,up);VectorAdd(pos,ent->p,pos);x=pos;}
    float d=distance048(x,entry.zone);
    if(!ent&&v->wall&&d<closest){wall=entry.zone;closest=d;}
    if(v->flags&1)d+=r->wave[(int)(fabsf(x[0])+fabsf(x[1])+fabsf(x[2]))%10];
    float a=fminf(max,fmaxf(0,(d-v->start)*scale));
    if((v->flags&2)&&height>0){float t=(r->top-x[2])/height;a*=t*t;}
    if(a>=1)show=1;
    VectorCopy(x,fan[k].p);
    for(int c=0;c<3;c++)fan[k].rgba[c]=v->color[c]/255.f;
    fan[k].rgba[3]=floorf(a)/255.f;
   }
   if(!show)continue;
   if(used+3*(p->n-2)>1536){flushFog048(used);used=0;}
   for(int k=2;k<p->n;k++){
    fogVerts048[used++]=fan[0];fogVerts048[used++]=fan[k-1];fogVerts048[used++]=fan[k];
   }
  }
 }
 flushFog048(used);glDisable(GL_POLYGON_OFFSET_FILL);
 if(wall>=0){
  for(int j=0;j<6;j++){
   int k=(int[]){0,1,2,2,1,3}[j];
   for(int c=0;c<3;c++)fogVerts048[j].p[c]=eye[c]+2000*forward[c]+(k&1?2500:-2500)*rightVec[c]+(k&2?2500:-2500)*upVec[c];
   for(int c=0;c<4;c++)fogVerts048[j].rgba[c]=vol[wall].color[c]/255.f;
  }
  flushFog048(6);
 }
 glDisableClientState(GL_COLOR_ARRAY);glEnableClientState(GL_TEXTURE_COORD_ARRAY);glEnable(GL_TEXTURE_2D);
 glDepthMask(GL_TRUE);glDisable(GL_BLEND);glColor4f(1,1,1,1);
}
// Use the object's local volume to prevent fog color leaking from the
// previously drawn room. A view weapon is drawn after liveActors and excluded.
static int modelFog048(const float*p,float along){
 if(!volumeCount048||!queued048||along<=1)return 0;
 int leaf=CM_PointLeafnum(p);if((unsigned)leaf>=COUNT(8,dleaf46_t))return 0;
 int id=((dleaf46_t*)PTR(8))[leaf].volume;
 if((unsigned)id>=volumeCount048)return 0;
 const Volume048*v=(Volume048*)PTR(21)+id;
 if(v->range<=0||v->density<=0)return 0;
 float d=distance048(p,id);
 if(v->flags&1)d+=zones048[id].wave[(int)(fabsf(p[0])+fabsf(p[1])+fabsf(p[2]))%10];
 float amount=fminf(v->density,(d-v->start)/(255*v->range));
 if(amount<=.01f)return 0;
 GLfloat color[4]={v->color[0]/255.f,v->color[1]/255.f,v->color[2]/255.f,1};
 glFogf(GL_FOG_MODE,GL_LINEAR);glFogf(GL_FOG_START,0);glFogf(GL_FOG_END,along/amount);
 glFogfv(GL_FOG_COLOR,color);glEnable(GL_FOG);return 1;
}
