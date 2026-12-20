#include <windows.h>
#include "LZ_UTY.h"
int main(){
    const char* paths[]={"GRAPH.DAT","Graph2.DAT","ENEMY.DAT","MUSIC.DAT","SOUND.DAT"};
    int total=0;
    for(auto path:paths){
        auto b=FilStartR(path,BD_FILE_READ);
        if(!b){printf("Directory failed: %s\n",path);return 1;}
        for(DWORD i=0;i<FileHead.n;i++){
            BYTE* data=MemExpand(b,i);
            if(!data){printf("Decode failed: %s %lu\n",path,i);return 2;}
            if(path[0]=='G' && (memcmp(data,"BM",2)||((BITMAPFILEHEADER*)data)->bfSize!=FileInfo[i].size)) {
                printf("Bitmap mismatch: %s %lu\n",path,i);return 3;
            }
            if(path[0]=='M' && memcmp(data,"MThd",4)) return 4;
            if(path[0]=='S' && memcmp(data,"RIFF",4)) return 5;
            LocalFree(data);total++;
        }
        printf("%s: %lu entries passed\n",path,FileHead.n);
        FilEnd(b);
    }
    return total==127?0:6;
}
