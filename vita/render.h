// SPDX-License-Identifier: GPL-2.0-or-later
// SoF BSP46 fog boundary faces specify volume planes, never solid meshes.
// This flag belongs to texinfo, not the brush contents used for collision.
#define SOFSURF_FOGBOUNDARY 0x10000
#define HIDDEN_MESH047 (SURF_NODRAW|SURF_SKY|SOFSURF_FOGBOUNDARY)
#define W 480
#define H 272
static uint32_t pixels[W*H];
// Retain original menu layout units while rasterizing directly at panel resolution.
enum { PW19=2*W, PH19=2*H };
static uint32_t panel19[PW19*PH19];
static float depth[W*H];
static dheader46_t *map;
#define PTR(i) ((void*)((byte*)map+map->lumps[i].fileofs))
#define COUNT(i,T) (map->lumps[i].filelen/sizeof(T))
typedef struct {uint32_t *data;int w,h,rate31,owner012;float detail[4];} Image;
static Image *images;
static byte *seen;
static char (*names23)[128];
static void loadWorld(void){
 if(FS_LoadFile(MAP,(void**)&map)<184)Com_Error(1,"BSP");
 int n=COUNT(5,texinfo_t),loaded=0,total=0;
 free(names23);names23=calloc(n,sizeof *names23);
 images=calloc(n,sizeof(Image));seen=calloc(COUNT(6,dface46_t),1);
 texinfo_t *t=PTR(5);
 int *head012=calloc(4096,sizeof(int)),*next012=calloc(n,sizeof(int));
 if(!images||!head012||!next012)Com_Error(1,"texture index");
 for(int i=0;i<n;i++){
 if(i==n/4||i==n/2||i==n*3/4)loading13(67+16*i/n);
 unsigned h012=0;for(int a=0;a<32&&t[i].texture[a];a++)h012=(h012*33u+(byte)t[i].texture[a])&4095;
 int j=head012[h012]-1;
 while(j>=0&&strncmp(t[j].texture,t[i].texture,32))j=next012[j]-1;
 if(j<0){j=i;next012[i]=head012[h012];head012[h012]=i+1;images[i].owner012=i;}
 if(j<i){images[i]=images[j];if(names23)memcpy(names23[i],names23[j],128);continue;}
 
 char path[80];snprintf(path,sizeof path,"textures/%.32s.m32",t[i].texture);
 void *raw;int size=FS_LoadFile(path,&raw);
 if(size<0x300){free(raw);continue;}
 if(names23&&size>=892){
  const char*env=(const char*)raw+732;
  if(memchr(env,0,128)&&!strstr(env,"..")&&*env)
   snprintf(names23[i],128,"%.127s",env);
 }
 int *p=raw,w=p[129],h=p[145],off=p[161];
 if(w>0&&h>0&&w<=2048&&h<=2048&&off>0&&off<=size-w*h*4&&!(w&(w-1))&&!(h&(h-1))){
 images[i]=(Image){malloc(w*h*4),w,h,p[0x2cc/4]&255,i};
 if(size>=892)memcpy(images[i].detail,(byte*)raw+0x35c,16);
 if(!images[i].data)Com_Error(1,"Texture memory");
 memcpy(images[i].data,(byte*)raw+off,w*h*4);loaded++;total+=w*h*4;}
 free(raw);
 }
 free(head012);free(next012);
 Com_Printf("%d M32, %d bytes, %d faces\n",loaded,total,(int)COUNT(6,dface46_t));
}
typedef struct {float x,y,z,u,v;} Point;
static Point mixPoint(Point a,Point b,float t){
 return (Point){a.x+t*(b.x-a.x),a.y+t*(b.y-a.y),a.z+t*(b.z-a.z),a.u+t*(b.u-a.u),a.v+t*(b.v-a.v)};
}
static int bound(int v,int top){return v<0?0:v>top?top:v;}
static int lit(int c,int l){return bound((c*(l*2+22))>>8,255);}
static float forward[3],rightVec[3],upVec[3];
static void faceView021(int id,dheader46_t*map,Image*images,const float*eye,const float*forward,const float*rightVec,const float*upVec,uint32_t*pixels,float*depth,int width,int height,int pick){
 float focal=245.f*width/W;
 dface46_t *f=(dface46_t*)PTR(6)+id;
 texinfo_t *t=(texinfo_t*)PTR(5)+f->texinfo;
 if((t->flags&(HIDDEN_MESH047|SURF_ALPHA_SOF))||f->numedges>96||f->numedges<3)return;
 Image im=images[f->texinfo];
 Point in[96],out[192];int n=0;
 for(int i=0;i<f->numedges;i++){
 int e=((int*)PTR(12))[f->firstedge+i];
 float *v=((dvertex_t*)PTR(2))[((dedge_t*)PTR(11))[abs(e)].v[e<0]].point;
 vec3_t d;VectorSubtract(v,eye,d);
 in[i]=(Point){DotProduct(d,rightVec),-DotProduct(d,upVec),DotProduct(d,forward),
 DotProduct(v,t->vecs[0])+t->vecs[0][3],DotProduct(v,t->vecs[1])+t->vecs[1][3]};
 }
 Point last=in[f->numedges-1];
 for(int i=0;i<f->numedges;i++){
 Point b=in[i];if((last.z>=2)!=(b.z>=2))out[n++]=mixPoint(last,b,(2-last.z)/(b.z-last.z));
 if(b.z>=2)out[n++]=b;
 last=b;
 }
 if(n<3)return;
 float top=height,bottom=0;
 for(int i=0;i<n;i++){

 Point *p=out+i;p->z=1/p->z;p->x=width/2+focal*p->x*p->z;p->y=height/2+focal*p->y*p->z;
 p->u*=p->z;p->v*=p->z;if(p->y<top)top=p->y;if(p->y>bottom)bottom=p->y;
 }
 int lw=f->lm_width,lh=f->lm_height;
 byte *light=(lw&&lh&&f->lightofs>=0&&f->lightofs<=map->lumps[7].filelen-3*lw*lh)?(byte*)PTR(7)+f->lightofs:NULL;
 float su=1.0f/(16*(f->lm_scale[0]?f->lm_scale[0]:1)),sv=1.0f/(16*(f->lm_scale[1]?f->lm_scale[1]:1));
 for(int y=bound(ceilf(top),height);y<bottom&&y<height;y++){
 Point left={.x=1e9},right={.x=-1e9};
 for(int i=0,j=n-1;i<n;j=i++){
 Point a=out[j],b=out[i];if((a.y>y)==(b.y>y))continue;
 Point p=mixPoint(a,b,(y-a.y)/(b.y-a.y));
 if(p.x<left.x)left=p;
 if(p.x>right.x)right=p;
 }
 if(right.x<=left.x)continue;
 float dx=1/(right.x-left.x);
 for(int x=bound(ceilf(left.x),width);x<right.x&&x<width;x++){
 int k=y*width+x;Point p=mixPoint(left,right,(x-left.x)*dx);
 if(p.z<=depth[k])continue;
 if(pick){pixels[k]=id+1;depth[k]=p.z;continue;}
 float z=1/p.z,u=p.u*z,v=p.v*z;
 float scale=width!=W&&im.rate31==1?.5f:1;
 uint32_t c=im.data?im.data[((int)floorf(u*scale)&(im.w-1))+im.w*((int)floorf(v*scale)&(im.h-1))]:0xff707070;
 if((t->flags&SURF_ALPHA_SOF)&&(c>>24)<128)continue;
 if(light){
 int s=bound((u-f->lm_mins[0])*su+0.5f,lw-1),r=bound((v-f->lm_mins[1])*sv+0.5f,lh-1);
 byte *l=light+3*(s+r*lw);
 c=lit(c&255,l[0])|(lit((c>>8)&255,l[1])<<8)|(lit((c>>16)&255,l[2])<<16);
 }
 pixels[k]=0xff000000|c;depth[k]=p.z;
 }
 }
}
static void render(void){
 vec3_t angles={pitch,yaw,0};AngleVectors(angles,forward,rightVec,upVec);
 memset(depth,0,sizeof depth);memset(pixels,0x16,sizeof pixels);memset(seen,0,COUNT(6,dface46_t));
 byte *vis=CM_ClusterPVS(CM_LeafCluster(CM_PointLeafnum(eye)));
 dleaf46_t *leaves=PTR(8);unsigned short *refs=PTR(9);
 for(int i=0;i<COUNT(8,dleaf46_t);i++){
 dleaf46_t *l=leaves+i;int c=l->cluster;if(c<0||!(vis[c>>3]&(1<<(c&7))))continue;
 for(int j=0;j<l->numleaffaces;j++){int id=refs[l->firstleafface+j];if(!seen[id]){seen[id]=1;faceView021(id,map,images,eye,forward,rightVec,upVec,pixels,depth,W,H,0);}}
 }
}
