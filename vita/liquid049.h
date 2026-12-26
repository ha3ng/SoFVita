// SPDX-License-Identifier: GPL-2.0-or-later
// SPEC-410. Cache only static samples, never the animated wave colour.
static int lightBelow(int,float,float,float,float,float*,int);
static void center049(const Brush*e,float*p){
 const dmodel_t*m=(dmodel_t*)PTR(13)+e->model;
 for(int k=0;k<3;k++)p[k]=.5f*(m->mins[k]+m->maxs[k])+e->p[k];
}
static void light049(const float*p,float*out){
 typedef struct {int grid[3],rev;float rgb[3];} Cell;
 static Cell cache[1024];
 int g[3];unsigned hash=0;
 for(int k=0;k<3;k++){g[k]=(int)floorf(p[k]/32);hash=hash*131u+g[k];}
 Cell*c=cache+(hash&1023);
 if(c->rev!=revision32||memcmp(c->grid,g,sizeof g)){
  memcpy(c->grid,g,sizeof g);c->rev=revision32;
  if(!map->lumps[7].filelen)VectorSet(c->rgb,1,1,1);
  else if(!lightBelow(0,p[0],p[1],p[2]+.25f,p[2]-2048,c->rgb,96))VectorSet(c->rgb,.1f,.1f,.1f);
 }
 VectorCopy(c->rgb,out);
}
static void tint049(Card23*c,const float*p,int flags,const float*base){
 float k=1;c->rgba[3]=1;
 if((flags&(SURF_WARP|0x2000))==(SURF_WARP|0x2000)){
  float a=(2.3f*p[0]+p[1])*.015f,b=(1.7f*p[1]+p[0])*.015f;
  k=.55f+.05625f*turb31(a+2*gameTime);
  c->rgba[3]=(.5625f*turb31(a+2.7f*gameTime)*.125f*turb31(b+3.37f*gameTime)+4.5f)*.038889f+.6f;
 }
 if(base)VectorCopy(base,c->rgba);else light049(p,c->rgba);
 for(int i=0;i<3;i++)c->rgba[i]*=k;
}
// One contiguous range of centre/edge fans per face. Roll back a whole
// face on allocation failure so the original unsplit BSP is still drawn.
typedef struct {int first,end;} Range049;
static Range049 *ranges049;
static vec3_t *grid049;
static int used049,cap049,opaque049[1024],nopaque049;
static int split049(vec3_t*v,int n,int depth){
 if(n<3||n>96||depth>24)return 0;
 for(int k=0;k<3;k++){
  float lo=v[0][k],hi=lo;
  for(int i=1;i<n;i++){lo=fminf(lo,v[i][k]);hi=fmaxf(hi,v[i][k]);}
  float m=64*floorf((lo+hi)/128+.5f);
  if(m-lo<8||hi-m<8)continue;
  vec3_t sides[2][98];int size[2]={0};
  for(int i=0;i<n;i++){
   float*a=v[i],*b=v[(i+1)%n],x=a[k]-m,y=b[k]-m;
   if(size[0]>96||size[1]>96)return 0;
   for(int j=0;j<2;j++)if(j?x>=0:x<=0){
    VectorCopy(a,sides[j][size[j]]);size[j]++;
   }
   if(x*y<0)for(int j=0;j<2;j++){
    float*p=sides[j][size[j]++];
    for(int l=0;l<3;l++)p[l]=l==k?m:a[l]+x/(x-y)*(b[l]-a[l]);
   }
  }
  return split049(sides[0],size[0],depth+1)&&split049(sides[1],size[1],depth+1);
 }
 if(used049+n+2>cap049){
  if(cap049>=65536)return 0;
  int cap=cap049?cap049*2:1024;
  void*buf=realloc(grid049,sizeof(vec3_t)*cap);if(!buf)return 0;
  grid049=buf;cap049=cap;
 }
 grid049[used049++][0]=n;
 float*center=grid049[used049++];VectorClear(center);
 for(int i=0;i<n;i++){VectorAdd(center,v[i],center);VectorCopy(v[i],grid049[used049]);used049++;}
 VectorScale(center,1.f/n,center);return 1;
}
static const float*point048(int);
static void initWater049(void){
 free(ranges049);ranges049=NULL;free(grid049);grid049=NULL;used049=cap049=0;
 int count=((dmodel_t*)PTR(13))->numfaces;
 if(count<1||count>COUNT(6,dface46_t))return;
 for(int i=0;i<count;i++){
  FaceInfo*q=faces+i;if(!q->num||!(q->flags31&SURF_WARP))continue;
  if(!ranges049){ranges049=calloc(count,sizeof *ranges049);if(!ranges049)return;}
  const dface46_t*f=(dface46_t*)PTR(6)+i;
  if(f->firstedge<0||f->firstedge+q->num>COUNT(12,int))continue;
  vec3_t v[96];int j=0,start=used049;
  for(;j<q->num;j++){const float*p=point048(f->firstedge+j);if(!p)break;VectorCopy(p,v[j]);}
  if(j==q->num&&split049(v,j,0))ranges049[i]=(Range049){start,used049};
  else used049=start;
 }
}
static void send23(GLuint,int);
static int stream049(int id,GLuint tex,int count){
 const texinfo_t*t=(texinfo_t*)PTR(5)+((dface46_t*)PTR(6))[id].texinfo;
 Range049 range=ranges049[id];
 for(int i=range.first;i<range.end;){
  int n=(int)grid049[i++][0];Card23 fan[97];
  for(int j=0;j<=n;j++){
   float*p=grid049[i++];Card23*c=fan+j;VectorCopy(p,c->p);
   water31(c->p,c->uv,p,t,1,1);tint049(c,p,t->flags,NULL);
  }
  if(count+3*n>4096){send23(tex,count);count=0;}
  for(int j=1;j<=n;j++){tri23[count++]=fan[0];tri23[count++]=fan[j];tri23[count++]=fan[j==n?1:j+1];}
 }
 return count;
}
static void colors049(void){
 glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE);
 glEnableClientState(GL_COLOR_ARRAY);glColorPointer(4,GL_FLOAT,sizeof(Card23),tri23[0].rgba);
}
static void drawWater049(void){
 if(!nopaque049)return;
 glDisable(GL_BLEND);colors049();
 GLuint tex=0;int count=0;
 for(int i=0;i<nopaque049;i++){
  int id=opaque049[i];GLuint next=frameTex31(batches+faces[id].batch,(int)(gameTime*2));
  if(count&&next!=tex){send23(tex,count);count=0;}
  tex=next;count=stream049(id,tex,count);
 }
 if(count)send23(tex,count);
 glDisableClientState(GL_COLOR_ARRAY);glColor4f(1,1,1,1);
}
