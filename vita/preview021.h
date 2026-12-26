// SPDX-License-Identifier: GPL-2.0-or-later
// Render a still from the installed BSP. No server or GL map change.
// Original info_player_intermission views, except the nycdm3 landing and Raven reception lobby.
// Build a reduced texture for thumbnails only. Avoid aliasing distant walls.
static Image previewTexture021(const char *path){
 Image src=art16(path);
 if(!src.data||src.w<64||src.h<64||(src.w&1)||(src.h&1))return src;
 for(int y=0;y<src.h;y+=2)for(int x=0;x<src.w;x+=2){
  const uint32_t *p=src.data+y*src.w+x;
  uint32_t a=p[0],b=p[1],c=p[src.w],d=p[src.w+1];
  unsigned mask=0x00ff00ff;
  unsigned rb=((a&mask)+(b&mask)+(c&mask)+(d&mask))>>2;
  unsigned g=((a&0xff00)+(b&0xff00)+(c&0xff00)+(d&0xff00))>>2;
  src.data[(y/2)*(src.w/2)+x/2]=0xff000000|(rb&mask)|(g&0xff00);
 }
 src.w/=2;src.h/=2;src.rate31=1;
 uint32_t *small=realloc(src.data,4*src.w*src.h);if(small)src.data=small;
 return src;
}
static Image mapView021(int id){
 static const float view[][5]={
  {-1256,-1208,248,17,-35},{-1024,-608,40,15,45},{604,1100,288,14,180},
  {-512,320,-136,-15,15},{1944,-48,-680,18,75},{648,1080,-104,-17,140},
  {1744,-752,256,15,135},{-64,-1004,184,37,90},{-784,-3312,144,30,45},
  {672,-264,24,-35,270},{1336,-224,24,-12,112},{360,8,-56,23,203},{840,-603,49,2,0}
 };
 static Image cache[13];
 if(cache[id].data)return cache[id];
 char path[96];snprintf(path,sizeof path,"maps/dm/%s.bsp",dmMaps018[id]);
 dheader46_t *map=NULL;int len=FS_LoadFile(path,(void**)&map);
 Image *images=NULL;uint32_t *picture=NULL;float *z=NULL;byte *seen=NULL;
 if(len<(int)sizeof(*map)||map->version!=46)goto end;
 for(int k=0;k<HEADER_LUMPS_SOF;k++){
  lump_t l=map->lumps[k];if(l.filelen<0||l.fileofs<0||l.fileofs>len-l.filelen)goto end;
 }
 if(!COUNT(13,dmodel_t))goto end;
 int n=((dmodel_t*)PTR(13))->numfaces,nt=COUNT(5,texinfo_t);
 if(n<=0||n>COUNT(6,dface46_t)||nt<=0)goto end;
 enum{w=320,h=180};
 images=calloc(nt,sizeof *images);picture=calloc(w*h,4);z=calloc(w*h,sizeof(float));seen=calloc(n,1);
 if(!images||!picture||!z||!seen)goto end;
 vec3_t f,r,u,angles={view[id][3],view[id][4],0};
 AngleVectors(angles,f,r,u);
 dface46_t *faces=PTR(6);texinfo_t *tex=PTR(5);
 // The first pass finds the nearest faces. Only load textures on those faces.
 for(int j=0;j<n;j++){
  dface46_t *a=faces+j;
  if(a->texinfo<0||a->texinfo>=nt||a->firstedge<0||a->numedges<3||a->numedges>96||(unsigned)a->firstedge+(unsigned)a->numedges>COUNT(12,int))continue;
  int ok=1;
  for(int k=0;k<a->numedges;k++){
   int e=((int*)PTR(12))[a->firstedge+k];
   unsigned idx=e<0?0u-(unsigned)e:(unsigned)e;
   if(idx>=COUNT(11,dedge_t)||((dedge_t*)PTR(11))[idx].v[e<0]>=COUNT(2,dvertex_t)){ok=0;break;}
  }
  if(ok)faceView021(j,map,images,view[id],f,r,u,picture,z,w,h,1);
 }
 for(int i=0;i<w*h;i++){
  if(picture[i])seen[picture[i]-1]=1;
  picture[i]=0xff674f3b;z[i]=0;
 }
 for(int j=0;j<n;j++)if(seen[j]){
  int t=faces[j].texinfo;
  if(!images[t].w){
   for(int k=0;k<nt;k++)if(images[k].w&&!strncmp(tex[k].texture,tex[t].texture,32)){images[t]=images[k];break;}
   if(!images[t].w){
    snprintf(path,sizeof path,"textures/%.32s.m32",tex[t].texture);
    images[t]=previewTexture021(path);images[t].owner012=t;
    if(!images[t].data)images[t].w=1;
   }
  }
  faceView021(j,map,images,view[id],f,r,u,picture,z,w,h,0);
 }
 cache[id]=(Image){picture,w,h};picture=NULL;
end:
 if(images)for(int i=0;i<COUNT(5,texinfo_t);i++)if(images[i].owner012==i)free(images[i].data);
 free(images);free(picture);free(seen);free(z);free(map);
 return cache[id];
}
