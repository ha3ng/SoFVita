// SPDX-License-Identifier: GPL-2.0-or-later
// SoF pics/sky face order and axes from openMERC gl3_warp.c.
extern const char *skyName31(void);
static GLuint skies31[6];
static int skyVisible31;
static void initSky31(void){
 static char key[72];const char*name=skyName31();
 if(!strcasecmp(key,name))return;
 for(int i=0;i<6;i++)if(skies31[i]){
  for(int j=i+1;j<6;j++)if(skies31[j]==skies31[i])skies31[j]=0;
  glDeleteTextures(1,&skies31[i]);skies31[i]=0;
 }
 snprintf(key,sizeof key,"%.70s",name);
 if(!*name||strstr(name,"..")||strchr(name,'/'))return;
 char path[160];snprintf(path,sizeof path,"pics/sky/%s.txt",key);
 void*raw=NULL;int n=FS_LoadFile(path,&raw);
 if(n<=0||n>=2048){free(raw);return;}
 char buf[2048];memcpy(buf,raw,n);buf[n]=0;free(raw);
 char*save=NULL,*token=strtok_r(buf," \t\r\n",&save),*names[6];
 for(int i=0;i<6&&token;i++,token=strtok_r(NULL," \t\r\n",&save)){
  names[i]=token;
  if(strncasecmp(token,"textures/",9)||strstr(token,".."))continue;
  for(int j=0;j<i;j++)if(!strcasecmp(token,names[j]))skies31[i]=skies31[j];
  if(skies31[i])continue;
  snprintf(path,sizeof path,"%.140s.m32",token);
  raw=NULL;n=FS_LoadFile(path,&raw);
  if(n>=900){
   int*h=raw,w=h[129],ht=h[145],off=h[161];
   if(w>0&&ht>0&&w<=512&&ht<=512&&off>=768&&off<=n-4*w*ht)
    skies31[i]=upload(w,ht,(byte*)raw+off,0);
  }
  free(raw);
 }
 Com_Printf("SKY31 %s %d%d%d%d%d%d\n",key,!!skies31[0],!!skies31[1],!!skies31[2],!!skies31[3],!!skies31[4],!!skies31[5]);
}
static void sky31(void){
 if(!skyVisible31)return;
 static const int axes[6][3]={{3,-1,2},{-3,1,2},{1,3,2},{-1,-3,2},{-2,-1,3},{2,-1,-3}};
 static const int order[6]={0,2,1,3,4,5};
 glDepthMask(GL_FALSE);glDisable(GL_DEPTH_TEST);glDisable(GL_BLEND);
 glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_REPLACE);
 for(int i=0;i<6;i++){
  GLuint tex=skies31[order[i]];if(!tex)continue;
  float mesh[4*4*6][5];int count=0;
  for(int y=0;y<4;y++)for(int x=0;x<4;x++)for(int z=0;z<6;z++){
   int j=(int[]){0,1,2,2,1,3}[z];float*v=mesh[count++];
   float a[]={.5f*(x+(j&1))-1,.5f*(y+(j>>1))-1,1};
   for(int k=0;k<3;k++){int d=axes[i][k];v[k]=eye[k]+(d<0?-1024:1024)*a[abs(d)-1];}
   v[3]=.5f+.499f*a[0];v[4]=.5f-.499f*a[1];
  }
  glBindTexture(GL_TEXTURE_2D,tex);glVertexPointer(3,GL_FLOAT,20,mesh);glTexCoordPointer(2,GL_FLOAT,20,mesh[0]+3);
  glDrawArrays(GL_TRIANGLES,0,count);
 }
 glEnable(GL_DEPTH_TEST);glDepthMask(GL_TRUE);
}
