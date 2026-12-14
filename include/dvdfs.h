#ifndef DVDFS_H
#define DVDFS_H

typedef struct DVDFileInfo DVDFileInfo;
typedef struct DVDCommandBlock DVDCommandBlock;
typedef struct OSThread OSThread;

typedef void (*DVDAsyncCallback)(int result, DVDFileInfo* info);

typedef struct OSThreadQueue {
    OSThread* head;
    OSThread* tail;
} OSThreadQueue;

typedef struct DVDDiskID {
    char gameName[4];
    char company[2];
    unsigned char disk;
    unsigned char version;
    unsigned char strmEnable;
    unsigned char strmBufSize;
    unsigned char padding[14];
    unsigned int rvlMagic;
    unsigned int gcMagic;
} DVDDiskID;

struct DVDCommandBlock {
    DVDCommandBlock* next;
    DVDCommandBlock* prev;
    unsigned int command;
    volatile int state;
    unsigned int offset;
    unsigned int length;
    char* addr;
    unsigned int transferSize;
    unsigned int transferTotal;
    DVDDiskID* id;
    DVDAsyncCallback callback;
    char* userData;
};

struct DVDFileInfo {
    DVDCommandBlock block;
    unsigned int offset;
    unsigned int size;
    DVDAsyncCallback callback;
};

typedef struct DVDFstNode {
    unsigned int packed;
    union {
        struct {
            int parent;
            int next;
        } dir;
        struct {
            unsigned int offset;
            unsigned int size;
        } file;
    };
} DVDFstNode;

typedef struct LocaleCtype {
    char name[8];
    const unsigned short* ctypeMap;
    const unsigned char* upperMap;
    const unsigned char* lowerMap;
} LocaleCtype;

typedef struct Locale {
    struct Locale* next;
    char name[48];
    char* coll;
    LocaleCtype* ctype;
} Locale;

extern Locale _current_locale;
extern DVDFstNode* FstStart;
extern char* FstStringStart;
extern unsigned int MaxEntryNum;
extern int CurrDir;
extern int __DVDLongFileNameFlag;
extern int __DVDLayoutFormat;
extern OSThreadQueue __DVDThreadQueue;
extern char s_dvdfsFileName[];
extern char s_dvdConvertPanicMsg[];
extern char s_dvdOpenWarnMsg[];
extern char s_dvdReadAsyncPanicMsg[];
extern char s_dvdReadPanicMsg[];

static inline int tolower(int c) {
    return (c < 0 || c >= 256) ? c : _current_locale.ctype->lowerMap[c];
}

void OSPanic(const char* file, int line, const char* fmt, ...);
void OSReport(const char* fmt, ...);
int OSDisableInterrupts(void);
void OSRestoreInterrupts(int enabled);
void OSSleepThread(OSThreadQueue* queue);
int DVDCancel(DVDCommandBlock* block);
int DVDReadAbsAsyncPrio(DVDCommandBlock* block, char* dst, unsigned int size,
                        unsigned int offset, DVDAsyncCallback callback,
                        int prio);
void cbForReadSync(int result, DVDFileInfo* info);

int DVDConvertPathToEntrynum(const char* path);
int DVDFastOpen(int entrynum, DVDFileInfo* info);
int DVDOpen(const char* path, DVDFileInfo* info);
int DVDClose(DVDFileInfo* info);
unsigned int DVDConvertEntrynumToPath(int entrynum, char* path,
                                      unsigned int maxlen);
int DVDReadAsyncPrio(DVDFileInfo* info, char* dst, int size, int offset,
                     DVDAsyncCallback callback, int prio);
void cbForReadAsync(int result, DVDFileInfo* info);
int DVDReadPrio(DVDFileInfo* info, char* dst, int size, int offset, int prio);

#endif
