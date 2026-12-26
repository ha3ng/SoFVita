// SPDX-License-Identifier: GPL-2.0-or-later
static void playIntro16(void){
 initGhoul16();
 float duration=openFront16(0);
 if(duration<=0||duration>60){closeFront16();return;}
 // Predecode the original Bumper cue so the first event starts with the animation.
 if(entries<512)loadSound(entries++,"sound/misc/bumper.wav");
 glViewport(0,0,fastMode?720:960,fastMode?408:544);
 glBindBuffer(GL_ARRAY_BUFFER,0);
 float previous=-1;
 unsigned start=sceKernelGetProcessTimeLow();
 for(;;){
  SceCtrlData pad={0};sceCtrlPeekBufferPositive(0,&pad,1);
  float t=(sceKernelGetProcessTimeLow()-start)*.000001f;
  if(pad.buttons&(SCE_CTRL_CROSS|SCE_CTRL_START)){cutAudio13=1;Com_Printf("INTRO16 skipped %.2f\n",t);break;}
  if(t>=duration)break;
  frontFrame16(0,t,previous,1);previous=t;vglSwapBuffers(GL_FALSE);
 }
 closeFront16();glDepthFunc(GL_LESS);
}
