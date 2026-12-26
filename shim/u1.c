#include <GLFW/glfw3.h>
#include <SDL.h>
#include <string.h>
static GLFWvidmode mode={480,320,8,8,8,45};
static GLFWmonitor *screen=(void*)&mode;
static SDL_Window *w;
static SDL_GLContext ctx;
static SDL_GameController *pad;
static int api,closed;
static GLFWjoystickfun hot;
static GLFWkeyfun key;
static void rescan(void){
 if(pad && !SDL_GameControllerGetAttached(pad)){
 SDL_GameControllerClose(pad);pad=NULL;if(hot)hot(0,GLFW_DISCONNECTED);}
 for(int i=0;!pad && i<SDL_NumJoysticks();i++)if(SDL_IsGameController(i)){
 pad=SDL_GameControllerOpen(i);if(pad && hot)hot(0,GLFW_CONNECTED);}
}
int glfwInit(void){if(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER))return 0;rescan();return 1;}
void glfwTerminate(void){if(pad)SDL_GameControllerClose(pad);pad=NULL;SDL_Quit();}
GLFWmonitor *glfwGetPrimaryMonitor(void){return screen;}
GLFWmonitor **glfwGetMonitors(int *n){*n=1;return &screen;}
const char *glfwGetMonitorName(GLFWmonitor*m){return "Fluid U1";}
const GLFWvidmode *glfwGetVideoMode(GLFWmonitor*m){return &mode;}
const GLFWvidmode *glfwGetVideoModes(GLFWmonitor*m,int*n){*n=1;return &mode;}
void glfwGetMonitorWorkarea(GLFWmonitor*m,int*x,int*y,int*a,int*b){if(x)*x=0;if(y)*y=0;if(a)*a=480;if(b)*b=320;}
void glfwWindowHint(int k,int v){if(k==GLFW_CLIENT_API)api=v;}
GLFWwindow *glfwCreateWindow(int a,int b,const char*t,GLFWmonitor*m,GLFWwindow*p){
 if(api!=GLFW_OPENGL_ES_API)return NULL;
 SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK,SDL_GL_CONTEXT_PROFILE_ES);
 SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,3);
 SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,1);
 SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE,24);SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE,8);
 w=SDL_CreateWindow(t,0,0,480,320,SDL_WINDOW_OPENGL|SDL_WINDOW_SHOWN);
 if(!w)return NULL;
 ctx=SDL_GL_CreateContext(w);if(!ctx){SDL_DestroyWindow(w);w=NULL;return NULL;}
 return (void*)w;
}
void glfwDestroyWindow(GLFWwindow*p){if(ctx)SDL_GL_DeleteContext(ctx);if(w)SDL_DestroyWindow(w);w=NULL;ctx=NULL;}
void glfwMakeContextCurrent(GLFWwindow*p){SDL_GL_MakeCurrent(w,p?ctx:NULL);}
GLFWglproc glfwGetProcAddress(const char*n){return (GLFWglproc)SDL_GL_GetProcAddress(n);}
void glfwSwapBuffers(GLFWwindow*p){SDL_GL_SwapWindow(w);}
void glfwSwapInterval(int v){SDL_GL_SetSwapInterval(v);}
void glfwGetWindowSize(GLFWwindow*p,int*a,int*b){if(a)*a=480;if(b)*b=320;}
void glfwGetFramebufferSize(GLFWwindow*p,int*a,int*b){glfwGetWindowSize(p,a,b);}
void glfwGetWindowFrameSize(GLFWwindow*p,int*a,int*b,int*c,int*d){if(a)*a=0;if(b)*b=0;if(c)*c=0;if(d)*d=0;}
void glfwSetWindowSize(GLFWwindow*p,int a,int b){}
void glfwSetWindowPos(GLFWwindow*p,int a,int b){}
void glfwShowWindow(GLFWwindow*p){}
void glfwSetInputMode(GLFWwindow*p,int a,int b){}
void glfwSetCursorPos(GLFWwindow*p,double a,double b){}
void glfwGetCursorPos(GLFWwindow*p,double*a,double*b){*a=240;*b=160;}
int glfwGetMouseButton(GLFWwindow*p,int b){return 0;}
int glfwWindowShouldClose(GLFWwindow*p){return closed;}
GLFWerrorfun glfwSetErrorCallback(GLFWerrorfun f){return NULL;}
GLFWjoystickfun glfwSetJoystickCallback(GLFWjoystickfun f){GLFWjoystickfun prev=hot;hot=f;return prev;}
GLFWkeyfun glfwSetKeyCallback(GLFWwindow*p,GLFWkeyfun f){GLFWkeyfun prev=key;key=f;return prev;}
#define CB(name,type) type glfwSet##name##Callback(GLFWwindow*p,type f){return NULL;}
CB(CursorEnter,GLFWcursorenterfun)
CB(CursorPos,GLFWcursorposfun)
CB(FramebufferSize,GLFWframebuffersizefun)
CB(Scroll,GLFWscrollfun)
CB(WindowFocus,GLFWwindowfocusfun)
CB(WindowIconify,GLFWwindowiconifyfun)
void glfwPollEvents(void){
 SDL_Event e;while(SDL_PollEvent(&e)){
 if(e.type==SDL_QUIT)closed=1;
 if(e.type==SDL_CONTROLLERDEVICEADDED||e.type==SDL_CONTROLLERDEVICEREMOVED)rescan();
 if(key && (e.type==SDL_KEYDOWN||e.type==SDL_KEYUP)){
 int k=e.key.keysym.sym;
 if(k==SDLK_RETURN)k=GLFW_KEY_ENTER;else if(k==SDLK_ESCAPE)k=GLFW_KEY_ESCAPE;
 else if(k>='a'&&k<='z')k-=32;else if(k>127)continue;
 key((void*)w,k,e.key.keysym.scancode,e.type==SDL_KEYDOWN,0);}
 }}
int glfwJoystickPresent(int i){return i==0 && pad!=NULL;}
int glfwJoystickIsGamepad(int i){return glfwJoystickPresent(i);}
const char *glfwGetJoystickName(int i){return glfwJoystickPresent(i)?SDL_GameControllerName(pad):NULL;}
int glfwUpdateGamepadMappings(const char*t){return SDL_GameControllerAddMappingsFromRW(SDL_RWFromConstMem(t,strlen(t)),1)>=0;}
int glfwGetGamepadState(int i,GLFWgamepadstate*s){
 if(!glfwJoystickPresent(i))return 0;
 int map[]={0,1,2,3,9,10,4,6,5,7,8,11,14,12,13};
 for(int j=0;j<15;j++)s->buttons[j]=SDL_GameControllerGetButton(pad,map[j]);
 for(int j=0;j<6;j++){float x=SDL_GameControllerGetAxis(pad,j)/32768.f;s->axes[j]=j>=4?2*x-1:x;}
 return 1;}
static GLFWgamepadstate raw;
const float*glfwGetJoystickAxes(int i,int*n){*n=glfwGetGamepadState(i,&raw)?6:0;return *n?raw.axes:NULL;}
const unsigned char*glfwGetJoystickButtons(int i,int*n){*n=glfwGetGamepadState(i,&raw)?15:0;return *n?raw.buttons:NULL;}
