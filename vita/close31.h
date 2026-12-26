// SPDX-License-Identifier: GPL-2.0-or-later
// Clip large convex BSP polygons that cross the camera plane before sending
// them to the GPU. Preserve the original base UV and lightmap interpolation.
typedef struct {int first,count,batch,frame,info36;} NearDraw31;
static Vertex closeVerts31[4096];
static NearDraw31 closeDraw31[256];
static int closeCount31,closeUsed31;
static int clipNear31(FaceInfo*q,dface46_t*f,Batch*b,int frame){
 if(closeCount31>=256||closeUsed31+q->num+6>4096||b->dynamic31)return 0;
 float depth=DotProduct(q->center,forward)-DotProduct(eye,forward);
 float nearest=depth-DotProduct(q->half,world25.extent[0]);
 if(nearest>fmaxf(6,.33f*depth))return 0;
 const texinfo_t*t=(texinfo_t*)PTR(5)+f->texinfo;
 vec3_t pts[2][108];int num=q->num,src=0;
 for(int j=0;j<num;j++){
  int edge=((int*)PTR(12))[f->firstedge+j];
  const float*p=((dvertex_t*)PTR(2))[((dedge_t*)PTR(11))[abs(edge)].v[edge<0]].point;
  VectorCopy(p,pts[0][j]);
 }
 for(int plane=0;plane<5;plane++){
  vec3_t n;VectorCopy(forward,n);
  if(plane){
   float slope=(plane<3?240.05f:136.05f)/(245.f*zoom);
   VectorScale(n,slope,n);
   const float*axis=plane<3?rightVec:upVec;
   VectorMA(n,(plane&1)?1.f:-1.f,axis,n);
  }
  float d=DotProduct(eye,n)+(plane?-.001f:2.01f);
  int count=0;
  for(int j=0;j<num;j++){
   const float*a=pts[src][j],*z=pts[src][(j+1)%num];
   float da=DotProduct(a,n)-d,dz=DotProduct(z,n)-d;
   if(count>=106)return 0;
   if(da>=0){VectorCopy(a,pts[1-src][count]);count++;}
   if((da>=0)!=(dz>=0)){
    float ratio=da/(da-dz);
    for(int k=0;k<3;k++)pts[1-src][count][k]=a[k]+(z[k]-a[k])*ratio;
    count++;
   }
  }
  if(count<3)return 1;
  num=count;src=1-src;
 }
 if(closeUsed31+num>4096)return 0;
 closeDraw31[closeCount31++]=(NearDraw31){closeUsed31,num,q->batch,frame,f->texinfo};
 for(int j=0;j<num;j++){
  Vertex*v=closeVerts31+closeUsed31++;VectorCopy(pts[src][j],v->pos);
  for(int k=0;k<2;k++){
   float uv=DotProduct(v->pos,t->vecs[k])+t->vecs[k][3];
   v->uv[k]=uv/(k?b->im.h:b->im.w);
   float lm=(uv-f->lm_mins[k])/(16*(f->lm_scale[k]?f->lm_scale[k]:1));
   float offset=k?q->y31:q->x31;
   v->lm[k]=(q->x31==65535?.5f:offset+1.5f+fmaxf(0,fminf(lm,(k?f->lm_height:f->lm_width)-1)))/(k?atlas31:ATLAS);
  }
 }
 return 1;
}
static void nearPass31(void){
 if(!closeCount31)return;
 glBindBuffer(GL_ARRAY_BUFFER,0);
 glVertexPointer(3,GL_FLOAT,sizeof(Vertex),closeVerts31->pos);
 glTexCoordPointer(2,GL_FLOAT,sizeof(Vertex),closeVerts31->uv);
 glClientActiveTexture(GL_TEXTURE1);glTexCoordPointer(2,GL_FLOAT,sizeof(Vertex),closeVerts31->lm);glClientActiveTexture(GL_TEXTURE0);
 for(int i=0;i<closeCount31;i++){
  NearDraw31*c=closeDraw31+i;Batch*b=batches+c->batch;
  if(b->cutout)glEnable(GL_ALPHA_TEST);else glDisable(GL_ALPHA_TEST);
  glBindTexture(GL_TEXTURE_2D,faceTex36(b,c->frame,c->info36));
  glDrawArrays(GL_TRIANGLE_FAN,c->first,c->count);gpuDraws++;gpuTris+=c->count-2;
 }
 glBindBuffer(GL_ARRAY_BUFFER,worldBuffer);
}
