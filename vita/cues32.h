// SPDX-License-Identifier: GPL-2.0-or-later
// Inspect only zero-terminated asset names in script bytes already read by the VM.
static unsigned cueGen32;
static int cueCount32;
static char cues32[192][96];
static void cuesFrom32(const unsigned char*data,int n){
 if(cueGen32!=generation15){cueGen32=generation15;cueCount32=0;}
 for(int j=0;j<n&&cueCount32<192;){
  int b=j;
  while(j<n&&((data[j]>='a'&&data[j]<='z')||(data[j]>='A'&&data[j]<='Z')||
   (data[j]>='0'&&data[j]<='9')||strchr("_./-\\",data[j])&&data[j]))j++;
  int len=j-b;
  // A script literal followed by HandleUnloadSound is not a playback request.
  if(j+1<n&&b>=2&&data[b-2]==0x11&&data[b-1]==4&&!data[j]&&data[j+1]==0x2c){j++;continue;}
  if(j<n&&!data[j]&&len>5&&len<88){
   const char*s=(const char*)data+b;
   if(!strcasecmp(s+len-4,".wav")||!strcasecmp(s+len-4,".adp")){
    char*dst=cues32[cueCount32];snprintf(dst,96,"sound/%s",s);
    for(char*p=dst;*p;p++)if(*p=='\\')*p='/';
    int k=0;while(k<cueCount32&&strcasecmp(dst,cues32[k]))k++;
    if(k==cueCount32)cueCount32++;
   }
  }
  j++;
 }
}
