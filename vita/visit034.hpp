// GLTEST only. Use the log coordinates as waypoints, not recorded player input.
extern "C" void visit034(float*pos,int hit){
 auto*p=g_edicts+1;
 if(!hit){
  p->flags|=FL_GODMODE;p->takedamage=DAMAGE_NO;level.maxdeadhostages=-1;
  VectorCopy(pos,p->s.origin);p->s.origin[2]-=p->viewheight;
  VectorClear(p->velocity);
  for(int k=0;k<3;k++){p->client->ps.pmove.origin[k]=(short)(p->s.origin[k]*8);p->client->ps.pmove.velocity[k]=0;}
  gi.linkentity(p);return;
 }
 edict_t*near=nullptr;float best=500*500;
 for(int i=2;i<globals.num_edicts;i++){
  auto*e=g_edicts+i;
  if(!e->inuse||!e->classname||strncmp(e->classname,"m_nyc_",6)||!e->ghoulInst||!e->g3body||e->health<=0||!e->takedamage||e->solid==SOLID_NOT||(e->svflags&SVF_NOCLIENT))continue;
  vec3_t d;VectorSubtract(e->s.origin,pos,d);float sq=DotProduct(d,d);
  if(sq<best){near=e;best=sq;}
 }
 if(near){
  vec3_t d={1,0,0},s;VectorMA(near->s.origin,-37,d,s);
  T_Damage(near,p,p,d,near->s.origin,s,near->health+5,0,0,MOD_SHOTGUN);
 }
}
