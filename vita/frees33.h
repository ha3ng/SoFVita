// SPDX-License-Identifier: GPL-2.0-or-later
typedef struct {unsigned seed;vec3_t f,r,u;float unit;} Axes34;
typedef struct {Axes34 axes;Effect11 shot;int born;unsigned generation;} Burst34;
static Burst34 bursts34[8];
static unsigned cursor34;
static void detach33(Effect11*e,float depth,float zoom33,float cs,float sn){
 Burst34*b=&bursts34[cursor34++%8];
 b->shot=*e;b->born=fight.tick;b->generation=generation15;
 Axes34 basis33={.seed=e->seed27};
 // FLASH local Z, Y, X under the same yaw and model transforms as the weapon.
 extern void flashAxes33(float*);
 float mat[9];flashAxes33(mat);VectorCopy(mat,flashForward34);
 float*axes[]={basis33.f,basis33.r,basis33.u};
 for(int i=0;i<3;i++){
  const float*q=mat+3*i;
  for(int k=0;k<3;k++)axes[i][k]=(-cs*q[1]-sn*q[0])*forward[k]+(-cs*q[0]+sn*q[1])*rightVec[k]+q[2]*upVec[k];
  VectorNormalize(axes[i]);
 }
#ifdef GLTEST
 if(getenv("SHOT33"))Com_Printf("AXES33 %.2f %.2f %.2f / %.2f %.2f %.2f / %.2f %.2f %.2f\n",basis33.f[0],basis33.f[1],basis33.f[2],basis33.r[0],basis33.r[1],basis33.r[2],basis33.u[0],basis33.u[1],basis33.u[2]);
#endif
 basis33.unit=18.f/(zoom33*depth);b->axes=basis33;
}
static void shotTrail33(Effect11*e,Axes34 basis33){
 if((unsigned)e->value>=20)return;
 int npc=e->kind==VFX_MUZZLE;
 Muzzle13*m=&muzzle13[npc][e->value];
 float clock=(e->duration-e->life)*.001f;
 for(int i=0;i<m->count;i++){
  Sprite13*s=m->layer+i;fx_eft_prim_t*q=(npc?npcLayers011:shotLayers33)[e->value]+i;
  fx_eft_emitter_t*em=&q->u.emitter;fx_eft_particle_t*p=&em->p;
  if(!s->tex||(p->flags&FXF_ONE_FRAME))continue;
  if(npc&&p->ptype!=FXPT_LINE&&p->ptype!=FXPT_ORIENTED)continue;
  vec3_t origin;VectorCopy(e->p,origin);
  Axes34 axes=basis33;
  if(em->style==8){
   vec3_t end;VectorMA(e->p,512,axes.f,end);
   trace_t tr=ray(e->p,end);
   if(!tr.startsolid){
    VectorCopy(tr.endpos,origin);
    if(tr.fraction<1){VectorCopy(tr.plane.normal,axes.f);axes011(axes.f,axes.r,axes.u);}
   }
  }
  // At most one draw call per texture, including overlapping bursts.
  static LightV verts[8*34*6];
  const int order[]={0,1,2,2,1,3};
  int n=bound(em->elements,34),draws=0;
  // Match the 60 Hz EFT clock, independently of the display frame interval.
  float delay=mid13(em->delay),duration=mid13(em->duration);
  float step=fmaxf(1,ceilf(delay*60.f))/60.f;
  for(int wave=0;wave<8;wave++){
   if(wave&&(delay<.01f||(wave-1)*step+delay>duration+.00001f))break;
   if(clock<wave*step)break;
   for(int j=0;j<n;j++){
    unsigned seed=e->seed27*2654435761u+i*7759+j*215483u+wave*735473u;
    seed^=seed>>16;seed*=0x7feb352du;seed^=seed>>15;seed*=0x846ca68bu;seed^=seed>>16;
    float age=clock-wave*step-pick33(q->trigger,&seed),life=pick33(p->life,&seed);
    if(age<0||age>=life||(!npc&&e->value==11&&age==0))continue;
    float t=age/life;
    vec3_t point,v={0},a={0},x,y;
    for(int k=0;k<3;k++){
     const float*axis=k==0?axes.f:k==1?axes.r:axes.u;
     float vel=pick33(p->vel[k],&seed),acc=pick33(p->accel[k],&seed);
     VectorMA(v,vel,axis,v);
     if(p->flags&FXF_ABS_ACCEL)a[k]=acc;else VectorMA(a,acc,axis,a);
    }
    float scale=(em->flags&FXE_SCALE_ELEMENT)?em->escale[0]+(em->escale[1]-em->escale[0])*(j+1)/n:1;
    VectorMA(origin,(p->ptype==FXPT_LINE&&p->point2==3)?0:age,v,point);
    if(em->style==1||em->style==4)for(int k=0;k<3;k++){
     float off=pick33((fx_range_t){em->rmin[k],em->rmax[k]},&seed);
     // autoalt and phos use fixed, rearward offsets in the PC view rig.
     // Keep their spread but center the group on the animated Vita FLASH node.
     if(!npc&&em->rmin[0]==em->rmax[0]&&em->rmin[0]<0)off-=.5f*(em->rmin[k]+em->rmax[k]);
     if(!k&&em->style==4)off+=j*em->dist_per_unit;
     const float*axis=k==0?axes.f:k==1?axes.r:axes.u;
     VectorMA(point,axes.unit*off,axis,point);
    }
    VectorMA(point,.5f*age*age,a,point);
    float start=pick33(p->size[0],&seed),end=pick33(p->size[1],&seed);
    float theta=pick33(p->start_angle,&seed)+age*pick33(p->angle_vel,&seed);
    rotate33(theta,rightVec,upVec,x,y);
    float radius=(start+(end-start)*((p->flags&FXF_NO_SCALING)?0:t))*axes.unit*scale;
    int line=p->ptype==FXPT_LINE;
    if(p->ptype==FXPT_ORIENTED)orient011(p->point2,axes.f,axes.r,axes.u,theta,x,y);
    if(line){
     vec3_t view;
     segment011(p->point2,v,a,age,axes.unit*pick33(p->endscale,&seed),y);
     if(DotProduct(y,y)<.00001f)continue;
     VectorSubtract(eye,point,view);CrossProduct(y,view,x);if(!VectorNormalize(x))VectorCopy(rightVec,x);
     VectorMA(point,.5f,y,point);VectorScale(y,.5f/fmaxf(.001f,radius),y);
    }else if(!(p->flags&FXF_WIDTH_EQ_HEIGHT)){
     float f=p->flags&FXF_NO_SCALING?0:t;
     float w=pick33(p->size[2],&seed);w+=(pick33(p->size[3],&seed)-w)*f;
     if(w>0)VectorScale(x,w*axes.unit*scale/fmaxf(.001f,radius),x);
    }
    float fade=alpha011(p,t);
    for(int v=0;v<6;v++){
     int corner=order[v];
     LightV*dst=verts+6*draws+v;
     dst->uv[0]=line?corner>>1:corner&1;dst->uv[1]=line?corner&1:corner>>1;
     for(int k=0;k<3;k++){
      dst->p[k]=point[k]+radius*((corner&1?1:-1)*x[k]+(corner&2?1:-1)*y[k]);
      dst->rgba[k]=s->rgba[k];
     }
     dst->rgba[3]=s->rgba[3]*fade;
    }
    draws++;
   }
  }
  if(draws){
   glBlendFunc(GL_SRC_ALPHA,(p->flags&FXF_ADDITIVE)?GL_ONE:GL_ONE_MINUS_SRC_ALPHA);
   glBindTexture(GL_TEXTURE_2D,s->tex);
   glVertexPointer(3,GL_FLOAT,sizeof(LightV),verts[0].p);
   glTexCoordPointer(2,GL_FLOAT,sizeof(LightV),verts[0].uv);
   glEnableClientState(GL_COLOR_ARRAY);
   glColorPointer(4,GL_FLOAT,sizeof(LightV),verts[0].rgba);
   if(p->flags&FXF_NO_ZBUFFER)glDisable(GL_DEPTH_TEST);
   glDrawArrays(GL_TRIANGLES,0,draws*6);
   if(p->flags&FXF_NO_ZBUFFER)glEnable(GL_DEPTH_TEST);
   glDisableClientState(GL_COLOR_ARRAY);
  }
#ifdef GLTEST
  if(getenv("SHOT33"))Com_Printf("TRAIL33 age=%d layer=%d particles=%d\n",e->duration-e->life,i,draws);
#endif
 }
}

static void npcParticles011(Effect11*e){
 Axes34 axes={.unit=1};
 VectorCopy(e->dir,axes.f);
 if(VectorNormalize(axes.f)<.001f)VectorCopy(forward,axes.f);
 axes011(axes.f,axes.r,axes.u);
 shotTrail33(e,axes);
}
static void drawBursts34(void){
 for(int j=0;j<8;j++){
  Burst34*b=&bursts34[(cursor34+j)%8];
  if(!b->shot.life)continue;
  int age=(fight.tick+60000-b->born)%60000;
  if(scene.remote||b->generation!=generation15||!fx11[0].life||age>=b->shot.life){b->shot.life=0;continue;}
  Effect11 e=b->shot;e.life-=age;
  shotTrail33(&e,b->axes);
 }
}
