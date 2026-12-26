// SPDX-License-Identifier: GPL-2.0-or-later
static int itemBlast38(const char*n){
 return !strcasecmp(n,"weapons/world/c4explode")||!strcasecmp(n,"weapons/world/grenadeexplode")||!strcasecmp(n,"weapons/world/claymore");
}
// Batch line particles with independent velocity-facing endpoints.
static void lines38(vec3_t *p,vec3_t *v,int count,float size,GLuint tex){
 static float verts[32*6][5];
 const int order[]={0,1,2,2,1,3};
 for(int i=0;i<count;i++){
  vec3_t axis,side,to;VectorCopy(v[i],axis);
  VectorSubtract(eye,p[i],to);CrossProduct(axis,to,side);
  if(VectorNormalize(side)<.001f)VectorCopy(rightVec,side);
  for(int j=0;j<6;j++){
   int q=order[j];float*o=verts[i*6+j];
   VectorMA(p[i],(q&1)?1:0,axis,o);
   VectorMA(o,(q&2)?size:-size,side,o);
   o[3]=q&1;o[4]=(q>>1);
  }
 }
 glBindTexture(GL_TEXTURE_2D,tex);
 glVertexPointer(3,GL_FLOAT,20,verts);glTexCoordPointer(2,GL_FLOAT,20,verts[0]+3);
 glDrawArrays(GL_TRIANGLES,0,6*count);beams16+=count;
}
static void scorch38(Burst16*b,const fx_eft_decal_t*d){
 vec3_t dir,start,end;VectorCopy(b->dir,dir);
 if(d->orientation==1){VectorSet(dir,0,0,-1);}
 else if(d->orientation==2){VectorScale(dir,-1,dir);}
 VectorMA(b->p,-2,dir,start);VectorMA(b->p,512,dir,end);
 trace_t hit=ray(start,end);
 if(hit.startsolid||hit.fraction>=1)return;
 int slot=8;for(int j=9;j<FX_CAP;j++)if(fx11[j].life<fx11[slot].life)slot=j;
 Effect11*e=fx11+slot;
 *e=(Effect11){.kind=27,.value=15,.duration=10000,.life=10000,.shown=(int)d->start_size};
 VectorCopy(hit.endpos,e->p);VectorCopy(hit.plane.normal,e->dir);
#ifdef GLTEST
 if(getenv("TRACE38"))Com_Printf("SCORCH38 %s %d %d\n",effectName16(b->id),d->orientation,e->shown);
#endif
}
