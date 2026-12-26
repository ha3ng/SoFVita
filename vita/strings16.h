// SPDX-License-Identifier: GPL-2.0-or-later
#include "../src/merc/engine/src/common/ko_game.inc"
// English on first launch. A saved selection (including Korean, 0) overrides it.
int language16=1;
int captionLife16,captionId16;
static struct {char ref[64];char*raw;char*lines[256];} pack16[256];
void package16(const char*name){
 if(!name||strstr(name,".."))return;
 char path[108];snprintf(path,sizeof path,"strip/%.80s.sp",name);
 void*raw=NULL;if(FS_LoadFile(path,&raw)<=0){free(raw);return;}
 char*id=strstr(raw,"ID "),*ref=strstr(raw,"REFERENCE ");if(!id||!ref){free(raw);return;}
 unsigned n=atoi(id+3);if(n>255||pack16[n].raw){free(raw);return;}
 pack16[n].raw=raw;sscanf(ref+10,"%63s",pack16[n].ref);
 char*p=raw;while((p=strstr(p,"INDEX "))){
  p+=6;unsigned k=atoi(p);if(k<256)pack16[n].lines[k]=p;
 }
}
const char*string16(int id){
 int n=(id>>8)&255,k=id&255;char*p=pack16[n].lines[k];if(!p)return "";
 if(!strcasecmp(pack16[n].ref,"TUT")){
  extern const char *tutorial017(int);
  const char *hint=tutorial017(k);if(hint)return hint;
 }
 if(!language16){
  char key[96];snprintf(key,sizeof key,"%s:%d",pack16[n].ref,k);
  int lo=0,hi=(int)(sizeof kosp/sizeof *kosp);
  while(lo<hi){
   int mid=(lo+hi)/2,cmp=strcasecmp(kosp[mid].key,key);
   if(!cmp)return kosp[mid].value;
   if(cmp<0)lo=mid+1;else hi=mid;
  }
 }
 const char*tag=((const char*[]){"TEXT_ENGLISH","TEXT_ENGLISH","TEXT_GERMAN","TEXT_FRENCH","TEXT_BRITISH"})[language16];
 char*end=strstr(p,"\n}");if(!end)return "";
 char*s=strstr(p,tag);if(!s||s>end)s=strstr(p,"TEXT_ENGLISH");
 if(!s||s>end||!(s=strchr(s,'"'))||s>end)return "";
 static char buf[8][1024];static unsigned cursor;char*out=buf[cursor++%8];int j=0;
 for(s++;s<end&&*s!='"'&&j<1020;s++){
  unsigned c=(unsigned char)*s;
  if(c=='\\'&&s+1<end&&(s[1]=='"'||s[1]=='\\'))c=(unsigned char)*++s;
  else if(c=='\\'&&s+1<end&&(s[1]=='n'||s[1]=='r')){s++;c=' ';}
  if(c>=128){out[j++]=192|(c>>6);out[j++]=128|(c&63);}
  else out[j++]=c;
 }
 out[j]=0;return out;
}
#include "fmt011.h"
Credit16 credit16[4];
static void display011(int id,const char*s){
 if(skipping||!id)return;
 if(!strncmp(s,"$P_CYAN",7))s+=7;
 else if(!strncmp(s,"$P_RED",6))s+=6;
 else if(!strncmp(s,"$P_YELLOW",9))s+=9;
 if(!*s)return;
 if(strstr(s,";console/")){
  Credit16 c={0};char key[48];
  if(sscanf(s,"%d;%d;%f;%f;%f;%d;%d;%d;console/%47[A-Za-z0-9_]",&c.x,&c.y,&c.duration,&c.in,&c.out,&c.r,&c.g,&c.b,key)==9){
   static unsigned cursor;
   snprintf(c.path,sizeof c.path,"pics/console/%s.m32",key);credit16[cursor++%4]=c;
  }return;
 }
 snprintf(captionText011,sizeof captionText011,"%s",s);
 size_t len=strlen(captionText011);
 while(len&&strchr(" \r\n",captionText011[len-1]))captionText011[--len]=0;
 captionSeq011++;
 captionId16=id;captionLife16=2800+(strlen(s)>137?3300:(int)strlen(s)*24);
#ifdef GLTEST
 Com_Printf("TEXT16 %d %s %s\n",id,pack16[(id>>8)&255].ref,s);
#endif
}
static void caption16(int id){display011(id,string16(id));}
// Delayed lines must not displace a currently playing line before their sound starts.
static struct {int id,ms,samples,channel;} lines27[16];
static void line27(int id,int samples){
 caption16(id);
 if(samples>0&&captionId16==id){
  captionLife16=samples/48+420;
  if(captionLife16<1400)captionLife16=1400;
 }
}
static void tickLines27(int ms){
 for(int i=0;i<16;i++)if(lines27[i].ms>0&&(lines27[i].ms-=ms)<=0)
  line27(lines27[i].id,lines27[i].samples);
}
void speech16(const char*name,int samples,int delay,int channel){
 if(channel)for(int i=0;i<16;i++)if(lines27[i].channel==channel)lines27[i].ms=0;
 // A playback request can have a captioned STRIP record even if decoding failed.
 if(!name||skipping)return;
 const char*part=strrchr(name,'/');if(!part)return;
 const char*s=part+1;int len=strcspn(s,".");
 if(!len||len>50||!strstr(s,"."))return;
 const char*map=!strcasecmp(sv.name,"tut1")?"tut":!strcasecmp(sv.name,"tsr2")?"tsr1":sv.name;
 for(int i=0;i<256;i++)if(*pack16[i].ref&&!strcasecmp(map,pack16[i].ref)){
  for(int j=0;j<256;j++)if(pack16[i].lines[j]){
   char*p=pack16[i].lines[j],*end=strstr(p,"\n}"),*ref=strstr(p,"REFERENCE ");
   if(!end||!ref||ref>end)continue;
   ref+=10;if(strncasecmp(ref,s,len)||ref[len]>32)continue;
   if(delay<=0)line27(i*256+j,samples);
   else for(int k=0;k<16;k++)if(lines27[k].ms<=0){
    lines27[k].id=i*256+j;lines27[k].samples=samples;
    lines27[k].ms=delay;lines27[k].channel=channel;break;
   }
   return;
  }
  break;
 }
}
