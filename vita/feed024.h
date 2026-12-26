// SPDX-License-Identifier: GPL-2.0-or-later
// Small outlined names. Rebuild only when a new obituary arrives.
static void drawFeed024(void){
 static GLuint texture;
 static unsigned revision;
 if(!arena18||!feed024.count)return;
 enum { TW=512, ROW=32, TH=ROW*FEED_LINES024 };
 if(!texture||revision!=feed024.revision){
  uint32_t *pixels=panel19;
  memset(pixels,0,TW*TH*sizeof *pixels);
  for(int row=0;row<feed024.count;row++){
   const char *p=feed024.line[row];int x=3;
   while(*p){
    const Letter16*g=glyph16(&p,1);
    for(int j=5;j<35;j++)for(int i=0;i<36&&x+i<TW-1;i++){
     unsigned a=ink19(g,i,j);
     if(a<35)continue;
     uint32_t *d=pixels+(row*ROW+j-4)*TW+x+i;
     for(int dy=-1;dy<=1;dy++)for(int dx=-1;dx<=1;dx++)
      if(!d[dy*TW+dx])d[dy*TW+dx]=0xff000000;
     *d=0xff000000|a*0x010101u;
    }
    x+=2*g->w;
   }
  }
  if(!texture)texture=upload(TW,TH,pixels,0);
  else{glBindTexture(GL_TEXTURE_2D,texture);glTexSubImage2D(GL_TEXTURE_2D,0,0,0,TW,TH,GL_RGBA,GL_UNSIGNED_BYTE,pixels);}
  revision=feed024.revision;
 }
 float bottom=(HUD_H15-TRAY_H15)*(float)H/HUD_H15-3;
 float top=bottom-feed024.count*12, v=feed024.count/(float)FEED_LINES024;
 float xy[]={9,top,0,201,top,0,9,bottom,0,201,bottom,0},uv[]={0,0,1,0,0,v,1,v};
 glBindTexture(GL_TEXTURE_2D,texture);glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
 glVertexPointer(3,GL_FLOAT,0,xy);glTexCoordPointer(2,GL_FLOAT,0,uv);glDrawArrays(GL_TRIANGLE_STRIP,0,4);
 glDisable(GL_BLEND);
}
