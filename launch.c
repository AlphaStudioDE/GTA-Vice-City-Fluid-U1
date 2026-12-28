#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/stat.h>
#define path(b,...) do{if((unsigned)snprintf(b,sizeof(b),__VA_ARGS__)>=sizeof(b))return 2;}while(0)
int main(void){
 const char*root=getenv("U1_GAME_ROOT"),*rt=getenv("U1_GAME_RUNTIME"),*save=getenv("U1_GAME_SAVE"),*card=getenv("U1_GAME_AUDIO_CARD");
 if(!root||!rt||!save||root[0]!='/'||rt[0]!='/'||save[0]!='/'||!getenv("DOOM_U1_DATA_FD"))return 1;
 char file[2048],exe[2048],data[2048];
 path(exe,"%s/engine/%s",rt,ENGINE);
 path(data,"%s/game",root);
 if(chdir(save))return 1;
 if(!strcmp(ENGINE,"gta_sa")){path(file,"%s/stream.ini",data);if(access(file,R_OK)){fprintf(stderr,"Missing GTA SA stream.ini\n");return 6;}}
 int log=open("game.log",O_WRONLY|O_CREAT|O_TRUNC|O_NOFOLLOW,0600);
 if(log<0||dup2(log,1)<0||dup2(log,2)<0)return 1;
 if(log>2)close(log);
 setenv("SDL_VIDEODRIVER","offscreen",1);setenv("SDL_VIDEO_GL_DRIVER","libGLESv2.so.2",1);
 setenv("SDL_VIDEO_EGL_DRIVER","libEGL.so.1",1);setenv("SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS","1",1);
 setenv("GTASA_USER_DIR",save,1);setenv("GTASA_RENDERER","gles2",1);setenv("GTASA_PORT_SELECT","skip",1);
 setenv("GTASA_PORT_NO_MESSAGE_BOX","1",1);setenv("XDG_DATA_HOME",save,1);
 setenv("SDL_AUDIODRIVER","dummy",1);
 if(getenv("ALSA_CONFIG_PATH")&&card&&*card&&strspn(card,"0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_")==strlen(card)){
 path(file,"%s/u1-audio.conf",save);
 int fd=open(file,O_WRONLY|O_CREAT|O_TRUNC|O_NOFOLLOW,0600);if(fd<0)return 2;
 int n=dprintf(fd,"[general]\ndrivers=alsa\nchannels=stereo\nfrequency=48000\nsample-type=int16\n[alsa]\ndevice=default\nmmap=false\n");
 if(close(fd)||n<=0)return 2;
 setenv("ALSOFT_CONF",file,1);setenv("ALSOFT_DRIVERS","alsa",1);
 }else setenv("ALSOFT_DRIVERS","null",1);
 if(!strcmp(ENGINE,"gta_sa"))execl("/lib/ld-linux-aarch64.so.1","ld-linux-aarch64.so.1",exe,"--data",data,(char*)0);
 else{
 const char*items[]={"audio","anim","data","models","movies","TEXT","txd","neo","gamecontrollerdb.txt","skins","mss","mp3",NULL};
 for(int j=0;items[j];j++){
 char src[2048],next[256];struct stat st;
 path(src,"%s/%s",data,items[j]);if(stat(src,&st))continue;
 path(next,".u1-%d-%d",getpid(),j);
 if(lstat(items[j],&st)==0&&!S_ISLNK(st.st_mode))return 3;
 if(symlink(src,next)||rename(next,items[j]))return 4;}
 execl("/lib/ld-linux-aarch64.so.1","ld-linux-aarch64.so.1",exe,(char*)0);}
 perror("exec");return 5;}
