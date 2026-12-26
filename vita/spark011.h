// Spark shower (10), spark emitter (15, 16). Analytical motion avoids collision
// queries for non-solid puffs. Reuse the same seed throughout each emission.
static void sparks011(const Break14*e,int age){
 if(age>=1200)return;
 int blue=e->mat==PROP_WHITE;
 float t=age*.001f;
 unsigned seed=e->serial*2654435761u;
 if(blue){
  glBlendFunc(GL_SRC_ALPHA,GL_ONE);
  if(age<500){
   Effect11 pulse={.kind=VFX_BLAST,.value=-411,.life=500-age,.duration=500};
   VectorCopy(e->p,pulse.p);
   if(lightFaces11<512)illuminate(&pulse);
   glColor4f((120+50*rand14(&seed))/255,(150+50*rand14(&seed))/255,(220+30*rand14(&seed))/255,.98f);
   patchQuad(e->p,rightVec,upVec,20-40*t,flare011?flare011:glow11);
  }
  seed=e->serial*2654435761u+17;
 }
 vec3_t p[9];float sizes[9];
 glColor4f(blue?.88f:.392f,blue?.88f:.392f,blue?.88f:.47f,blue?.686f:.98f);
 for(int i=0;i<e->count;i++){
  int j=i%9;
  for(int a=0;a<3;a++){
   float v=(e->dir[a]+.2f*rand14(&seed)-.1f)*(32+(int)(129*rand14(&seed)))+(int)(65*rand14(&seed))-32;
   p[j][a]=e->p[a]+(int)(4*rand14(&seed))-1+v*t;
  }
  p[j][2]-=(blue?150:400)*t*t;
  sizes[j]=(blue?.5f+.5f*rand14(&seed):1)*(1-.8333f*t);
  if(j==8||i==e->count-1)sprayBatch13(p,sizes,j+1,blue?blue011:streak13);
 }
 glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
}
