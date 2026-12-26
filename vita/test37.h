static void render37(void){
 extern int hitProp37(const char*,float*);
 extern void camera20(float*);
 const char*names[]={"misc_newyork_trashcan","misc_generic_tv_ceiling","misc_generic_comp_monitor","misc_generic_phone_booth","misc_generic_fire_extinguisher","misc_generic_tank_gas","misc_generic_barrel_chemical"};
 for(int i=0;i<7;i++){
  startMission(i==5?"arm1":i==6?"ger1":"tsr1",2);syncScene(0,0);
  if(i<5){primeIntro20();skipCinema();syncScene(0,0);}
  Com_Printf("TARGET37 %s\n",names[i]);
  int id=hitProp37(names[i],scene.eye);assert(id);
  vec3_t cam;VectorCopy(scene.eye,cam);camera20(cam);
  for(int j=0;j<12;j++){
   if(j)advance(50,0,0,0,0,0,0,0,0);
   syncScene(50,0);VectorCopy(cam,eye);yaw=0;pitch=0;
   gpuWorld();actors();glFinish();assert(!glGetError());
   short block[1024];for(int k=0;k<5;k++)mixBlock(block);
  }
  camera20(NULL);
  Com_Printf("DRAW37 %s id=%d GL=0\n",names[i],id);
 }
 assert(boom37&&explode37&&fire37);
}
