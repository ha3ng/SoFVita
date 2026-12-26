#ifdef GLTEST
#include <assert.h>
void testStrings011(void){
 char buf[128],tiny[3];int lang=language16;
 for(size_t k=1;k<sizeof kosp/sizeof *kosp;k++)assert(strcasecmp(kosp[k-1].key,kosp[k].key)<0);
 package16("tut");language16=0;
 for(int i=0;i<256;i++)if(!strcasecmp(pack16[i].ref,"TUT")){
  assert(strstr(string16(i*256+20),"왼쪽 아래")&&strstr(string16(i*256+36),"△"));
  Com_Printf("TUTORIAL012 OK\n");
 }
 for(int l=0;l<5;l++){
  language16=l;
  local_SP_Print(NULL,0x604,7);
  assert(strstr(captionText011,"7")&&!strchr(captionText011,'$'));
  unsigned before=captionSeq011;
  local_SP_Print(NULL,0x604,3);
  assert(before!=captionSeq011&&strstr(captionText011,"3"));
  local_SP_Print(NULL,0x60b,21);
  assert(strstr(captionText011,"21"));
  assert(local_SP_SPrint(buf,sizeof buf,0x30e,43,"SPAS")>0&&strstr(buf,"43")&&strstr(buf,"SPAS"));
  local_SP_Print(NULL,0x30d,"Grenade");
  if(!l)assert(strstr(captionText011,"수류탄"));
  assert(local_SP_SPrint(tiny,sizeof tiny,0x604,99)==2&&!tiny[2]);
  before=captionSeq011;
  voice27("cin/sud3/c49d8.adp",1,123,0,.2f,2);
  tickLines27(199);assert(before==captionSeq011);
  tickLines27(1);assert(before!=captionSeq011&&captionId16==108*256+26&&captionLife16>0);
  if(!l)assert(strstr(captionText011,"4분"));
  Com_Printf("PASS011 lang=%d %s %s\n",l,buf,captionText011);
 }
 language16=lang;
}
#endif
