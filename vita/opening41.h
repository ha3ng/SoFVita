// SPDX-License-Identifier: GPL-2.0-or-later
// First-use order from the TSR1 opening. Reuse the normal texture and audio caches.
static void opening41(void){
 static const char *const sounds[]={
  "sound/Ambient/Locs/Subway/UpLvl.wav",
  "sound/Ambient/Gen/Traffic/Trafflp.wav",
  "sound/Ambient/Locs/Subway/Train/Move.wav",
  "sound/Ambient/Models/Alarm/Police.wav",
  "sound/Ambient/Locs/Subway/TrnRmb1.wav",
  "sound/Ambient/Models/Monitor/Static.wav",
  "sound/weapons/gpistol/fire.wav",
  "sound/impact/gore/impact2.wav",
  "sound/impact/gore/spout.wav",
  "sound/impact/gore/fall2.wav",
  "sound/impact/gore/fall1.wav",
  "sound/impact/gore/impact3.wav",
  "sound/Ambient/Locs/Subway/TrkChng.wav",
  "sound/impact/gore/impact1.wav",
 };
 static const char *const credits[]={
  "pics/console/logo_activision.m32",
  "pics/console/logo_raven.m32",
  "pics/console/logo_sof.m32",
  "pics/console/l_creative_directors.m32",
  "pics/console/r_art_animation_directors.m32",
  "pics/console/l_design_directors.m32",
  "pics/console/r_programming_directors.m32",
  "pics/console/l_sound.m32",
  "pics/console/r_technology.m32",
  "pics/console/l_art.m32",
  "pics/console/r_art.m32",
  "pics/console/l_animation.m32",
  "pics/console/r_design.m32",
  "pics/console/l_programming.m32",
  "pics/console/r_support.m32",
 };
 unsigned n=0,c=0;
 for(unsigned i=0;i<sizeof sounds/sizeof *sounds;i++)n+=preloadSound32(sounds[i])>=0;
 for(unsigned i=0;i<sizeof credits/sizeof *credits;i++)c+=creditTexture41(credits[i])>=0;
 const float *v;float radius;mesh18("items/projectiles/shell",&v,&radius);
 Com_Printf("WARM41 tsr1 sounds=%u credits=%u pcm=%d\n",n,c,totalSamples*2);
}
