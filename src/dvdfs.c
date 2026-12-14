#include "dvdfs.h"

DVDFstNode* FstStart;
char* FstStringStart;
unsigned int MaxEntryNum;
int CurrDir;
char s_dvdfsFileName[] = "dvdfs.c";
char s_dvdConvertPanicMsg[] =
    "DVDConvertEntrynumToPath(possibly DVDOpen or DVDChangeDir or "
    "DVDOpenDir): specified directory or file (%s) doesn't match standard "
    "8.3 format. This is a temporary restriction and will be removed soon\n";
char s_dvdOpenWarnMsg[] =
    "Warning: DVDOpen(): file '%s' was not found under %s.\n";
char s_dvdReadAsyncPanicMsg[] =
    "DVDReadAsync(): specified area is out of the file  ";
char s_dvdReadPanicMsg[] = "DVDRead(): specified area is out of the file  ";

enum {
    DVD_RESULT_CANCELED = -3,
    DVD_STATE_IDLE = 0,
    DVD_STATE_CANCELED = 10,
};

static unsigned int myStrncpy(char* dst, char* src, unsigned int maxlen) {
    unsigned int i = maxlen;
    while (i != 0 && src[0] != '\0') {
        *dst++ = *src++;
        i--;
    }
    return maxlen - i;
}

int DVDConvertPathToEntrynum(const char* path) {
    const char* origPath;
    const char* p;
    const char* compEnd;
    const char* dotPos;
    int entry;
    int hasDot;
    int bad;
    int negativeDelimiter;
    int i;

    p = path;
    entry = CurrDir;
    origPath = p;

nextComponent:
    if (*p == '\0') {
        return entry;
    }
    if (*p == '/') {
        entry = 0;
        p++;
        goto nextComponent;
    }
    if (*p == '.') {
        if (p[1] == '.') {
            if (p[2] == '/') {
                entry = FstStart[entry].dir.parent;
                p += 3;
                goto nextComponent;
            }
            if (p[2] == '\0') {
                return FstStart[entry].dir.parent;
            }
        } else {
            if (p[1] == '/') {
                p += 2;
                goto nextComponent;
            }
            if (p[1] == '\0') {
                return entry;
            }
        }
    }

    compEnd = p;
    if (__DVDLongFileNameFlag == 0) {
        hasDot = 0;
        bad = 0;
        dotPos = 0;
        while (*compEnd != '\0' && *compEnd != '/') {
            if (*compEnd == '.') {
                if (compEnd - p > 8 || hasDot == 1) {
                    bad = 1;
                    break;
                }
                dotPos = compEnd + 1;
                hasDot = 1;
            } else if (*compEnd == ' ') {
                bad = 1;
            }
            compEnd++;
        }
        if (hasDot == 1 && compEnd - dotPos > 3) {
            bad = 1;
        }
        if (bad != 0) {
            OSPanic(s_dvdfsFileName, 452, s_dvdConvertPanicMsg, origPath);
        }
    } else {
        while (*compEnd != '\0' && *compEnd != '/') {
            compEnd++;
        }
    }

    negativeDelimiter = (*compEnd < 0);
    for (i = entry + 1;
         (unsigned int)i < (unsigned int)FstStart[entry].dir.next; ) {
        DVDFstNode* node = &FstStart[i];
        int found = 0;

        if ((node->packed & 0xFF000000) != 0 || !negativeDelimiter) {
            const char* fstName =
                FstStringStart + (node->packed & 0x00FFFFFF);
            const char* namePtr = p;

            for (;;) {
                char fstChar = *fstName;
                if (fstChar == '\0') {
                    found = (*namePtr == '/' || *namePtr == '\0');
                    break;
                }
                if (tolower(fstChar) != tolower(*namePtr)) {
                    found = 0;
                    break;
                }
                fstName++;
                namePtr++;
            }
        }
        if (found) {
            if (!negativeDelimiter) {
                return i;
            }
            entry = i;
            p = compEnd + 1;
            goto nextComponent;
        }
        if ((node->packed & 0xFF000000) == 0) {
            i++;
        } else {
            i = node->dir.next;
        }
    }
    return -1;
}

