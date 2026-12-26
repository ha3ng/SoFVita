// SPDX-License-Identifier: GPL-2.0-or-later
// Rasterize the already posed opaque triangles into one tile. Each texel
// receives a single opacity, even where several limbs overlap.
extern "C" int silhouette018(const float*m,float foot,unsigned*tile){
 int spans=0;
 float ax[3],ay[3];
 for(int j=0;j<3;j++){
  ax[j]=(m[4*j]-.36f*m[4*j+2])*.625f;
  ay[j]=(m[4*j+1]+.48f*m[4*j+2])*.625f;
 }
 for(size_t i=0;i<usedGroups;i++){
  auto&g=groups[i];if(g.blend==2||g.color[3]<.32f)continue;
  for(size_t k=0;k+14<g.vertices.size();k+=15){
   const float *v=g.vertices.data()+k;float x[3],y[3];
   for(int j=0;j<3;j++,v+=5){
    x[j]=31.5f+.625f*(10+.36f*foot)+ax[0]*v[0]+ax[1]*v[1]+ax[2]*v[2];
    y[j]=31.5f-.625f*(14+.48f*foot)+ay[0]*v[0]+ay[1]*v[1]+ay[2]*v[2];
   }
   int lo=std::max(1,(int)ceilf(std::min(y[0],std::min(y[1],y[2]))));
   int hi=std::min(62,(int)floorf(std::max(y[0],std::max(y[1],y[2]))));
   for(int r=lo;r<=hi;r++){
    float a=64,b=-1;
    for(int j=0,h=2;j<3;h=j++){
     if((y[h]>r)==(y[j]>r))continue;
     float t=x[h]+(x[j]-x[h])*(r-y[h])/(y[j]-y[h]);
     a=std::min(a,t);b=std::max(b,t);
    }
    int l=std::max(1,(int)ceilf(a)),u=std::min(62,(int)floorf(b));
    if(l<=u){std::fill(tile+r*128+l,tile+r*128+u+1,0xffffffffu);spans++;}
   }
  }
 }
 return spans;
}
