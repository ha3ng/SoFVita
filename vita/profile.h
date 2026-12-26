// SPDX-License-Identifier: GPL-2.0-or-later
// Measure CPU submission and presentation separately. No forced GPU waits.
extern unsigned logicTicks,logicUs,logicMax,thinkUs,snapUs,worldQueries,worldHits;
extern unsigned over12_034,over16_034,over25_034;
#include "display038.h"
#include "logic039.h"
#include "detail042.h"
extern unsigned rays041[5];
static void resetPerf(void){
 memset(rays041,0,sizeof rays041);
 reset038();reset042();
 hits040=miss040=inkUs040=uploadUs040=0;
 memset(sums039,0,sizeof sums039);memset(peak039,0,sizeof peak039);
 over12_034=over16_034=over25_034=0;
 readCount15=readTime15=readMax15=0;
 logicTicks=logicUs=logicMax=thinkUs=snapUs=worldQueries=worldHits=0;
}
static void profileFrame(unsigned begin,unsigned game,unsigned world,unsigned actorsEnd,unsigned beforeSwap){
 static unsigned start,nsamples,total[4],peak[4],calls,records;
 static unsigned previousReport,gap43,report43;
 static unsigned slow,miss,worst,at[4],last,hud42,swap42;
 static Trace35 hitch,voice;
 static Render013 peak013;
 static int cine41,xyz41[3],time41;
 static unsigned voiceWorst,requests,uncached,slowVoice;
 unsigned end=sceKernelGetProcessTimeLow(),span=end-last,between=begin-last,previous=previousReport;last=end;previousReport=0;
 if(page!=PLAY||!gpu||!start||end-start>5000000u){
  voiceWorst=requests=uncached=slowVoice=0;slow=miss=worst=0;resetPerf();start=end;nsamples=calls=0;memset(total,0,sizeof total);memset(peak,0,sizeof peak);return;
 }
 unsigned dt[]={game-begin,world-game,actorsEnd-world,end-actorsEnd};
 if(span>25000)slow++;
 if(span>40000)miss++;
 if(frame35.voices){
  requests+=frame35.voices;uncached+=frame35.miss;slowVoice+=span>25000;
  if(span>voiceWorst){voiceWorst=span;voice=frame35;}
 }
 if(dt[2]>peak[2]){peak013=render013;peak013.brushes=(unsigned)c_brush_traces-render013.brushes;}
 if(span>worst){
  gap43=between;report43=previous;
  cine41=scene.remote;time41=(int)(gameTime*1000);
  for(int i=0;i<3;i++)xyz41[i]=(int)eye[i];
  hud42=beforeSwap-actorsEnd;swap42=end-beforeSwap;
  hitch=frame35;worst=span;memcpy(at,dt,sizeof at);}
 for(int i=0;i<4;i++){total[i]+=dt[i];if(peak[i]<dt[i])peak[i]=dt[i];}
 calls+=gpuDraws+surfaces;nsamples++;
 if(end-start<2000000u||records>=300)return;
 report038();report042();
 Com_Printf("RAY041 count=%u cached_tri=%u fresh_tri=%u total_us=%u max_us=%u\n",rays041[0],rays041[1],rays041[2],rays041[3],rays041[4]);
 Com_Printf("MODEL041 id=%d total_us=%u build_us=%u draw_us=%u shadow_us=%u skins=%u\n",peak013.id,peak013.peak,peak013.mesh041,peak013.submit041,peak013.shadow041,peak013.uploads041);
 Com_Printf("CAP040 reused=%u built=%u ink_max_us=%u upload_max_us=%u\n",hits040,miss040,inkUs040,uploadUs040);
 if(logicTicks){print039("STAGE039",sums039,logicTicks,logicUs);print039("SLOW039",peak039,1,logicMax);}
 Com_Printf("TICK xyz=%d,%d,%d count=%u avg_us=%u max_us=%u think_us=%u snapshot_us=%u world_cache=%u/%u post=%d\n",
 (int)eye[0],(int)eye[1],(int)eye[2],logicTicks,logicUs/(logicTicks?logicTicks:1),logicMax,thinkUs/nsamples,snapUs/nsamples,worldHits,worldQueries,postEnabled);
 Com_Printf("LOGIC034 over12ms=%u over16666us=%u over25ms=%u\n",over12_034,over16_034,over25_034);
 extern unsigned checks44,rests44,wakes44;
 Com_Printf("REST44 checks=%u rests=%u wakes=%u\n",checks44,rests44,wakes44);
 extern unsigned idleFar036,idleHidden036,near036;
 Com_Printf("IDLE040 far=%u reserved=%u near=%u\n",idleFar036,idleHidden036,near036);
 idleFar036=idleHidden036=near036=0;
 extern unsigned frozenHits037,frozenMiss037,frozenVerts037;
 Com_Printf("MESH037 hits=%u miss=%u verts=%u\n",frozenHits037,frozenMiss037,frozenVerts037);
 frozenHits037=frozenMiss037=frozenVerts037=0;
 checks44=rests44=wakes44=0;
 Com_Printf("SKIN15 count=%d bytes=%u reads=%u us=%u max_us=%u\n",skinCount,skinBytes15,readCount15,readTime15,readMax15);
 resetPerf();
 Com_Printf("PERF map=%s width=%d cine=%d fps=%u calls=%u avg_us game=%u world=%u actors=%u present=%u peak_us %u %u %u %u\n",
 MAP,fastMode?720:960,scene.remote,(nsamples*1000000u+(end-start)/2)/(end-start),calls/nsamples,
 total[0]/nsamples,total[1]/nsamples,total[2]/nsamples,total[3]/nsamples,peak[0],peak[1],peak[2],peak[3]);
 if(volumeCount048||nglass23)Com_Printf("WORLD048 volumes=%d faces=%d fog_tris=%d overflow=%d alpha=%d\n",volumeCount048,queued048,drawn048,fogOverflow048,nglass23);
 if(cached045||trn.built)Com_Printf("WORLD045 swaps=%d strip_uploads=%d switch_rects=%d terrain=%d\n",swaps045,uploads045,patches045,trn.built);
 Com_Printf("PACE over25ms=%u over40ms=%u worst_us=%u stages_us=%u,%u,%u,%u props=%u\n",slow,miss,worst,at[0],at[1],at[2],at[3],serial14);
 unsigned counters013[4];stats013(counters013);
 if(peak[2]>16000){
  unsigned *s=peak013.stage;
  Com_Printf("RENDER013 peak_us=%u live=%u models=%u build=%u count=%u slowest=%d/%u layers=%u pose=%u hits=%u debris=%u eft=%u gun=%u overlay=%u brushes=%u\n",
   peak[2],s[0],peak013.model,peak013.build,peak013.count,peak013.id,peak013.peak,s[1],s[2],s[3],s[4],s[5],s[6],s[7],peak013.brushes);
  Com_Printf("UI029 post=%u fx=%u hud=%u caption=%u\n",s[8],s[9],s[10],s[7]-s[8]-s[9]-s[10]);
  Com_Printf("CACHE013 pose_hit=%u miss=%u lists=%u reused=%u\n",counters013[0],counters013[1],counters013[2],counters013[3]);
 }
 if(worst>25000)Com_Printf("PRESENT42 hud_us=%u swap_us=%u\n",hud42,swap42);
 if(worst>25000&&cine41)Com_Printf("CINE41 time_ms=%d xyz=%d,%d,%d frame_us=%u game=%u world=%u actors=%u present=%u\n",
 time41,xyz41[0],xyz41[1],xyz41[2],worst,at[0],at[1],at[2],at[3]);
 if(worst>25000)Com_Printf("HITCH35 frame_us=%u logic_us=%u ghoul_us=%u sound_us=%u fx_us=%u other_us=%u longest_us=%u file=%s\n",
 worst,hitch.logic,hitch.io[0],hitch.io[1],hitch.io[2],hitch.io[3],hitch.longest,hitch.longest?hitch.path:"-");
 if(requests)Com_Printf("VOICE35 requests=%u miss=%u over25=%u worst_us=%u dispatch_us=%u logic_us=%u ghoul_us=%u sound_us=%u\n",
 requests,uncached,slowVoice,voiceWorst,voice.voiceUs,voice.logic,voice.io[0],voice.io[1]);
 voiceWorst=requests=uncached=slowVoice=0;
 Com_Printf("GAP43 before_us=%u previous_report_us=%u writer_peak_us=%u dropped=%u worker=%d\n",
 gap43,report43,atomic_exchange(&peakWrite43,0),atomic_load(&drops43),worker43>=0);
 slow=miss=worst=0;previousReport=sceKernelGetProcessTimeLow()-end;
 records++;start=end;nsamples=calls=0;memset(total,0,sizeof total);memset(peak,0,sizeof peak);
}
