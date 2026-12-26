// SPDX-License-Identifier: GPL-2.0-or-later
// These tutorial lines describe controls that differ from the PC keyboard.
const char *tutorial017(int index){
 static const struct {int index,action;const char *text[4];} lines[]={
 {4,USE17,{"앞에 있는 문으로 다가가서 %s 버튼을 눌러 봐.","Walk up to the door and press %s.","Geh zur Tür und drücke %s.","Approche de la porte et appuie sur %s."}},
 {6,USE17,{"민간인을 돕거나 정보를 얻으려면 그 사람에게 다가가 %s 버튼을 누르면 돼.","Press %s near civilians to help them or ask for information.","Drücke %s bei Zivilisten, um zu helfen oder Informationen zu erhalten.","Appuie sur %s près des civils pour les aider ou obtenir des informations."}},
 {20,CYCLE17,{"왼쪽 아래 아이템을 터치하면 장비를 바꿀 수 있어. %s","Tap the lower left item to switch equipment. %s","Tippe unten links auf das Objekt, um zu wechseln. %s","Touche l’objet en bas à gauche pour changer d’équipement. %s"}},
 {21,ITEM17,{"선택한 아이템은 %s 버튼을 눌러 사용해.","Press %s to use the selected item.","Drücke %s für das gewählte Objekt.","Appuie sur %s pour utiliser l’objet sélectionné."}},
 {24,PREV17,{"이전 무기는 %s 버튼, 다음 무기는 %s 버튼으로 선택해.","Previous weapon %s, next weapon %s.","Vorige Waffe %s, nächste Waffe %s.","Arme précédente %s, arme suivante %s."}},
 {26,-1,{"존, 이건 중요해. 모퉁이 너머를 살필 때는 엄폐물을 끼고 옆으로 조금씩 움직여 봐.","Move sideways slowly to look around corners from cover.","Geh in Deckung und bewege dich langsam seitwärts, für einen Blick um die Ecke.","Déplace-toi lentement sur le côté pour regarder au coin du mur."}},
 {28,CROUCH17,{"%s 버튼으로 앉고 다시 누르면 일어서. 낮은 통로를 지나거나 엄폐물 뒤에 숨을 때 유용해.","Press %s to crouch. Press again to stand up.","Drücke %s zum Ducken und erneut zum Aufstehen.","Appuie sur %s pour t’accroupir et à nouveau pour te relever."}},
 {29,CROUCH17,{"앉아서 앞으로 나아가 봐.","Move forward while crouching.","Geh geduckt vorwärts.","Avance en restant accroupi."}},
 {30,JUMP17,{"이제 다리 힘을 볼까? %s 버튼으로 점프해서 낮은 엄폐물 위로 올라가 봐.","Press %s to jump onto low cover.","Springe mit %s auf die niedrige Deckung.","Appuie sur %s pour sauter sur l’obstacle."}},
 {34,AIM17,{"저격소총을 들고 %s 버튼을 누르고 있으면 조준경으로 볼 수 있어.","Hold %s to look through the scope.","Halte %s für das Zielfernrohr gedrückt.","Maintiens %s pour regarder dans la lunette."}},
 {35,AIM17,{"조준한 채 오른쪽 스틱으로 표적을 겨눠 봐. %s 버튼을 놓으면 다시 시야가 넓어져.","Aim with the right stick. Release %s to zoom out.","Ziele mit dem rechten Stick. Lass %s los, um herauszuzoomen.","Vise avec le stick droit. Relâche %s pour dézoomer."}},
 {36,RELOAD17,{"탄창이 비어 가면 낭패를 보기 전에 %s 버튼으로 재장전해.","Press %s to reload before the magazine runs dry.","Lade mit %s nach, bevor das Magazin leer ist.","Appuie sur %s pour recharger avant de vider ton chargeur."}}
 };
 static char buf[8][512];static unsigned next;
 for(unsigned i=0;i<sizeof lines/sizeof *lines;i++)if(index==lines[i].index){
  int a=lines[i].action,k=owner17(a),n=owner17(NEXT17);
  const char *fmt=lines[i].text[language16==4?1:language16];
  char *out=buf[next++%8];
  if(a<0)return fmt;
  if(index==20){
   char combo[72]="";int aim=owner17(AIM17),item=owner17(ITEM17);
   if(k>=0)snprintf(combo,sizeof combo,"(%s)",key17[k]);
   else if(aim>=0&&item>=0)snprintf(combo,sizeof combo,"(%s + %s)",key17[aim],key17[item]);
   snprintf(out,512,fmt,combo);
  }else if(k<0||(index==24&&n<0)){
   int missing=k<0?a:NEXT17;
   snprintf(out,512,"%s  /  %s  (%s)",B17(NA17),B17(missing),B17(NONE17));
  }else snprintf(out,512,fmt,key17[k],n>=0?key17[n]:"");
  return out;
 }
 return NULL;
}
