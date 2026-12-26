// SPDX-License-Identifier: GPL-2.0-or-later
// Project each impact once in entity space. Keep triangle indices and decal UVs,
// then reuse the animated vertices already transformed for this frame.
struct Patch21 {unsigned tri;float sign;float uv[6];};
struct Mark21 {int part,n,node,material;unsigned count;Patch21 patch[24];};
struct Wounds21 {Inst*inst;int id;unsigned next;Mark21 mark[10];};
static Wounds21 wounds21[64];
static Floats decals21;
static unsigned victim012;
static Wounds21* lookup012(Inst*in,bool create){
 unsigned start=(unsigned)in->id&63;
 for(unsigned j=0;j<64;j++){
  auto&w=wounds21[(start+j)&63];
  if(w.inst==in&&w.id==in->id)return &w;
  if(!w.inst)return create?&w:nullptr;
 }
 return create?&wounds21[victim012++&63]:nullptr;
}
extern "C" void clearMarks21(){victim012=0;for(auto&w:wounds21)w.inst=nullptr;}
extern "C" void markHit21(void*instance,float time,int part,const float*at,const float*normal){
 auto*in=(Inst*)instance;Pose p;
 if(!in||!part||!in->EvalPose(time,p)||!p.file->hasGeometry)return;
 auto&f=*p.file;auto&g=f.geo;
 Vec3 n(normal),hit(at);if(Length(n)<.001f)return;n=Normalize(n);
 Vec3 x=Normalize(Cross(n,fabsf(n.z)<.9f?Vec3(0,0,1):Vec3(1,0,0))),y=Cross(n,x);
 auto&w=*lookup012(in,true);
 if(w.inst!=in||w.id!=in->id){w.inst=in;w.id=in->id;w.next=0;}
 float angle=w.next*2.39996f;
 Vec3 r=(x*cosf(angle)+y*sinf(angle))*.22f,u=Cross(n,r);
 // Cache only interpolated model-local samples. Always project each
 // impact against its own live instance transform and current visible part.
 static Floats pos;
 static uint32_t serial042;
 static FramePair fp042;
 if(!f.serial||serial042!=f.serial||memcmp(&fp042,&p.fp,sizeof fp042)){
  sampleData(f,p.fp,pos,false);serial042=f.serial;fp042=p.fp;++vertex042[12];
 }else ++vertex042[11];
 Matrix4 root=in->XF(p);
 Mark21 mark={};mark.part=part;
 struct Point042 {unsigned tag;int index;Vec3 point;};
 static Point042 points[512];static unsigned tag;
 if(!++tag){for(auto &v:points)v.tag=0;++tag;}
 for(auto&sf:g.surfaces){
  if(sf.node<0||in->obj->PartOfNode(&f,sf.node)!=part)continue;
  if(!in->PartShown(part)||!f.nodes[sf.node].visible.At(p.dominant))continue;
  mark.node=sf.node;mark.material=sf.material;mark.count=sf.tris.size();

  for(unsigned j=0;j+2<sf.tris.size()&&mark.n<24;j+=3){
   Vec3 v[3];Patch21 a={};a.tri=j;
   float z[3];
   for(int k=0;k<3;k++){
    int idx=g.corners[sf.tris[j+k]*3];
    auto &q=points[unsigned(idx)&511];
    if(q.tag!=tag||q.index!=idx){
     q.point=XformPoint(Vec3(idx<0?&g.pos[~idx*3]:&pos[idx*3]),root)-hit;
     q.tag=tag;q.index=idx;
    }
    v[k]=q.point;
    a.uv[2*k]=.5f+Dot(v[k],r);a.uv[2*k+1]=.5f+Dot(v[k],u);z[k]=Dot(v[k],n);
   }

   if((z[0]>2&&z[1]>2&&z[2]>2)||(z[0]<-2&&z[1]<-2&&z[2]<-2))continue;
   Vec3 face=Cross(v[2]-v[0],v[1]-v[0]);
   float facing=Dot(face,n);
   if(fabsf(facing)<=.15f*Length(face))continue;
   a.sign=facing<0?-1:1;
   bool outside=false;
   for(int k=0;k<2;k++){
    float a0=a.uv[k],a1=a.uv[k+2],a2=a.uv[k+4];
    if((a0<0&&a1<0&&a2<0)||(a0>1&&a1>1&&a2>1))outside=true;
   }
   if(!outside)mark.patch[mark.n++]=a;
  }
  if(mark.n)break;
 }
 if(mark.n)w.mark[w.next++%10]=mark;
#ifdef GLTEST
 fprintf(stderr,"MARK21 inst=%d part=%d xyz=%.1f %.1f %.1f triangles=%d total=%u\n",in->id,part,at[0],at[1],at[2],mark.n,w.next);
#endif
}
static void place21(const Wounds21&w,int part,int node,int material,const float*src,unsigned count){
 for(unsigned i=0;i<w.next&&i<10;i++){
  auto&m=w.mark[i];if(m.part!=part||m.node!=node||m.material!=material||m.count!=count)continue;
  for(int j=0;j<m.n;j++){
   auto&a=m.patch[j];const float*t=src+5*a.tri;
   Vec3 n=Cross(Vec3(t+10)-Vec3(t),Vec3(t+5)-Vec3(t));
   if(Length(n)<.0001f)continue;
   n=Normalize(n)*(.09f*a.sign);
   size_t start=decals21.size();decals21.resize(start+15);float*out=decals21.data()+start;
   for(int k=0;k<3;k++,out+=5){
    (Vec3(t+5*k)+n).Store(out);out[3]=a.uv[k*2];out[4]=a.uv[k*2+1];
   }
  }
 }
}
