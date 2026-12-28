#include <revolution/MEM.h>
#include <revolution/VF/VFInternal.h>

#define HEAP_SIZE_PER_DRIVE 0x4000

typedef struct VFDriveHeap {
    MEMiHeapHead* heap; // 0x00
    u32 mUnk04;         // 0x04
    void* mUnk08;       // 0x08
    void* mUnk0C;       // 0x0C
} VFDriveHeap;

typedef struct VFDrive {
    char unk000[0x1C];
    VFDriveHeap heap; // 0x01C
    char unk02C[0x114];
} VFDrive;

#define UNK_8085FA78_SIZE 0xA0

static int sUnk80880484;
static int sUnk80880480;
static u32 sUnk8088047C;
static VFDrive* sDrives;
static BOOL sUnk80880474;
static MEMiHeapHead* sHeap;
static int sUnk8088046C;
static u32 sDriveNum;

static void* sUnk8085FA78[VF_DRIVE_MAX];

static inline void* AllocFromHeap(u32 size) {
    if (sHeap == NULL) {
        return NULL;
    }
    return MEMAllocFromExpHeapEx(sHeap, size, 32);
}

static inline void FreeToHeap(void* block) {
    if (sHeap != NULL) {
        MEMFreeToExpHeap(sHeap, block);
    }
}

static inline VFDrive* AllocDrives(u32 num) {
    if (sHeap == NULL) {
        return NULL;
    }
    return MEMAllocFromExpHeapEx(sHeap, num * sizeof(VFDrive), 32);
}

static inline VFDrive* GetDrives(void) {
    if (sDriveNum != 0 && sDrives != NULL) {
        return sDrives;
    }
    return NULL;
}

static inline void InitDriveHeap(VFDriveHeap* heap) {
    if (heap != NULL) {
        heap->heap = NULL;
        heap->mUnk04 = 0;
        heap->mUnk08 = NULL;
        heap->mUnk0C = NULL;
    }
}

static inline void FinishDriveHeap(VFDriveHeap* heap) {
    if (heap != NULL) {
        if (heap->mUnk08 != NULL && heap->heap != NULL) {
            MEMFreeToExpHeap(heap->heap, heap->mUnk08);
        }
        if (heap->mUnk0C != NULL && heap->heap != NULL) {
            MEMFreeToExpHeap(heap->heap, heap->mUnk0C);
        }
        InitDriveHeap(heap);
    }
}

static inline void InitDrive(VFDrive* drive) {
    VFipf_memset(drive, 0, sizeof(VFDrive));
    InitDriveHeap(&drive->heap);
}

static inline void FinishDrive(VFDrive* drive) {
    VFDriveHeap* driveHeap;
    MEMiHeapHead* heap;

    if (drive != NULL) {
        driveHeap = &drive->heap;
        heap = driveHeap->heap;
        FinishDriveHeap(driveHeap);
        if (heap != sHeap && heap != NULL) {
            MEMDestroyExpHeap(heap);
        }
    }
}

static inline void InitDrives(void) {
    VFDrive* drive;
    VFDrive* end;

    if (sDrives == NULL) {
        sDrives = AllocDrives(sDriveNum);
    }
    drive = GetDrives();
    end = drive + sDriveNum;
    for (; drive != end; drive++) {
        InitDrive(drive);
    }
}

static inline void DestroyDrives(VFDrive* drive, u32 num) {
    VFDrive* end;

    if (drive != NULL) {
        end = drive + num;
        for (; drive != end; drive++) {
            FinishDrive(drive);
        }
    }
}

static inline void FinishDrives(void) {
    if (sDrives != NULL) {
        DestroyDrives(GetDrives(), sDriveNum);
        FreeToHeap(sDrives);
        sDrives = NULL;
    }
}

static inline void InitUnk8085FA78(u32 num) {
    u32 i;

    if (!sUnk80880474) {
        for (i = 0; i < num; i++) {
            sUnk8085FA78[i] = AllocFromHeap(UNK_8085FA78_SIZE);
        }
        sUnk80880474 = TRUE;
    }
}

static inline void FinishUnk8085FA78(u32 num) {
    u32 i;

    if (sUnk80880474) {
        for (i = 0; i < num; i++) {
            if (sUnk8085FA78[i] != NULL) {
                FreeToHeap(sUnk8085FA78[i]);
                sUnk8085FA78[i] = NULL;
            }
        }
        sUnk80880474 = FALSE;
    }
}

void VFSysInit(void* heapStart, u32 heapSize) {
    u32 num = heapSize / HEAP_SIZE_PER_DRIVE;

    if (heapStart != NULL && heapSize != 0 && sHeap == NULL) {
        sHeap = MEMCreateExpHeapEx(heapStart, heapSize, 0);
    }

    sDriveNum = num > VF_DRIVE_MAX ? VF_DRIVE_MAX : num;
    InitDrives();
    InitUnk8085FA78(sDriveNum);
    dCommon_initDriveInfo();
    sUnk8088046C = 0;
    sUnk80880484 = 2;
    sUnk80880480 = 8;
    VFi_InitSDWrok();
}

// 0x806A68F0
void VFSysFinalize(void) {
    FinishDrives();
    FinishUnk8085FA78(sDriveNum);
    if (sHeap != NULL) {
        MEMDestroyExpHeap(sHeap);
        sHeap = NULL;
    }
    sDriveNum = 0;
}

// 0x806A6A80: sets a value and returns the previous one
u32 VFSysSetTimeStampCallback(u32 value) {
    u32 old = sUnk8088047C;

    sUnk8088047C = value;
    return old;
}
