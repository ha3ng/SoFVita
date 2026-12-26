// SPEC-401, FX_ElectricArc. Sample once per event, never per rendered frame.
static void arc011(const Trail27*t){
 vec3_t dir,step,h,v,prev={0},from,q;
 VectorSubtract(t->b,t->a,dir);
 float len=VectorNormalize(dir),seg=t->seg;
 if(seg<3||len<2*seg)return;
 int n=(int)(len/seg),jitter=(int)(1.6f*seg);
 VectorScale(dir,len/n,step);PerpendicularVector(h,dir);CrossProduct(dir,h,v);
 unsigned seed=t->seed;
 glColor4f(.98f,.98f,.98f,(150+.5f*t->life)/255.f);
 for(int k=1;k<n;k++){
  int dx=(int)(rand14(&seed)*jitter)-jitter/2,dy=(int)(rand14(&seed)*jitter)-jitter/2;
  for(int a=0;a<3;a++){
   float delta=step[a]+dx*h[a]+dy*v[a];
   from[a]=k==1?t->a[a]:prev[a]-.06f*delta;
   q[a]=k==1?t->a[a]+delta:.3f*(t->a[a]+(k-1)*step[a])+.7f*(prev[a]+delta);
  }
  line16(from,q,.14f*seg,lit011?lit011:glow11);VectorCopy(q,prev);
 }
}
