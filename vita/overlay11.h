// macOS visual regression tests. FPS values for badge testing are synthetic.
static void capture11(const char*name){
 static unsigned rgba[960*544];int w=PW19,h=PH19;
 glReadPixels(0,0,w,h,GL_RGBA,GL_UNSIGNED_BYTE,rgba);
 assert(glGetError()==GL_NO_ERROR);
 FILE*f=fopen(name,"wb");assert(f);fwrite(rgba,4,w*h,f);fclose(f);
}
static void menu11(void){
 FILE*f=fopen(PREFIX "controls.cfg","wb");assert(f);
 unsigned char old[]={1,0,7,6,9,1};fwrite(old,1,6,f);fclose(f);
 preferences(0);assert(!postEnabled&&gyro&&!rear&&sensitivity==7&&gyroGain==6&&volume==9&&reverseY);
 enter(SETTINGS,0);action(UP);assert(selected==10);action(UP);assert(selected==9);action(UP);assert(selected==8);action(UP);assert(selected==7);
 action(OK);assert(postEnabled);postEnabled=0;preferences(0);assert(postEnabled);
 memset(pixels,0,sizeof pixels);menu();frameOverlay(0,0);capture11("option11.rgba");
 action(LEFT);assert(!postEnabled);postEnabled=1;preferences(0);assert(!postEnabled);
 enter(PLAY,0);
}
static void show11(int i){
 int cine=i==350;assert(!!scene.remote==cine);
 for(int j=0;j<6;j++){
  fastMode=j==3||j==5;postEnabled=j==2||j==3;
  beginPost();assert(postActive==(postEnabled||fastMode));gpuWorld();actors();endPost();
  if(!scene.remote)combatHUD();
  frameOverlay(j==1||j==2||j==3||j==5,47);
  char path[64];snprintf(path,sizeof path,"sample%d-%d.rgba",i,j);capture11(path);
 }
 fastMode=0;
 Com_Printf("Overlay OK at %d remote=%d\n",i,scene.remote);
}
