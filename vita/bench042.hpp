// SPDX-License-Identifier: GPL-2.0-or-later
// Host only. Compare decompression on cold input, excluding the map lookup.
#include <ctime>
static void bench042(const GhbFile&f){
 const auto &g=f.geo;
 const auto *base=f.PartB()+g.nodeanimSize;
 static volatile float sample;
 unsigned us[2][5]={};
 for(int k=0;k<5;k++)for(int t=0;t<2;t++){
  int mode=(k+t)&1;clock_t start=clock();
  for(auto &c:g.chunks){
   Floats pos(size_t(c.count)*g.nApos*3);
   if(!mode){
    Floats n(size_t(c.count)*g.nAnorm*3);
    ref042::DecodePositionStream(base+c.posOffset,c.normOffset-c.posOffset,g.nApos,c.count,c.bits,c.scale,c.offset,pos.data());
    if(!n.empty()){DecodeNormalStream(base+c.normOffset,c.normEnd-c.normOffset,g.nAnorm,c.count,n.data());sample=n.back();}
   }else DecodePositionStream(base+c.posOffset,c.normOffset-c.posOffset,g.nApos,c.count,c.bits,c.scale,c.offset,pos.data());
   if(!pos.empty())sample=pos.back();
  }
  us[mode][k]=unsigned(1e6*(clock()-start)/CLOCKS_PER_SEC);
 }
 for(auto &r:us)std::sort(r,r+5);
 fprintf(stderr,"COLD042 chunks=%zu old_median_us=%u position_only_median_us=%u\n",g.chunks.size(),us[0][2],us[1][2]);
}
