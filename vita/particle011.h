// FX_AxesFromDir with zero roll: right = horizontal perpendicular, up = right x forward.
static void axes011(const float*f,float*r,float*u){
 VectorSet(r,f[1],-f[0],0);
 if(VectorNormalize(r)<.00001f)VectorSet(r,0,-1,0);
 CrossProduct(r,f,u);
}
// FXPT_LINE, point2=0 uses a lookahead interval fixed at emission.
// point2=3 retains the launch direction but moves only under acceleration.
static void segment011(int mode,const float*v,const float*a,float age,float length,float*out){
 float speed=VectorLength(v);
 if(mode==0&&speed>=.1f){
  float dt=length/speed;
  for(int i=0;i<3;i++)out[i]=dt*(v[i]+a[i]*(age+.5f*dt));
 }else{
  VectorCopy((speed>=.1f?v:a),out);VectorNormalize(out);VectorScale(out,length,out);
 }
}
static void orient011(int mode,const float*f,const float*r,const float*u,float angle,float*x,float*y){
 if(mode==1)rotate33(angle,u,f,x,y);
 else if(mode==2)rotate33(angle,f,r,x,y);
 else if(mode==3){vec3_t neg;VectorScale(r,-1,neg);rotate33(angle,neg,u,x,y);}
 else rotate33(angle,r,u,x,y);
}
static float alpha011(const fx_eft_particle_t*p,float t){
 float a=p->alpha_min_ratio;
 if(p->alpha_style==0)return 1+(a-1)*t;
 if(p->alpha_style==1)return a+(1-a)*t;
 return p->alpha_style==2?1-fabsf(2*t-1):sinf(t*3.14159265f);
}
