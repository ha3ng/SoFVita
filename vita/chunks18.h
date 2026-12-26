// SPDX-License-Identifier: GPL-2.0-or-later
unsigned texture18(int w,int h,const void*p){return upload(w,h,(void*)p,1);}
extern int mesh18(const char*,const float**,float*);
extern unsigned blast28(const char*,int*,float*);
extern unsigned skin18(const char*);
static int budget18,parts18;
// Transform the camera into model space to fade grazing faces of the blast.
static void rotate28(float*v,int a,int b,float degrees){
 float t=degrees*.017453293f,c=cosf(t),s=sinf(t),x=v[a],y=v[b];
 v[a]=c*x-s*y;v[b]=s*x+c*y;
}
static int piece18(const char*path,const char*skin,const float*p,float yaw,float roll,float pitch,float size,int normalize,const float*rgb,float alpha){
 if(!budget18)return 1;
 const float*v;float radius;int count=mesh18(path,&v,&radius);
 if(!count||radius<.001f)return 0;
 int add=0,blast=!strncmp(path,"effects/explosion/",18);
 unsigned tex=blast?blast28(path,&add,&alpha):skin18(skin);
 if(blast&&!tex)return 0;
 #ifdef GLTEST
 if(!strncmp(path,"objects/generic/chunks_rock/",28)&&strstr(skin,"/flesh")&&!tex)Com_Printf("HEAD22 missing skin\n");
#endif
 if(normalize)size/=radius;
 glPushMatrix();glTranslatef(p[0],p[1],p[2]);glRotatef(yaw,0,0,1);glRotatef(roll,1,0,0);glRotatef(pitch,0,1,0);
 glScalef(size,size,size);glBindTexture(GL_TEXTURE_2D,tex?tex:white14);
 glVertexPointer(3,GL_FLOAT,20,v);glTexCoordPointer(2,GL_FLOAT,20,v+3);
 glBlendFunc(GL_SRC_ALPHA,add?GL_ONE:GL_ONE_MINUS_SRC_ALPHA);glDepthMask(!add&&alpha>.99f);
 if(blast&&count<=240){
  float colors[240][4];vec3_t view;
  VectorSubtract(eye,p,view);
  rotate28(view,0,1,-yaw);rotate28(view,1,2,-roll);rotate28(view,2,0,-pitch);
  for(int i=0;i<count;i++){
   const float*n=v+i*5;vec3_t ray28;
   VectorMA(view,-size,n,ray28);
   float facing=DotProduct(n,ray28)/(radius*sqrtf(.001f+DotProduct(ray28,ray28)));
   float k=fmaxf(0,fminf(1,(facing-.18f)*1.5f));
   VectorCopy(rgb,colors[i]);colors[i][3]=alpha*k*k*(3-2*k);
  }
  glEnableClientState(GL_COLOR_ARRAY);glColorPointer(4,GL_FLOAT,0,colors);
  glDrawArrays(GL_TRIANGLES,0,count);glDisableClientState(GL_COLOR_ARRAY);
 }else{
  glColor4f(rgb[0],rgb[1],rgb[2],alpha);glDrawArrays(GL_TRIANGLES,0,count);
 }
 glDepthMask(GL_FALSE);glPopMatrix();budget18--;parts18++;return 1;
}
static int solid18(Break14 const*e,Burst14*b,float light){
 if(b->can36||b->paper){
  const char*asset=b->paper?"objects/generic/paper_blowing/paper":"objects/generic/soda_can/can";
  vec3_t rgb;for(int j=0;j<3;j++)rgb[j]=fminf(1,b->rgb[j]+light+.13f);
  for(int j=0;j<b->count;j++){
   Chip14*c=b->chip+j;if(c->asleep==2)continue;
   if(!piece18(asset,asset,c->p,b->can36?c->yaw011:b->age*.0572958f*c->spin,0,b->paper?50-b->age*.1f:0,1,0,rgb,1))return 0;
  }
  return 1;
 }
 if(e->mat>34||(e->mat==32&&budget18<b->count))return 0;
 static const char*names[]={"brick/brick","glass/glass_sm","glass/glass_med","glass/glass_lrg",
 "metal/metal_sm","metal/metal_med","metal/metal_lg","rock/rock_sm","rock/rock_med","rock/rock_lg","rock/rock_tiny",
 "wall/wall_sm","wall/wall_med","wall/wall_lrg","wall/wall_tiny","wood/wood_sm","wood/wood_med","wood/wood_large"};
 static const char*skins[]={"light","brwn_lt","brwn_dk","brwn_lt","grey_lt","grey_dk","red","glass","light","dark","rusty","shiny","brwn_lt","brwn_lt","brwn_dk","grey_dk","grey_dk","brwn_lt","brwn_dk","grey_dk","grey_lt","black","brown","dbrown","lbrown","grey","dgrey","lgrey","green","orange_cone","red","white","flesh","straw","snow"};
 int m=e->mat,base=m==32?7:!m?4:m<7?0:m==7?1:m<12?4:m<17||m==34?7:m<21?15:11;
 int index=base+(base&&e->size?bound(e->size-1,(base==7||base==11)?3:2):0);
 char path[96],skin[96];snprintf(path,sizeof path,"objects/generic/chunks_%s",names[index]);
 snprintf(skin,sizeof skin,"%.*s/%s",(int)(strrchr(path,'/')-path),path,skins[m]);
 vec3_t rgb;for(int k=0;k<3;k++)rgb[k]=fminf(1,b->rgb[k]+light+.12f);
 for(int i=0;i<b->count;i++){
  Chip14*c=b->chip+i;if(c->asleep==2)continue;
  float a=b->age*.0572958f*c->spin+i*137.5f;
  if(!piece18(path,skin,c->p,a,c->asleep?0:a*1.7f,0,c->radius*1.65f*fminf(1,e->life*.004f),1,rgb,m==7?.68f:1))return 0;
 }
 return 1;
}
