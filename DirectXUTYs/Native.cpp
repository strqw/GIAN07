#include "DX_TYPE.h"
#include "MtoB.h"
HRESULT WINAPI DirectInputCreateA(HINSTANCE instance,DWORD version,LPDIRECTINPUTA* input,LPUNKNOWN outer){
    static HMODULE module=LoadLibraryExW(L"dinput.dll",nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32);
    static auto create=module?reinterpret_cast<decltype(&DirectInputCreateA)>(GetProcAddress(module,"DirectInputCreateA")):nullptr;
    return create?create(instance,version,input,outer):E_FAIL;
}
static char prefix[80]="GIAN07";
void GrpSetCaptureFilename(const char* s){strcpy_s(prefix,s);}
void PutSurfaceToBmp(LPDIRECTDRAWSURFACE surface){
    DDSURFACEDESC d={sizeof d};
    if(FAILED(surface->GetSurfaceDesc(&d))) return;
    HDC dc;
    if(FAILED(surface->GetDC(&dc))) return;
    BITMAPINFO info={};
    DWORD size=((d.dwWidth*3+3)&~3)*d.dwHeight;
    info.bmiHeader={40,(LONG)d.dwWidth,(LONG)d.dwHeight,1,24,BI_RGB,size};
    void* pixels=nullptr;
    HBITMAP bitmap=CreateDIBSection(dc,&info,DIB_RGB_COLORS,&pixels,nullptr,0);
    HDC dest=CreateCompatibleDC(dc);
    auto old=SelectObject(dest,bitmap);
    if(bitmap && BitBlt(dest,0,0,d.dwWidth,d.dwHeight,dc,0,0,SRCCOPY)){
        char path[128];
        sprintf_s(path,"%s-%llu.bmp",prefix,GetTickCount64());
        if(FILE* f=fopen(path,"wb")){
            BITMAPFILEHEADER h={0x4d42,54+size,0,0,54};
            fwrite(&h,14,1,f); fwrite(&info,40,1,f); fwrite(pixels,size,1,f); fclose(f);
        }
    }
    SelectObject(dest,old); DeleteDC(dest); DeleteObject(bitmap); surface->ReleaseDC(dc);
}
