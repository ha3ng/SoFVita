// SPDX-License-Identifier: GPL-2.0-or-later
extern "C" void Com_Printf(const char*,...);
extern "C" void frontFace16(const char*,int,int,const void*,const float*,int,float,float,float,float,int);
extern "C" void runtimeSound(const char*,float);
static Inst*frontRoot16;
static std::vector<IGhoulObject*> objects16;
static float duration16;
static Inst*loadFront16(const char*name,Inst*parent=nullptr,const char*bolt=nullptr,const char*child=nullptr,bool loop=false){
 auto*obj=GetSystemObject(2)->CreateObject();if(!obj)return nullptr;
 char path[128];snprintf(path,sizeof path,"ghoul/menus/%s.ghl",name);
 auto seq=obj->RegisterSequence(path,false);if(!seq){obj->Destroy();return nullptr;}
 objects16.push_back(obj);obj->FinishRegistration(true);obj->Prepare(true);
 auto*in=static_cast<Inst*>(obj->CreateInstance());if(!in)return nullptr;
 in->Play(seq,0,0,true,loop?kPlayLoop:kPlayOnce,false,false);
 if(!parent){duration16=in->SequenceDuration(seq,1,nullptr);Com_Printf("FRONT16 %s %.3fs\n",name,duration16);}
 else parent->AttachChild(parent->obj->FindPart(bolt),in,obj->FindPart(child));
 return in;
}
extern "C" void releaseFront16(){
 if(frontRoot16)frontRoot16->Destroy();
 frontRoot16=nullptr;
 for(auto*o:objects16)o->Destroy();
 objects16.clear();
}
extern "C" float openFront16(int mode){
 releaseFront16();
 frontRoot16=loadFront16(mode==0?"intro":mode==1?"b_web_home":"b_web_home_ingame");
 if(!frontRoot16)return 0;
 if(mode){
  for(auto name:{"body_main","center_circle","door_mail","door_tickertape","panel_wires","piston_outer","ring1","ring2","ring3","ring4","door_arm01","nut01","door_buttons","panel_mail_blank"}){
   std::string n=name,b=n=="panel_mail_blank"?"panel_mail":n;
   loadFront16(("m_"+n).c_str(),frontRoot16,("b_"+b).c_str(),("a_"+b).c_str());
  }
  loadFront16("m_buttons",frontRoot16,"b_button01","a_button01");
  loadFront16("m_door_arm01",frontRoot16,"b_door_arm02","a_door_arm01");
  loadFront16("m_nut01",frontRoot16,"b_nut02","a_nut01");
  auto*globe=loadFront16("constant_b_globe",frontRoot16,"b_center_circle","a_center_circle",true);
  if(globe)loadFront16("m_globe",globe,"b_globe","a_globe",true);
 }
 Pose p;if(frontRoot16->EvalPose(0,p))for(auto&e:p.seq->events)Com_Printf("NOTE16 %.1f %s %s\n",e.timeMs,e.type.c_str(),e.arg.c_str());
 return duration16;
}
static void frontNode16(Inst*in,float t,const Matrix4&root,int depth){
 Pose p;if(depth>5||!in->EvalPose(t,p))return;
 auto R=MatMul(in->XF(p),root);
 auto&f=*p.file;auto&g=f.geo;
 static Floats pos,uv,out;
 if(f.hasGeometry){
 sampleData(f,p.fp,pos,false);sampleData(f,p.fp,uv,true);
 for(auto&sf:g.surfaces){
  if(sf.node<0||sf.material>=f.materials.size()||sf.tris.empty()||!f.nodes[sf.node].visible.At(p.dominant))continue;
  auto&m=f.materials[sf.material];float a=m.opacity.At(p.dominant);if(a<=.005f)continue;
  auto&slot=m.slots[0];Texture*tex=nullptr;
  if(slot.hasTexture)if(auto*l=in->obj->SlotList(&f,sf.material,0))tex=ListTexture(l,slot.image.At(p.dominant),true);
  out.resize(sf.tris.size()*5);float*v=out.data();
  for(auto ci:sf.tris){
   int j=g.corners[ci*3],k=g.corners[ci*3+2];
   XformPoint(Vec3(j<0?&g.pos[~j*3]:&pos[j*3]),R).Store(v);
   auto*tc=k<0?&g.uv[~k*2]:size_t(k*2+1)<uv.size()?&uv[k*2]:nullptr;
   v[3]=tc?tc[0]:0;v[4]=tc?tc[1]:0;v+=5;
  }
  Vec3 c=m.diffuse.At(p.dominant);
  if(!tex||!tex->decoded||tex->rgba.empty())tex=nullptr;
  frontFace16(tex?tex->name.c_str():"",tex?tex->width:1,tex?tex->height:1,tex?tex->rgba.data():nullptr,out.data(),out.size()/5,c.x,c.y,c.z,a,m.blend);
 }}
 for(auto&ch:in->children)frontNode16(ch.inst,t,in->ChildRoot(t,R,ch.bolt),depth+1);
}
extern "C" void renderFront16(float t,float prev,int sound){
 if(!frontRoot16)return;
 Pose p;if(sound&&frontRoot16->EvalPose(t,p)){
  for(auto&e:p.seq->events)if(e.typeUpper=="SOUND"&&e.timeMs>prev*1000&&e.timeMs<=t*1000)
   runtimeSound(e.arg.c_str(),1);
 }
 frontNode16(frontRoot16,t,MatIdentity(),0);
}
