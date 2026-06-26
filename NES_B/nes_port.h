#ifndef __NES_PORT_H
#define __NES_PORT_H
#include "ff.h"      

extern int ReadFile(void *buf, unsigned int len, unsigned short num, const unsigned char* FileSrc) ;
extern int ReadFile_FATFS(void *buf, unsigned int len, unsigned short num, FIL *pFile) ;
#endif
