// SPDX-License-Identifier: GPL-2.0-or-later
extern int silhouette018(const float*,float,unsigned*);
extern int casterOn032(void*),bodyVisible032(void);
static GLuint blob018,detail018;
static unsigned tiles018[128*128];
typedef struct {Live*a;int tile;float fade,floor,detail,opacity;} Cast018;
static Cast018 casts018[16];
static int nc018,nt018,drawn018;
// If the foot lies inside a wall or prop, look for an adjacent horizontal
// receiver under the contact patch, never more than a step above the feet.
static float support027(const Live*a){
 float level;
 if(shadowFloor027(a->id,a->pos,&level))return level;
 // Obstructed ray: use a fixed reference, never an animated hull.
 float z=a->pos[2]-24,best=1e9f;
 level=z;
 for(int i=0;i<nf018;i++){
  Receiver018 *rec=floors018+i;FaceInfo*q=faces+rec->id;
  if(q->half[2]>.1f)continue;
  const float *s=rec->shift;
  float floor=q->center[2]+(s?s[2]:0);
  if(floor>a->pos[2]+8||floor<z-48||floor>z+48)continue;
  float dx=fmaxf(0,fabsf(q->center[0]+(s?s[0]:0)-a->pos[0])-q->half[0]);
  float dy=fmaxf(0,fabsf(q->center[1]+(s?s[1]:0)-a->pos[1])-q->half[1]);
  float d=dx*dx+dy*dy;
  if(d>24*24)continue;
  float score=d+.15f*(floor-z)*(floor-z);
  if(score<best){best=score;level=floor;}
 }
 return level;
}
static void begin018(void){
 nc018=nt018=drawn018=0;
 if(!shadow018||!nf018)return;
 // Keep nearby (including fallen) characters when the scene is crowded.
 for(int i=0;i<liveCount;i++){
  Live*a=live+i;if(!caster018[a->id]||!casterOn032(a->inst))continue;
  vec3_t d;VectorSubtract(a->pos,eye,d);float sq=DotProduct(d,d);
  if(sq>=1100*1100||!visibleSphere(d,a->radius))continue;
  int j=nc018;
  while(j&&casts018[j-1].fade>sq)j--;
  if(j==16)continue;
  if(nc018<16)nc018++;
  memmove(casts018+j+1,casts018+j,(nc018-j-1)*sizeof(Cast018));
  casts018[j]=(Cast018){a,-1,sq};
 }
 // Both sides of a rank swap approach the same contact shadow. Only
 // the nearest four need silhouette rasterization, even during a transition.
 float cutoff=nc018>4?fminf(570,sqrtf(casts018[4].fade)):570;
 for(int j=0;j<nc018;j++){
  Cast018*c=casts018+j;Live*a=c->a;
  c->floor=support027(a);
  float height=fmaxf(0,a->pos[2]-c->floor-32);
  c->opacity=fminf(1,(1210000-c->fade)/480000)*fminf(1,fmaxf(0,(80-height)/56));
  if(shadow018==2&&j<4){
   float k=fminf(1,fmaxf(0,(cutoff-sqrtf(c->fade))/64));
   c->detail=k*k*(3-2*k);
  }
 }
 if(nc018&&shadow018==2)memset(tiles018,0,sizeof tiles018);
}
static void pose018(Live*a,const float*m){
 if(!nc018||!caster018[a->id])return;
 // Empty root geometry is not a failed high-detail projection. No blob either.
 if(!bodyVisible032()){
  for(int j=0;j<nc018;j++)if(casts018[j].a==a){casts018[j].opacity=0;break;}
  return;
 }
 if(shadow018!=2||nt018==4)return;
 for(int j=0;j<nc018&&j<4;j++)if(casts018[j].a==a&&casts018[j].detail>0&&casts018[j].opacity>0){
  int t=nt018;
  Cast018*c=casts018+j;
  unsigned *tile=tiles018+64*(t%2)+8192*(t/2);
  if(silhouette018(m,c->floor-a->pos[2],tile)){
   c->tile=nt018++;
   if(c->detail<1){
    // Blend inside the existing tile, without an extra draw or depth pass.
    float r=caster018[a->id]==2?26:20;
    float scale=51.2f/(31.5f*r);
    for(int y=1;y<63;y++)for(int x=1;x<63;x++){
     float u=(x-31.5f)*scale-10/r,v=(y-31.5f)*scale+14/r;
     unsigned *p=tile+y*128+x;
     float alpha=(1-c->detail)*fmaxf(0,1-u*u-v*v)+c->detail*(*p?.39f/.49f:0);
     *p=0xffffffu|((unsigned)(255*alpha)<<24);
    }
   }
  }
  break;
 }
}
typedef struct {float p[3],uv[2];} ShadeVertex018;
static int clip018(vec3_t*src,int n,vec3_t*dst,int axis,float dir,float edge){
 int count=0;
 for(int j=0,k=n-1;j<n;k=j++){
  float a=dir*(src[k][axis]-edge),b=dir*(src[j][axis]-edge);
  if((a<0)!=(b<0)){
   float t=a/(a-b);
   for(int l=0;l<3;l++)dst[count][l]=src[k][l]+t*(src[j][l]-src[k][l]);
   count++;
  }
  if(b>=0){VectorCopy(src[j],dst[count]);count++;}
 }
 return count;
}
static void end018(void){
 if(!nc018)return;
 if(!blob018){
  unsigned pix[32*32];
  for(int y=0;y<32;y++)for(int x=0;x<32;x++){
   float a=(x-15.5f)/15,b=(y-15.5f)/15;
   pix[32*y+x]=0xffffffu|((unsigned)(255*fmaxf(0,1-a*a-b*b))<<24);
  }
  blob018=upload(32,32,pix,0);
 }
 if(nt018){
  if(!detail018)detail018=upload(128,128,tiles018,0);
  else{glBindTexture(GL_TEXTURE_2D,detail018);glTexSubImage2D(GL_TEXTURE_2D,0,0,0,128,128,GL_RGBA,GL_UNSIGNED_BYTE,tiles018);}
 }
 // Bias the depth values, not the geometry. A fixed world-space lift
 // becomes ineffective at a grazing angle and detaches on nearby steps.
 glEnable(GL_POLYGON_OFFSET_FILL);glPolygonOffset(-1,-1);
 glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glDepthMask(GL_FALSE);
 for(int j=0;j<nc018;j++){
  Cast018*c=casts018+j;Live*a=c->a;int t=c->tile;
  if(c->opacity<=0)continue;
  float x=a->pos[0]-(t>=0?10:0),y=a->pos[1]+(t>=0?14:0),z=c->floor;
  float r=t>=0?51.2f:caster018[a->id]==2?26:20;
  float opacity=(t>=0&&c->detail>=1?.39f:.49f)*c->opacity;
  static ShadeVertex018 verts[1536];int n=0;
  for(int i=0;i<nf018;i++){
   Receiver018 *rec=floors018+i;
   FaceInfo*q=faces+rec->id;const float *s=rec->shift;
   float dx=s?s[0]:0,dy=s?s[1]:0,dz=s?s[2]:0;
   if(fabsf(q->center[0]+dx-x)>r+q->half[0]||fabsf(q->center[1]+dy-y)>r+q->half[1]||
     fabsf(q->center[2]+dz-z)>32+q->half[2])continue;
   dface46_t*f=(dface46_t*)PTR(6)+rec->id;
   vec3_t a0[76],b0[76];int k=q->num;
   for(int h=0;h<k;h++){
    int e=((int*)PTR(12))[f->firstedge+h];
    float*p=((dvertex_t*)PTR(2))[((dedge_t*)PTR(11))[abs(e)].v[e<0]].point;
    VectorSet(a0[h],p[0]+dx,p[1]+dy,p[2]+dz);
   }
   k=clip018(a0,k,b0,0,1,x-r);k=clip018(b0,k,a0,0,-1,x+r);
   k=clip018(a0,k,b0,1,1,y-r);k=clip018(b0,k,a0,1,-1,y+r);
   k=clip018(a0,k,b0,2,1,z-32);k=clip018(b0,k,a0,2,-1,z+13);
   if(k<3||n+3*(k-2)>1536)continue;
   for(int h=2;h<k;h++)for(int l=0;l<3;l++){
    float*p=a0[l?h-2+l:0];ShadeVertex018*v=verts+n++;
    VectorCopy(p,v->p);
    float u=.5f+(p[0]-x)/(2*r),w=.5f+(p[1]-y)/(2*r);
    v->uv[0]=t<0?u:((t%2)*64+.5f+u*63)/128;
    v->uv[1]=t<0?w:((t/2)*64+.5f+w*63)/128;
   }
  }
#ifdef GLTEST
  if(getenv("TRACE027"))Com_Printf("CAST027 %.3f %d %d %d %d %.1f %.1f %.1f %.1f %.1f %.1f\n",gameTime,shadow018,a->id,t,n,a->pos[0],a->pos[1],a->pos[2],z,sqrtf(c->fade),opacity);
#endif
  if(!n||opacity<=0)continue;
  glBindTexture(GL_TEXTURE_2D,t<0?blob018:detail018);
  glColor4f(0,0,0,opacity);
  glVertexPointer(3,GL_FLOAT,sizeof(*verts),verts->p);glTexCoordPointer(2,GL_FLOAT,sizeof(*verts),verts->uv);
  glDrawArrays(GL_TRIANGLES,0,n);drawn018++;gpuDraws++;
 }
 glPolygonOffset(0,0);glDisable(GL_POLYGON_OFFSET_FILL);
 glColor4f(1,1,1,1);glDepthMask(GL_TRUE);glDisable(GL_BLEND);
}
