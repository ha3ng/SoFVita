// SPDX-License-Identifier: GPL-2.0-or-later
// Stable on-disk action IDs. The first eleven are also the factory layout.
enum {FIRE17,AIM17,RELOAD17,USE17,JUMP17,CROUCH17,ALT17,ITEM17,PREV17,NEXT17,FPS17,
      CYCLE17,NONE17,NA17,NB17=CYCLE17};
static const char *const key17[NB17]={"R","L","△","□","×","○","↑","↓","←","→","SELECT"};
static const char *const names17[4][NA17+5]={
 {"사격","조준","재장전","상호작용","점프","앉기","보조 공격","장비 사용","이전 무기","다음 무기","FPS 표시","장비 전환","사용 안 함","버튼 설정","기본값 복원","동작 선택","저장 실패","교환"},
 {"Fire","Aim","Reload","Use","Jump","Crouch","Alt fire","Use item","Previous weapon","Next weapon","Toggle FPS","Next item","Unassigned","Buttons","Reset defaults","Choose action","Save failed","Swap"},
 {"Feuern","Zielen","Nachladen","Benutzen","Springen","Ducken","Sekundärfeuer","Objekt nutzen","Vorige Waffe","Nächste Waffe","FPS anzeigen","Nächstes Objekt","Nicht belegt","Tasten","Zurücksetzen","Aktion wählen","Speicherfehler","Tausch"},
 {"Tirer","Viser","Recharger","Interagir","Sauter","S’accroupir","Tir secondaire","Utiliser un objet","Arme précédente","Arme suivante","Afficher FPS","Objet suivant","Non attribué","Commandes","Réinitialiser","Choisir une action","Échec de sauvegarde","Échanger"}
};
#define B17(i) names17[language16==4?1:language16][i]
static unsigned char binds17[NB17];
static int pick17=-1,reset17,error17;
static void defaults17(unsigned char *out){for(int i=0;i<NB17;i++)out[i]=i;}
static int valid17(const unsigned char *b){
 unsigned seen=0;
 for(int i=0;i<NB17;i++){
  if(b[i]>=NA17)return 0;
  if(b[i]==NONE17)continue;
  if(seen&(1u<<b[i]))return 0;
  seen|=1u<<b[i];
 }
 return 1;
}
static int load17(const char *path){
 FILE*f=fopen(path,"rb");if(!f)return 0;
 unsigned char data[NB17+1];
 int ok=fread(data,1,sizeof data,f)==sizeof data&&fgetc(f)==EOF&&!ferror(f)&&data[0]==1&&valid17(data+1);
 fclose(f);if(ok)memcpy(binds17,data+1,NB17);
 return ok;
}
#define CFG17 PREFIX "buttons.cfg"
static void read17(void){
 defaults17(binds17);
 if(!load17(CFG17))load17(CFG17 ".bak");
}
static int commit17(const unsigned char *b){
 FILE*f=fopen(CFG17 ".tmp","wb");if(!f)return 0;
 int ok=fputc(1,f)==1&&fwrite(b,1,NB17,f)==NB17;
 if(fclose(f)||!ok){remove(CFG17 ".tmp");return 0;}
 remove(CFG17 ".bak");int old=!rename(CFG17,CFG17 ".bak");
 if(rename(CFG17 ".tmp",CFG17)){
  if(old)rename(CFG17 ".bak",CFG17);
  return 0;
 }
 memcpy(binds17,b,NB17);return 1;
}
static int owner17(int a){
 if(a!=NONE17)for(int i=0;i<NB17;i++)if(binds17[i]==a)return i;
 return -1;
}
static void edit17(int key){
 error17=0;
 if(key==BACK){
  if(reset17||pick17>=0){reset17=0;pick17=-1;}
  else enter(SETTINGS,10);
  return;
 }
 if(reset17){
  if(key==OK){unsigned char b[NB17];defaults17(b);error17=!commit17(b);reset17=0;}
  return;
 }
 int d=key==UP||key==LEFT?-1:key==DOWN||key==RIGHT?1:0;
 if(pick17<0){
  if(key==DELETE_KEY)reset17=1;
  else if(key==OK)pick17=binds17[selected];
  else selected=(selected+d+NB17)%NB17;
 }else if(key==OK){
  unsigned char b[NB17];memcpy(b,binds17,NB17);
  int other=owner17(pick17);
  if(other>=0)b[other]=b[selected];
  b[selected]=pick17;
  error17=!commit17(b);pick17=-1;
 }else pick17=(pick17+d+NA17)%NA17;
}
static unsigned actions17(unsigned physical){
 unsigned out=0;
 for(int i=0;i<NB17;i++)if(physical&(1u<<i))out|=1u<<binds17[i];
 return out&~(1u<<NONE17);
}
typedef struct {int aim,attack,jump,crouch,use,weapon,fps;} Play17;
#define HAS17(mask,a) (!!((mask)&(1u<<(a))))
static Play17 play17(unsigned held,unsigned hit,int gun,int touch,int rearJump){
 Play17 p={0};
 p.aim=HAS17(held,AIM17);p.jump=HAS17(held,JUMP17)||rearJump;
 p.attack=attack38(gun,HAS17(held,ALT17),p.aim,HAS17(held,FIRE17),
                   (held&~hit)&((1u<<ALT17)|(1u<<AIM17)));
 p.crouch=HAS17(hit,CROUCH17);p.use=HAS17(hit,USE17);p.fps=HAS17(hit,FPS17);
 p.weapon=HAS17(hit,RELOAD17)?1:HAS17(hit,NEXT17)?2:HAS17(hit,PREV17)?3:
          HAS17(hit,ITEM17)?(p.aim?4:5):HAS17(hit,CYCLE17)||touch?4:0;
 return p;
}
#include "tutorial017.h"
#ifdef VITA
static unsigned pad17(unsigned b){
 static const unsigned keys[NB17]={SCE_CTRL_RTRIGGER,SCE_CTRL_LTRIGGER,SCE_CTRL_TRIANGLE,SCE_CTRL_SQUARE,
  SCE_CTRL_CROSS,SCE_CTRL_CIRCLE,SCE_CTRL_UP,SCE_CTRL_DOWN,SCE_CTRL_LEFT,SCE_CTRL_RIGHT,SCE_CTRL_SELECT};
 unsigned mask=0;for(int i=0;i<NB17;i++)if(b&keys[i])mask|=1u<<i;
 return actions17(mask);
}
#endif
