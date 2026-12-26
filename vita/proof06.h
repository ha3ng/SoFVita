// SPDX-License-Identifier: GPL-2.0-or-later
// Controlled lighting test: same geometry, pose and black backdrop, two world positions.
static void lightTest(unsigned *frame){
 vec3_t oldEye;VectorCopy(eye,oldEye);
 Battle keep=fight;
 int energy[2][2]={{0}};
 for(int weapon=0;weapon<2;weapon++)for(int j=0;j<2;j++){
  VectorCopy(keep.enemy[j?2:0].p,eye);eye[2]+=51;fight.n=0;fight.knife=weapon;poseEpoch++;
  gpuWorld();glClearColor(0,0,0,1);glClear(GL_COLOR_BUFFER_BIT);actors();
  glReadPixels(0,0,960,544,GL_RGBA,GL_UNSIGNED_BYTE,frame);
  char path[64];snprintf(path,sizeof path,"light%d%d.rgba",weapon,j);
  FILE *fp=fopen(path,"wb");for(int i=543;i>=0;i--)fwrite(frame+i*960,4,960,fp);fclose(fp);
  for(int y=0;y<100;y++)for(int x=500;x<740;x++){
   byte *p=(byte*)(frame+y*960+x);energy[weapon][j]+=p[0]+p[1]+p[2];
  }
  float *c=displayPose[4].rgb;
  Com_Printf("Hand weapon %d zone %d RGB %.3f %.3f %.3f lower crop sum %d\n",weapon,j,c[0],c[1],c[2],energy[weapon][j]);
 }
 for(int w=0;w<2;w++)assert(energy[w][0]>energy[w][1]&&energy[w][1]>0);
 VectorCopy(oldEye,eye);fight=keep;poseEpoch++;
}
static float floorMin;
static void measureLow(int tex,const float *v,int n){
 for(int i=0;i<n;i++)floorMin=fminf(floorMin,v[5*i+2]);
}
static void poseTest(void){
 float start=0,end=0;
 for(int j=0;j<=78;j++){
  float z=sampleClip(2,0,1123,27,j/3.f,0,j?16:-1);
  floorMin=1000;drawPose(2,measureLow);assert(fabsf(z-floorMin)<.001f);
  if(!j)start=z;
  end=z;
 }
 assert(start< -30&&end> -12&&end<0);
 Com_Printf("Fall: 79 poses grounded, start %.2f final %.2f, old gap %.2f\n",start,end,36+end);
 for(int i=0;i<3;i++){
  int first=i==0?1:i==1?6:1247;
  float a=sampleClip(i,i,first,2,0,0,-1);
  float b=sampleClip(i,i,first,2,1,0,16);
  float mid=sampleClip(i,i,first,2,.5f,0,16);
  Com_Printf("Pose %d vertex minima %.4f %.4f %.4f\n",i,a,mid,b);
 }
 poseEpoch++;
}
