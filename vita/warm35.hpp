// SPDX-License-Identifier: GPL-2.0-or-later
// Only upload to the map's normal GL skin cache. Ghoul owns decoded images.
extern "C" unsigned skinBytes15;
extern "C" int room35();
static void precache35(ImageList*l,int index){
 if(!l||index<0||index>=(int)l->images.size()||!room35())return;
 Texture*t=ListTexture(l,index,true);
 if(t&&t->decoded&&!t->rgba.empty()&&skinBytes15+t->width*t->height*4u<=8u*1024*1024)
  drawSurface(t->name.c_str(),t->width,t->height,t->rgba.data(),nullptr,0,nullptr,0);
}
extern "C" void variants35(void*ptr,float time){
 auto*sys=static_cast<Inst*>(ptr)->sys;
 for(auto&pair:sys->objects){
  auto*obj=pair.second;
  for(auto&sk:obj->skins){
   if(!room35())return;
   if(sk.image<0)continue;
   auto*l=obj->MaterialList(sk.material);
   if(!l)continue;
#ifdef GLTEST
   if(getenv("IO35"))fprintf(stderr,"SK35 %s %s %d\n",l->key.c_str(),sk.name.c_str(),sk.image);
#endif
   if(l->key.find("GHOUL/ENEMY/")==0||l->key.find("GHOUL/COMSKIN/")==0)precache35(l,sk.image);
  }
  if(obj->insts.empty())continue;
  for(auto&entry:obj->insts){
   auto*in=entry.second;
   if(!room35())return;
   Pose p;if(!in||!in->EvalPose(time,p)||!p.file)continue;
   for(auto&overrideSkin:in->skinOverrides){
    auto*l=obj->MaterialList(overrideSkin.first.first);
    int idx=obj->SkinImage(overrideSkin.second);
    if(!l||idx<0||idx>=(int)l->images.size())continue;
    precache35(l,idx);
    const auto&name=l->images[idx];
    if(name.compare(0,2,"F_")==0){
     auto end=name.rfind('_');
     if(end>1&&end!=std::string::npos)for(size_t i=0;i<l->images.size();++i)
      if(l->images[i].compare(0,end+1,name,0,end+1)==0)precache35(l,i);
    }
   }
   auto*f=p.file;
   for(size_t m=0;m<f->materials.size();m++){
    auto&slot=f->materials[m].slots[0];
    if(!slot.hasTexture||slot.texture.empty())continue;
    auto*l=obj->SlotList(f,m,0);
    if(l&&l->images.size()<=12&&(l->key.find("GHOUL/OBJECTS/")==0||
       l->key.find("GHOUL/ENEMY/BOLT/W_")==0||l->key.find("GHOUL/ITEMS/")==0))
     for(size_t j=0;j<l->images.size();j++)precache35(l,j);
   }
  }
 }
}