int DVDFastOpen(int entrynum, DVDFileInfo* info) {
    if (entrynum < 0 || (unsigned int)entrynum >= MaxEntryNum) {
        return 0;
    }
    if ((FstStart[entrynum].packed & 0xFF000000) != 0) {
        return 0;
    }
    info->offset = FstStart[entrynum].file.offset >> __DVDLayoutFormat;
    info->size = FstStart[entrynum].file.size;
    info->callback = 0;
    info->block.state = 0;
    return 1;
}

int DVDOpen(const char* path, DVDFileInfo* info) {
    int entry = DVDConvertPathToEntrynum(path);

    if (entry < 0) {
        char buf[128];
        int currDir = CurrDir;
        unsigned int len = DVDConvertEntrynumToPath(currDir, buf, 128);

        if (len == 128) {
            buf[127] = '\0';
        } else {
            if ((FstStart[currDir].packed & 0xFF000000) != 0) {
                if (len == 127) {
                    buf[len] = '\0';
                    goto report;
                }
                buf[len++] = '/';
            }
            buf[len] = '\0';
        }
    report:
        OSReport(s_dvdOpenWarnMsg, path, buf);
        return 0;
    }

    if ((FstStart[entry].packed & 0xFF000000) != 0) {
        return 0;
    }
    info->offset = FstStart[entry].file.offset >> __DVDLayoutFormat;
    info->size = FstStart[entry].file.size;
    info->callback = 0;
    info->block.state = 0;
    return 1;
}

int DVDClose(DVDFileInfo* info) {
    DVDCancel(&info->block);
    return 1;
}

unsigned int DVDConvertEntrynumToPath(int entrynum, char* path,
                                      unsigned int maxlen) {
    DVDFstNode* cur;
    char* name;
    int parent;
    unsigned int written;

    if (entrynum == 0) {
        return 0;
    }

    cur = &FstStart[entrynum];
    name = FstStringStart + (cur->packed & 0x00FFFFFF);
    if ((cur->packed & 0xFF000000) != 0) {
        parent = cur->dir.parent;
    } else {
        int i;

        for (i = entrynum; i != 0; i--) {
            if ((cur->packed & 0xFF000000) != 0 &&
                (unsigned int)cur->dir.next > (unsigned int)entrynum) {
                break;
            }
            cur--;
        }
        parent = i;
    }

    written = DVDConvertEntrynumToPath(parent, path, maxlen);
    if (written == maxlen) {
        return written;
    }

    path[written++] = '/';
    return written + myStrncpy(path + written, name, maxlen - written);
}

int DVDReadAsyncPrio(DVDFileInfo* info, char* dst, int size, int offset,
                     DVDAsyncCallback callback, int prio) {
    if (offset < 0 || (unsigned int)offset > info->size) {
        OSPanic(s_dvdfsFileName, 845, s_dvdReadAsyncPanicMsg);
    }
    if (offset + size < 0 ||
        (unsigned int)(offset + size) >= info->size + 0x20) {
        OSPanic(s_dvdfsFileName, 851, s_dvdReadAsyncPanicMsg);
    }
    info->callback = callback;
    DVDReadAbsAsyncPrio(&info->block, dst, size,
                        info->offset + (offset >> 2), cbForReadAsync, prio);
    return 1;
}

void cbForReadAsync(int result, DVDFileInfo* info) {
    if (info->callback != 0) {
        info->callback(result, info);
    }
}

int DVDReadPrio(DVDFileInfo* info, char* dst, int size, int offset, int prio) {
    int enabled;
    int result;

    if (offset < 0 || (unsigned int)offset > info->size) {
        OSPanic(s_dvdfsFileName, 915, s_dvdReadPanicMsg);
    }
    if (offset + size < 0 ||
        (unsigned int)(offset + size) >= info->size + 0x20) {
        OSPanic(s_dvdfsFileName, 921, s_dvdReadPanicMsg);
    }
    if (DVDReadAbsAsyncPrio(&info->block, dst, size,
                            info->offset + (offset >> 2), cbForReadSync,
                            prio) == 0) {
        return -1;
    }
    enabled = OSDisableInterrupts();
    for (;;) {
        int state = info->block.state;

        if (state == DVD_STATE_IDLE) {
            result = info->block.transferTotal;
            break;
        }
        if (state == -1) {
            result = -1;
            break;
        }
        if (state == DVD_STATE_CANCELED) {
            result = DVD_RESULT_CANCELED;
            break;
        }
        OSSleepThread(&__DVDThreadQueue);
    }
    OSRestoreInterrupts(enabled);
    return result;
}
