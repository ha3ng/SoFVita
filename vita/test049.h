// SPDX-License-Identifier: GPL-2.0-or-later
static void test049(void){
 extern int registration049(void);
 startMission("kos2",2);syncScene(0,0);assert(registration049());
 int pan;float gain=1;
 stereo049(1,0,&gain,&pan);assert(gain==.5f&&pan==256);
 gain=1;stereo049(-1,1,&gain,&pan);assert(gain==1&&pan==0);
 gain=1;stereo049(-1,.5f,&gain,&pan);assert(gain==.75f&&pan==-85);
 assert(ranges049&&used049>0);
 int total=0,waves=0;gameTime=0;
 for(int id=0;id<((dmodel_t*)PTR(13))->numfaces;id++){
  if(!ranges049[id].end)continue;
  int n=stream049(id,0,0);assert(n%3==0&&n>0);total+=n/3;
  if(faces[id].flags31&0x2000)waves++;
  for(int j=0;j<n;j++)for(int k=0;k<4;k++)assert(tri23[j].rgba[k]>=0&&tri23[j].rgba[k]<=1);
 }
 vec3_t p={0},white={1,1,1};Card23 c;
 tint049(&c,p,0x2008,white);
 assert(fabsf(c.rgba[0]-.55f)<.00001f&&fabsf(c.rgba[3]-.775f)<.00001f);
 assert(waves==2);Com_Printf("PASS049 slots stereo waves=%d triangles=%d\n",waves,total);
}
