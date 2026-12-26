#ifdef GLTEST
extern void census31(void);
static void shot31(const char*m,int step){
 static unsigned char pixels[960*544*4];
 glFinish();glReadPixels(0,0,960,544,GL_RGBA,GL_UNSIGNED_BYTE,pixels);
 assert(!glGetError());
 Com_Printf("GEOM31 %s %d close=%d draws=%d sky=%d panes=%d\n",m,step,closeCount31,gpuDraws,skyVisible31,nglass23);
 int holes=0;for(int i=3;i<sizeof pixels;i+=4)holes+=pixels[i]!=255;
 int n=0;for(int j=0;j<MAX_FX16;j++)n+=effects16[j].id!=0;
 Com_Printf("SHOT31 %s %d alpha=%d queue=%d drawn=%d remote=%d\n",m,step,holes,n,drawn16,scene.remote);
 char path[200];snprintf(path,sizeof path,"%s/%s-%d.rgba",getenv("OUT31"),m,step);
 FILE*f=fopen(path,"wb");assert(f);assert(fwrite(pixels,1,sizeof pixels,f)==sizeof pixels);fclose(f);
}
static void map31(const char*m){
 startMission(m,2);enter(PLAY,0);
 for(int i=0;i<13;i++){
  if(i)advance(100,scene.yaw,scene.pitch,0,0,0,0,0,0);
  syncScene(100,0);
  if(i==0||i==6||i==12){
   fastMode=postEnabled=i==6;
   beginPost();gpuWorld();actors();endPost();screenFX16();if(!scene.remote)combatHUD();shot31(m,i);
  }
 }
 census31();
 for(int id=1;id<256;id++)if(*effectName16(id)){
  Def16*f=resolveFX16(id);int miss=0;
  for(int j=0;j<f->data.count;j++){fx_eft_prim_t*q=f->data.prims+j;
   if(q->type!=FXP_EMITTER)continue;
   fx_eft_particle_t*p=&q->u.emitter.p;
   if(p->ptype<=FXPT_ORIENTED&&!f->tex[j]&&*p->graphic){miss++;Com_Printf("MISSING31 %s %s\n",effectName16(id),p->graphic);}
  }
  Com_Printf("DEF31 %s %d %d\n",effectName16(id),f->valid,miss);
 }
 extern void inspect31(const char*);inspect31(m);
 Com_Printf("END31 %s %s\n",m,scene.path);
}
#endif
