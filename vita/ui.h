// SPDX-License-Identifier: GPL-2.0-or-later
#include "labels.h"
const char *itemName011(const char*name){
 static const char*const raw[]={"Flash Packs","C4","Light Amplification Goggles","Claymore","Medkit","Grenade","Flag","LM"};
 for(int i=0;name&&i<8;i++)if(!strcmp(raw[i],name))return menus16[language16][UI_FPAK15+i];
 return name;
}
#include "motion12.h"
static void rect(int x,int y,int w,int h,uint32_t c){
 for(int j=y*2;j<2*(y+h);j++)for(int i=x*2;i<2*(x+w);i++)panel19[j*PW19+i]=c;
}
#include "font16.h"
#include "input16.h"
#include "session.h"
#if defined(VITA) || defined(GLTEST)
#include "touch15.h"
#include "hud.h"
#include "caption16.h"
#include "post.h"
static void frameOverlay(int show,int fps){
 if(show&&page==PLAY&&(!gpu||badgeFPS!=fps)){
  rect(444,4,36,24,0);
  char digits[4];snprintf(digits,sizeof digits,"%d",bound(fps,99));
  int x=W-7-width16(digits,0);
  textUI16(digits,x+1,7,0xff000000,0);
  textUI16(digits,x,6,0xffffffff,0);
 }
 if(gpu&&(page!=PLAY||show))gpuOverlay(page!=PLAY,fps);
}
#endif
#include "audio.h"
#if defined(VITA)||defined(GLTEST)
#include "front16.h"
// A menu before the first mission must never reveal the bootstrap map.
static void titleSurface17(void){
 if(!gpu)return;
 glViewport(0,0,PW19,PH19);
 glClearColor(0,0,0,1);clearOpaque30();
 glBindBuffer(GL_ARRAY_BUFFER,0);
 glDisable(GL_DEPTH_TEST);glDisable(GL_BLEND);glEnable(GL_TEXTURE_2D);
 glEnableClientState(GL_VERTEX_ARRAY);glEnableClientState(GL_TEXTURE_COORD_ARRAY);
 glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_REPLACE);
}
#endif
#include "runtime.h"
#if defined(VITA)||defined(GLTEST)
#include "root035.h"
#endif
#ifdef VITA
static uint32_t *buffers[2];
static int flip;
static void display(int game){
 uint32_t *dst=buffers[flip];
 if(!game)memcpy(dst,panel19,sizeof panel19);
 else for(int y=0;y<H;y++){
 for(int x=0;x<W;x++){uint32_t c=pixels[y*W+x];dst[2*x]=c;dst[2*x+1]=c;}
 memcpy(dst+960,dst,3840);
 for(int k=0;k<1920;k++)if(panel19[y*1920+k]>>24)dst[k]=panel19[y*1920+k];
 dst+=1920;
 }
 SceDisplayFrameBuf fb={sizeof fb,buffers[flip],960,SCE_DISPLAY_PIXELFORMAT_A8B8G8R8,960,544};
 int err=sceDisplaySetFrameBuf(&fb,SCE_DISPLAY_SETBUF_NEXTFRAME);
 if(err<0)Com_Error(1,"Display %x",err);
 sceDisplayWaitVblankStart();flip^=1;
}
static void initDisplay(void){
 for(int i=0;i<2;i++){
 int block=sceKernelAllocMemBlock("OMScreen",SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW,0x200000,NULL);
 if(block<0||sceKernelGetMemBlockBase(block,(void**)&buffers[i])<0)Com_Error(1,"CDRAM");
 }
 memset(panel19,0,sizeof panel19);display(0);
}
#include "play16.h"
static int loadProgress13;
void loading13(int percent){
 if(percent!=3 && (!loadProgress13 || percent<=loadProgress13))return;
 loadProgress13=percent;
 magazine19(percent);
 if(gpu){
  titleSurface17();
  gpuOverlay(1,0);vglSwapBuffers(GL_FALSE);
 }else display(0);
 memset(panel19,0,sizeof panel19);
 if(percent>=100)loadProgress13=0;
}
static float stick(int a){
 float v=a-127.5f;return fabsf(v)<22?0:copysignf((fabsf(v)-22)/105.5f,v);
}
#include "profile.h"
static void runVita(void){
 sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG);
 sceTouchSetSamplingState(SCE_TOUCH_PORT_BACK,SCE_TOUCH_SAMPLING_STATE_START);
 SceTouchPanelInfo panel15={0};int held15=0;
 int front15=sceTouchSetSamplingState(SCE_TOUCH_PORT_FRONT,SCE_TOUCH_SAMPLING_STATE_START)>=0;
 if(sceTouchGetPanelInfo(SCE_TOUCH_PORT_FRONT,&panel15)<0||panel15.maxDispX<=panel15.minDispX||panel15.maxDispY<=panel15.minDispY)
  panel15=(SceTouchPanelInfo){.maxDispX=1919,.maxDispY=1087};
 int panelW15=panel15.maxDispX-panel15.minDispX+1,panelH15=panel15.maxDispY-panel15.minDispY+1;
 Com_Printf("FRONT15 enabled=%d panel=%dx%d\n",front15,panelW15,panelH15);
 sceMotionStartSampling();
 int thread=sceKernelCreateThread("OMAudio",audioLoop,0x10000100,0x10000,0,0,NULL);
 if(thread>=0)sceKernelStartThread(thread,0,NULL);
 if(gpu){vglSetDisplayCallback(display038);playIntro16();readResolution();}
 Nav16 nav={0};
 FrameClock clock12={0};
 unsigned last=sceKernelGetProcessTimeLow(),mark=last,prev=SCE_CTRL_START|SCE_CTRL_CROSS;
 unsigned blocked17=0;int crouch13=0;
 int fps=0,frames=0,show=1,foot=0,drawn=0;float dist=0;
 for(;;){
 levelVolume=volume;pause18=page!=PLAY;
 frame35=(Trace35){0};unsigned logicStart35=logicUs;
 unsigned now=sceKernelGetProcessTimeLow();unsigned delta=now-last;last=now;
 if(page!=PLAY)clock12=(FrameClock){0};
 int ms=stepClock(&clock12,delta);
 if(page!=PLAY){mark=now;frames=0;}else if(now-mark>=1000000){fps=bound((frames*1000000u+(now-mark)/2)/(now-mark),99);frames=0;mark=now;}
 SceCtrlData pad={0};if(sceCtrlPeekBufferPositive(0,&pad,1)<=0){sceDisplayWaitVblankStart();continue;}
 unsigned b=pad.buttons,hit=b&~prev;prev=b;
 if(page==PLAY)nav=(Nav16){0};
 else{
  int dir=navTimed035(&nav,pad.lx,pad.ly,b&SCE_CTRL_UP?-1:b&SCE_CTRL_DOWN?1:b&SCE_CTRL_LEFT?-2:b&SCE_CTRL_RIGHT?2:0,now,page==HOME||page==PAUSE);
  hit&=~(SCE_CTRL_UP|SCE_CTRL_DOWN|SCE_CTRL_LEFT|SCE_CTRL_RIGHT);
  if(dir)hit|=dir==-1?SCE_CTRL_UP:dir==1?SCE_CTRL_DOWN:dir==-2?SCE_CTRL_LEFT:SCE_CTRL_RIGHT;
 }
 SceTouchData ft15={0};int cycle15=0;
 if(front15&&sceTouchPeek(SCE_TOUCH_PORT_FRONT,&ft15,1)>0)
  cycle15=touchItem15(&held15,ft15.reportNum,ft15.report[0].x-panel15.minDispX,ft15.report[0].y-panel15.minDispY,
   panelW15,panelH15,page==PLAY&&gpu&&scene.hp>0&&!scene.remote&&!cinematicActive()&&!mission15);
 if(!hit&&(page==HOME||page==PAUSE)&&spin16!=(int)(now/85000%128)){spin16=now/85000%128;drawn=0;}
 if(page!=PLAY&&!hit&&drawn){sceDisplayWaitVblankStart();continue;}
 int wasPlaying=page==PLAY;
 if(hit&SCE_CTRL_START){
 if(page==PLAY)enter(arena18?BOARD018:PAUSE,0);else action(BACK);
 playSound(0,1);
 }else if(page!=PLAY){
 unsigned keys[]={SCE_CTRL_UP,SCE_CTRL_DOWN,SCE_CTRL_LEFT,SCE_CTRL_RIGHT,SCE_CTRL_CROSS,SCE_CTRL_CIRCLE,SCE_CTRL_SQUARE};
 for(int i=0;i<7;i++)if(hit&keys[i]){action(i);playSound(0,1);break;}
 if(page<0)break;
 }else if(!arena18&&*scene.path&&!fight.hp&&(hit&SCE_CTRL_CROSS)){
  // Reuse the menu load transition. Do not feed the dead player's input
  // or elapsed time into the restored scene, or skip its opening camera.
  blocked17=b;cutAudio13=1;ms=0;wasPlaying=0;crouch13=0;
  retryCampaign043();
 }else{
 int cinema17=cinematicActive();
 blocked17&=b;
 // A respawn press must not remain a held trigger after the spawn.
 int respawn018=arena18&&!fight.hp&&(hit&SCE_CTRL_CROSS);
 if(respawn018)blocked17|=b;
 SceTouchData td={0};if(rear)sceTouchPeek(SCE_TOUCH_PORT_BACK,&td,1);
 Play17 input=play17(pad17(b&~blocked17),pad17(hit&~blocked17),scene.gun,cycle15,td.reportNum);
 if(arena18&&!fight.hp){
  respawn018|=!!(pad17(hit&~blocked17)&(1u<<FIRE17));
  blocked17|=b;
  input=(Play17){.fps=input.fps};
 }
 if(cinema17){
  blocked17|=b;
  input=(Play17){.use=!!(hit&SCE_CTRL_SQUARE),.fps=input.fps&&!(hit&(SCE_CTRL_CROSS|SCE_CTRL_SQUARE))};
 }
 if(input.fps)show=!show;
 aiming=input.aim;
 float speed=(.145f+aimAmount21*((inv.weapon==SIG?.025f:.055f)-.145f))*(.4f+.12f*sensitivity);
 float lookMs038=clock12.look*.001f;
 sample038(clock12.look,ms);
 yaw-=stick(pad.rx)*speed*lookMs038;pitch+=stick(pad.ry)*speed*lookMs038*(reverseY?-1:1);
 SceMotionState m;if(gyro&&sceMotionGetState(&m)>=0){yaw+=m.angularVelocity.y*lookMs038*.01f*gyroGain;pitch-=m.angularVelocity.x*lookMs038*.01f*gyroGain;}
 pitch=fminf(85,fmaxf(-85,pitch));yaw=fmodf(yaw,360);
 if(scene.remote||fight.hp<=0||cinema17)crouch13=0;
 else if(input.crouch)crouch13=!crouch13;
 int weapon=input.weapon;
 if((hit&SCE_CTRL_CROSS)&&cinema17){
  cutAudio13=1;skipCinema();visualKick=0;poseEpoch++;ms=0;
  clock12=(FrameClock){0};last=mark=sceKernelGetProcessTimeLow();frames=0;
 }else advance(ms,yaw,pitch,-stick(pad.ly)*300,stick(pad.lx)*300,input.jump?300:crouch13?-300:0,
 respawn018?1:input.attack,input.use,weapon);
 if(strcmp(MAP,scene.path)){poseEpoch++;crouch13=0;remaining=quotas[active[0]];}
 syncScene(ms,weapon==1);
 if(matchOver018())enter(RESULT018,0);
 else if(mission15==6){mission15=0;scene.path[0]=0;root16=parent=HOME;enter(GAME16,1);cutAudio13=1;}
 else if(mission15){enter(BRIEF15,0);cutAudio13=1;}
 if(!scene.remote&&scene.ground){dist+=hypotf(scene.velocity[0],scene.velocity[1])*ms*.000125f;
 if(dist>90){playSound(1+foot,.55f);foot^=1;dist=0;}}
 }
 if(page==PLAY&&!*scene.path){newCampaign044();startMission("tsr1",active[2]);}
 if(page==PLAY&&!wasPlaying){blocked17=b;syncScene(0,0);clock12=(FrameClock){0};last=sceKernelGetProcessTimeLow();}
 if(page==PLAY&&loadProgress13){crouch13=0;if(primeIntro20())syncScene(0,0);loading13(100);last=mark=sceKernelGetProcessTimeLow();clock12=(FrameClock){0};frames=0;}
 unsigned afterGame=sceKernelGetProcessTimeLow(),afterWorld=afterGame;
 if(root035.page && page!=HOME && page!=PAUSE)drop035();
 if(page!=PLAY){titleSurface17();}
 else if(gpu){beginPost();gpuWorld();afterWorld=sceKernelGetProcessTimeLow();actors();step013(6);endPost();step013(8);screenFX16();step013(9);if(!scene.remote)combatHUD();step013(10);captionDraw16();step013(7);render013.stage[7]+=render013.stage[8]+render013.stage[9]+render013.stage[10];}else {render();memset(panel19,0,sizeof panel19);}
 unsigned afterActors=sceKernelGetProcessTimeLow();
 if(gpu&&(page==HOME||page==PAUSE))drawRoot035();
 else {if(page!=PLAY)menu();frameOverlay(show,fps);}
 unsigned swapped42=sceKernelGetProcessTimeLow();
 if(gpu)vglSwapBuffers(GL_FALSE);else display(page==PLAY);drawn=1;if(page==PLAY)frames++;
 frame35.logic=logicUs-logicStart35;
 profileFrame(now,afterGame,afterWorld,afterActors,swapped42);
 if(frames==1&&fps==0)Com_Printf("Frame displayed %s %d draws %d tris\n",gpu?"vitaGL":"CPU",gpuDraws,gpuTris);
 }
 stopAudio=1;if(thread>=0)sceKernelWaitThreadEnd(thread,NULL,NULL);
 if(front15)sceTouchSetSamplingState(SCE_TOUCH_PORT_FRONT,SCE_TOUCH_SAMPLING_STATE_STOP);
 sceMotionStopSampling();sceTouchSetSamplingState(SCE_TOUCH_PORT_BACK,SCE_TOUCH_SAMPLING_STATE_STOP);
}
#endif
