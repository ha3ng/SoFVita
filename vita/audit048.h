// SPDX-License-Identifier: GPL-2.0-or-later
// Run one stage per process to isolate original scripts and map-local state.
static void audit048(const char*m){
 if(!strncmp(m,"dm/",3))beginArena18(m,3);else startMission(m,2);
 syncScene(0,0);assert(!strcasecmp(scene.path+5,m)||strstr(scene.path,m));
 const dface46_t*fs=PTR(6);const texinfo_t*ts=PTR(5);
 int missing=0,hidden=0,alpha=0,legacy=0,flow=0,fog=0,over=0,fxmiss=0;
 for(int i=0;i<COUNT(6,dface46_t);i++){
  const dface46_t*f=fs+i;if(f->texinfo<0||f->texinfo>=COUNT(5,texinfo_t))continue;
  const texinfo_t*t=ts+f->texinfo;FaceInfo*q=faces+i;
  if(t->flags&0x10000){assert(!q->num);hidden++;continue;}
  if(t->flags&0x84||f->numedges<3||f->numedges>96)continue;
  assert(q->num==f->numedges);
  if(!images[f->texinfo].data){if(!missing)Com_Printf("TEX048 %.32s\n",t->texture);missing++;}
  if(t->flags&0x800)alpha++;
  else if(t->flags&0x30)legacy++;
  if((t->flags&0x48)==0x40){
   float p[3]={0},uv[2];water31(p,uv,p,t,1,1);
   for(int k=0;k<2;k++){
    float expected=t->vecs[k][3]-fmodf((short)(k?t->value:t->value>>16)*gameTime*.01f,1);
    assert(fabsf(uv[k]-expected)<.001f);
   }
   flow++;
  }
 }
 int liquids=0,fallback=0;for(int i=0;i<((dmodel_t*)PTR(13))->numfaces;i++)if(faces[i].num&&(faces[i].flags31&SURF_WARP)){liquids++;if(!ranges049||!ranges049[i].end)fallback++;}
 Com_Printf("WATER049 faces=%d fallback=%d points=%d\n",liquids,fallback,used049);
 for(int step=0;step<=12;step++){
  if(step)advance(100,scene.yaw,scene.pitch,0,0,0,0,0,0);syncScene(100,0);
  if(step%6)continue;
  postEnabled=step!=6;gpuWorld();actors();glFinish();assert(!glGetError());
  fog+=drawn048;over+=fogOverflow048;
  static unsigned px[960*544];glReadPixels(0,0,960,544,GL_RGBA,GL_UNSIGNED_BYTE,px);
  int dark=0,holes=0;
  for(int i=0;i<960*544;i++){dark+=!(px[i]&0xf8f8f8);holes+=(px[i]>>24)!=255;}
  Com_Printf("FRAME048 %d dark=%d holes=%d draws=%d fog=%d glass=%d\n",step,dark,holes,gpuDraws,drawn048,nglass23);
  assert(!holes);
 }
 for(int id=1;id<256;id++)if(*effectName16(id)){
  Def16*d=resolveFX16(id);if(!d->valid){fxmiss++;Com_Printf("FX048 %s\n",effectName16(id));}
 }
 Com_Printf("MAP048 %s hidden=%d alpha=%d legacy=%d flow=%d fog=%d overflow=%d missing=%d fxmiss=%d\n",m,hidden,alpha,legacy,flow,fog,over,missing,fxmiss);
}
