// SPDX-License-Identifier: GPL-2.0-or-later
#include <stdarg.h>
char notice27[512];
int life27,seqNotice27;
static void noticeText27(const char*s){
 if(!s||!*s||skipping||sv.state!=ss_game)return;
 int n=0;
 for(;*s&&n<507;s++){
  unsigned c=(unsigned char)*s;
  if(c=='\r')continue;
  if(c<32&&c!='\n')c=' ';
  if(c>=128){notice27[n++]=192|(c>>6);c=128|(c&63);}
  notice27[n++]=c;
 }
 while(n&&(notice27[n-1]=='\n'||notice27[n-1]==' '))n--;
 notice27[n]=0;seqNotice27++;life27=n?3200:0;
}
#define NOTICE27() do {char buf[512];va_list ap;va_start(ap,fmt);vsnprintf(buf,sizeof buf,fmt,ap);va_end(ap);noticeText27(buf);}while(0)
