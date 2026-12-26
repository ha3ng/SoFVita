// SPDX-License-Identifier: GPL-2.0-or-later
typedef struct {unsigned key;float time;vec3_t p,v,a,angles,spin,light;int stopped;} Particle18;
static Particle18 pool18[128];
static void resetParticles012(void){memset(pool18,0,sizeof pool18);}
static void emitter18(Burst16*b,fx_eft_particle_t*p,int index,int count,float t,float size,const float*r,const float*u){
 unsigned seed=b->seed*1171+index*67;
 int debris=p->ptype==FXPT_DEBRIS,meat20=strstr(p->graphic,"chunks_meat")!=NULL;
 vec3_t ambient={.65f,.65f,.65f};
 if(debris||p->flags&FXF_LIT)lightBelow(0,b->p[0],b->p[1],b->p[2]+16,b->p[2]-256,ambient,96);
 else VectorSet(ambient,1,1,1);
 for(int j=0;j<count&&budget18;j++){
  unsigned key=(b->seed*331u+index*37u+j+1u)*2654435761u;
  Particle18*c=pool18+(key%128);
  if(c->key!=key||t<c->time){
   *c=(Particle18){.key=key};VectorCopy(b->p,c->p);
   seed=key*2707;
   for(int k=0;k<3;k++){
    const float*axis=k==0?b->dir:k==1?r:u;
    float v=sample16(p->vel[k],&seed);
    if(meat20)c->v[k]=v;else VectorMA(c->v,v,axis,c->v);
    float acc=sample16(p->accel[k],&seed);
    if(meat20||(p->flags&FXF_ABS_ACCEL))c->a[k]=acc;else VectorMA(c->a,acc,axis,c->a);
    c->angles[k]=sample16(p->gang[k],&seed);c->spin[k]=sample16(p->gavel[k],&seed);
    c->light[k]=ambient[k];
   }
   c->angles[1]+=atan2f(b->dir[1],b->dir[0])*57.29578f;
   c->angles[0]-=asinf(fmaxf(-1,fminf(1,b->dir[2])))*57.29578f;
  }
  float dt=t-c->time;c->time=t;
  // Keep collision ticks bounded when a previously culled burst becomes visible.
  int steps=bound((int)ceilf(dt*60),8);
  for(int step=0;step<steps&&!c->stopped;step++){
   float h=dt/steps;
   vec3_t end;VectorMA(c->v,h,c->a,c->v);VectorMA(c->p,h,c->v,end);
   VectorMA(c->angles,h,c->spin,c->angles);
   if(debris)VectorScale(c->spin,powf(.9f,h*60),c->spin);
   if(debris||(p->flags&FXF_PHYSICS)){
    vec3_t zero={0};
    // CM_BoxTrace takes both world points first. Passing end as maxs swept
    // a map-sized box toward the origin for every shell and every substep.
    trace_t hit=CM_BoxTrace(c->p,end,debris?zero:p->bmin,debris?zero:p->bmax,0,MASK_SOLID);
    if(hit.fraction<=.99f||hit.startsolid){
     if(hit.startsolid||(hit.surface&&(hit.surface->flags&(SURF_SKY|SURF_NODRAW)))){
      c->stopped=2;break;
     }
     float vn=DotProduct(c->v,hit.plane.normal);
     VectorMA(c->v,-1.8f*vn,hit.plane.normal,c->v);
     VectorScale(c->v,(debris?.7f:p->elasticity),c->v);
     if(fabsf(c->v[0])<30&&fabsf(c->v[1])<30&&fabsf(c->v[2])<30)c->stopped=1;
     continue;
    }
   }
   VectorCopy(end,c->p);
  }
  if(c->stopped==2)continue;
  float scale=debris||p->flags&FXF_NO_SCALING?mid13(p->size[0])*b->scale:size;
  if(meat20)scale*=.36f;
  const char*skin=!strcmp(p->graphic,"objects/generic/chunks_rock/rock_sm")?"objects/generic/chunks_rock/grey_lt":
   !strcmp(p->graphic,"items/projectiles/shell_high")?"items/projectiles/shell":
   !strcmp(p->graphic,"items/projectiles/shell_shotgun_high")?"items/projectiles/shell_shotgun":p->graphic;
  if(scale>0&&piece18(p->graphic,skin,c->p,c->angles[1],c->angles[2],c->angles[0],scale,0,c->light,!strncmp(p->graphic,"effects/explosion/",18)?1-t/fmaxf(.04f,mid13(p->life)):1))drawn16++;
 }
}
