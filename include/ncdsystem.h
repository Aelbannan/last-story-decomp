#ifndef NCDSYSTEM_H
#define NCDSYSTEM_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OSThread OSThread;
typedef struct OSMutex OSMutex;

typedef struct OSThreadQueue {
    OSThread* head;
    OSThread* tail;
} OSThreadQueue;

struct OSMutex {
    OSThreadQueue queue;
    OSThread* thread;
    int lock;
    OSMutex* next;
    OSMutex* prev;
};

typedef struct NCDSystem {
    OSMutex mutex;
    char reserved[8];
    char state20[0x20];
    char state40[0x20];
} NCDSystem;

extern NCDSystem s_ncdSystem;
extern int s_ncdState;
extern unsigned int s_ncdHeapLo;
extern char __NCDVersion[];
extern char* s_ncdVersion;
extern char s_ncdSystemFileName[];
extern char s_ncdHeapMsg[];

int OSDisableInterrupts(void);
void OSRestoreInterrupts(int enabled);
void OSRegisterVersion(const char* version);
void OSInitMutex(OSMutex* mutex);
void OSLockMutex(OSMutex* mutex);
char* IPCGetBufferLo(void);
char* IPCGetBufferHi(void);
void IPCSetBufferLo(char* lo);
char* memset(char* dst, int value, unsigned int size);
void OSPanic(const char* file, int line, const char* fmt, ...);

void NCDInit(void);

#ifdef __cplusplus
}
#endif

#endif
