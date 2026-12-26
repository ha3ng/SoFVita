// SPDX-License-Identifier: GPL-2.0-or-later
// Plane tests in the same local coordinates as the VBO. Keep intersecting
// bounds, including large faces with no vertex inside the frustum.
typedef struct {vec3_t axis[5],extent[5];float offset[5];} Clip25;
static Clip25 world25;
static void setup25(Clip25*c,const float*origin,const float*f,const float*r,const float*u){
 for(int i=0;i<5;i++){
  vec3_t v;
  if(i==0)VectorCopy(forward,v);
  else{
   const float*side=i<3?rightVec:upVec;
   float angle=(i<3?480.f:272.f)/(245.f*zoom);
   VectorScale(forward,angle,v);VectorMA(v,(i&1)?1.f:-1.f,side,v);
  }
  if(f){
   c->axis[i][0]=DotProduct(v,f);c->axis[i][1]=-DotProduct(v,r);c->axis[i][2]=DotProduct(v,u);
  }else VectorCopy(v,c->axis[i]);
  for(int k=0;k<3;k++)c->extent[i][k]=fabsf(c->axis[i][k]);
  c->offset[i]=DotProduct(origin,c->axis[i])+(i?0:2)-.05f;
 }
}
static inline int outside25(const Clip25*c,const float*center,const float*half){
 for(int i=0;i<5;i++)
  if(DotProduct(c->axis[i],center)+DotProduct(c->extent[i],half)<c->offset[i])return 1;
 return 0;
}
