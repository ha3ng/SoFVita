#ifdef GLTEST
extern void view31(const char*,int,int,const float*,int);
void inspect31(const char*m){
 int seen31[256]={0};int sample=0;
 for(int i=1;i<ge->num_edicts;i++){
  edict_t*e=EDICT_NUM(i);if(!e->inuse||(e->s.effects&1))continue;
  for(int j=0;j<12;j+=3){
   int id=e->s.effect_slots[j];if(id<1||id>=256)continue;
   memset(effects16,0,sizeof effects16);memset(fx11,0,sizeof fx11);memset(breaks14,0,sizeof breaks14);
   VectorCopy(e->s.origin,scene.eye);
   slot31(e,i,j);
   if(!seen31[id]++)view31(m,i,id,e->s.origin,++sample);
  }
 }
}
#endif
