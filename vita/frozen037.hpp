// SPDX-License-Identifier: GPL-2.0-or-later
// Cache only expanded, model-local triangles of paused corpses. Lighting,
// damage decals, visibility and texture changes stay on the live draw path.
extern "C" { unsigned frozenHits037, frozenMiss037, frozenVerts037; int corpse037; }
#ifdef GLTEST
extern "C" { int bypass037; }
#endif
struct Mesh037 {
 uint32_t serial,index,offset,end,generation;
 FramePair frames;
 Matrix4 matrix;
 bool adjacent,uv;
};
static Mesh037 entries037[256][4];
static float pool037[256*1024];
static uint32_t cursor037,epoch037=1;
static bool valid037(const Mesh037 &m){
 return m.serial && (m.generation==epoch037 ||
        (m.generation+1==epoch037 && m.offset>=cursor037));
}
static Mesh037 *mesh037(Inst *in,const Pose &p,const Matrix4 &matrix,unsigned index,
                        bool uv,float *dst,size_t count,bool &hit){
 hit=false;
#ifdef GLTEST
 if(bypass037)return nullptr;
#endif
 if(!corpse037||!in->paused||count>sizeof(pool037)/sizeof(float))return nullptr;
 auto &bucket=entries037[(unsigned(in->id)*73u+index*17u)&255u];
 Mesh037 *old=&bucket[0];
 for(auto &m:bucket){
  if(!valid037(m)){old=&m;continue;}
  if(m.serial==p.file->serial&&m.index==index&&m.end-m.offset==count&&
     m.uv==uv&&m.adjacent==p.adjacent&&!memcmp(&m.frames,&p.fp,sizeof(m.frames))&&
     !memcmp(&m.matrix,&matrix,sizeof(matrix))){
   memcpy(dst,pool037+m.offset,count*sizeof(float));
   ++frozenHits037;frozenVerts037+=count/5;hit=true;
   return nullptr;
  }
  if(valid037(*old)&&(m.generation<old->generation||
     (m.generation==old->generation&&m.offset<old->offset)))old=&m;
 }
 ++frozenMiss037;
 if(cursor037+count>sizeof(pool037)/sizeof(float)){
  cursor037=0;
  if(!++epoch037){for(auto &b:entries037)for(auto &m:b)m.serial=0;epoch037=1;}
 }
 uint32_t offset=cursor037;cursor037+=count;
 *old={p.file->serial,index,offset,cursor037,epoch037,p.fp,matrix,p.adjacent,uv};
 return old;
}
