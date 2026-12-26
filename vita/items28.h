// Host integration test through the same itemnext and itemuse commands as Vita.
extern int inventory28(int,int);
static void items28(void){
 startMission("tsr1",2);
 for(int i=0;i<120&&!cinematicActive();i++)advance(17,90,0,0,0,0,0,0,0);
 skipCinema();
 for(int i=0;i<120;i++)advance(17,90,0,0,0,0,0,0,0);
 const char*fx[]={"","", "weapons/world/grenadeexplode","weapons/world/c4explode","weapons/world/claymore"};
 for(int k=getenv("LM28")?5:0;k<=6;k++){
  if(k==1)continue;
  int item=(int[]){1,0,6,2,4,8,8}[k];
  if(!inventory28(item,0))inventory28(item,2);
  for(int j=0;j<10&&scene.item!=item;j++)
   for(int i=0;i<36;i++)advance(17,90,0,0,0,0,0,0,!i?4:0);
  float yaw28=k==6?0:90;
  for(int j=0;j<15;j++)advance(17,yaw28,10,0,0,0,0,0,0);
  int before=inventory28(item,0),selected=scene.item,visible=0,anim=0,hit=0,flight=0;
  int step014=getenv("LOW014")?33:17,first014=-1,release014=-1;float white=0;
  for(int i=0;i<245;i++){
   int side=k==6&&getenv("STEP28")&&i>=25&&i<44?-150:0;
   advance(step014,k==6&&getenv("STEP28")&&i>60?-90:yaw28,10,0,side,0,0,0,!i?5:0);
   if(k==6&&getenv("STEP28")&&i==180){
    Com_Printf("BEAM28 count=%d\n",laserCount28);assert(laserCount28==1);shot18(4999);
   }
   vec3_t pos,ang;int id=flight18(k>=5?5:k,pos,ang);
   if(scene.throwMs18&&first014<0)first014=i;
   if(id&&release014<0){
    release014=i;Com_Printf("RELEASE014 item=%d hand=%d spawn=%d phase=%d\n",item,first014,i,scene.throwMs18);
    if(item==1||item==2||item==6)assert(first014>=0&&(i-first014)*step014>=110&&(i-first014)*step014<=265&&scene.throwMs18==200);
   }
   if(id){flight++;for(int j=0;j<liveCount;j++)if(live[j].id==id){visible++;break;}}
   if(scene.throwMs18>0&&scene.throwMs18<600)anim++;
   if(!k&&scene.blend[0]>.8f&&scene.blend[1]>.8f)white=fmaxf(white,scene.blend[3]);
   int now=0;
   if(k>=5)now=id!=0;
   else if(k){for(int j=0;j<MAX_FX16;j++)if(effects16[j].id&&!strcasecmp(effectName16(effects16[j].id),fx[k]))now=1;}
   else for(int j=0;j<4;j++)if(fx11[j].life&&fx11[j].kind==VFX_FLASH18)now=1;
   if(now&&!hit)hit=i+1;
   if(i==12||i==32||(hit&&(i==hit||i==hit+8||i==hit+20)))shot18(3000+300*k+i);
  }
  int after=inventory28(item,0);
  assert(selected==item&&before>0);
  if(k==5)assert(before==after&&!hit&&!anim&&!flight);
  else assert(before==after+1&&hit&&anim&&flight&&visible);
  if(!k)assert(white>.01f);
  Com_Printf("ITEM28 item=%d selected=%d before=%d after=%d visible=%d flight=%d anim=%d hit=%d white=%.3f hp=%d\n",item,selected,before,inventory28(item,0),visible,flight,anim,hit,white,scene.hp);
 }
}
