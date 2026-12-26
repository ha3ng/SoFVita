#ifdef GLTEST
static void play45(void){
 extern int hp45(int);extern void equip27(int);
 startMission("tsr1",2);primeIntro20();skipCinema();
 put("cheats","1");strcpy(arg[0],"heretic");ge->ClientCommand(sv_player);arg[0][0]=0;
 put("g3_debug","1");
 equip27(8);
 edict_t *p=sv_player,*tv=EDICT_NUM(275);
 float pos[]={getenv("X45")?atof(getenv("X45")):550,-221,-200};
 for(int k=0;k<3;k++){p->s.origin[k]=pos[k];p->client->ps.pmove.origin[k]=pos[k]*8;p->client->ps.pmove.velocity[k]=0;}
 SV_LinkEdict(p);
 for(int i=0;i<255;i++){
  vec3_t d,ang;VectorSubtract(tv->s.origin,scene.eye,d);ang[1]=atan2f(d[1],d[0])*57.29578f;ang[0]=-atan2f(d[2],hypotf(d[0],d[1]))*57.29578f;
  advance(17,ang[1],ang[0],0,0,0,i>=160&&i<172,0,0);
  if(i==159||i==254||fired11)Com_Printf("PLAY45 i=%d pos=%.1f %.1f %.1f gun=%d ammo=%d tv=%d in=%d\n",i,scene.eye[0],scene.eye[1],scene.eye[2],scene.gun,scene.ammo,hp45(275),tv->inuse);
 }
}
#endif
