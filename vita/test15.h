#ifdef GLTEST
extern void renderRoute15(int);
static void routeTest15(int render){
 const char *levels[]={"tsr1","tsr2","trn1","arm1","kos1","kos2","kos3","sib1","sib2","sib3","irq1a","irq2a","irq3a","arm2","nyc1","nyc2","nyc3","sud1","sud2","sud3","arm3","jpn1","jpn2","jpn3","irq1b","irq2b","irq3b","ger1","ger2","ger3","ger4"};
 startMission(levels[0],2);
 for(int i=0;i<31;i++){
 if(strcmp(sv.name,levels[i]))Com_Error(1,"wrong map %s expected %s",sv.name,levels[i]);
 Com_Printf("PASS15 %d %s hp=%d gun=%d\n",i,sv.name,scene.hp,scene.gun);
 if(render)renderRoute15(0);
 if(i==1){
 for(int k=0;k<120&&!cinematicActive();k++)advance(17,90,0,0,0,0,0,0,0);
 skipCinema();continue;}
 if(i<30)put("menu_nextmap",levels[i+1]);
 queueCommand(i==30?"disconnect;intermission endgame":i==0||i==2||i==12||i==19?"intermission acc2":i==3||i==13||i==20?"menu login":i==6||i==9||i==16||i==23||i==26?"intermission acc":"intermission blankscreen");
 advance(1,90,0,0,0,0,0,0,0);
 if(i==30){if(mission15!=5)Com_Error(1,"endgame missing");if(render)renderRoute15(1);break;}
 if(render&&mission15)renderRoute15(1);
 else if(mission15==4){if(!openRack16()||!toggle16(1)||!toggle16(3)||!toggle16(12)||!deploy16())Com_Error(1,"rack failure");}
 else if(mission15&&!continue15())Com_Error(1,"route failed");
 }
 Com_Printf("END15 OK\n");
}
#endif
