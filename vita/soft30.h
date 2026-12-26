// SPDX-License-Identifier: GPL-2.0-or-later
// Constrain bright billboards to the open span of a corridor. Keep the
// surface illumination, damage radius and depth test independent of the halo.
static float halo30(const float*p,float radius){
 if(radius<40)return radius;
 float span=radius;
 for(int i=-1;i<=1;i+=2){
  vec3_t end,zero={0};
  VectorMA(p,i*radius,rightVec,end);
  trace_t tr=CM_BoxTrace(p,end,zero,zero,0,MASK_SOLID);
  if(!tr.startsolid&&tr.fraction<1)span=fminf(span,radius*tr.fraction);
 }
 return fmaxf(radius*.32f,span);
}
