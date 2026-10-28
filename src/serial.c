#ifdef __APPLE__
#define _DARWIN_C_SOURCE
#endif
#define _POSIX_C_SOURCE 200809L
#include "entropybridge.h"
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
struct eb_device {HANDLE handle;};
eb_result eb_device_open(const char *port,eb_device **device) {
  if(!port||!device) return EB_ARGUMENT;
  *device=NULL;HANDLE h=CreateFileA(port,GENERIC_READ|GENERIC_WRITE,0,NULL,OPEN_EXISTING,0,NULL);
  if(h==INVALID_HANDLE_VALUE)return EB_IO;
  DCB config={0};config.DCBlength=sizeof(config);
  if(!GetCommState(h,&config)){CloseHandle(h);return EB_IO;}
  config.BaudRate=CBR_115200;config.ByteSize=8;config.Parity=NOPARITY;config.StopBits=ONESTOPBIT;
  config.fBinary=TRUE;config.fParity=FALSE;config.fOutxCtsFlow=FALSE;config.fOutxDsrFlow=FALSE;
  config.fOutX=FALSE;config.fInX=FALSE;config.fDtrControl=DTR_CONTROL_DISABLE;config.fRtsControl=RTS_CONTROL_DISABLE;
  if(!SetCommState(h,&config)){CloseHandle(h);return EB_IO;}
  eb_device *d=calloc(1,sizeof(*d));if(!d){CloseHandle(h);return EB_IO;}
  d->handle=h;*device=d;return EB_OK;
}
static uint64_t now_ms(void){return GetTickCount64();}
static int exact(eb_device *d,uint8_t *p,size_t n,uint64_t deadline){
  while(n){uint64_t now=now_ms();if(now>=deadline)return 0;
    COMMTIMEOUTS t={0};t.ReadIntervalTimeout=MAXDWORD;t.ReadTotalTimeoutConstant=(DWORD)(deadline-now);
    if(!SetCommTimeouts(d->handle,&t))return 0;
    DWORD got=0;if(!ReadFile(d->handle,p,(DWORD)n,&got,NULL)||!got)return 0;
    p+=got;n-=got;
  }return 1;
}
void eb_device_close(eb_device *d){if(d){CloseHandle(d->handle);free(d);}}
#else
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>
struct eb_device {int fd;struct termios original;};
eb_result eb_device_open(const char *port,eb_device **device){
  if(!port||!device)return EB_ARGUMENT;
  *device=NULL;int fd=open(port,O_RDWR|O_NOCTTY|O_NONBLOCK);
  if(fd<0)return EB_IO;
  struct termios original,config;
  if(tcgetattr(fd,&original)){close(fd);return EB_IO;}
  config=original;
  config.c_iflag=0;config.c_oflag=0;config.c_lflag=0;
  config.c_cflag=CS8|CREAD|CLOCAL;
  config.c_cc[VMIN]=0;config.c_cc[VTIME]=0;
  cfsetispeed(&config,B115200);cfsetospeed(&config,B115200);
  if(tcsetattr(fd,TCSANOW,&config)){close(fd);return EB_IO;}
  eb_device *d=calloc(1,sizeof(*d));
  if(!d){tcsetattr(fd,TCSANOW,&original);close(fd);return EB_IO;}
  d->fd=fd;d->original=original;*device=d;return EB_OK;
}
static uint64_t now_ms(void){struct timespec t;if(clock_gettime(CLOCK_MONOTONIC,&t))return 0;return (uint64_t)t.tv_sec*1000u+(uint64_t)t.tv_nsec/1000000u;}
static int exact(eb_device *d,uint8_t *p,size_t n,uint64_t deadline){
  while(n){uint64_t now=now_ms();if(now>=deadline)return 0;
    struct pollfd poller={d->fd,POLLIN,0};int r=poll(&poller,1,(int)(deadline-now));
    if(r<0&&errno==EINTR)continue;
    if(r<=0||!(poller.revents&POLLIN))return 0;
    ssize_t got=read(d->fd,p,n);
    if(got<0&&(errno==EINTR||errno==EAGAIN))continue;
    if(got<=0)return 0;
    p+=(size_t)got;n-=(size_t)got;
  }return 1;
}
void eb_device_close(eb_device *d){if(d){tcsetattr(d->fd,TCSANOW,&d->original);close(d->fd);free(d);}}
#endif
eb_result eb_device_read(eb_device *d,eb_frame *frame,unsigned timeout_ms){
  if(!d||!frame||!timeout_ms||timeout_ms>60000u)return EB_ARGUMENT;
  memset(frame,0,sizeof(*frame));uint8_t wire[EB_MAX_PAYLOAD+20u];
  uint64_t deadline=now_ms()+timeout_ms;
  if(!exact(d,wire,16,deadline))return EB_IO;
  if(memcmp(wire,"EB01",4))return EB_PROTOCOL;
  uint32_t n=(uint32_t)wire[4]|((uint32_t)wire[5]<<8)|((uint32_t)wire[6]<<16)|((uint32_t)wire[7]<<24);
  if(!n||n>EB_MAX_PAYLOAD)return EB_PROTOCOL;
  if(!exact(d,wire+16,(size_t)n+4u,deadline))return EB_IO;
  return eb_decode(wire,(size_t)n+20u,frame);
}
