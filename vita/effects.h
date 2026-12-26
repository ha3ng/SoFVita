// SPDX-License-Identifier: GPL-2.0-or-later
static GLuint markTex,flashTex;
static void initFX(void){
 uint32_t hole[32*32],flare[32*32];
 for(int i=0;i<1024;i++){
  float x=(i%32-15.5f)/16,y=(i/32-15.5f)/16,r=hypotf(x,y),a=atan2f(y,x);
  int dust=bound(230-245*r+(i*13%31),255);
  hole[i]=(r<.38f?0x00101010:0x00484848)|((unsigned)dust<<24);
  float star=powf(fabsf(sinf(5*a)),6);
  unsigned glow=bound(345*(1-r/(.39f+.59f*star)),255);
  flare[i]=0x0027b9ff|(glow<<24);
 }
 markTex=upload(32,32,hole,0);flashTex=upload(32,32,flare,0);
}
static void patchQuad(const float *pos,const float *r,const float *u,float size,GLuint tex){
 float quad[12],uv[]={0,0,1,0,0,1,1,1};
 for(int j=0;j<4;j++)for(int k=0;k<3;k++)quad[j*3+k]=pos[k]+size*((j&1?r[k]:-r[k])+(j&2?u[k]:-u[k]));
 glBindTexture(GL_TEXTURE_2D,tex);glVertexPointer(3,GL_FLOAT,0,quad);glTexCoordPointer(2,GL_FLOAT,0,uv);
 glDrawArrays(GL_TRIANGLE_STRIP,0,4);
}
static void worldDetails(void){
 if(!markTex)initFX();
 for(int j=0;j<16;j++){
  Loot *l=inv.loot+j;int k=l->kind;
  if(k<1||k>3)continue;
  vec3_t delta;VectorSubtract(l->p,eye,delta);
  if(DotProduct(delta,forward)<-18||DotProduct(delta,delta)>640000)continue;
  int id=10+k;
  float low=poseModel(id,13+k,0,0,0,0,16);
  glPushMatrix();glTranslatef(l->p[0],l->p[1],l->p[2]+1.5f-low+sinf(fight.tick*.004f+j)*.85f);
  glRotatef(fight.tick*.036f+37*j,0,0,1);glColor4f(.93f,.93f,.93f,1);drawPose(id,vertices);glPopMatrix();
 }
 glEnable(GL_BLEND);glDepthMask(GL_FALSE);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
 for(int i=0;i<20;i++){
  Impact *m=marks+i;if(!m->life)continue;
  vec3_t r,u,axis={0,0,1};if(fabsf(m->normal[2])>.9f){axis[0]=1;axis[2]=0;}
  CrossProduct(m->normal,axis,r);VectorNormalize(r);CrossProduct(m->normal,r,u);
  glColor4f(1,1,1,fminf(1,m->life*.002f));patchQuad(m->pos,r,u,2.8f,markTex);
 }
 glBlendFunc(GL_SRC_ALPHA,GL_ONE);glColor4f(1,1,1,1);
 for(int i=0;i<20;i++)if(marks[i].life>6420)patchQuad(marks[i].pos,rightVec,upVec,4,flashTex);
 for(int i=0;i<fight.n;i++){
  Guard *e=fight.enemy+i;
  if(e->hp<=0||e->flash<100)continue;
  vec3_t p={e->p[0],e->p[1],e->p[2]+50};VectorMA(p,-21,forward,p);
  patchQuad(p,rightVec,upVec,11,flashTex);
 }
 glDepthMask(GL_TRUE);glDisable(GL_BLEND);
}
