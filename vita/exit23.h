// SPDX-License-Identifier: GPL-2.0-or-later
// Stock gb_exitw: style 4 offsets, element scaling, free world acceleration.
// Reuse the burst seed every frame so each droplet keeps its own initial state.
static void exit23(const Burst16*b,const fx_eft_emitter_t*em,unsigned seed,float t,float frac,GLuint tex){
 static LightV out[60*6];
 static const int order[]={0,1,2,0,2,3};
 const fx_eft_particle_t*p=&em->p;
 int n=bound(em->elements,60);if(!n)return;
 vec3_t right={b->dir[1],-b->dir[0],0},up;
 if(VectorNormalize(right)<.0001f)VectorSet(right,0,-1,0);
 CrossProduct(right,b->dir,up);
 for(int j=0;j<n;j++){
  float f=(j+1.f)/n,scale=b->scale;
  if(em->flags&FXE_SCALE_ELEMENT)scale*=em->escale[0]*(1-f)+em->escale[1]*f;
  vec3_t start,pos;VectorCopy(b->p,start);
  for(int k=0;k<3;k++){
   float off=em->rmin[k]+rand14(&seed)*(em->rmax[k]-em->rmin[k]);
   if(!k)off+=j*em->dist_per_unit;
   const float*axis=k==0?b->dir:k==1?right:up;
   VectorMA(start,off,axis,start);
  }
  VectorCopy(start,pos);
  for(int k=0;k<3;k++){
   const float*axis=k==0?b->dir:k==1?right:up;
   float v=sample16(p->vel[k],&seed)*t;
   float a=sample16(p->accel[k],&seed)*.5f*t*t;
   if(em->targets&FXT_VELOCITY)v*=scale;
   if(em->targets&FXT_ACCEL)a*=scale;
   if(p->flags&FXF_ABS_ACCEL)pos[k]+=a;else v+=a;
   VectorMA(pos,v,axis,pos);
  }
  float color=rand14(&seed),rgba[4];
  for(int k=0;k<3;k++)rgba[k]=floorf(p->rgba[k].min+color*(p->rgba[k].max-p->rgba[k].min))/255.f;
  rgba[3]=sample16(p->rgba[3],&seed)/255.f*(1-frac+frac*p->alpha_min_ratio);
  float size=sample16(p->size[0],&seed)*(1-frac);
  size+=sample16(p->size[1],&seed)*frac;
  if(em->targets&FXT_HEIGHT)size*=scale;
  float angle=sample16(p->start_angle,&seed);
  angle+=t*sample16(p->angle_vel,&seed);
  float c=cosf(angle)*size,s=sinf(angle)*size;
  for(int i=0;i<6;i++){
   LightV*v=out+j*6+i;int q=order[i];
   float x=q>=2?1:-1,y=q==1||q==2?1:-1;
   VectorMA(pos,x*c-y*s,rightVec,v->p);VectorMA(v->p,y*c+x*s,upVec,v->p);
   v->uv[0]=(x+1)*.5f;v->uv[1]=(y+1)*.5f;
   memcpy(v->rgba,rgba,sizeof rgba);
  }
#ifdef GLTEST
  if(getenv("EXIT23"))Com_Printf("DROP23 t=%.2f j=%d dz=%.4f scale=%.5f size=%.4f tex=%u\n",t,j,pos[2]-start[2],scale,size,tex);
#endif
 }
 glBindTexture(GL_TEXTURE_2D,tex);
 glVertexPointer(3,GL_FLOAT,sizeof(LightV),out[0].p);
 glTexCoordPointer(2,GL_FLOAT,sizeof(LightV),out[0].uv);
 glEnableClientState(GL_COLOR_ARRAY);glColorPointer(4,GL_FLOAT,sizeof(LightV),out[0].rgba);
 glDrawArrays(GL_TRIANGLES,0,6*n);glDisableClientState(GL_COLOR_ARRAY);
}
