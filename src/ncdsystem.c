#include "ncdsystem.h"

NCDSystem s_ncdSystem;
int s_ncdState;
unsigned int s_ncdHeapLo;
char __NCDVersion[] =
    "<< RVL_SDK - NCD \trelease build: Jun  9 2009 11:59:48 (0x4199_60831) >>";
char* s_ncdVersion = __NCDVersion;
char s_ncdSystemFileName[] = "ncdsystem.c";
char s_ncdHeapMsg[] = "Could not reserve heap for NCD library from IPC arena";

void NCDInit(void) {
    NCDSystem* system = &s_ncdSystem;
    int enabled;
    char* heapLo;
    unsigned int heapHi;

    enabled = OSDisableInterrupts();
    if ((s_ncdState & 1) == 0) {
        OSRegisterVersion(s_ncdVersion);
        OSInitMutex(&system->mutex);
        heapLo = (char*)(((unsigned int)IPCGetBufferLo() + 31) & ~31u);
        heapHi = (unsigned int)IPCGetBufferHi();
        if (heapHi - (unsigned int)heapLo < 0x1B60u) {
            OSPanic(s_ncdSystemFileName, 1500, s_ncdHeapMsg);
        }
        IPCSetBufferLo(heapLo + 0x1B60);
        s_ncdHeapLo = (unsigned int)heapLo;
        memset(heapLo, 0, 0x1B60);
        memset(system->state20, 0, sizeof(system->state20));
        memset(system->state40, 0, sizeof(system->state40));
        s_ncdState |= 1;
    }
    OSRestoreInterrupts(enabled);
    OSLockMutex(&system->mutex);
}
