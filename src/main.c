#include "entropybridge.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#endif

int main(int argc,char **argv) {
  if(argc==2&&!strcmp(argv[1],"--version")) {puts(eb_version());return 0;}
  if(argc==3&&!strcmp(argv[1],"inspect")) {
    eb_device *device=NULL;eb_frame frame;
    if(eb_device_open(argv[2],&device)!=EB_OK) {fputs("Cannot open serial port\n",stderr);return 1;}
    eb_result status=eb_device_read(device,&frame,3000);eb_device_close(device);
    if(status!=EB_OK) {fprintf(stderr,"Diagnostic read failed: %d\n",status);return 1;}
    printf("sequence=%u bytes=%zu health=%s simulated=%s\n",frame.sequence,frame.length,
      (frame.flags&EB_FLAG_HEALTH_OK)?"reported-ok":"failed-or-starting",
      (frame.flags&EB_FLAG_SIMULATED)?"yes":"no");
    puts("Diagnostic frame only: hardware entropy is not validated.");return 0;
  }
  if(argc!=3||strcmp(argv[1],"system")) {
    fputs("Usage: entropy-bridge system BYTE_COUNT | inspect SERIAL_PORT\nOS cryptographic random bytes to stdout; 1..1048576.\nHardware backend is experimental and is not exposed as a production RNG.\n",stderr);return 2;
  }
  char *end;unsigned long n=strtoul(argv[2],&end,10);
  if(!*argv[2]||*end||*argv[2]=='-'||!n||n>1048576ul) return 2;
  unsigned char *buffer=malloc(n);if(!buffer) return 1;
  if(eb_system_random(buffer,n)!=EB_OK) {free(buffer);return 1;}
#ifdef _WIN32
  /* Avoid CRLF conversion on binary stdout. */
  _setmode(_fileno(stdout),_O_BINARY);
#endif
  int ok=fwrite(buffer,1,n,stdout)==n&&!fflush(stdout);
  memset(buffer,0,n);free(buffer);return ok?0:1;
}
