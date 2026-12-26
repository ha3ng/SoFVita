// SPDX-License-Identifier: GPL-2.0-or-later
// 9 quads per sprayBatch13. Rebuild trajectories from a stable visual seed.
static void draw38(void){
 for(int i=0;i<12;i++){
  Story38*e=storyFx38+i;
  if(!e->type)continue;
  vec3_t d,p[9];float sizes[9];VectorSubtract(e->p,eye,d);
  if(!visibleSphere(d,e->type==44?500:180))continue;
  unsigned seed=e->seed;
  float t=e->age*.001f;
  if(e->type==26){
   for(int pass=0;pass<2;pass++){
    for(int j=0;j<6;j++){
     for(int k=0;k<3;k++)p[j][k]=e->p[k]+(120*rand14(&seed)-60)*t;
     p[j][2]+=50*t*t;sizes[j]=8+e->arg*1.25f*t;
    }
    glColor4f(.98f,.98f,.98f,.62f*fminf(1,(.8f-t)*8));
    sprayBatch13(p,sizes,6,mist14?mist14:glow11);
   }
  }else if(e->type==52){
   if(e->rgb[0]==1&&e->rgb[1]==1&&e->rgb[2]==1)lightBelow(0,e->p[0],e->p[1],e->p[2]+8,e->p[2]-256,e->rgb,96);
   for(int j=0;j<e->arg&&j<20;j++){
    float a=((100-10*j)&255)-(100+10*j)*t;if(a<=0)continue;
    VectorCopy(e->p,p[0]);p[0][2]-=(50+20*j)*t*t;
    sizes[0]=(5+2*j)*(1+t);
    glColor4f(.98f*e->rgb[0],.98f*e->rgb[1],.98f*e->rgb[2],a/255);
    sprayBatch13(p,sizes,1,dirt38?dirt38:mist14);
   }
  }else{
   // TE_BIGEXPLOSION. Keep smoke and burning fragments alive past the light.
   int a=e->arg>>5,b=2+(e->arg>>6);
   for(int j=0;j<8;j++){
    float u=t-j*.2f;
    for(int k=0;k<3;k++)p[j][k]=e->p[k]+(320*rand14(&seed)-160)*u;
    p[j][2]+=400*u*u;sizes[j]=u>=0&&u<1?(30+30*u)*(1-u):0;
   }
   glColor4f(.84f,.81f,.78f,.52f);sprayBatch13(p,sizes,8,mist14?mist14:glow11);
   glBlendFunc(GL_SRC_ALPHA,GL_ONE);
   if(t<.5f){
    glColor4f(.98f,.98f,.98f,(100-200*t)/255);
    patchQuad(e->p,rightVec,upVec,halo30(e->p,360-640*t),glow11);
   }
   for(int j=0;j<8;j++){
    float u=t-j*.065f;
    for(int k=0;k<3;k++)p[j][k]=e->p[k]+(200*rand14(&seed)-100)*u;
    sizes[j]=u>=0&&u<.5f?(20+40*u)*(1-2*u):0;
   }
   glColor4f(.98f,.9f,.75f,.58f);sprayBatch13(p,sizes,8,explode37?explode37:glow11);
   for(int pass=0;pass<2;pass++){
    int n=pass?b:a;
    for(int j=0;j<n;j++){
     float life=pass?1.5f+.5f*rand14(&seed):1+.2f*rand14(&seed);
     for(int k=0;k<2;k++)p[j][k]=e->p[k]+(rand14(&seed)*600-300)*t;
     p[j][2]=e->p[2]+t*((pass?600:450)*rand14(&seed)-225*t);
     sizes[j]=fmaxf(0,1-t/life)*(pass?12:24);
    }
    if(n)sprayBatch13(p,sizes,n,fire37?fire37:glow11);
   }
   if(t<.6f){
    glColor4f(1,.67f,.28f,1-t/.6f);
    for(int j=0;j<a+4;j++){
     vec3_t v,q,r;
     for(int k=0;k<3;k++)v[k]=1200*rand14(&seed)-600;
     VectorMA(e->p,t,v,q);VectorMA(q,-.08f,v,r);
     line16(r,q,2,streak38?streak38:glow11);
    }
   }
   glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
  }
#ifdef GLTEST
  if(getenv("TRACE38"))Com_Printf("DRAW38 %d %d %d\n",e->type,e->arg,e->age);
#endif
 }
}
