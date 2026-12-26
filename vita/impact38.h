// SPDX-License-Identifier: GPL-2.0-or-later
// SPEC-401 impact rows. Limit the pellets of one volley per material and tick.
static struct {int tick[43];unsigned seed;} impact38;
static float audible38(const float*p){
 vec3_t d;VectorSubtract(p,scene.eye,d);
 return fmaxf(0,1-fmaxf(0,VectorLength(d)-80)*.0005f);
}
static void electric38(const float*p){
 float vol=.6f*audible38(p);if(vol>.01f)point012(p,(++impact38.seed&1)?"ambient/gen/electric/spark1.wav":"ambient/gen/electric/spark2.wav",vol);
}
static void surface38(const float*p,int value){
 int mat=value&255,power=(value>>8)&255,stage=value&65536;
 if(mat>42||mat==35)return;
 float a=audible38(p);if(a<.01f)return;
 int tick=frame+1;
 if(impact38.tick[mat]==tick&&!stage)return;
 impact38.tick[mat]=tick;
 if(mat==37||mat==38)point012(p,"impact/glassbreak/gbsmall.wav",.6f*a);
 if(mat==40&&power==1&&!stage)point012(p,"impact/surfs/wood.wav",.6f*a);
 if(power==1&&!stage&&mat!=39)return;
 const char *name;
 if(mat==1||(mat>=28&&mat<=32)||(mat>=37&&mat<=39)||mat>=41){
  static const char*metal[]={"impact/surfs/metal1.wav","impact/surfs/metal2.wav","impact/surfs/metal3.wav"};
  name=metal[(++impact38.seed)%3];
 }else if(mat>=2&&mat<=5)name="impact/surfs/sand.wav";
 else if(mat>=6&&mat<=8)name="impact/surfs/gravel.wav";
 else if(mat==9)name="impact/surfs/snow.wav";
 else if((mat>=10&&mat<=13)||mat==27||mat==36)name="impact/surfs/water.wav";
 else if((mat>=14&&mat<=16)||mat==40)name="impact/surfs/wood.wav";
 else if(mat==25||mat==26)name="impact/surfs/grass.wav";
 else name="impact/surfs/stone.wav";
 float vol=power?fminf(1,.4f+.053333f*power):.6f;
 spatial012(p,name,a*vol,0,0,0,stage||mat==39);
#ifdef GLTEST
 if(getenv("TRACE38"))Com_Printf("SURFACE38 %d %d %s %.3f\n",mat,!!stage,name,a*vol);
#endif
}
