// Single-player SP argument layouts, verified against strip/singleplr and strip/items.
// Read only the declared arguments. PAK text never becomes a printf format.
#include <stdarg.h>
extern const char *itemName011(const char*);
static int format011(char *out,int cap,int id,va_list args){
 if(!out||cap<1)return 0;
 const char *s=string16(id),*layout=id==0x604||id==0x60b?"d":id==0x30d?"s":id==0x30e?"ds":"";
 int n=0;
 while(*s&&n<cap-1){
  if(*s!='%'){out[n++]=*s++;continue;}
  if(s[1]=='%'){out[n++]='%';s+=2;continue;}
  if(!*layout||s[1]!=*layout){out[0]=0;return 0;}
  char number[32];const char*value;
  if(*layout=='d'){snprintf(number,sizeof number,"%d",va_arg(args,int));value=number;}
  else value=itemName011(va_arg(args,const char*));
  if(value)while(*value&&n<cap-1)out[n++]=*value++;
  layout++;s+=2;
 }
 out[n]=0;
 return n;
}
char captionText011[1024];
unsigned captionSeq011;
