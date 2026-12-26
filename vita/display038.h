// Called on the vitaGL display queue thread just before SetFrameBuf.
// Keep IO on the main thread and never wait on the GPU here.
#include <stdatomic.h>
static atomic_uint queued038,missed038;
static unsigned lookMin038,lookMax038,minMs038,maxMs038,first038,missBase038;
static void display038(void *buffer){
 (void)buffer;
 static unsigned last;
 unsigned v=(unsigned)sceDisplayGetVcount();
 if(last && v-last>1)atomic_fetch_add_explicit(&missed038,v-last-1,memory_order_relaxed);
 last=v;atomic_fetch_add_explicit(&queued038,1,memory_order_relaxed);
}
static void reset038(void){
 first038=atomic_load_explicit(&queued038,memory_order_relaxed);
 missBase038=atomic_load_explicit(&missed038,memory_order_relaxed);
 lookMin038=minMs038=100000;lookMax038=maxMs038=0;
}
static void sample038(unsigned us,unsigned ms){
 if(us<lookMin038)lookMin038=us;
 if(us>lookMax038)lookMax038=us;
 if(ms<minMs038)minMs038=ms;
 if(ms>maxMs038)maxMs038=ms;
}
static void report038(void){
 unsigned count=atomic_load_explicit(&queued038,memory_order_relaxed)-first038;
 unsigned gaps=atomic_load_explicit(&missed038,memory_order_relaxed)-missBase038;
 Com_Printf("DISPLAY038 queued=%u vblank_gaps=%u look_us=%u..%u sim_ms=%u..%u\n",count,gaps,lookMin038,lookMax038,minMs038,maxMs038);
}
