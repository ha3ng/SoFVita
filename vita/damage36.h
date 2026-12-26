// SPDX-License-Identifier: GPL-2.0-or-later
// One GPU image per damage variant. Unchanged surfaces stay batched by material.
extern const char*SV_Variant36(int);
extern int SV_Image36(int);
static GLuint variants36[500];
static void loadDamage36(void){
 int count=0;
 for(int i=1;i<500;i++){
  const char*name=SV_Variant36(i);
  if(variants36[i])glDeleteTextures(1,&variants36[i]);
  variants36[i]=0;
  if(!name||strstr(name,".."))continue;
  char path[96];snprintf(path,sizeof path,"textures/%s.m32",name);
  void*data=NULL;int size=FS_LoadFile(path,&data);
  if(size>=896){
   int*p=data,w=p[129],h=p[145],off=p[161];
   if(w>0&&w<=2048&&h>0&&h<=2048&&off>=896&&off<=size-w*h*4){
    variants36[i]=upload(w,h,(byte*)data+off,1);
    count++;
   }
  }
  if(!variants36[i])Com_Printf("Missing damaged image %s\n",path);
  free(data);
 }
 Com_Printf("DAMAGE36 loaded=%d\n",count);
}
static GLuint damage36(int index){
 int id=SV_Image36(index);
 return (unsigned)id<500?variants36[id]:0;
}
static GLuint faceTex36(Batch*b,int frame,int index){
 GLuint damaged=damage36(index);
 return damaged?damaged:frameTex31(b,frame);
}
