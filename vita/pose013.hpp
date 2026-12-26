// SPDX-License-Identifier: GPL-2.0-or-later
// Cache only immutable frame samples. Never cache an entity, wound or material.
// Even when two actors share a frame their transitions and root matrices differ.
static unsigned hits013,miss013,slots013,reuse013;
static const float* positions013(const GhbFile&f,unsigned id,Floats&scratch){
 constexpr size_t cap=6144;
 struct Entry{uint32_t serial,frame,stamp;float data[cap];};
 // Keep overlapping bot transitions and attached weapons hot.
 static Entry cache[64];
 static uint32_t stamp;
 size_t n=(size_t)f.geo.nApos*3;
 if(n>cap){scratch.resize(n);f.AnimPositions(id,scratch.data());return scratch.data();}
 Entry*old=cache;
 ++stamp;
 for(auto&e:cache){
  if(e.stamp&&e.serial==f.serial&&e.frame==id){
   hits013++;e.stamp=stamp;return e.data;
  }
  if(!e.stamp||stamp-e.stamp>stamp-old->stamp)old=&e;
 }
 miss013++;f.AnimPositions(id,old->data);old->serial=f.serial;old->frame=id;old->stamp=stamp;
 return old->data;
}
static void pose013(const GhbFile&f,const FramePair&fp,Floats&dst,const Matrix4&R){
 size_t n=(size_t)f.geo.nApos*3;
 dst.resize(n);if(!n)return;
 unsigned start042=modelClock013();
 static Floats scratch[4];
 const float*a=positions013(f,fp.a,scratch[0]);
 const float*b=(fp.a!=fp.b&&fp.w<1)?positions013(f,fp.b,scratch[1]):nullptr;
 const float*c=fp.k>0?positions013(f,fp.c,scratch[2]):nullptr;
 const float*d=(c&&fp.c!=fp.d&&fp.w2<1)?positions013(f,fp.d,scratch[3]):nullptr;
 unsigned blend042=modelClock013();vertex042[0]+=blend042-start042;
 for(size_t i=0;i<n;i+=3){
  Vec3 v(a+i);
  if(b)v=v*fp.w+Vec3(b+i)*(1-fp.w);
  if(c){
   Vec3 t(c+i);
   if(d)t=t*fp.w2+Vec3(d+i)*(1-fp.w2);
   v=v+(t-v)*fp.k;
  }
  XformPoint(v,R).Store(dst.data()+i);
 }
 vertex042[1]+=modelClock013()-blend042;
}
extern "C" void stats013(unsigned*p){
 p[0]=hits013;p[1]=miss013;p[2]=slots013;p[3]=reuse013;
 hits013=miss013=slots013=reuse013=0;
}
