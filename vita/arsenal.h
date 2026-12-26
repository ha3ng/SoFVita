// SPDX-License-Identifier: GPL-2.0-or-later
extern int capacity(int),ammoType(int),ammoLimit(int),pickupSize(int);
extern float baseSpread(int),gunKick(int);
enum {GLOCK,BLADE,EAGLE,SPAS,INGRAM,HK53,SIG,MINIMI,JACK,GUNS};
typedef struct {
 int model,idle,fire,frames,load,loadFrames,period,reloadTime,damage,pellets,sfx;
} Gun;
static int equipped15;
static const Gun guns[GUNS+3]={
 {0,120,0,7,14,14,245,1050,36,1,3},
 {1,82,4,17,0,0,460,0,95,1,4},
 {4,80,22,9,191,19,375,1360,65,1,7},
 {5,23,11,12,137,14,780,610,16,9,8},
 {6,24,4,16,85,16,90,1250,19,1,6},
 {7,99,22,16,160,26,115,1820,32,1,9},
 {8,35,12,7,117,33,930,2150,118,1,10},
 {9,36,13,4,162,46,105,3200,30,1,11},
 {10,33,4,5,163,38,295,2480,75,1,12},
 {14,32,10,8,99,26,850,2400,120,1,28},
 {15,60,31,10,191,21,650,2100,100,1,29},
 {16,67,9,4,0,0,110,0,20,1,30}
};
typedef struct {vec3_t p;int kind;} Loot;
typedef struct {
 int zone,quiet,weapon,previous,mag[GUNS],reserve[11],armor,shots,kills,notice,noticeMs;
 Loot loot[16];
} Inventory;
static Inventory inv;
static float zoom=1,aimAmount21;
static int aiming,sensitivity=5,gyroGain=5,volume=8,reverseY,visualKick;
static int extraCue=-1;
static void inventoryStart(Inventory *a){
 *a=(Inventory){.previous=GLOCK};
 for(int i=0;i<GUNS;i++){
  a->mag[i]=capacity(i);
  int type=ammoType(i),n=capacity(i)*3;
  if(n>a->reserve[type])a->reserve[type]=bound(n,ammoLimit(i));
 }
}
static void changeGun(int w){
 int old=inv.weapon;
 if(w==old||w<0||w>=GUNS)return;
 if(old!=BLADE){
  inv.previous=old;inv.mag[old]=fight.ammo;inv.reserve[ammoType(old)]=fight.stock;
 }
 inv.weapon=w;fight.knife=w==BLADE;
 fight.ammo=inv.mag[w];fight.stock=inv.reserve[ammoType(w)];
 fight.delay=180;fight.reload=0;visualKick=0;zoom=1;cue=13;
}
static void addLoot(float x,float y,float z,int kind){
 for(int j=0;j<16;j++)if(!inv.loot[j].kind){
  vec3_t p;if(!floorAt(x,y,z,p)&&!floorAt(x,y,z-32,p))return;
  inv.loot[j]=(Loot){{p[0],p[1],p[2]},kind};return;
 }
}
static void placeSupplies(void){
 addLoot(-612,1060,16,3);addLoot(-540,1140,16,2);addLoot(-574,1200,16,1);
 // Original TSR1 single player ammo entities, also present beyond the test encounter.
 char *s=CM_EntityString();
 while((s=strstr(s,"\"item_ammo_sp_"))){
  char *start=s,*end=strchr(s,'}');if(!end)break;
  while(start>CM_EntityString()&&*start!='{')start--;
  char *o=strstr(start,"\"origin\"");float x,y,z;
  if(o&&o<end&&sscanf(o+10,"%f %f %f",&x,&y,&z)==3)addLoot(x,y,z,1);
  s=end+1;
 }
}
static void takeSupplies(void){
 for(int i=0;i<16;i++){
  Loot *l=inv.loot+i;
  if(!l->kind||fabsf(eye[2]-l->p[2])>80||hypotf(eye[0]-l->p[0],eye[1]-l->p[1])>34)continue;
  vec3_t center={l->p[0],l->p[1],l->p[2]+10};
  if(ray(eye,center).fraction<1)continue;
  if(l->kind==1){
   int w=fight.knife?inv.previous:inv.weapon;
   int *stock=fight.knife?&inv.reserve[ammoType(w)]:&fight.stock;
   if(*stock>=ammoLimit(w))continue;
   *stock=bound(*stock+pickupSize(w)*2,ammoLimit(w));
  }else if(l->kind==2){
   if(fight.hp>=100)continue;
   fight.hp=bound(fight.hp+25,100);
  }else{
   if(inv.armor>=100)continue;
   inv.armor=bound(inv.armor+50,100);
  }
  inv.notice=l->kind;inv.noticeMs=1250;extraCue=l->kind==2?14:15;l->kind=0;
 }
}
typedef struct {vec3_t pos,normal;int life;} Impact;
static Impact marks[20];
static unsigned cursor;
static void fireRay(const vec3_t dir,int w){
 Battle *b=&fight;
 vec3_t end;float range=w==BLADE?78:4096;
 VectorMA(eye,range,dir,end);trace_t tr=ray(eye,end);
 float best=range*tr.fraction;Guard *victim=NULL;int damage=0;
 for(int i=0;i<b->n;i++){
  Guard *e=b->enemy+i;if(e->hp<=0)continue;
  float near=0,far=best;
  for(int k=0;k<3;k++){
   float r=k==2?33:(w==BLADE?19:13),d=e->p[k]+(k==2?33:0)-eye[k];
   if(fabsf(dir[k])<.00001f){if(fabsf(d)>r)far=-1;continue;}
   float t=d/dir[k],half=r/fabsf(dir[k]);near=fmaxf(near,t-half);far=fminf(far,t+half);
  }
  if(near<far){
   best=near;victim=e;damage=guns[w].damage;
   float height=eye[2]+near*dir[2]-e->p[2];
   if(w!=BLADE)damage=height>54?damage*3:height<23?damage*2/3:damage;
  }
 }
 if(victim){
  victim->hp-=damage;b->hit=145;victim->wait+=100;
  if(w==BLADE)extraCue=16;
  if(victim->hp<=0){
   victim->wait=-1000-(int)(atan2f(eye[0]-victim->p[0],victim->p[1]-eye[1])*100.f);
   inv.kills++;addLoot(victim->p[0],victim->p[1],victim->p[2],1);
  }
 }else if(tr.fraction<1){
  Impact *m=marks+(cursor++%20);m->life=6500;
  VectorCopy(tr.plane.normal,m->normal);VectorMA(tr.endpos,.32f,m->normal,m->pos);
  if((inv.shots%3)==0)extraCue=17;
 }
}
static void weaponStep(int dt,int trigger,int swap,int reload){
 Battle *b=&fight;
 for(int i=0;i<20;i++)marks[i].life=dec(marks[i].life,dt);
 inv.noticeMs=dec(inv.noticeMs,dt);visualKick=dec(visualKick,dt);
 if(swap==1)changeGun(b->knife?inv.previous:BLADE);
 else if(swap)changeGun((inv.weapon+GUNS+(swap==2?1:-1))%GUNS);
 int w=inv.weapon;const Gun *g=guns+w;
 float goal=aiming&&!b->reload&&!b->knife?(w==SIG?3.6f:1.22f):1;
 zoom+=(goal-zoom)*(1-expf(-dt*.018f));
 int cap=capacity(w);
 if(b->reload&&!(b->reload=dec(b->reload,dt))){
  int take=bound(cap-b->ammo,b->stock);if(w==SPAS&&take>1)take=1;
  b->ammo+=take;b->stock-=take;
  if(w==SPAS&&!trigger&&b->stock&&b->ammo<cap){b->reload=g->reloadTime;cue=18;}
  else cue=13;
 }
 if(w==SPAS&&trigger&&b->ammo)b->reload=0;
 if(!b->knife&&!b->reload&&!b->delay&&b->ammo<cap&&b->stock&&(reload||(!b->ammo&&trigger))){
  b->reload=g->reloadTime;cue=w==SPAS?18:w==SIG?19:w==MINIMI?20:5;
 }
 if(trigger&&!b->delay&&!b->reload){
  if(!b->knife&&!b->ammo){cue=21;b->delay=250;return;}
  b->delay=g->period;cue=g->sfx;inv.shots++;if(!b->knife){b->ammo--;visualKick=bound(g->period,125);}
  for(int p=0;p<g->pellets;p++){
   float spread=w==SPAS?4.2f:baseSpread(w)*(aiming?.35f:1);
   float phi=inv.shots*2.39996f+p*2.39996f;
   float radius=spread*(g->pellets>1?sqrtf(p/9.f):.55f);
   vec3_t angles={pitch+radius*sinf(phi),yaw+radius*cosf(phi),0},dir;
   AngleVectors(angles,dir,NULL,NULL);fireRay(dir,w);
  }
 }
 takeSupplies();
}
