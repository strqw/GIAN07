#include <windows.h>
#include "LZ_UTY.h"

PBG_FILEHEAD FileHead;
PBG_FILEINFO FileInfo[256];

BIT_DEVICE* BitFilCreate(const char* name,int mode) {
    FILE* f=fopen(name,mode==BD_FILE_READ?"rb":"wb");
    if(!f) return nullptr;
    auto b=new BIT_DEVICE{};
    b->p.file=f;
    b->mask=128;
    return b;
}
BIT_DEVICE* BitMemCreate(BYTE* data,int,DWORD size) {
    auto b=new BIT_DEVICE{};
    b->p.mem=data;
    b->size=size;
    b->pos=1; // memory device
    b->mask=128;
    return b;
}
void BitDevRelease(BIT_DEVICE* b) {
    if(b && !b->pos) fclose(b->p.file);
    delete b;
}
void FilEnd(BIT_DEVICE* b){BitDevRelease(b);}
void PutChar(int c,BIT_DEVICE* b){fputc(c,b->p.file); b->size+=BYTE(c);}
void PutBit(BIT_DEVICE* b,int value) {
    if(value) b->rack|=b->mask;
    if(!(b->mask>>=1)) {
        PutChar(b->rack,b);
        b->mask=128; b->rack=0;
    }
}
void PutBits(BIT_DEVICE* b,DWORD v,int count) {
    while(count) PutBit(b,(v>>--count)&1);
}
int GetBit(BIT_DEVICE* b) {
    if(b->mask==128) b->rack=BYTE(fgetc(b->p.file));
    int v=!!(b->rack & b->mask);
    if(!(b->mask>>=1)) b->mask=128;
    return v;
}
DWORD GetBits(BIT_DEVICE* b,int count) {
    DWORD v=0;
    while(count--) v=(v<<1)|GetBit(b);
    return v;
}
DWORD DirectorySum() {
    DWORD sum=0;
    for(DWORD j=0;j<FileHead.n;j++){
        auto e=FileInfo[j];
        sum+=e.size+e.offset+e.sum;
    }
    return sum;
}
BIT_DEVICE* FilStartR(const char* path,int mode) {
    auto b=BitFilCreate(path,mode);
    if(!b) return nullptr;
    auto f=b->p.file;
    if(fread(&FileHead,12,1,f)!=1 || FileHead.name!=PBG_HEADNAME ||
       !FileHead.n || FileHead.n>256 ||
       fread(FileInfo,12,FileHead.n,f)!=FileHead.n || FileHead.sum!=DirectorySum()){
        FilEnd(b); return nullptr;
    }
    fseek(f,0,SEEK_END);
    b->size=ftell(f);
    return b;
}
BYTE* MemExpand(BIT_DEVICE* b,DWORD id) {
    if(!b || id>=FileHead.n) return nullptr;
    auto e=FileInfo[id];
    DWORD end=id+1<FileHead.n?FileInfo[id+1].offset:b->size;
    if(end>b->size || end<=e.offset || e.size>64*1024*1024 || !e.size) return nullptr;
    DWORD len=end-e.offset;
    auto src=new BYTE[len];
    fseek(b->p.file,e.offset,SEEK_SET);
    if(fread(src,1,len,b->p.file)!=len){delete[] src;return nullptr;}
    DWORD sum=0;
    for(DWORD k=0;k<len;k++) sum+=src[k];
    if(sum!=e.sum){delete[] src;return nullptr;}
    BYTE* out=(BYTE*)LocalAlloc(LPTR,e.size);
    if(!out){delete[] src;return nullptr;}
    DWORD bit=0,p=0;
    auto read=[&](int n){
        DWORD v=0;
        while(n--){
            v=(v<<1)|((src[bit/8]>>(7-bit%8))&1);
            ++bit;
        }
        return v;
    };
    // MSB-first LZSS, 8192-byte history starting at slot 1.
    while(p<e.size && bit+9<=len*8){
        if(read(1)){out[p++]=BYTE(read(8));continue;}
        if(bit+17>len*8) break;
        DWORD slot=read(13),count=read(4)+3;
        if(!slot || count>e.size-p) break;
        DWORD distance=(p+1-slot)&8191;
        if(!distance) distance=8192;
        while(count--){
            out[p]=p>=distance?out[p-distance]:0;
            ++p;
        }
    }
    delete[] src;
    if(p!=e.size){LocalFree(out);return nullptr;}
    return out;
}
BIT_DEVICE* FilStartW(const char* path,int mode,int n) {
    if(n<1 || n>256) return nullptr;
    FileHead={PBG_HEADNAME,0,(DWORD)n};
    ZeroMemory(FileInfo,sizeof FileInfo);
    return BitFilCreate(path,mode);
}
void Compress(BIT_DEVICE* in,BIT_DEVICE* out,int id){
    // Literal-only PBG stream for newly recorded replays.
    out->size=0;
    auto& e=FileInfo[id];
    e.offset=ftell(out->p.file);
    e.size=in->size;
    for(DWORD j=0;j<e.size;j++) PutBits(out,256|in->p.mem[j],9);
    PutBits(out,0,14);
    while(out->mask!=128) PutBit(out,0);
    e.sum=out->size;
}
void WriteHead(BIT_DEVICE* b){
    FileHead.sum=DirectorySum();
    rewind(b->p.file);
    fwrite(&FileHead,12,1,b->p.file);
    fwrite(FileInfo,12,FileHead.n,b->p.file);
}
