// SPDX-License-Identifier: GPL-2.0-or-later
#include "ghb_file.h"
#include <cstdio>
#include <cstdlib>
#ifdef __vita__
#include <psp2/kernel/processmgr.h>
extern "C" long long Sys_Microseconds(){return sceKernelGetProcessTimeWide();}
#else
#include <chrono>
extern "C" long long Sys_Microseconds(){return std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();}
#endif
extern "C" int FS_LoadFile(const char*,void**);
extern "C" void Com_Printf(const char*,...);
using namespace ghoul;
struct Mesh {
 GhbFile file;
 std::vector<float> texcoords,verts[22];
};
static Mesh models[18];
static Vec3 grip,bolt13;
static Matrix4 flash33;
extern "C" void flashAxes33(float*out){
 for(int i=0;i<3;i++)for(int j=0;j<3;j++)out[3*i+j]=flash33.m[2-i][j];
}
static bool haveBolt13,haveShell27;
static Vec3 shell27,exhaust27;static bool hasExhaust27;
extern "C" int exhaustBolt27(float*out){exhaust27.Store(out);return hasExhaust27;}
extern "C" int shellBolt27(float*out){shell27.Store(out);return haveShell27;}
extern "C" int muzzleBolt13(float *out){bolt13.Store(out);return haveBolt13;}
extern "C" void handPoint(float *out){grip.Store(out);}
static const char *paths[]={"weapon/inview/pistol1/pistol1","weapon/inview/knife/knife","enemy/meso/meso_tsr2","enemy/bolt/w_machinepistol","weapon/inview/pistol2/pistol2","weapon/inview/shotgun/shotgun","weapon/inview/mpistol/mpistol","weapon/inview/assaultrifle/assaultrifle","weapon/inview/sniperrifle/sniperrifle","weapon/inview/machinegun/machinegun","weapon/inview/autoshotgun/autoshotgun","items/pick-ups/ammo/box","items/pick-ups/healthsm/health","items/pick-ups/armor/armor","weapon/inview/rocket/rocket","weapon/inview/mpg/mpg","weapon/inview/flamegun/flamegun","weapon/inview/throwhand/throwhand"};
extern "C" void loadModel(){
 for(int i=0;i<18;i++){
  char path[128];snprintf(path,sizeof path,"ghoul/%s.ghb",paths[i]);
  void *raw=nullptr;int n=FS_LoadFile(path,&raw);
  auto &m=models[i].file;std::string error;
  if(n>0&&m.ParseMemory((const uint8_t*)raw,n,path,&error))
   Com_Printf("GHOUL %s %u frames %u meshes\n",paths[i],m.frames,(unsigned)m.meshes.size());
  else Com_Printf("GHOUL unavailable %s\n",path);
#ifdef GLTEST
  if(getenv("TRACE34"))for(auto&s:m.sequences)if(s.nameUpper.find("FIRE")==0||s.nameUpper.find("IDLE")==0)Com_Printf("CLIP34 %d %s %d %d %.3f\n",i,s.nameUpper.c_str(),s.first,s.count,s.frameMs);
#endif
#ifdef GLTEST
  if(i==17&&getenv("DATA014")){
   for(auto&s:m.sequences)for(auto&e:s.events)Com_Printf("EVENT014 %s %.1f %s\n",e.type.c_str(),e.timeMs,e.arg.c_str());
   for(auto&s:m.geo.surfaces){
    auto&g=m.geo;std::vector<float> v(g.nApos*3);
    Com_Printf("NODE014 %s",m.nodes[s.node].name.c_str());
    for(unsigned j=0;j<m.frames;j++){
     m.AnimPositions(j,v.data());Vec3 c(0,0,0);
     for(auto index:s.tris){int k=g.corners[3*index];c+=Vec3(k<0?&g.pos[~k*3]:&v[k*3]);}
     c=c*(1.f/s.tris.size());Com_Printf(" %d:%.1f/%.1f/%.1f",m.nodes[s.node].visible.At(j),c.x,c.y,c.z);
    }Com_Printf("\n");
   }
  }
#endif
  if(i==17||i==5){
   for(auto &s:m.sequences)if(i==17||s.nameUpper.find("RELOAD")==0)Com_Printf("CLIP18 %s %d %d %.1f\n",s.name.c_str(),s.first,s.count,s.frameMs);
   if(i==17)for(auto &s:m.materials)Com_Printf("HAND18 %s %s\n",s.name.c_str(),s.slots[0].texture.c_str());
  }
  free(raw);
 }
}
extern "C" int clip33(int*first,int*count,float*ms){
 auto&f=models[5].file;
 for(auto&s:f.sequences)if(s.nameUpper=="FIRE1"&&s.frameMs>0&&s.count>0){
  *first=s.first;*count=s.count;*ms=s.frameMs;return 1;
 }
 return 0;
}
static bool part(const std::string& name){
 static const char* names[]={"_BALDHEAD","_COMFACE","_REAR","_LEAR","_NECK","_LCLOSED","_RCLOSED","_LFOREARM_T_T","_RFOREARM_T_T","_LBICEP_T_T","_RBICEP_T_T","_RTIGHTTHIGH","_LTIGHTTHIGH","_RTIGHTCALF","_LTIGHTCALF","_RBOOTFOOT","_LBOOTFOOT","_TIGHTHIPS","_TIGHTCHEST"};
 for(auto s:names)if(name==s)return true;
 return false;
}
// Two decoded keyframes per instance. Retain the last blended pose across clip changes.
struct PoseCache {
 int a=-1,b=-1,clip=-1;
 float fade=0;
 Vec3 bolt,previousBolt;bool validBolt=false;
 std::vector<float> first,next,pose,previous;
};
static PoseCache poses[17];
extern "C" float poseModel(int id,int slot,int clip,int frame,int next,float t,int dt){
 Mesh &m=models[id];auto &f=m.file;auto &g=f.geo;
 for(auto& v:m.verts)v.clear();
 if(!f.hasGeometry||(unsigned)frame>=f.frames||(unsigned)next>=f.frames)return 0;
 auto &c=poses[slot];
 if(slot>=4&&slot<16){
  haveBolt13=false;haveShell27=false;hasExhaust27=false;
  if(id==14)for(auto &node:f.nodes)if(node.nameUpper=="EXHAUST_L"){
   Matrix4 mat;FramePair pair;pair.a=frame;pair.b=next;pair.w=1-t;
   f.NodeMatrixPair(node,pair,mat);exhaust27=Vec3(mat.m[3]);hasExhaust27=true;break;
  }
  for(auto &node:f.nodes)if(node.nameUpper=="SHELL"){
   Matrix4 mat;FramePair pair;pair.a=frame;pair.b=next;pair.w=1-t;
   f.NodeMatrixPair(node,pair,mat);shell27=Vec3(mat.m[3]);haveShell27=true;break;
  }
  for(auto &node:f.nodes)if(node.nameUpper=="FLASH"){
   Matrix4 mat;FramePair pair;pair.a=frame;pair.b=next;pair.w=1-t;
   f.NodeMatrixPair(node,pair,mat);
   flash33=mat;bolt13=Vec3(mat.m[3]);haveBolt13=true;break;
  }
 }
 if(dt<0){c.clip=-1;c.fade=0;}
 if(c.clip!=clip){
  if(c.clip!=-1){c.previous=c.pose;c.previousBolt=c.bolt;c.fade=1;}
  c.clip=clip;
 }
 size_t len=g.nApos*3;
 if(c.b==frame){std::swap(c.a,c.b);c.first.swap(c.next);}
 if(c.a!=frame){c.first.resize(len);if(len)f.AnimPositions(frame,c.first.data());c.a=frame;}
 if(c.b!=next){c.next.resize(len);if(len)f.AnimPositions(next,c.next.data());c.b=next;}
 c.pose.resize(len);
 for(size_t i=0;i<len;i++)c.pose[i]=c.first[i]+(c.next[i]-c.first[i])*t;
 if(c.fade>0){
  c.fade=std::max(0.f,c.fade-dt/(id==2?118.f:60.f));
  float u=c.fade*c.fade*(3-2*c.fade);
  for(size_t i=0;i<len;i++)c.pose[i]+=(c.previous[i]-c.pose[i])*u;
  if(slot>=4&&slot<16&&haveBolt13&&c.validBolt)bolt13+=(c.previousBolt-bolt13)*u;
 }
 if(slot>=4&&slot<16&&haveBolt13){c.bolt=bolt13;c.validBolt=true;}
 m.texcoords.resize(g.nAtex*2);
 if(g.nAtex)f.AnimTexCoords(frame,m.texcoords.data());
 float low=1e6f;
 for(auto &s:g.surfaces){
  if(s.node<0||s.material>=f.materials.size())continue;
  auto &node=f.nodes[s.node];auto &name=node.nameUpper;
  if(id==2?!part(name):(!node.visible.At(frame)||name.find("BLUR")==0))continue;
  auto &mat=f.materials[s.material].name;
  int tex=id==3?7:id==2?(mat=="H"?3:mat=="F"?4:mat=="A"?5:6):mat=="HANDS"?2:mat=="ARMS_SLEEVE"?18:id==17?2:id>=14?id+5:id>=4?id+4:id;
  auto &v=m.verts[tex];size_t pos=v.size();v.resize(pos+5*s.tris.size());
  bool hand=id==2&&name=="_RCLOSED";
  if(hand)grip=Vec3();
  for(auto ci:s.tris){
   int pi=g.corners[ci*3],ti=g.corners[ci*3+2];
   const float *p=pi<0?&g.pos[~pi*3]:&c.pose[pi*3];
   const float *uv=ti<0?&g.uv[~ti*2]:size_t(ti*2+1)<m.texcoords.size()?&m.texcoords[ti*2]:nullptr;
   if(hand)grip+=Vec3(p);
   low=std::min(low,p[2]);
   v[pos++]=p[0];v[pos++]=p[1];v[pos++]=p[2];v[pos++]=uv?uv[0]:0;v[pos++]=uv?uv[1]:0;
  }
  if(hand&&!s.tris.empty())grip=grip*(1.f/s.tris.size());
 }
#ifdef GLTEST
 if(slot>=4&&slot<16&&haveBolt13){
  float best=1e6;Vec3 near;
  for(int k=0;k<22;k++)if(k!=2&&k!=18)for(size_t j=0;j<m.verts[k].size();j+=5){
   Vec3 v(&m.verts[k][j]);float d=Length(v-bolt13);if(d<best){best=d;near=v;}
  }
  Com_Printf("OFFSET21 gun=%d frame=%d d=%.2f bolt=%.2f %.2f %.2f near=%.2f %.2f %.2f\n",id,frame,best,bolt13.x,bolt13.y,bolt13.z,near.x,near.y,near.z);
 }
#endif
 return low==1e6f?0:low;
}
extern "C" void drawPose(int id,void (*draw)(int,const float*,int)){
 auto &m=models[id];
 for(int i=0;i<22;i++)if(!m.verts[i].empty())draw(i,m.verts[i].data(),m.verts[i].size()/5);
}
