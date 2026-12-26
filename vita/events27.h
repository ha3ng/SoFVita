#ifdef GLTEST
void loop27(void){
 for(int i=1;i<env27.count[0];i++){
  Set27*s=&env27.sets[0][i];if(s->loop<0||s->loop>=env27.waves||s->lo<1)continue;
  Com_Printf("LOOP27 %s\n",env27.name[s->loop]);general27(i,1);return;
 }
}
void events27(void){
 extern int ai27(void);extern void heli27(float*);
 int ai=ai27();if(ai!=3)Com_Error(1,"AI activation or crouch");
 vec3_t p,q;VectorCopy(scene.eye,p);VectorCopy(p,q);q[0]+=100;
 unsigned old=serial14;heli27(p);
 if(serial14-old!=3)Com_Error(1,"heli sparks");
 int prior=seqNotice27;
 extern void diagnostic33(void);diagnostic33();
 if(seqNotice27!=prior)Com_Error(1,"console diagnostic reached HUD");
 local_cprintf(sv_player,2,"CLIENT %d",33);
 if(strcmp(notice27,"CLIENT 33"))Com_Error(1,"player message lost");
 Com_Printf("NOTICE33 console=0 client=1\n");
 local_centerprintf(NULL,"TEST %d",27);
 if(strcmp(notice27,"TEST 27"))Com_Error(1,"message");
 local_WriteByte(1);local_WriteByte(65);local_WritePosition(p);local_WritePosition(q);local_multicast(p,0);
 local_WriteByte(1);local_WriteByte(16);local_multicast(p,0);
 if(!trails27[0].life||!trails27[1].bolt)Com_Error(1,"tracer");
 if(env27.waves!=337)Com_Error(1,"AMS");
 Com_Printf("EVENTS27 sparks=3 msg=1 trail=1 lightning=1 ai=%d\n",ai);
}
#endif
