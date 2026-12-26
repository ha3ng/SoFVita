// SPDX-License-Identifier: GPL-2.0-or-later
extern float poseModel(int,int,int,int,int,float,int);
extern void drawPose(int,void (*)(int,const float*,int));
extern void handPoint(float*);
static GLuint skins[22];
static void initActors(void){
 const char *names[]={"weapon/inview/pistol1/pistol1","weapon/inview/knife/knife","comskin/hands","comskin/h_b_1_s","comskin/f_b_1_n","enemy/meso/a_nycskinhead2","enemy/meso/b_nycskinhead2","enemy/bolt/w_machinepistol","weapon/inview/pistol2/pistol2","weapon/inview/shotgun/shotgun","weapon/inview/mpistol/mpistol","weapon/inview/assaultrifle/assaultrifle","weapon/inview/sniperrifle/sniperrifle","weapon/inview/machinegun/machinegun","weapon/inview/autoshotgun/autoshotgun","items/pick-ups/ammo/pistolbox","items/pick-ups/healthsm/health","items/pick-ups/armor/flak_jacket","comskin/arms_sleeve","weapon/inview/rocket/rocket","weapon/inview/mpg/mpg","weapon/inview/flamegun/flamethrower"};
 for(int i=0;i<22;i++){
  char path[128];snprintf(path,sizeof path,"ghoul/%s.tga",names[i]);
  void *raw;int n=FS_LoadFile(path,&raw);byte *d=raw;
  int w=n>=18?d[12]+256*d[13]:0,h=n>=18?d[14]+256*d[15]:0;
  if(w&&h&&w<=1024&&h<=1024&&d[2]==2&&d[16]==24&&18+d[0]+3*w*h<=n){
   uint32_t *rgba=malloc(w*h*4);if(!rgba)Com_Error(1,"Skin memory");
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
    byte *p=d+18+d[0]+3*(x+w*((d[17]&32)?y:h-1-y));
    rgba[y*w+x]=0xff000000u|p[2]|(p[1]<<8)|(p[0]<<16);
   }
   skins[i]=upload(w,h,rgba,1);free(rgba);
  }else{uint32_t fallback=0xff807060;skins[i]=upload(1,1,&fallback,1);Com_Printf("No skin %s\n",path);}
  free(raw);
 }
}
static void vertices(int tex,const float *v,int n){
 glBindTexture(GL_TEXTURE_2D,skins[tex]);glVertexPointer(3,GL_FLOAT,20,v);
 glTexCoordPointer(2,GL_FLOAT,20,v+3);glDrawArrays(GL_TRIANGLES,0,n);
}
// Vertical BSP walk adapted from openMERC gl3_light.c RecursiveLightPoint.
// Read the same RGB lightmap layers and exposure as the Vita world mesh.
static int lightBelow(int index,float x,float y,float top,float bottom,float *rgb,int depthLeft){
 if(index<0||!depthLeft||index>=COUNT(4,dnode_t))return 0;
 dnode_t *node=(dnode_t*)PTR(4)+index;
 dplane_t *plane=(dplane_t*)PTR(1)+node->planenum;
 float base=x*plane->normal[0]+y*plane->normal[1]-plane->dist;
 float a=base+top*plane->normal[2],b=base+bottom*plane->normal[2];
 int side=a<0;
 if(side==(b<0))return lightBelow(node->children[side],x,y,top,bottom,rgb,depthLeft-1);
 float z=top+(bottom-top)*a/(a-b);
 if(lightBelow(node->children[side],x,y,top,z,rgb,depthLeft-1))return 1;
 vec3_t mid={x,y,z};
 for(int j=0;j<node->numfaces;j++){
  dface46_t *f=(dface46_t*)PTR(6)+node->firstface+j;
  int w=f->lm_width,h=f->lm_height;
  if(!w||!h||f->lightofs<0||f->lightofs>map->lumps[7].filelen-3*w*h||f->texinfo<0||f->texinfo>=COUNT(5,texinfo_t))continue;
  texinfo_t *tex=(texinfo_t*)PTR(5)+f->texinfo;
  if(tex->flags&(HIDDEN_MESH047|SURF_WARP|SURF_ALPHA_SOF))continue;
  float uv[2];
  for(int k=0;k<2;k++)uv[k]=(DotProduct(mid,tex->vecs[k])+tex->vecs[k][3]-f->lm_mins[k])/(16.f*(f->lm_scale[k]?f->lm_scale[k]:1));
  if(uv[0]<0||uv[1]<0||uv[0]>w-1||uv[1]>h-1)continue;
  int u=uv[0],v=uv[1],du=u+1<w?3:0,dv=v+1<h?3*w:0;
  float s=uv[0]-u,t=uv[1]-v;
  byte *p=(byte*)PTR(7)+f->lightofs+3*(v*w+u);
  for(int k=0;k<3;k++,p++){
   float l=(channel32(f,p)*(1-s)+channel32(f,p+du)*s)*(1-t)+(channel32(f,p+dv)*(1-s)+channel32(f,p+du+dv)*s)*t;
   rgb[k]=fminf(1,.17f+2*l/255.f);
  }
  return 1;
 }
 return lightBelow(node->children[!side],x,y,z,bottom,rgb,depthLeft-1);
}
typedef struct {vec3_t rgb;float ground,angle;int valid,last;} DisplayPose;
static DisplayPose displayPose[5];
static void shade(DisplayPose *d,const float *p,int dt,float flash){
 vec3_t target={.57f,.54f,.51f};
 lightBelow(0,p[0],p[1],p[2]+8,p[2]-256,target,96);
 float strength=dt<0?1:1-expf(-dt*.007f);
 for(int k=0;k<3;k++)d->rgb[k]+=(target[k]-d->rgb[k])*strength;
 glColor4f(fminf(1,d->rgb[0]+flash),fminf(1,d->rgb[1]+flash*.72f),fminf(1,d->rgb[2]+flash*.35f),1);
}
static float sampleClip(int id,int slot,int first,int count,float phase,int loop,int dt){
 if(loop)phase=fmodf(phase,count);else phase=fminf(phase,count-1);
 int a=(int)phase,b=a+1<count?a+1:loop?0:a;
 return poseModel(id,slot,first,first+a,first+b,phase-a,dt);
}
static int elapsedPose(DisplayPose *d){
 int dt=(fight.tick+60000-d->last)%60000;
 d->last=fight.tick;int reset=!d->valid||dt>200;d->valid=1;
 return reset?-1:dt;
}
static float groundZ(float x,float y,float z){
 vec3_t a={x,y,z+20},b={x,y,z-28};
 trace_t tr=ray(a,b);
 return tr.fraction<1&&!tr.startsolid&&tr.plane.normal[2]>.6f?tr.endpos[2]:z;
}
#include "effects.h"
#include "trace013.h"
#include "combatfx.h"
#include "draw.h"
static void actors(void){
 render013=(Render013){.brushes=(unsigned)c_brush_traces};buildTime013=0;last013=now013();
 int w=fight.knife?BLADE:scene.path[0]?equipped15:inv.weapon;const Gun *gun=guns+w;
 static unsigned epoch;static float step,bob,raise;static int prevKnife;
 Battle *b=&fight;
 if(epoch!=poseEpoch){memset(displayPose,0,sizeof displayPose);epoch=poseEpoch;step=bob=raise=0;prevKnife=w;}
 glEnable(GL_DEPTH_TEST);glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE);
 if(scene.path[0])liveActors();else for(int i=0;i<b->n;i++){
  Guard *e=b->enemy+i;int dead=e->hp<=0;
  if(dead&&e->fall>=1500)continue;
  float x=eye[0]-e->p[0],y=eye[1]-e->p[1];
  if(x*forward[0]+y*forward[1]>40)continue;
  DisplayPose *d=displayPose+i;int dt=elapsedPose(d);
  float facing=atan2f(x,-y);
  if(dead&&e->wait<=-680&&e->wait>=-1320)d->angle=(-1000-e->wait)*.01f;
  else if(dt<0)d->angle=facing;
  else if(!dead)d->angle+=remainderf(facing-d->angle,6.2831853f)*(1-expf(-dt*.018f));
  float low=dead?sampleClip(2,i,1123,27,e->fall/48.f,0,dt):
   e->flash?sampleClip(2,i,377,2,(175-e->flash)/140.f,0,dt):
   e->walk?sampleClip(2,i,1245,10,(b->tick+i*211)/80.f,1,dt):
   sampleClip(2,i,422,17,(b->tick+i*391)/90.f,1,dt);
  float floor=e->p[2],tiltX=0,tiltY=0;
  if(dead){
   float s=fminf(1,e->fall/620.f);
   floor=groundZ(e->p[0],e->p[1],floor);
   float dx=groundZ(e->p[0]+18,e->p[1],floor)-groundZ(e->p[0]-18,e->p[1],floor);
   float dy=groundZ(e->p[0],e->p[1]+18,floor)-groundZ(e->p[0],e->p[1]-18,floor);
   tiltX=s*atanf(dy/36.f);tiltY=-s*atanf(dx/36.f);
  }
  if(dt<0||dead)d->ground=floor;else d->ground+=(floor-d->ground)*(1-expf(-dt*.022f));
  shade(d,e->p,dt,!dead&&e->flash>100?.26f:0);
  glPushMatrix();glTranslatef(e->p[0],e->p[1],d->ground);
  if(dead){glRotatef(tiltX*57.29578f,1,0,0);glRotatef(tiltY*57.29578f,0,1,0);}
  glTranslatef(0,0,-low);
  glRotatef(d->angle*57.29578f,0,0,1);
  drawPose(2,vertices);
  if(!dead){
   float grip[3];handPoint(grip);
   glTranslatef(grip[0],grip[1]-3,grip[2]+3);glRotatef(90,0,0,1);glRotatef(-90,1,0,0);
   poseModel(3,13,0,0,0,0,dt);drawPose(3,vertices);
  }
  glPopMatrix();
 }
 render013.build=buildTime013;step013(0);layers23(1);step013(1);
 extern void viewFx27(const float*,const float*,const float*);
 if(scene.remote||(scene.path[0]&&(scene.gun<=0||scene.gun>12))){
  pendingShell27=0;viewFx27(NULL,NULL,NULL);
  if(scene.path[0])combatFX();
  glColor4f(1,1,1,1);glDisable(GL_DEPTH_TEST);return;
 }
 int dt=elapsedPose(displayPose+4);
 float ms=dt>0?dt:0;
 float moving=pm.groundentity?fminf(1,hypotf(pm.s.velocity[0],pm.s.velocity[1])/2160.f):0;
 bob+=(moving-bob)*(1-expf(-ms*.012f));step=fmodf(step+ms*bob*.0105f,6.2831853f);
 if(prevKnife!=w){prevKnife=w;raise=150;dt=-1;}
 else raise=fmaxf(0,raise-ms);
 if(scene.view34.action)raise=0;
 float kick=visualKick?sinf(visualKick*3.14159f/bound(gun->period,125))*(.78f+gunKick(w)*.12f):0;

 // Travel is calibrated to each in-view model's resting FLASH position.
 static const float lift21[][2]={{2.25f,1.22f},{0,0},{12.3f,5.8f},{7.4f,7.8f},{2.5f,1.65f},{5.7f,2.6f},{4.5f,4.2f},{4.6f,4.9f},{2.2f,2.6f},{6,-1},{6.4f,5.4f},{7,4}};
 float aim=scene.path[0]&&!b->knife?aimAmount21:0,sway=bob*(1-.78f*aim);
 // Bot mode uses the fixed A grip. Keep the sight below the centre mark,
 // with a clear line of sight above the bulky launcher housing.
 static const float sight020[][2]={{2.53f,1.72f},{0,0},{14.2f,4.1f},{8.7f,6.4f},{2.83f,1.15f},{7.05f,1.45f},{4.5f,4.2f},{5.3f,3.2f},{2.6f,1.3f},{15.3f,-10.8f},{9.4f,4.6f},{11.2f,6.5f}};
 const float *offset=arena18?sight020[w]:lift21[w];
 float tx=-1.8f-offset[0]*aim+.21f*sway*sinf(step);
 float ty=1.2f+kick*.65f-.14f*sway*cosf(step*2)-raise*.029f+offset[1]*aim;
 float tz=-6+kick*.6f+.65f*aim;
 // Bring the stock inward around the muzzle instead of sliding the entire gun sideways.
 static const float yaw21[]={6,0,6,1.8f,5,9,3,4,4,0,0,0};
 static const float reach21[]={12.5f,0,48,76,16,30,68,48,36,43,71,54};
 float turn=-aim*yaw21[w];
 int id=gun->model;
 int throwing=scene.throwMs18>0&&scene.throwMs18<600;
 if(throwing){tx=-1.8f;ty=1.2f;tz=-6;turn=0;id=17;sampleClip(id,16,0,12,scene.throwMs18*.02f,0,dt);}
 else if(w==BLADE&&scene.reload18>=4)poseModel(id,4+w,800,scene.ra18,scene.rb18,scene.rw18,dt);
 else if(w==SPAS&&scene.reload18)poseModel(id,4+w,137,scene.ra18,scene.rb18,scene.rw18,dt);
 else if(scene.path[0]&&scene.view34.count&&(scene.view34.action||!b->reload)){
  Clip34 c=scene.view34;
  // The Vita sight offsets are measured on the campaign A grip. The game
  // can randomly change grips even with no input. Keep firing time intact.
  if(arena18&&(w==GLOCK||w==EAGLE||w==HK53)){
   if(!c.action&&c.first!=gun->idle){
    c.first=gun->idle;c.count=23;c.loop=1;c.phase=b->tick/100.f;
   }else if(c.action&&c.first==gun->fire+gun->frames&&c.count==gun->frames)c.first=gun->fire;
  }
  sampleClip(id,4+w,c.first,c.count,c.phase,c.loop,dt);
 }
 else if(!b->knife&&b->reload)sampleClip(id,4+w,gun->load,gun->loadFrames,fmaxf(0,1-b->reload/(float)gun->reloadTime)*gun->loadFrames,0,dt);
 else if(scene.path[0]&&w==SPAS&&fx11[0].value==11&&fx11[0].life){
  float phase33=(fx11[0].duration-fx11[0].life)/shotMs33;
  if(phase33<shotFrames33)sampleClip(id,4+w,shotFirst33,shotFrames33,phase33,0,dt);
  else sampleClip(id,4+w,gun->idle,23,b->tick/100.f,1,dt);
 }
 else if(b->delay&&!raise){
  float cycle=fmaxf(0,1-b->delay/(float)gun->period);
  sampleClip(id,4+w,gun->fire,gun->frames,cycle*gun->frames,0,dt);
 }else sampleClip(id,4+w,gun->idle,23,b->tick/100.f,1,raise?-1:dt);
 vec3_t pt,r21,u21;int haveFlash21=0;
 if(!throwing&&w!=BLADE&&!b->reload&&!scene.reload18&&(scene.path[0]?fx11[0].life>0:visualKick>bound(gun->period,125)-60)&&zoom<2&&!b->knife){
  // Draw on the actual FLASH node under the same matrix as the view weapon.
  // After Rx(90) and scale(-1,1,-1), local -X is right and +Z is up.
  extern int muzzleBolt13(float*);
  if((!scene.path[0]||!fx11[0].depth32)&&muzzleBolt13(pt)){
   float rad=turn*.0174532925f,sn=sinf(rad),cs=cosf(rad);
   float depth=-tz+reach21[w]-cs*(pt[1]+reach21[w])-sn*pt[0];
   if(depth>1){
    float scale=scene.path[0]?1.f:depth*.083f;
    // Use the same screen ray for the world light and the visible flash.
    if(scene.path[0]){
     float x=(tx-cs*pt[0]+sn*(pt[1]+reach21[w]))/depth,y=(ty+pt[2])/depth;
     fx11[0].depth32=depth;
     // World near plane is 2 with twice the weapon frustum width.
     float reach=18.f/zoom;
     for(int k=0;k<3;k++)fx11[0].p[k]=eye[k]+18*forward[k]+reach*(x*rightVec[k]+y*upVec[k]);
     detach33(fx11,depth,zoom,cs,sn);
#ifdef GLTEST
     if(getenv("TRACE34")){
      vec3_t d;VectorSubtract(fx11[0].p,eye,d);
      float dx=490*zoom*DotProduct(d,rightVec)/DotProduct(d,forward)-480*x/.98f;
      float dy=490*zoom*DotProduct(d,upVec)/DotProduct(d,forward)-272*y/.555f;
      Com_Printf("RAY34 %d %.4f %.4f\n",fx11[0].value,dx,dy);
      assert(fabsf(dx)<.5f&&fabsf(dy)<.5f);
     }
#endif
    }
    VectorSet(r21,-scale*cs,scale*sn,0);VectorSet(u21,0,0,scale);haveFlash21=1;
   }
  }

 }
 if(scene.path[0]){
  extern int shellBolt27(float*),exhaustBolt27(float*),muzzleBolt13(float*);
  vec3_t points[3],q;const float*found[3]={0};
  for(int j=0;!throwing&&j<3;j++){
   if(j==0&&(!pendingShell27||!shellBolt27(q)))continue;
   if(j==1&&(id<14||!muzzleBolt13(q)))continue;
   if(j==2&&(id!=14||!exhaustBolt27(q)))continue;
   float rad=turn*.0174532925f,sn=sinf(rad),cs=cosf(rad);
   float depth=-tz+reach21[w]-cs*(q[1]+reach21[w])-sn*q[0];
   float x=tx-cs*q[0]+sn*(q[1]+reach21[w]),y=ty+q[2];
   for(int k=0;k<3;k++)points[j][k]=eye[k]+depth*forward[k]+(x*rightVec[k]+y*upVec[k])/zoom;
   found[j]=points[j];
  }
  if(found[0])ejectPlayer27(pendingShell27,found[0]);
  pendingShell27=0;viewFx27(found[1],found[2],forward);
 }
 if(scene.path[0])combatFX();else worldDetails();
 glEnable(GL_DEPTH_TEST);glDepthMask(GL_TRUE);glClear(GL_DEPTH_BUFFER_BIT);
 glMatrixMode(GL_PROJECTION);glLoadIdentity();glFrustum(-.98,.98,-.555,.555,1,128);
 glMatrixMode(GL_MODELVIEW);glLoadIdentity();
 glTranslatef(tx,ty,tz-reach21[w]);glRotatef(turn,0,1,0);glTranslatef(0,0,reach21[w]);
 glRotatef(90,1,0,0);glScalef(-1,1,-1);
 if(haveFlash21){
  // Composite before the opaque weapon, including EFT layers that ignore world depth.
  glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE);glEnable(GL_DEPTH_TEST);glDepthMask(GL_FALSE);
  if(scene.path[0]){muzzleDraw13(fx11,pt,r21,u21,0);}
  else patchQuad(pt,r21,u21,1,flashTex);
  glDepthMask(GL_TRUE);glDisable(GL_BLEND);
 }
 shade(displayPose+4,eye,dt,kick*.38f+flashAmount(eye));
 if(throwing||zoom<2)drawPose(id,vertices);
 glColor4f(1,1,1,1);glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_REPLACE);glDisable(GL_DEPTH_TEST);
}
