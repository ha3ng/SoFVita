extern const char*seq18(void*,float);
extern void shot18(int);
static void test18(void){
 startMission("tsr1",2);
 for(int i=0;i<120&&!cinematicActive();i++)advance(17,90,0,0,0,0,0,0,0);
 skipCinema();
 for(int i=0;i<120;i++)advance(17,90,0,0,0,0,0,0,0);
 for(int i=0;i<630;i++){
  advance(17,90,15,0,0,0,i==180||i==260||i==340,0,!i?5:i==425?1:0);
  if(i==0||i==8||i==15||i==22||i==94||i==100||i==432||i==444||i==458||i==498)shot18(i);
  if(i%6==0){void*g=sv_player->client->ps.gun;Com_Printf("P18 %d %d %d %d %d %.2f %p %s throw=%d reload=%d key=%d\n",i,scene.gun,scene.ammo,scene.stock,scene.itemCount,scene.blend[3],g,seq18(g,gameTime),scene.throwMs18,scene.reload18,scene.ra18);}
 }
}
extern int probeBurst18(float*),countPieces18(void);
static void mpg18(void){
 startMission("irq3a",2);
 for(int i=0;i<120&&!cinematicActive();i++)advance(17,90,0,0,0,0,0,0,0);
 skipCinema();
 for(int i=0;i<120;i++)advance(17,90,0,0,0,0,0,0,0);
 vec3_t at;int id=probeBurst18(at);Com_Printf("BURST18 id=%d\n",id);if(id<0)return;
 vec3_t cam;VectorCopy(at,cam);cam[0]-=96;cam[2]+=9;probeEye18=cam;
 for(int i=0;i<55;i++){
  advance(100,90,0,0,0,0,0,0,0);
  edict_t*e=EDICT_NUM(id);
  Com_Printf("MPG18 %d %s pieces=%d\n",i,seq18(e->ghoulInst,gameTime),countPieces18());
  VectorCopy(cam,scene.eye);scene.yaw=0;scene.pitch=3;scene.remote=1;
  if(i<20)shot18(1000+i);
 }
 probeEye18=NULL;
}
extern void equip18(int),shot18(int);
extern int flight18(int,float*,float*);
static void checkThrows18(void){
 startMission("tsr1",2);
 for(int i=0;i<120&&!cinematicActive();i++)advance(17,90,0,0,0,0,0,0,0);
 skipCinema();
 for(int i=0;i<120;i++)advance(17,90,0,0,0,0,0,0,0);
 for(int k=0;k<4;k++){
  if(k==1||k==2)equip18(k);
  if(k==2||k==3)for(int j=0;j<6&&scene.item!=(k==2?6:2);j++)
   for(int i=0;i<36;i++)advance(17,90,0,0,0,0,0,0,!i?4:0);
  for(int i=0;i<100;i++)advance(17,90,0,0,0,0,0,0,0);
  int views=0,flight=0,animated=0;float prev=0;int forwardSpin=0;
  Com_Printf("BEGIN18 kind=%d weapon=%d item=%d count=%d\n",k,scene.gun,scene.item,scene.itemCount);
  for(int i=0;i<160;i++){
   advance(17,90,10,0,0,0,k==1&&i<5?2:0,0,k!=1&&!i?5:0);
   vec3_t pos,ang;int id=flight18(k,pos,ang);
   if(id){flight++;for(int j=0;j<liveCount;j++)if(live[j].id==id){
    float pitch=live[j].angles[0];
    if(k==1&&views&&pitch<prev)forwardSpin++;
    prev=pitch;views++;
   }}
   const char*n=seq18(sv_player->client->ps.gun,gameTime);
   animated+=k==1?scene.reload18>=4:scene.throwMs18>0&&scene.throwMs18<600;
   if(i%6==0&&i<55)Com_Printf("FLY18 %d %d seq=%s frame=%d id=%d y=%.0f z=%.0f pitch=%.0f\n",k,i,n,scene.ra18,id,id?pos[1]:0,id?pos[2]:0,id?ang[0]:0);
   if(i%6==0&&i<=42)shot18(2000+k*100+i);
  }
  if(k==1)Com_Printf("SPIN18 forward=%d\n",forwardSpin);
  Com_Printf("END18 kind=%d visible=%d flight=%d animated=%d\n",k,views,flight,animated);
 }
}
