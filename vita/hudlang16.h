static void name16(int which,int sel,int x,int y){
 const char*en=which?weaponName15[sel]:itemName15[sel];
 if(language16==1||language16==4||!sel){text15(x,y,en,0xff00dc00);return;}
 int id=which?((int[]){0,0,2,1,6,5,4,8,3,7,10,11,9})[sel]+UI_B0:UI_FPAK15+sel-1;
 const char*s=menus16[language16][id];
 // Slots 1..12 are weapons, 13..20 are equipment. Row 21 exceeds 512 px.
 int row=(which?0:12)+sel,ox=(row%3)*160,oy=368+row/3*20;
 static int loaded[24];int w=width16(s,1);
 if(w>158){text15(x,y,en,0xff00dc00);return;}
 if(loaded[row]!=language16+1){
  uint32_t data[160*20]={0};int at=0;
  while(*s){const Letter16*g=glyph16(&s,1);
   for(int a=0;a<20;a++)for(int b=0;b<18&&b+at<160;b++)
    {
     unsigned alpha=0;
     for(int i=0;i<2;i++)for(int j=0;j<2;j++)alpha+=ink19(g,2*b+i,2*a+j);
     data[160*a+at+b]=0xffffffu|((alpha/4)<<24);
    }
   at+=g->w;
  }
  glBindTexture(GL_TEXTURE_2D,atlas15);glTexSubImage2D(GL_TEXTURE_2D,0,ox,oy,160,20,GL_RGBA,GL_UNSIGNED_BYTE,data);
  loaded[row]=language16+1;
 }
 float scale=w>76?76.f/w:1;
 int first=hn15;
 part15(28,x,y-5,ox,oy,ox+w,oy+20,0xff00dc00);
 for(int i=first;i<hn15;i++)hv15[i].x=x+(hv15[i].x-x)*scale;
}
