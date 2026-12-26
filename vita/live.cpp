// SPDX-License-Identifier: GPL-2.0-or-later
#include "ghoul_internal.h"
#ifdef GLTEST
#include <set>
#endif
using namespace ghoul;
extern "C" void spawnDepth021(const float*,int);
extern "C" int spawnPlayer021;
extern "C" void drawSurface(const char*,int,int,const void*,float*,int,const float*,int);
// This renderer shades at entity level. Decode only positions and UVs.
using Floats=std::vector<float>;
static void pairData(const GhbFile&f,const FramePair&fp,Floats&dst,bool uv){
 static Floats next;
 size_t n=uv?f.geo.nAtex*2:f.geo.nApos*3;
 dst.resize(n);if(!n)return;
 auto sample=[&](unsigned id,float*out){if(uv)f.AnimTexCoords(id,out);else f.AnimPositions(id,out);};
 sample(fp.a,dst.data());
 if(fp.a==fp.b||fp.w>=1)return;
 next.resize(n);sample(fp.b,next.data());
 for(size_t i=0;i<n;i++)dst[i]=dst[i]*fp.w+next[i]*(1-fp.w);
}
static void sampleData(const GhbFile&f,const FramePair&fp,Floats&dst,bool uv){
 pairData(f,fp,dst,uv);
 if(fp.k<=0||dst.empty())return;
 static Floats last;
 pairData(f,fp.Second(),last,uv);
 for(size_t i=0;i<dst.size();i++)dst[i]+=(last[i]-dst[i])*fp.k;
}
struct Group {Texture*tex;float color[10];int blend;Floats vertices;};
template<typename T>static T material18(const Track<T>&tr,const FramePair&fp){
 auto sample=[&](FramePair f){return tr.At(f.b)+(tr.At(f.a)-tr.At(f.b))*f.w;};
 T v=sample(fp);if(fp.k>0)v=v+(sample(fp.Second())-v)*fp.k;return v;
}
static std::vector<Group> groups;
static size_t usedGroups;
static Floats& acquire(Texture*t,const float*color,int blend){
 // Keep translucent material order. Merge opaque pieces of the same instance.
 // Adjacent translucent triangles retain their submission order.
 if(blend&&usedGroups){
  auto&g=groups[usedGroups-1];
  if(g.blend==blend&&g.tex==t&&!memcmp(color,g.color,sizeof(g.color))&&
     g.vertices.size()<250000&&color[9]==0)return g.vertices;
 }
 if(!blend)for(size_t i=usedGroups;i>0;i--){
  auto&g=groups[i-1];if(g.blend)break;
  if(t==g.tex&&!memcmp(color,g.color,sizeof(g.color))&&g.vertices.size()<250000)return g.vertices;
 }
 if(usedGroups==groups.size())groups.emplace_back();
 auto&g=groups[usedGroups++];g.tex=t;memcpy(g.color,color,sizeof(g.color));g.blend=blend;g.vertices.clear();return g.vertices;
}
extern "C" void highlight23(float*,int,const float*,float,float);
extern "C" void drawMarks21(float*,int);
extern "C" unsigned modelClock013();
extern "C" {unsigned vertex042[13];extern unsigned codec042[7];}
#include "marks21.hpp"
#include "pose013.hpp"
// Cache only the union of the exact local mesh bounds. Model lifetime,
// dominant frame, all part switches and the full local transform must match.
extern "C" int bounds039(void *ptr,float time,float *lo,float *hi,int save){
 Inst *in=(Inst*)ptr;
 if(!in->paused || in->obj->parts.size()>512 || in->partFlags.size()>512)return 0;
 Pose p;if(!in->EvalPose(time,p))return 0;
 struct Entry{
  unsigned serial,frame,parts,flags;
  const Object *object;
  Matrix4 xf;
  uint8_t shown[512];
  float low[3],high[3];
 };
 static Entry slots[128];
 Entry &s=slots[unsigned(in->id)&127];
 Matrix4 m=in->XF(p);
 unsigned n=in->partFlags.size();
 if(save){
  s.serial=p.file->serial;s.frame=p.dominant;s.parts=in->obj->parts.size();s.object=in->obj;
  s.flags=n;s.xf=m;if(n)memcpy(s.shown,in->partFlags.data(),n);
  memcpy(s.low,lo,12);memcpy(s.high,hi,12);
  return 0;
 }
 if(!s.serial||s.serial!=p.file->serial||s.frame!=p.dominant||s.object!=in->obj||
    s.parts!=in->obj->parts.size()||s.flags!=n||memcmp(&s.xf,&m,sizeof m)||
    (n&&memcmp(s.shown,in->partFlags.data(),n)))return 0;
 memcpy(lo,s.low,12);memcpy(hi,s.high,12);
 return 1;
}
#include "frozen037.hpp"
extern "C" int Hinge45(void*);
extern "C" float tickFraction45(void);
static float*flashPoint21;
static bool found21;
// At rest and when child animations freeze, include interpolated vertices and bolt-ons.
// No texture loads, draw-list mutations or per-frame work for resting drops.
static void bounds015(Inst*in,float time,const Matrix4&root,int depth,float*mn,float*mx){
 Pose p;if(depth>10||!in->EvalPose(time,p))return;
 Matrix4 R=MatMul(in->XF(p),root);
 auto&f=*p.file;auto&g=f.geo;
 if(f.hasGeometry){
  static Floats pos;
  bool sampled=false;
  const auto&map=in->obj->Map(&f);
  for(auto&sf:g.surfaces){
   if(sf.node<0||sf.material>=f.materials.size()||sf.tris.empty())continue;
   int part=map.nodePart[sf.node];
   if((part&&!in->PartShown(part))||!f.nodes[sf.node].visible.At(p.dominant))continue;
   if(material18(f.materials[sf.material].opacity,p.fp)*(in->tint[3]/255.f)<.01f)continue;
   if(!sampled){sampleData(f,p.fp,pos,false);sampled=true;}
   for(auto ci:sf.tris){
    int idx=g.corners[ci*3];float v[3];
    XformPoint(Vec3(idx<0?&g.pos[~idx*3]:&pos[idx*3]),R).Store(v);
    for(int j=0;j<3;j++){mn[j]=std::min(mn[j],v[j]);mx[j]=std::max(mx[j],v[j]);}
   }
  }
 }
 if(depth<0)return; // DM ground contact excludes carried weapons and accessories.
 for(auto&ch:in->children)bounds015(ch.inst,time,in->ChildRoot(time,R,ch.bolt),depth+1,mn,mx);
}
extern "C" void pieceBounds015(void*ptr,float time,float*mn,float*mx){
 bounds015((Inst*)ptr,time,MatIdentity(),0,mn,mx);
}
// Cache a resting pose relative to its root so server lift changes cancel at render time.
extern "C" float base022(void*ptr,float time,int slot,unsigned gen){
 struct Entry{void*inst;unsigned gen;const void*file;FramePair fp;float low,stamp;};
 static Entry cache[32];auto &c=cache[slot%32];
 auto in=(Inst*)ptr;Pose p;if(!in->EvalPose(time,p))return 9999;
 float lift=in->XF(p).m[3][2];
 if(c.inst!=ptr||c.gen!=gen||c.file!=p.file||memcmp(&c.fp,&p.fp,sizeof(p.fp))||time<c.stamp||time-c.stamp>.25f){
  float mn[]={9999,9999,9999},mx[]={-9999,-9999,-9999};
  bounds015(in,time,MatIdentity(),-1,mn,mx);
  c={ptr,gen,p.file,p.fp,mn[2]-lift,time};
 }
 return c.low+lift;
}
#ifdef GLTEST
extern "C" void audit028(void*ptr,float time,int slot,int dm,const float *pos,float raw){
 auto in=(Inst*)ptr;Pose p;if(!in->EvalPose(time,p))return;
 float mn[]={9999,9999,9999},mx[]={-9999,-9999,-9999};
 bounds015(in,time,MatIdentity(),-1,mn,mx);
 fprintf(stderr,"REST028 %d %d %p %.3f %.2f %.2f %.2f %.2f %.2f %.2f %s %d %d %.3f\n",dm,slot,ptr,time,pos[0],pos[1],raw,pos[2]+in->XF(p).m[3][2],pos[2]+mn[2],pos[2]+mx[2],p.seq?p.seq->name.c_str():"-",p.fp.a,p.fp.b,p.fp.w);
}
#endif
// Explosive gibbing switches the instance off before its corpse slot is retired.
extern "C" int casterOn032(void*ptr){
 auto in=(Inst*)ptr;
 return in&&in->on&&in->seq&&in->tint[3];
}
static bool bodyDrawn032;
extern "C" int bodyVisible032(){return bodyDrawn032;}
static void drawNode(Inst*in,float time,const Matrix4&root,int depth,bool warm=false){
 Pose p;if(depth>10||!in->EvalPose(time,p))return;
 Matrix4 local=in->XF(p);
 if(!warm&&depth==1&&Hinge45(in)){
  float a=.3f*(1.f-tickFraction45());
  Matrix4 rot=MatIdentity(),bolt;
  rot.flags=0;rot.m[0][0]=rot.m[1][1]=cosf(a);
  rot.m[0][1]=sinf(a);rot.m[1][0]=-rot.m[0][1];
  local=MatMul(rot,in->xf);
  if(in->attachBolt&&in->BoltModel(p,in->attachBolt,bolt))local=MatMul(MatInverse(bolt),local);
 }
 Matrix4 R=MatMul(local,root);
 auto &f=*p.file;auto &g=f.geo;auto*o=in->obj;
 if(flashPoint21&&depth&&!found21){
  int bolt=o->FindPart("flash");Matrix4 b;
  if(bolt&&in->BoltModel(p,bolt,b)){
   XformPoint(Vec3(b.m[3]),R).Store(flashPoint21);found21=true;
  }
 }
 auto*w21=(depth||warm)?nullptr:lookup012(in,false);
 if(f.hasGeometry){
 static Floats pos,uv;
 bool sampled=false;
 // A static position may be referenced by many corners with different UVs.
 // The transform belongs only to this node, including attachments.
 struct Static042 {unsigned epoch;float value[3];};
 static Static042 fixed[2048];
 static unsigned epoch;
 unsigned node042=++epoch;
 if(!node042){memset(fixed,0,sizeof fixed);node042=++epoch;}
 const auto&map013=o->Map(&f);
 ImageList*lists013[64];uint64_t known013=0;
 for(auto&sf:g.surfaces){
 if(sf.node<0||sf.material>=f.materials.size()||sf.tris.empty())continue;
 int part=map013.nodePart[sf.node];
 if((part&&!in->PartShown(part))||!f.nodes[sf.node].visible.At(p.dominant))continue;
 auto&m=f.materials[sf.material];float opacity=material18(m.opacity,p.fp)*(in->tint[3]/255.f);if(opacity<.01f)continue;
 ImageList*l=nullptr;Texture*t=nullptr;
 if(m.slots[0].hasTexture){
  unsigned index=sf.material;
  uint64_t bit=index<64?uint64_t(1)<<index:0;
  if(known013&bit){l=lists013[index];reuse013++;}
  else{
   l=o->SlotList(&f,index,0);slots013++;
   if(bit){known013|=bit;lists013[index]=l;}
  }
 }
 if(l&&m.slots[0].hasTexture){
 int mid=map013.fileMatId[sf.material],idx=m.slots[0].image.At(p.dominant);
 auto it=in->skinOverrides.find({mid,part});
 if(it==in->skinOverrides.end())it=in->skinOverrides.find({mid,0});
 if(it!=in->skinOverrides.end())idx+=std::max(0,o->SkinImage(it->second));
 t=ListTexture(l,idx,true);
 }
#ifdef GLTEST
 if(getenv("TEX23")&&t&&(!strncasecmp(t->name.c_str(),"GHOUL/OBJECTS/",14)||m.specularCapable)){
  static std::set<std::string> names23;
  if(names23.insert(t->name).second)fprintf(stderr,"SPEC23 %s %d slot=%d gloss=%.2f level=%.2f\n",t->name.c_str(),m.specularCapable,m.slots[1].hasTexture,material18(m.gloss,p.fp),material18(m.specLevel,p.fp));
 }
 if(!warm&&(f.nodes[sf.node].nameUpper.find("GZ")!=std::string::npos|| (p.seq&&p.seq->nameUpper.find("GUTS")!=std::string::npos))){
  fprintf(stderr,"SKIN20 %s %s tex=%s decoded=%d alpha=%d blend=%d opacity=%.2f\n",p.seq?p.seq->name.c_str():"-",f.nodes[sf.node].name.c_str(),t?t->name.c_str():"-",t&&t->decoded,m.alphaTexture,m.blend,opacity);
 }
#endif
 if(warm){if(t&&t->decoded&&!t->rgba.empty())drawSurface(t->name.c_str(),t->width,t->height,t->rgba.data(),nullptr,0,nullptr,0);continue;}
 Vec3 rgb=t&&t->decoded?Vec3(1,1,1):material18(m.diffuse,p.fp);
 float color[10]={rgb.x*in->tint[0]/255.f,rgb.y*in->tint[1]/255.f,rgb.z*in->tint[2]/255.f,opacity,material18(m.selfIllum,p.fp)};
 if(m.specularCapable&&t&&!strncasecmp(t->name.c_str(),"GHOUL/OBJECTS/",14)&&color[4]<.99f){
  auto gloss=material18(m.gloss,p.fp),level=material18(m.specLevel,p.fp);
  if(gloss>0&&level>.051f){
   material18(m.specular,p.fp).Store(color+5);
   color[8]=exp2f(10*gloss);color[9]=level*opacity;
  }
 }
 int blend=m.blend==1?2:(m.alphaTexture||opacity<.99f||m.blend)?1:0;
 if(t&&!strncasecmp(t->name.c_str(),"GHOUL/COMSKIN/GZ_",17)&&strcasecmp(t->name.c_str(),"GHOUL/COMSKIN/GZ_ARMOR")){
  blend=1;color[3]*=.88f;color[4]=0;
 }
 // A translucent spawn must still occlude its own back faces.
 if(spawnPlayer021&&!depth&&blend==1&&!m.alphaTexture&&!m.blend&&in->tint[3]<255&&material18(m.opacity,p.fp)>.99f)blend=3;
 auto&slot=m.slots[0];bool transform=t&&!slot.staticUV&&!slot.uv.v.empty();
 Matrix4 uvmat;
 if(transform){
  uvmat=slot.uv.At(p.fp.a);
  if(p.adjacent){
   auto&other=slot.uv.At(p.fp.b);
   for(int row:{0,1,3})for(int c=0;c<2;c++)uvmat.m[row][c]+=(other.m[row][c]-uvmat.m[row][c])*(1-p.fp.w);
  }
 }
 if(!depth)bodyDrawn032=true;
 auto&buf=acquire(t,color,blend);size_t start=buf.size();
 buf.resize(start+sf.tris.size()*5);float*b=buf.data()+start;
 bool hit037=false;
 auto *store037=mesh037(in,p,R,unsigned(&sf-g.surfaces.data()),transform,b,sf.tris.size()*5,hit037);
 if(!hit037){
 if(!sampled){
  pose013(f,p.fp,pos,R);
  if(g.nAtex){unsigned start=modelClock013();sampleData(f,p.fp,uv,true);vertex042[2]+=modelClock013()-start;}
  else uv.clear();
  sampled=true;
 }
 unsigned expand042=modelClock013();
 for(auto ci:sf.tris){
 int a=g.corners[ci*3],u=g.corners[ci*3+2];
 if(a<0){
  unsigned idx=~a;
  if(idx<2048){
   auto &cache=fixed[idx];
   if(cache.epoch!=node042){XformPoint(Vec3(&g.pos[idx*3]),R).Store(cache.value);cache.epoch=node042;}
   memcpy(b,cache.value,12);
  }else XformPoint(Vec3(&g.pos[idx*3]),R).Store(b);
 }else memcpy(b,&pos[a*3],12);
 auto*tc=u<0?&g.uv[~u*2]:size_t(u*2+1)<uv.size()?&uv[u*2]:nullptr;
 if(tc&&transform)for(int j=0;j<2;j++)b[3+j]=tc[0]*uvmat.m[0][j]+tc[1]*uvmat.m[1][j]+uvmat.m[3][j];
 else {b[3]=tc?tc[0]:0;b[4]=tc?tc[1]:0;}b+=5;
 }

 vertex042[3]+=modelClock013()-expand042;
 if(store037)memcpy(pool037+store037->offset,buf.data()+start,sf.tris.size()*5*sizeof(float));
 }
 if(w21&&w21->next)place21(*w21,part,sf.node,sf.material,buf.data()+start,sf.tris.size());
 }}
 for(auto&ch:in->children)drawNode(ch.inst,time,in->ChildRoot(time,R,ch.bolt),depth+1,warm);
}
#ifdef GLTEST
// Measure preparation only. The live frame is submitted exactly once afterward.
extern "C" unsigned modelClock013();
extern "C" {unsigned batch037[2],calls037;int measure037;}
static void testMesh037(Inst *in,float time){
 int old=bypass037;
 for(int k=0;k<2;k++){
  bypass037=(calls037+k)&1;
  unsigned start=modelClock013();
  for(int rep=0;rep<32;rep++){
   bodyDrawn032=false;decals21.clear();usedGroups=0;
   drawNode(in,time,MatIdentity(),0);
  }
  batch037[bypass037]+=modelClock013()-start;
 }
 ++calls037;bypass037=old;
}
#endif
extern "C" void warmModel15(void*i,float time){drawNode((Inst*)i,time,MatIdentity(),0,true);}
extern "C" unsigned modelClock013();
extern "C" void liveModel(void*i,float time){
#ifdef GLTEST
 if(measure037&&corpse037&&((Inst*)i)->paused&&!flashPoint21)testMesh037((Inst*)i,time);
#endif
 unsigned before042[]={vertex042[0],vertex042[1],vertex042[2],vertex042[3],codec042[2]};
 unsigned start013=modelClock013();
 bodyDrawn032=false;decals21.clear();usedGroups=0;drawNode((Inst*)i,time,MatIdentity(),0);
 extern unsigned buildTime013;
 unsigned elapsed042=modelClock013()-start013;
 buildTime013+=elapsed042;vertex042[4]+=elapsed042;
 if(elapsed042>vertex042[5]){
  vertex042[5]=elapsed042;
  for(int k=0;k<4;k++)vertex042[6+k]=vertex042[k]-before042[k];
  vertex042[10]=codec042[2]-before042[4];
 }
 if(spawnPlayer021){
  for(size_t j=0;j<usedGroups;j++)if(groups[j].blend==3){
   auto &v=groups[j].vertices;spawnDepth021(v.data(),v.size()/5);
  }
 }
 for(size_t j=0;j<usedGroups;j++){
  auto&g=groups[j];auto*t=g.tex;auto&v=g.vertices;
  if(t&&t->decoded&&!t->rgba.empty())drawSurface(t->name.c_str(),t->width,t->height,t->rgba.data(),v.data(),v.size()/5,g.color,g.blend);
  else drawSurface("",1,1,nullptr,v.data(),v.size()/5,g.color,g.blend);
  if(g.color[9]>0)highlight23(v.data(),v.size()/5,g.color+5,g.color[8],g.color[9]);
 }
 if(!decals21.empty()){

  drawMarks21(decals21.data(),(int)decals21.size()/5);
 }
}
extern "C" int liveShot21(void*i,float time,float*point){
 flashPoint21=point;found21=false;liveModel(i,time);flashPoint21=nullptr;return found21;
}
#include "front16.hpp"
extern "C" int weaponPose18(void*v,float time,int*a,int*b,float*w){
 Pose p;if(!v||!((Inst*)v)->EvalPose(time,p)||!p.seq)return 0;
 auto&n=p.seq->nameUpper;
 int phase=n=="FIRE2_1"?4:n=="FIRE2_2"?5:n=="RELOAD_1"?1:n=="RELOAD_LOOP"?2:n=="RELOAD_2"?3:0;
 if(phase){*a=p.fp.a;*b=p.fp.b;*w=1-p.fp.w;}
 return phase;
}
#ifdef GLTEST
extern "C" const char*seq18(void*v,float time){
 Pose p;return v&&((Inst*)v)->EvalPose(time,p)&&p.seq?p.seq->name.c_str():"-";
}
#endif
#include "chunks18.hpp"

