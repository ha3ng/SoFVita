// SPDX-License-Identifier: GPL-2.0-or-later
static FILE*stream;
static int ioError;
static unsigned checksum;
static void hashBytes(const byte*p,int n){while(n-->0)checksum=(checksum^*p++)*16777619u;}
static void emit(const void*data,int n){
 if(!stream||ioError||n<=0)return;
 hashBytes(data,n);if(fwrite(data,1,n,stream)!=n)ioError=1;
}
static int local_WriteChunk(int id,const void*data,int length){
 int h[]={id,length};emit(h,8);emit(data,length);return stream&&!ioError;
}
static int local_ReadChunk(int id,void*buffer,int length,void**allocated){
 int h[2];if(!stream||fread(h,1,8,stream)!=8||h[0]!=id||h[1]<0||h[1]>16777216||
 (length>0&&h[1]!=length)||(length<0&&h[1]>-length))fatal("Save chunk %x expected %d",id,length);
 if(!buffer&&allocated)buffer=*allocated=allocTag(h[1]?h[1]:1,765);
 if(buffer){if(fread(buffer,1,h[1],stream)!=h[1])fatal("Save truncated");}
 else fseek(stream,h[1],SEEK_CUR);
 return h[1];
}
