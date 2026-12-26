static void gate047(void){
 extern void camera20(float*);
 startMission("tsr1",2);syncScene(0,0);
 for(int i=0;i<120&&!cinematicActive();i++)advance(17,90,0,0,0,0,0,0,0);
 skipCinema();
 for(int i=0;i<120;i++)advance(17,90,0,0,0,0,0,0,0);
 int hidden=0;
 for(int i=0;i<COUNT(6,dface46_t);i++)if(faces[i].flags31&SOFSURF_FOGBOUNDARY){
  assert(!faces[i].num);hidden++;
 }
 vec3_t a={1160,2396,-476},b={1300,2396,-476},lo={-16,-16,-24},hi={16,16,14};
 int stands=0;
 for(int y=2360;y<=2432;y+=4)for(int z=-490;z<=-475;z++){
  vec3_t from={1160,y,z},to={1300,y,z},tall={16,16,40};
  trace_t t=CM_BoxTrace(from,to,lo,tall,0,MASK_PLAYERSOLID);
  if(t.fraction==1&&!t.startsolid)stands++;
 }
 Com_Printf("STAND047 clear paths=%d\n",stands);
 trace_t pass=CM_BoxTrace(a,b,lo,hi,0,MASK_PLAYERSOLID);
 b[1]=2490;trace_t wall=CM_BoxTrace(a,b,lo,hi,0,MASK_PLAYERSOLID);
 Com_Printf("GATE047 hidden=%d pass=%.3f wall=%.3f\n",hidden,pass.fraction,wall.fraction);
 assert(hidden==11&&stands>0&&pass.fraction==1&&!pass.startsolid&&wall.fraction<1);
 float views[][4]={{759,-830,-445,90},{760,-252,-445,90},{785,110,-445,75},{860,370,-445,45},{1059,566,-445,80},{1130,1024,-445,90},{1130,1570,-445,90},{1120,2320,-445,0},{1328,2377,-455,-42},{1465,2210,-450,0},{1893,2168,-400,-56},{1956,1963,-350,0},{2132,1872,-312,52},{2220,2160,-265,90},{2234,2455,-254,175},{2038,2572,-255,177},{1760,2540,-255,-90},{1160,2396,-463,0},{1120,2396,-463,0}};
 for(int i=0;i<sizeof views/sizeof *views;i++){
  float*v=views[i];camera20(v);advance(17,v[3],0,0,0,0,0,0,0);
  VectorCopy(v,scene.eye);scene.yaw=v[3];scene.pitch=0;scene.remote=1;syncScene(17,0);gpuWorld();actors();glFinish();
  char path[48];snprintf(path,sizeof path,"frame%03d.rgba",i);capture11(path);
 }
 camera20(NULL);
}
