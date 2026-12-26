// SPDX-License-Identifier: GPL-2.0-or-later
// Static GHB debris is shared across bursts. Keep GPU objects independent of
// liveSkins, which is discarded at each map transition.
extern "C" int FS_LoadFile(const char*,void**);
extern "C" unsigned texture18(int,int,const void*);
struct Fragment18 {std::string path,skin;int add=0;float alpha=1;Floats v;float radius=0;};
static Fragment18 fragments18[64];
extern "C" int mesh18(const char*path,const float**out,float*radius){
 if(!path||!*path||strstr(path,".."))return 0;
 for(auto&f:fragments18){
  if(f.path.empty()){
   f.path=path;
   auto file=std::string("ghoul/")+path+".ghb";
   void*d=nullptr;int n=FS_LoadFile(file.c_str(),&d);
   GhbFile model;std::string err;
   bool ok=n>0&&model.ParseMemory((const uint8_t*)d,n,file,&err);
   free(d);if(!ok||!model.hasGeometry||!model.frames)return 0;
   // Static explosion meshes select the first frame in the material IFL.
   if(f.path.find("effects/explosion/")==0&&!model.materials.empty()){
    auto&m=model.materials.front();
    auto dir=f.path.substr(0,f.path.rfind('/')+1);
    auto name=m.slots[0].texture;
    for(auto&ch:name)if(ch>='A'&&ch<='Z')ch+=32;
    void*list=nullptr;
    int len=FS_LoadFile(("ghoul/"+dir+name+".ifl").c_str(),&list);
    if(len>0){
     std::string line((char*)list,len);
     line=line.substr(0,line.find_first_of(" \t\r\n"));
     if(line.size()>4&&line.substr(line.size()-4)==".tga"&&line.find_first_of("/\\")==std::string::npos)
      f.skin=dir+line.substr(0,line.size()-4);
    }
    free(list);f.add=m.blend==1;
    if(!m.opacity.v.empty())f.alpha=m.opacity.At(0);
   }
   auto&g=model.geo;Floats p(g.nApos*3),uv(g.nAtex*2);
   if(g.nApos)model.AnimPositions(0,p.data());
   if(g.nAtex)model.AnimTexCoords(0,uv.data());
   for(auto&s:g.surfaces){
    if(f.v.size()+5*s.tris.size()>30000){f.v.clear();return 0;}
    for(auto ci:s.tris){
     int a=g.corners[ci*3],u=g.corners[ci*3+2];
     auto*xyz=a<0?&g.pos[~a*3]:&p[a*3];
     auto*t=u<0?&g.uv[~u*2]:size_t(u*2+1)<uv.size()?&uv[u*2]:nullptr;
     f.v.insert(f.v.end(),xyz,xyz+3);f.v.push_back(t?t[0]:0);f.v.push_back(t?t[1]:0);
     f.radius=std::max(f.radius,sqrtf(Dot(Vec3(xyz),Vec3(xyz))));
    }
   }
   Com_Printf("MESH18 %s verts=%d radius=%.2f\n",path,(int)f.v.size()/5,f.radius);
  }
  if(f.path==path){*out=f.v.data();*radius=f.radius;return f.v.size()/5;}
 }
 return 0;
}
extern "C" unsigned skin18(const char*path){
 static std::vector<std::pair<std::string,unsigned>> cache;
 for(auto&it:cache)if(it.first==path)return it.second;
 if(cache.size()>=72||strstr(path,".."))return 0;
 auto file=std::string("ghoul/")+path+".tga";
 void*d=nullptr;int n=FS_LoadFile(file.c_str(),&d);Texture t;
 unsigned tex=0;
 if(n>0&&DecodeTGA((const uint8_t*)d,n,file,t)&&t.width<=512&&t.height<=512&&!t.rgba.empty())
  tex=texture18(t.width,t.height,t.rgba.data());
 free(d);cache.emplace_back(path,tex);return tex;
}

extern "C" unsigned blast28(const char*path,int*add,float*alpha){
 for(auto&f:fragments18)if(f.path==path&&!f.skin.empty()){
  *add=f.add;*alpha*=f.alpha;return skin18(f.skin.c_str());
 }
 return 0;
}
