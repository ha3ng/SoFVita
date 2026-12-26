// SPDX-License-Identifier: GPL-2.0-or-later
// Reconstruct a bounded set of cohorts for each persistent source. Samples
// keep their seed for their whole lifetime. All quads share a single draw.
static void flow31(Burst16*b,fx_eft_emitter_t*em,float t,float repeat,GLuint tex,int index,float dist){
 fx_eft_particle_t*p=&em->p;
 int line=p->ptype==FXPT_LINE, dark=!!(p->flags&FXF_SUBTRACTIVE);
 float life=fmaxf(.04f,mid13(p->life));
 float step=repeat>0?repeat:.05f;
 if(mid13(em->duration)>0&&mid13(em->delay)>0)step=mid13(em->delay);
 int cap=dist>800?3:dist>420?5:10;
 if(strstr(p->graphic,"gb_waterdrip")&&repeat<=0)cap=18;
 int per=bound(em->elements,cap);if(per<1)per=1;
 if(per>cap/2)per=cap/2;
 int waves=cap/per;
 step=fmaxf(step,life/waves);
 int last=(int)floorf(t/step);
 static LightV verts[18*6];int n=0;
 vec3_t rgb={1,1,1};
 if(p->flags&FXF_LIT)lightBelow(0,b->p[0],b->p[1],b->p[2]+4,b->p[2]-256,rgb,96);
 for(int k=0;k<3;k++)rgb[k]=fminf(1,fmaxf(.20f,rgb[k]))*mid13(p->rgba[k])/255.f;
 for(int w=0;w<waves&&last>=w;w++){
  float age=t-(last-w)*step;if(age>=life)break;
  float frac=fmaxf(0,age/life);
  for(int j=0;j<per;j++){
   unsigned seed=b->seed+index*2707u+(unsigned)(last-w)*1103515245u+j*3793u;
   vec3_t pos,v={0},a={0},x,y;VectorCopy(b->p,pos);
   for(int k=0;k<3;k++){
    const float*axis=k==0?b->dir:k==1?b->right20:b->up20;
    if(em->style==1){
     float offset=em->rmin[k]+rand14(&seed)*(em->rmax[k]-em->rmin[k]);
     VectorMA(pos,offset,axis,pos);
    }
    float vel=sample16(p->vel[k],&seed),acc=sample16(p->accel[k],&seed);
    VectorMA(v,vel,axis,v);
    if(p->flags&FXF_ABS_ACCEL)a[k]=acc;else VectorMA(a,acc,axis,a);
   }
   if(!line||p->point2!=3){VectorMA(pos,age,v,pos);}VectorMA(pos,.5f*age*age,a,pos);
   float f=p->flags&FXF_NO_SCALING?0:frac;
   float size=(sample16(p->size[0],&seed)*(1-f)+mid13(p->size[1])*f)*b->scale;
   if(size<=0)continue;
   if(line){
    segment011(p->point2,v,a,age,sample16(p->endscale,&seed),y);
    if(DotProduct(y,y)<.0001f)continue;
    vec3_t view;VectorSubtract(eye,pos,view);CrossProduct(y,view,x);
    if(VectorNormalize(x)<.01f)VectorCopy(rightVec,x);
    VectorScale(x,size,x);VectorScale(y,.5f,y);VectorAdd(pos,y,pos);
   }else{
    float width=(p->flags&FXF_WIDTH_EQ_HEIGHT)?size:(mid13(p->size[2])*(1-f)+mid13(p->size[3])*f)*b->scale;
    float angle=sample16(p->start_angle,&seed);angle+=age*sample16(p->angle_vel,&seed);
    float cs=cosf(angle),sn=sinf(angle);
    for(int k=0;k<3;k++){x[k]=width*(cs*rightVec[k]+sn*upVec[k]);y[k]=size*(cs*upVec[k]-sn*rightVec[k]);}
   }
   float alpha=fminf(1,mid13(p->rgba[3])/255.f)*alpha011(p,frac);
   if(per==1&&step<life*.4f&&!line)alpha*=.65f;
   for(int k=0;k<6;k++){
    int q=(int[]){0,1,2,2,1,3}[k];LightV*out=verts+n++;
    for(int d=0;d<3;d++){
     out->p[d]=pos[d]+(q&1?x[d]:-x[d])+(q&2?y[d]:-y[d]);
     out->rgba[d]=dark?rgb[d]*alpha:rgb[d];
    }
    out->rgba[3]=dark?1:alpha;out->uv[0]=line?q>>1:q&1;out->uv[1]=line?q&1:q>>1;
   }
  }
 }
 if(!n||!tex)return;
 if(dark)glBlendFuncSeparate(GL_ZERO,GL_ONE_MINUS_SRC_COLOR,GL_ZERO,GL_ONE);
 else glBlendFunc(GL_SRC_ALPHA,(p->flags&FXF_ADDITIVE)?GL_ONE:GL_ONE_MINUS_SRC_ALPHA);
 glBindTexture(GL_TEXTURE_2D,tex);
 glEnableClientState(GL_COLOR_ARRAY);glColorPointer(4,GL_FLOAT,sizeof(LightV),verts->rgba);
 glVertexPointer(3,GL_FLOAT,sizeof(LightV),verts->p);glTexCoordPointer(2,GL_FLOAT,sizeof(LightV),verts->uv);
 glDrawArrays(GL_TRIANGLES,0,n);glDisableClientState(GL_COLOR_ARRAY);drawn16++;
}
