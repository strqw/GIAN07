#include "GIAN.h"

namespace {
int slot=-1;
bool opened=false, paused=false;
DWORD fadeStart=0, fadeLength=0, lastUpdate=0, pauseStart=0;

bool command(const wchar_t* operation){
    return mciSendStringW(operation,nullptr,0,nullptr)==0;
}
}

static void ApplyMp3Gain(DWORD fade){
    wchar_t request[80];
    swprintf_s(request,L"setaudio gianBgm volume to %lu",fade*ConfigDat.BgmPercent/100);
    if(!command(request)) OutputDebugStringW(L"MP3 volume change failed\n");
}

void MusicApplyVolume(){
    Mid_SetLevel(ConfigDat.BgmPercent);
    if(opened && !fadeLength) ApplyMp3Gain(1000);
}

void MusicStop(){
    if(opened){
        command(L"close gianBgm");
        opened=paused=false;
        fadeLength=Mid_PlayTime=0;
    }
    Mid_Stop();
}

void MusicSelect(int next){
    MusicStop();
    slot=next;
}

void MusicPlay(){
    if(slot<0) return;
    if(ConfigDat.SoundFlags&SNDF_MIDI_ENABLE){
        Mid_Play();
        return;
    }
    if(!(ConfigDat.SoundFlags&SNDF_MP3_ENABLE) || opened) return;
    wchar_t request[128];
    swprintf_s(request,L"open \"MP3\\%02d.mp3\" type mpegvideo alias gianBgm",slot+1);
    opened=command(request);
    if(opened) ApplyMp3Gain(1000);
    if(!opened || !command(L"play gianBgm repeat")){
        MusicStop();
        OutputDebugStringW(L"GIAN07 could not play the selected MP3\n");
    }
}

void MusicFocus(bool active){
    if(opened){
        if(!active && !paused){
            paused=command(L"pause gianBgm");
            pauseStart=timeGetTime();
        }else if(active && paused){
            if(fadeLength) fadeStart+=timeGetTime()-pauseStart;
            paused=!command(L"play gianBgm repeat");
        }
    }else if(ConfigDat.SoundFlags&SNDF_MIDI_ENABLE){
        if(active) Mid_Play();
        else Mid_Stop();
    }
}

void MusicFade(BYTE speed){
    if(opened && !fadeLength){
        fadeStart=timeGetTime();
        // The MIDI engine takes 127 volume steps at a 10 ms tick.
        fadeLength=1270*(1+(256-speed)*4/128);
    }else if(ConfigDat.SoundFlags&SNDF_MIDI_ENABLE) Mid_FadeOut(speed);
}

void MusicUpdate(){
    if(!opened || paused) return;
    DWORD now=timeGetTime();
    if(now-lastUpdate<32) return;
    lastUpdate=now;
    wchar_t value[80];
    // VBR recordings can have an inaccurate MCI length. Follow actual playback.
    if(!mciSendStringW(L"status gianBgm mode",value,80,nullptr) && !wcscmp(value,L"stopped")){
        if(!command(L"play gianBgm from 0 repeat")){ MusicStop(); return; }
    }
    if(!mciSendStringW(L"status gianBgm position",value,80,nullptr))
        Mid_PlayTime=wcstoul(value,nullptr,10);
    if(fadeLength){
        DWORD elapsed=now-fadeStart;
        if(elapsed>=fadeLength){ MusicStop(); return; }
        ApplyMp3Gain(1000-1000*elapsed/fadeLength);
    }
}

void MusicCycle(int direction){
    int current=ConfigDat.SoundFlags&SNDF_MUSIC;
    int index=current==SNDF_MP3_ENABLE?2:current==SNDF_MIDI_ENABLE?1:0;
    const int modes[]={0,SNDF_MIDI_ENABLE,SNDF_MP3_ENABLE};
    int next=modes[(index+direction+3)%3];
    if(next==SNDF_MIDI_ENABLE && !Mid_Start(MIDFN_CALLBACK,MIDPL_NORM)) return;
    MusicStop();
    if(current==SNDF_MIDI_ENABLE) Mid_End();
    ConfigDat.SoundFlags=(ConfigDat.SoundFlags&~SNDF_MUSIC)|next;
    Mid_TableInit();
    if(next && LoadMusic(0)) MusicPlay();
}
