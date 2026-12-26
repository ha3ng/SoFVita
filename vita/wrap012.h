// UTF-8 byte offsets. Keep a full word together when it fits on the next line.
typedef struct {int start[65],end[64],count,small,duration,page;} Layout012;
static void layout012(Layout012*l,const char*s,int small){
 const char*p=s;
 l->count=0;l->small=small;
 while(*p&&l->count<64){
  const char*start=p,*space=NULL;int w=0;
  while(*p&&*p!='\n'){
   const char*before=p;if(*p==' ')space=p;
   w+=glyph16(&p,small)->w;
   if(w>426&&before>start){p=space&&space>start?space:before;break;}
  }
  l->start[l->count]=start-s;l->end[l->count++]=p-s;
  while(*p==' '||*p=='\n'||*p=='\r')p++;
 }
 l->start[l->count]=p-s;
 if(l->count>3&&!small)layout012(l,s,1);
}
