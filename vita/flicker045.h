// SPDX-License-Identifier: GPL-2.0-or-later
// Avoid rewriting an in-flight atlas for each tick of the stock candle style.
// Refresh independent switches only when a variant is next used.
static GLuint variants045[4];
static const int brightness045[]={12,13,14,16};
static byte used045[256];
static int cached045,swaps045,uploads045,patches045,stored045[4][256];
static void discard045(void){
 for(int i=0;i<4;i++){
  if(variants045[i]&&variants045[i]!=lightTex)glDeleteTextures(1,variants045+i);
  variants045[i]=0;
 }
 cached045=0;
}
static void prime045(unsigned *atlas,int height){
 swaps045=uploads045=patches045=0;
 if(height>512||!nstyles32)return;
 memset(used045,0,sizeof used045);
 int changing=0;
 for(int i=0;i<nstyles32;i++){
  dface46_t*f=(dface46_t*)PTR(6)+styled32[i];
  for(int k=0;k<4&&f->styles[k]!=255;k++){
   used045[f->styles[k]]=1;changing+=f->styles[k]==1;
  }
 }
 if(changing<32)return;
 int orig=levels32[1];
 for(int i=0;i<4;i++)if(brightness045[i]==orig)variants045[i]=lightTex;
 for(int i=0;i<4;i++){
  memcpy(stored045[i],levels32,sizeof levels32);stored045[i][1]=brightness045[i];
  if(variants045[i])continue;
  levels32[1]=brightness045[i];
  for(int j=0;j<nstyles32;j++){
   int id=styled32[j];dface46_t*f=(dface46_t*)PTR(6)+id;
   lightRect32(f,atlas+faces[id].y31*ATLAS+faces[id].x31,ATLAS);
  }
  variants045[i]=upload(ATLAS,height,atlas,0);
  if(!variants045[i]||glGetError()!=GL_NO_ERROR){discard045();levels32[1]=orig;return;}
 }
 levels32[1]=orig;
 for(int i=0;i<4;i++)if(variants045[i]==lightTex)cached045=1;
 if(!cached045){discard045();return;}
 Com_Printf("LIGHT045 cached=4 surfaces=%d height=%d\n",changing,height);
}
static int select045(byte*changed){
 if(!cached045)return 0;
 for(int i=0;i<4;i++)if(levels32[1]==brightness045[i]){
  int changedTexture=lightTex!=variants045[i];
  if(changedTexture){lightTex=variants045[i];swaps045++;}
  int patch=0;
  for(int j=0;j<255;j++)if(used045[j]&&stored045[i][j]!=levels32[j])patch=1;
  if(patch){
   // The four switch-controlled surfaces in the snowy cutscene change
   // independently of style 1. Don't invalidate all 97 flickering faces.
   static unsigned rect[257*257];
   glActiveTexture(GL_TEXTURE0);glBindTexture(GL_TEXTURE_2D,lightTex);
   for(int j=0;j<nstyles32;j++){
    int id=styled32[j];dface46_t*f=(dface46_t*)PTR(6)+id;
    for(int k=0;k<4&&f->styles[k]!=255;k++){
     int style=f->styles[k];if(stored045[i][style]==levels32[style])continue;
     lightRect32(f,rect,f->lm_width+2);
     glTexSubImage2D(GL_TEXTURE_2D,0,faces[id].x31,faces[id].y31,f->lm_width+2,f->lm_height+2,GL_RGBA,GL_UNSIGNED_BYTE,rect);
     patches045++;break;
    }
   }
   memcpy(stored045[i],levels32,sizeof levels32);
  }
  if(patch||changedTexture)revision32++;
  return 1;
 }
 // strip32 still contains the initial state. Rebuild all animated rectangles.
 discard045();memset(changed,1,255);return 0;
}
