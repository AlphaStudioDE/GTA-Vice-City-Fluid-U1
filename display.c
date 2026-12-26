#include <GLES3/gl3.h>
#include "doom_u1_egl_output.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
static long long us(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return (long long)t.tv_sec*1000000+t.tv_nsec/1000;}
static void stop(int reason){fprintf(stderr,"U1 display stop %d\n",reason);fflush(stderr);_exit(reason?70:0);}
void u1_present(int w,int h){
 static long long last,base;
 static int count,slow;
 if(!getenv("DOOM_U1_DATA_FD"))return;
 if(doom_u1_stop_requested()||doom_u1_output_ended())stop(0);
 if(w<=0||h<=0)return;
 static long long previous;
 long long gap=us()-previous;
 if(previous && gap<22223){
  if(gap<7000){glFlush();return;}
  usleep((useconds_t)(22223-gap));
 }
 previous=us();
 static int logged; for(int i=0;i<8;i++){GLenum old=glGetError();if(!old)break;if(logged++<5)fprintf(stderr,"engine GL %x\n",old);}
 GLint read,draw,tex;
 glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING,&read);
 glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING,&draw);
 glGetIntegerv(GL_TEXTURE_BINDING_2D,&tex);
 GLboolean clip=glIsEnabled(GL_SCISSOR_TEST);
 unsigned out=0;
 int rc=doom_u1_output_begin(&out,true);
 if(rc<0||!out){fprintf(stderr,"begin failed\n");stop(rc);}
 glDisable(GL_SCISSOR_TEST);
 glBindFramebuffer(GL_READ_FRAMEBUFFER,0);
 glBindFramebuffer(GL_DRAW_FRAMEBUFFER,out);
 glBlitFramebuffer(0,0,w,h,0,320,480,0,GL_COLOR_BUFFER_BIT,GL_NEAREST);
 GLenum err=glGetError();
 glBindFramebuffer(GL_READ_FRAMEBUFFER,read);
 glBindFramebuffer(GL_DRAW_FRAMEBUFFER,draw);
 glBindTexture(GL_TEXTURE_2D,tex);
 if(clip)glEnable(GL_SCISSOR_TEST);
 if(err)stop(err);
 rc=doom_u1_output_present();
 if(rc<=0){fprintf(stderr,"present failed\n");stop(rc);}
 long long t=us();
 if(last && t-last>50000)slow++;
 if(!base)base=t;else count++;
 if(t-base>=2000000){
 fprintf(stderr,"U1 video %dx%d frames=%d us=%lld slow50=%d\n",w,h,count,t-base,slow);
 base=t;count=slow=0;}
 last=t;
}
