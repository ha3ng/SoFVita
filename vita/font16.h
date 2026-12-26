// SPDX-License-Identifier: GPL-2.0-or-later
static const Letter16*glyph16(const char**text,int small){
 const unsigned char*p=(const unsigned char*)*text;unsigned c=*p++;
 if(c>=192){int n=c>=240?3:c>=224?2:1;c&=127>>(n+1);while(n--&&(*p&192)==128)c=c*64+(*p++&63);}
 *text=(const char*)p;
 int a=0,b=sizeof letters16[0]/sizeof(Letter16);
 while(a<b){int m=(a+b)/2;const Letter16*g=&letters16[small][m];if(g->code==c)return g;if(g->code<c)a=m+1;else b=m;}
 // The atlas starts with control characters. ASCII does not start at index zero.
 static const Letter16 *fallback[2];
 if(!fallback[small]){
  const char*q="?";
  fallback[small]=&letters16[small][0];
  fallback[small]=glyph16(&q,small);
 }
 return fallback[small];
}
static int width16(const char*t,int small){
 int w=0;while(*t)w+=glyph16(&t,small)->w;return w;
}
static unsigned ink19(const Letter16*g,int x,int y){
 return ((g->pix[y*18+x/2]>>((x&1)*4))&15)*17;
}
static void textUI16(const char*t,int x,int y,unsigned color,int small){
 while(*t&&x<W){
  const Letter16*g=glyph16(&t,small);
  for(int j=0;j<40;j++)for(int i=0;i<36;i++){
   unsigned a=ink19(g,i,j);if(!a||(unsigned)(2*x+i)>=PW19||(unsigned)(2*y+j)>=PH19)continue;
   uint32_t*dest=panel19+(2*y+j)*PW19+2*x+i,c=0xff000000;
   for(int b=0;b<=16;b+=8)c|=((((color>>b)&255)*a+((*dest>>b)&255)*(255-a))/255)<<b;
   *dest=c;
  }
  x+=g->w;
 }
}
static void label(int id,int x,int y,uint32_t color){
 if(id<0||id>=(int)sizeof small16)return;
 const char*t=menus16[language16][id];int small=small16[id];
 int w=width16(t,small);if(x+w>W-3&&w<W-3)x=W-3-w;
 textUI16(t,x,y+3,color,small);
}
