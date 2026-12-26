// SPDX-License-Identifier: GPL-2.0-or-later
// SPAS flash is a view-weapon sprite. Its sparks and smoke are free particles.
static fx_eft_prim_t shotLayers33[20][8],npcLayers011[20][8];
static void npcParticles011(Effect11*);
static vec3_t flashForward34;
static int shotFirst33,shotFrames33;
static float shotMs33;
static void shotClock33(void){
 extern int clip33(int*,int*,float*);
 if(!clip33(&shotFirst33,&shotFrames33,&shotMs33)){
  shotFirst33=11;shotFrames33=12;shotMs33=50;
 }
 Com_Printf("SPAS33 first=%d frames=%d frameMs=%.2f\n",shotFirst33,shotFrames33,shotMs33);
}
static float pick33(fx_range_t v,unsigned*s){
 *s=*s*1664525u+1013904223u;
 return v.min+(v.max-v.min)*((*s>>8)*(1.f/16777216.f));
}
static void rotate33(float angle,const float*r,const float*u,float*x,float*y){
 float c=cosf(angle),s=sinf(angle);
 for(int k=0;k<3;k++){x[k]=c*r[k]+s*u[k];y[k]=c*u[k]-s*r[k];}
}
