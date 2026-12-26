// SPDX-License-Identifier: GPL-2.0-or-later
// Issue the model pipeline variants during loading. Degenerate triangles
// cannot contribute color or depth. No readback or finish on gameplay frames.
static void warm041(void){
 static int done;
 if(done||!skinCount)return;
 done=1;
 static const float xyzuv[15]={0},xyzrgba[21]={0};
 glBindBuffer(GL_ARRAY_BUFFER,0);
 glActiveTexture(GL_TEXTURE0);glClientActiveTexture(GL_TEXTURE0);
 glEnableClientState(GL_VERTEX_ARRAY);glEnableClientState(GL_TEXTURE_COORD_ARRAY);
 glDisableClientState(GL_COLOR_ARRAY);
 glEnable(GL_TEXTURE_2D);glTexEnvi(GL_TEXTURE_ENV,GL_TEXTURE_ENV_MODE,GL_MODULATE);
 glBindTexture(GL_TEXTURE_2D,liveSkins[0].id);
 glEnable(GL_DEPTH_TEST);glDepthFunc(GL_LEQUAL);
 glVertexPointer(3,GL_FLOAT,20,xyzuv);glTexCoordPointer(2,GL_FLOAT,20,xyzuv+3);
 glColor4f(1,1,1,1);
 glDisable(GL_BLEND);glEnable(GL_ALPHA_TEST);glAlphaFunc(GL_GREATER,.4f);
 glDrawArrays(GL_TRIANGLES,0,3);
 glDisable(GL_ALPHA_TEST);glEnable(GL_BLEND);glDepthMask(GL_FALSE);
 glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
 glDrawArrays(GL_TRIANGLES,0,3);
 glBlendFunc(GL_ONE,GL_ONE);glDrawArrays(GL_TRIANGLES,0,3);
 glDisable(GL_TEXTURE_2D);glDisableClientState(GL_TEXTURE_COORD_ARRAY);
 glEnableClientState(GL_COLOR_ARRAY);glColorPointer(4,GL_FLOAT,28,xyzrgba+3);
 glVertexPointer(3,GL_FLOAT,28,xyzrgba);glDrawArrays(GL_TRIANGLES,0,3);
 glDisableClientState(GL_COLOR_ARRAY);glEnableClientState(GL_TEXTURE_COORD_ARRAY);
 glEnable(GL_TEXTURE_2D);glDepthMask(GL_TRUE);glDisable(GL_DEPTH_TEST);
 glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glDisable(GL_BLEND);
}
