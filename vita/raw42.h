// SPDX-License-Identifier: GPL-2.0-or-later
// Keep immutable PAK bytes, not caller-owned FS_LoadFile allocations.
static struct {const char *name;void *data;int size,next;} raw42[96];
static unsigned char bucket42[256];
static unsigned count42,bytes42,epoch42;
static void reset42(void){
 for(unsigned i=0;i<count42;i++)free(raw42[i].data);
 memset(bucket42,0,sizeof bucket42);count42=bytes42=0;epoch42=generation15;
}
static int from42(unsigned key,const char *name,void **buf){
 if(epoch42!=generation15||!count42)return 0;
 for(int i=bucket42[key&255]-1;i>=0;i=raw42[i].next)if(!strcasecmp(raw42[i].name,name)){
  int n=raw42[i].size;
  *buf=malloc(n+1);if(!*buf)return 0;
  memcpy(*buf,raw42[i].data,n+1);
  return n;
 }
 return 0;
}
