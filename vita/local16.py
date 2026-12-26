import json,math
from pathlib import Path
from PIL import Image,ImageFont,ImageDraw
base=['뉴욕 지하철','계속하기','시작 위치로 돌아가기','자이로 조준     켜짐','자이로 조준     꺼짐','후면 터치 점프     켜짐','후면 터치 점프     꺼짐','종료','↑ ↓   이동      ×   선택      START   닫기','지도 불러오는 중','게임 데이터를 확인하세요','ux0:data/sof/base/pak0.pak','초당 프레임',*map(str,range(10))]
items=[line.strip().split(' ',1) for line in open('extra.txt')]
ko=base+[v for k,v in items]
langs=[ko]+[ko.copy() for i in range(3)]
def group(start,end,en,de,fr):
 for l,data in zip(langs[1:],[en,de,fr]):
  parts=data.split('|');assert len(parts)==end-start+1,(start,len(parts))
  l[start+22:end+23]=parts
group(-22,-12,'Subway|Continue|Restart|Gyro aim    On|Gyro aim    Off|Rear jump    On|Rear jump    Off|Exit|↑ ↓ Move    × Select    START Close|Loading map|Check game data','U-Bahn|Weiter|Neustart|Gyro-Zielhilfe    Ein|Gyro-Zielhilfe    Aus|Touch-Sprung    Ein|Touch-Sprung    Aus|Ende|↑ ↓ Bewegen   × Wählen   START Zurück|Karte wird geladen|Spieldaten prüfen','Métro|Continuer|Recommencer|Gyroscope    Oui|Gyroscope    Non|Saut tactile    Oui|Saut tactile    Non|Quitter|↑ ↓ Déplacer   × Choisir   START Fermer|Chargement|Vérifiez les données')
for l in langs[1:]:l[12]='FPS'
group(1,20,'Main menu|Paused|Resume|Save game|Load game|New game|Quit game|Options|Very easy|Easy|Normal|Hard|Very hard|Custom|Saves per mission|Enemy spawns|Enemy strength|Weapon limit|Cheats|Deploy','Hauptmenü|Pause|Weiter|Speichern|Laden|Neues Spiel|Beenden|Optionen|Sehr leicht|Leicht|Normal|Schwer|Sehr schwer|Benutzerdefiniert|Speicherungen|Gegnerzahl|Gegnerstärke|Waffenlimit|Cheats|Starten','Menu principal|Pause|Reprendre|Sauvegarder|Charger|Nouvelle partie|Quitter|Options|Très facile|Facile|Normal|Difficile|Très difficile|Personnalisé|Sauvegardes|Ennemis|Force ennemie|Limite des armes|Triche|Commencer')
for l,inf in zip(langs[1:],['No limit','Ohne Limit','Illimité']):l[43:53]=['0','2','5','8',inf,'1','2','3','4','5']
group(34,56,'Off|On|New save|Slot|Saves left|No saved games.|No saves left.|All slots full.|Overwrite?|Delete?|Start new game?|Quit game?|Load save?|Cancel|Confirm|↑ ↓ Move     × Select     ○ Back|□ Delete|← → Change|Soldier of Fortune|Adjust enemies and saves.|Unsaved progress will be lost.|File error.|Time','Aus|Ein|Neuer Spielstand|Platz|Verbleibend|Keine Spielstände.|Speicherlimit erreicht.|Alle Plätze belegt.|Überschreiben?|Löschen?|Neues Spiel starten?|Spiel beenden?|Spiel laden?|Abbrechen|OK|↑ ↓ Bewegen   × Wählen   ○ Zurück|□ Löschen|← → Ändern|Soldier of Fortune|Gegner und Speicherlimit|Fortschritt geht verloren.|Dateifehler.|Zeit','Non|Oui|Nouvelle sauvegarde|Case|Restantes|Aucune sauvegarde.|Limite atteinte.|Aucune place.|Écraser ?|Supprimer ?|Nouvelle partie ?|Quitter le jeu ?|Charger la partie ?|Annuler|Valider|↑ ↓ Déplacer   × Choisir   ○ Retour|□ Supprimer|← → Modifier|Soldier of Fortune|Ennemis et sauvegardes|Progression non sauvée perdue.|Erreur de fichier.|Heure')
group(60,60,'Back','Zurück','Retour')
group(66,75,'Display 960 × 544|Display 720 × 408|CPU display|Health|Ammo|Knife|Reload|× Retry|Area clear|Enemy','Bild 960 × 544|Bild 720 × 408|CPU-Modus|Leben|Munition|Messer|Nachladen|× Neustart|Sicher|Feind','Écran 960 × 544|Écran 720 × 408|Mode CPU|Santé|Munitions|Couteau|Recharger|× Réessayer|Zone libre|Ennemi')
group(77,77,'Knife','Messer','Couteau')
group(85,104,'Armor|Ammo|Health|Armor|Look sensitivity|Gyro sensitivity|Sound volume|Invert Y|← → Switch weapons|△ Reload|L Aim    R Fire|□ Use|Right at stairs|East platform|Next area|Cannot save during a scene or after death.|Post-processing|Sharpen and boost contrast|May lower frame rate|SELECT   FPS','Rüstung|Munition|Leben|Rüstung|Blicktempo|Gyro-Tempo|Lautstärke|Y umkehren|← → Waffenwechsel|△ Nachladen|L Zielen    R Feuer|□ Benutzen|Treppe rechts|Bahnsteig Ost|Weiter|Im Film oder nach dem Tod nicht möglich.|Nachbearbeitung|Schärfe und Kontrast|Kann die Bildrate senken|SELECT   FPS','Armure|Munitions|Santé|Armure|Sensibilité|Sensibilité gyro|Volume|Inverser Y|← → Changer d’arme|△ Recharger|L Viser    R Tirer|□ Utiliser|Escalier à droite|Quai est|Zone suivante|Impossible pendant une scène ou après la mort.|Post-traitement|Netteté et contraste|Peut réduire les FPS|SELECT   FPS')
group(105,124,'Mission complete|Next mission|Equipment|× Continue|Campaign complete|× Main menu|Kills|Headshots|↑ Alt fire   ↓ Use item|Switch item   Tap lower left or L + ↓|Rocket launcher|MPG|Flamethrower|Flash pack|C4|Night vision|Mine|Medkit|Grenade|Flag','Auftrag erfüllt|Nächster Einsatz|Ausrüstung|× Weiter|Kampagne beendet|× Hauptmenü|Abschüsse|Kopftreffer|↑ Zweitfeuer   ↓ Benutzen|Wechsel   Links unten oder L + ↓|Raketenwerfer|MPG|Flammenwerfer|Blendgranate|C4|Nachtsicht|Mine|Medikit|Granate|Flagge','Mission réussie|Mission suivante|Équipement|× Continuer|Campagne terminée|× Menu principal|Éliminations|Tirs à la tête|↑ Tir secondaire   ↓ Utiliser|Changer   En bas à gauche ou L + ↓|Lance-roquettes|MPG|Lance-flammes|Flash|C4|Vision nocturne|Mine|Soins|Grenade|Drapeau')
group(158,176,'Game|Multiplayer|Statistics|Tutorial|Credits|Parental lock|Network play unavailable.|↑ ↓ Move   × Select   ○ Back|Armory|Weapons|Items|Deploy|Deploy with this loadout?|← → Tab   ↑ ↓ Move   × Equip / Remove   □ Deploy   ○ Back|Not enough slots.|Knife always equipped.|Ammo|Quantity|Select equipment','Spiel|Mehrspieler|Statistik|Training|Mitwirkende|Kindersicherung|Netzwerkmodus nicht verfügbar.|↑ ↓ Bewegen   × Wählen   ○ Zurück|Waffenkammer|Waffen|Objekte|Einsatz|Mit dieser Ausrüstung starten?|← → Tab   ↑ ↓ Wahl   × An / Aus   □ Start   ○ Zurück|Zu wenig Platz.|Messer ist fest ausgerüstet.|Munition|Anzahl|Ausrüstung wählen','Jeu|Multijoueur|Statistiques|Entraînement|Crédits|Contrôle parental|Mode réseau indisponible.|↑ ↓ Déplacer   × Choisir   ○ Retour|Armurerie|Armes|Objets|Partir|Partir avec cet équipement ?|← → Onglet   ↑ ↓ Choix   × Équiper / Retirer   □ Partir   ○ Retour|Place insuffisante.|Couteau obligatoire.|Munitions|Quantité|Choisir l’équipement')
group(177,203,'Knife|9mm pistol|.44 pistol|Shotgun|Sniper rifle|Assault rifle|Machine pistol|Machine gun|Auto shotgun|Flamethrower|Rocket launcher|MPG|Armor|Grenade|Flash pack|Night vision|C4|Medkit|Enemies killed|Friendlies killed|Throat shots|Groin shots|Headshots|Gibs|Saves used|Time played (s)|Cash earned','Messer|9mm-Pistole|.44-Pistole|Schrotflinte|Präzisionsgewehr|Sturmgewehr|Maschinenpistole|Maschinengewehr|Automatikflinte|Flammenwerfer|Raketenwerfer|MPG|Rüstung|Granate|Blendgranate|Nachtsicht|C4|Medikit|Gegner getötet|Verbündete getötet|Halstreffer|Leistentreffer|Kopftreffer|Zerstückelungen|Speicherungen|Spielzeit (s)|Einnahmen','Couteau|Pistolet 9 mm|Pistolet .44|Fusil à pompe|Fusil de précision|Fusil d’assaut|Pistolet mitrailleur|Mitrailleuse|Fusil automatique|Lance-flammes|Lance-roquettes|MPG|Armure|Grenade|Flash|Vision nocturne|C4|Soins|Ennemis tués|Alliés tués|Tirs à la gorge|Tirs à l’aine|Tirs à la tête|Démembrements|Sauvegardes|Temps de jeu (s)|Gains')
group(205,208,'Start campaign|↑ ↓ Move   × Select   START Resume|× Continue|Language','Kampagne starten|↑ ↓ Bewegen   × Wahl   START Weiter|× Weiter|Sprache','Campagne|↑ ↓ Déplacer   × Choisir   START Reprendre|× Continuer|Langue')
langs.append([s.replace('Armor','Armour') for s in langs[1]])
from stages016 import apply016
apply016(langs)
assert all(len(l)==len(ko) for l in langs)
text=''.join(''.join(l) for l in langs)+Path('../src/merc/engine/src/common/ko_game.inc').read_text()
chars=sorted(set(text+''.join(chr(x) for x in range(32,256))+'…’–“”'))
def quote(s):return json.dumps(s,ensure_ascii=False)
with open('labels.h','w') as f:
 print('enum {'+','.join('UI_'+k+'='+str(i+23) for i,(k,v) in enumerate(items))+'};',file=f)
 print('static const char *const menus16[5][%d]={'%len(ko),file=f)
 for row in langs:print('{'+','.join(map(quote,row))+'},',file=f)
 print('};',file=f)
 print('typedef struct {unsigned short code;unsigned char w;unsigned char pix[18*40];} Letter16;',file=f)
 print('static const Letter16 letters16[2][%d]={'%len(chars),file=f)
 for size in [28,22]:
  font=ImageFont.truetype('../src/merc/data/base/fonts/om/Pretendard-SemiBold.otf',size)
  print('{',file=f)
  for ch in chars:
   im=Image.new('L',(36,40));ImageDraw.Draw(im).text((0,20),ch,font=font,fill=255,anchor='lm')
   cov=[(a+8)//17 for a in im.tobytes()]
   packed=[a|(b<<4) for a,b in zip(cov[::2],cov[1::2])]
   print('{%d,%d,{'%(ord(ch),max(1,round(font.getlength(ch)/2)))+','.join(map(str,packed))+'}},',file=f)
  print('},',file=f)
 print('};',file=f)
 print('static const unsigned char small16[]={'+','.join(str(int(8<=i<=22 or i>=23 and (items[i-23][0].startswith(("TIP","MAP15_")) or items[i-23][0] in "RHELP16 HELP HELP16 NAV16 WARN NOTE FAIL DISABLED LR ITEM15 ALT15 POST_A POST_B GPU CPU INFO DELETE SLASH DASH COLON".split()))) for i in range(len(ko)))+'};',file=f)
print(len(chars),len(ko))
