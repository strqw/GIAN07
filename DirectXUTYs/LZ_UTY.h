#pragma once
#include <stdio.h>
#include <io.h>
typedef struct { union {FILE* file; BYTE* mem;} p; DWORD size,pos; BYTE rack,mask; } BIT_DEVICE;
typedef struct {DWORD name,sum,n;} PBG_FILEHEAD;
typedef struct {DWORD size,offset,sum;} PBG_FILEINFO;
extern PBG_FILEHEAD FileHead;
extern PBG_FILEINFO FileInfo[256];
#define PBG_HEADNAME 0x1a474250
enum {BD_FILE_READ,BD_MEMORY_READ,BD_FILE_WRITE};
#ifdef __cplusplus
extern "C" {
#endif
BIT_DEVICE* FilStartR(const char*,int);
BIT_DEVICE* FilStartW(const char*,int,int);
void FilEnd(BIT_DEVICE*);
BYTE* MemExpand(BIT_DEVICE*,DWORD);
BIT_DEVICE* BitMemCreate(BYTE*,int,DWORD);
BIT_DEVICE* BitFilCreate(const char*,int);
void BitDevRelease(BIT_DEVICE*);
DWORD GetBits(BIT_DEVICE*,int);
int GetBit(BIT_DEVICE*);
void PutBits(BIT_DEVICE*,DWORD,int);
void PutBit(BIT_DEVICE*,int);
void PutChar(int,BIT_DEVICE*);
void WriteHead(BIT_DEVICE*);
void Compress(BIT_DEVICE*,BIT_DEVICE*,int);
#ifdef __cplusplus
}
#endif

