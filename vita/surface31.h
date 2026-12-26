// SPDX-License-Identifier: GPL-2.0-or-later
// Preserve static lightmap coordinates. Only moving surfaces have a CPU copy.
static float turb31(float x){
 static float table[256];static int ready;
 if(!ready){for(int i=0;i<256;i++)table[i]=4*sinf(i*.0245436926f);ready=1;}
 return table[((int)(x*40.743665f))&255];
}
static void water31(float*out,float*uv,const float*point,const texinfo_t*t,int w,int h){
 float s=DotProduct(point,t->vecs[0]),v=DotProduct(point,t->vecs[1]);
 if(t->flags&SURF_WARP){
  uv[0]=(s+turb31(v*.125f+gameTime))/64;
  uv[1]=(v+turb31(s*.125f+gameTime))/64;
  if(t->flags&0x2000)out[2]+=.5625f*turb31((2.3f*point[0]+point[1])*.015f+2*gameTime);
 }else{
  uv[0]=(s+t->vecs[0][3])/w;uv[1]=(v+t->vecs[1][3])/h;
 }
 if((t->flags&SURF_FLOWING)&&!(t->flags&SURF_WARP)){
  uv[0]-=fmodf((short)(t->value>>16)*gameTime*.01f,1);
  uv[1]-=fmodf((short)t->value*gameTime*.01f,1);
 }
}
static GLuint frameTex31(Batch*b,int frame){
 if(b->length31<=1)return b->texture;
 int k=b->rate31?(int)floorf(gameTime*b->rate31):frame;
 k%=b->length31;if(k<0)k+=b->length31;
 GLuint tex=batches[b->chain31[k]].texture;return tex?tex:b->texture;
}
static void move31(Batch*b){
 if(!b->moving31)return;
 Vertex*src=b->moving31,*dst=src+b->capacity;
 texinfo_t*ts=PTR(5);
 for(int i=0;i<b->used;i++){
  dst[i]=src[i];water31(dst[i].pos,dst[i].uv,src[i].pos,ts+b->info31[i],b->im.w,b->im.h);
 }
}