extern "C" int bolt31(void*ptr,float time,int bolt,float*out){
 Matrix4 m={};m.m[3][3]=-12345.f;
 static_cast<Inst*>(ptr)->GetBoltMatrix(time,&m,bolt,5,true);
 if(m.m[3][3]==-12345.f)return 0;
 memcpy(out,m.m,sizeof(m.m));return 1;
}

// Resolve only descendants of the emitting entity, never an unrelated recycled handle.
extern "C" void* child32(void*ptr,int id,int depth){
 Inst*p=static_cast<Inst*>(ptr);
 if(!p||depth>12)return nullptr;
 if(!id||p->GetInstanceId()==id)return p;
 for(int i=0;i<p->NumChildren();i++){
  if(void*q=child32(p->GetChild(i,nullptr),id,depth+1))return q;
 }
 return nullptr;
}

#include "view34.h"
extern "C" Clip34 clip34(void*v,float time){
 Pose p;
 if(!v||!((Inst*)v)->EvalPose(time,p)||!p.seq)return {};
 auto&s=*p.seq;
 auto&n=s.nameUpper;
 int action=n.find("FIRE")==0||n.find("CHARGE")==0||n=="DRYFIRE";
 if(!action&&n.find("IDLE")!=0)return {};
 if(!s.count||!(s.frameMs>0))return {};
 auto*in=static_cast<Inst*>(v);
 return {(int)s.first,(int)s.count,action,s.frameMs,p.f*(s.count-(in->mode!=0)),in->S,in->mode==0};
}
#include "warm35.hpp"
#ifdef GLTEST
// Two GHOUL sequence requests in one server tick, e.g. movement then pain.
extern "C" int blend014(void*ptr,float t){
 auto*in=(Inst*)ptr;Pose old;
 if(!in->EvalPose(t,old)||!old.file||old.file->geo.nApos<80)return -1;
 int a=0,b=0;
 for(int i=1;i<=int(in->obj->seqs.size());i++){
  auto*s=in->obj->Seq(i);
  if(s->file!=old.file||s->index<0||s->placeholder)continue;
  auto&seq=old.file->sequences[s->index];
  if(seq.count<4||seq.first==old.fp.a||seq.first==old.fp.b)continue;
  if(!a)a=i;
  else if(seq.nameUpper.find(getenv("LIMB014")?getenv("LIMB014"):"SDEAD")!=std::string::npos){b=i;break;}
 }
 if(!a||!b)return -1;
 in->Play(a,t,0,true,1,false,false);in->Play(b,t,0,true,1,false,false);
 Pose hit,end;
 if(!in->EvalPose(t,hit)||!in->EvalPose(t+.15f,end))return -1;
 Floats v,w;sampleData(*old.file,old.fp,v,false);sampleData(*hit.file,hit.fp,w,false);
 float jump=0;for(size_t i=0;i<v.size();i++)jump=std::max(jump,fabsf(v[i]-w[i]));
 fprintf(stderr,"BLEND014 %s -> %s jump=%.3f final=%.3f\n",old.seq->name.c_str(),hit.seq->name.c_str(),jump,end.fp.k);
 return jump<.001f&&end.fp.k==0;
}
#endif
#ifdef GLTEST
extern "C" float bottom015(void*ptr,float time,const float*z){
 bodyDrawn032=false;decals21.clear();usedGroups=0;drawNode((Inst*)ptr,time,MatIdentity(),0);
 float low=1e6;
 for(size_t j=0;j<usedGroups;j++){
  auto&v=groups[j].vertices;
  for(size_t k=0;k<v.size();k+=5)low=std::min(low,v[k]*z[0]+v[k+1]*z[1]+v[k+2]*z[2]);
 }
 return low;
}
#endif
#include "project018.hpp"
#ifdef GLTEST
#include "ref042.hpp"
#include "bench042.hpp"
namespace ghoul {std::shared_ptr<const DecodedChunk> PositionChunk042(const GhbFile &,uint32_t);}
extern "C" void checkFile042(void *ptr,float time){
 static std::set<unsigned> seen;
 static unsigned count,verts,normals;
 if(!ptr){fprintf(stderr,"CHECK042 files=%zu chunks=%u positions=%u normals=%u\n",seen.size(),count,verts,normals);return;}
 Pose p;if(!((Inst*)ptr)->EvalPose(time,p))return;
 const auto&f=*p.file;const auto&g=f.geo;
 if(!g.chunked||!seen.insert(f.serial).second)return;
 if(getenv("BENCH042"))bench042(f);
 for(unsigned ci=0;ci<g.chunks.size();ci++){
  const auto&c=g.chunks[ci];const auto *base=f.PartB()+g.nodeanimSize;
  auto pos=ghoul::PositionChunk042(f,ci);
  Floats expected(size_t(c.count)*g.nApos*3);
  unsigned bits=ref042::DecodePositionStream(base+c.posOffset,c.normOffset-c.posOffset,g.nApos,c.count,c.bits,c.scale,c.offset,expected.data());
  if(bits!=pos->posBitsUsed||expected.size()!=pos->pos.size()||(!expected.empty()&&memcmp(expected.data(),pos->pos.data(),expected.size()*4)))abort();
  auto full=GetDecodedChunk(f,ci);
  Floats normal(size_t(c.count)*g.nAnorm*3);
  if(!normal.empty())DecodeNormalStream(base+c.normOffset,c.normEnd-c.normOffset,g.nAnorm,c.count,normal.data());
  if(full->norm.size()!=normal.size()||(!normal.empty()&&memcmp(full->norm.data(),normal.data(),normal.size()*4)))abort();
  ++count;verts+=expected.size()/3;normals+=normal.size()/3;
 }
}
#endif
