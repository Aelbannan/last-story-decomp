#include <THP.h>
#include <revolution/BASE.h>
#include <revolution/OS.h>

// The two inverse DCT functions and the three Huffman decoders are written in assembly language in the SDK and are not
// here: 0x805E52E0, 0x805E5770, 0x805E60C0, 0x805E6740 and 0x805E6DE0.

// clang-format off
const char* __THPVersion = "<< RVL_SDK - THP \trelease build: Aug 23 2010 17:28:21 (0x4302_145) >>";
// clang-format on

#define THP_ALIGN32 __attribute__((aligned(32)))

typedef u8 THPSample;
typedef s16 THPCoeff;

// sizeof 0xE0
typedef struct THPHuffmanTab {
    u8 quick[32];      // at 0x0
    u8 increment[32];  // at 0x20
    u8* Vij;           // at 0x40
    s32 maxCode[18];   // at 0x44
    s32 valPtr[17];    // at 0x8C
    char pad[16];      // at 0xD0
} THPHuffmanTab;

typedef struct THPComponent {
    u8 quantizationTableSelector;  // at 0x0
    u8 DCTableSelector;            // at 0x1
    u8 ACTableSelector;            // at 0x2
    s16 predDC;                    // at 0x4
} THPComponent;

// sizeof 0x6BC
typedef struct THPFileInfo {
    f32 quantTabs[3][64];          // at 0x0
    THPHuffmanTab huffmanTabs[4];  // at 0x300
    THPComponent components[3];    // at 0x680
    u16 xPixelSize;                // at 0x692
    u16 yPixelSize;                // at 0x694
    u16 xMCU;                      // at 0x696
    u16 decompressedY;             // at 0x698
    u8* c;                         // at 0x69C
    u32 currByte;                  // at 0x6A0
    u32 cnt;                       // at 0x6A4
    u8 validHuffmanTabs;           // at 0x6A8
    u8 RST;                        // at 0x6A9
    u16 nMCU;                      // at 0x6AA
    u16 currMCU;                   // at 0x6AC
    THPSample* dLC[3];             // at 0x6B0
} THPFileInfo;

static u8 __THPReadFrameHeader(void);
static u8 __THPReadScaneHeader(void);
static u8 __THPReadQuantizationTable(void);
static u8 __THPReadHuffmanTableSpecification(void);
static void __THPHuffGenerateSizeTable(void);
static void __THPHuffGenerateCodeTable(void);
static void __THPHuffGenerateDecoderTables(u8 tabIndex);
static void __THPPrepBitStream(void);
static void __THPDecompressiMCURow512x448(void);
static void __THPDecompressiMCURow640x480(void);
static void __THPDecompressiMCURowNxN(void);

static void __THPDecompressYUV(void* tileY, void* tileU, void* tileV);

// Assembly language
void __THPInverseDCTNoYPos(THPCoeff* in, u32 xPos);
void __THPInverseDCTY8(THPCoeff* in, u32 xPos);
void __THPHuffDecodeDCTCompY(THPFileInfo* info, THPCoeff* block);
void __THPHuffDecodeDCTCompU(THPFileInfo* info, THPCoeff* block);
void __THPHuffDecodeDCTCompV(THPFileInfo* info, THPCoeff* block);

static const u8 __THPJpegNaturalOrder[80] = {
    0,  1,  8,  16, 9,  2,  3,  10, 17, 24, 32, 25, 18, 11, 4,  5,  12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13,
    6,  7,  14, 21, 28, 35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51, 58, 59, 52, 45, 38, 31,
    39, 46, 53, 60, 61, 54, 47, 55, 62, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63, 63,
};

static const f64 __THPAANScaleFactor[8] = {
    1.0, 1.387039845, 1.306562965, 1.175875602, 1.0, 0.785694958, 0.541196100, 0.275899379,
};

static THPHuffmanTab* Ydchuff THP_ALIGN32;
static THPHuffmanTab* Udchuff THP_ALIGN32;
static THPHuffmanTab* Vdchuff THP_ALIGN32;
static THPHuffmanTab* Yachuff THP_ALIGN32;
static THPHuffmanTab* Uachuff THP_ALIGN32;
static THPHuffmanTab* Vachuff THP_ALIGN32;

static u8* __THPHuffmanBits;
static u8* __THPHuffmanSizeTab;
static u16* __THPHuffmanCodeTab;
static THPSample* Gbase THP_ALIGN32;
static u32 Gwid THP_ALIGN32;
static f32* Gq THP_ALIGN32;
static u8* __THPLCWork640[3];
static u8* __THPLCWork512[3];
static u8* __THPWorkArea;
static THPCoeff* __THPMCUBuffer[6];
static THPFileInfo* __THPInfo;
static BOOL __THPInitFlag = FALSE;

s32 THPVideoDecode(u8* file, u8* tileY, u8* tileU, u8* tileV, u8* work) {
    u8 status;
    BOOL allDone;
    THPCoeff* buffer;

    if (file == NULL) {
        goto errNoInput;
    }
    if (tileY == NULL || tileU == NULL || tileV == NULL) {
        goto errNoOutput;
    }
    if (work == NULL) {
        goto errNoWork;
    }
    if (!(PPCMfhid2() & 0x10000000)) {
        goto errLCNotEnabled;
    }
    if (__THPInitFlag == FALSE) {
        goto errNotInitialized;
    }

    __THPWorkArea = work;
    __THPInfo = (THPFileInfo*)ROUND_UP((u32)__THPWorkArea, 32);
    __THPWorkArea = (u8*)__THPInfo + sizeof(THPFileInfo);
    DCZeroRange(__THPInfo, sizeof(THPFileInfo));
    __THPInfo->cnt = 33;
    __THPInfo->decompressedY = 0;
    __THPInfo->c = file;
    allDone = FALSE;

    for (;;) {
        if (*(__THPInfo->c)++ != 0xFF) {
            goto errBadSyntax;
        }
        while (*__THPInfo->c == 0xFF) {
            (__THPInfo->c)++;
        }

        status = *(__THPInfo->c)++;

        switch (status) {
        case 0xC4:
            status = __THPReadHuffmanTableSpecification();
            if (status != 0) {
                goto errBadStatus;
            }
            break;
        case 0xC0:
            status = __THPReadFrameHeader();
            if (status != 0) {
                goto errBadStatus;
            }
            break;
        case 0xDD:
            __THPInfo->RST = 1;
            __THPInfo->c += 2;
            __THPInfo->nMCU = (u16)(__THPInfo->c[0] << 8 | __THPInfo->c[1]);
            __THPInfo->c += 2;
            __THPInfo->currMCU = __THPInfo->nMCU;
            break;
        case 0xDB:
            status = __THPReadQuantizationTable();
            if (status != 0) {
                goto errBadStatus;
            }
            break;
        case 0xDA:
            status = __THPReadScaneHeader();
            if (status != 0) {
                goto errBadStatus;
            }
            allDone = TRUE;
            break;
        case 0xE0:
        case 0xE1:
        case 0xE2:
        case 0xE3:
        case 0xE4:
        case 0xE5:
        case 0xE6:
        case 0xE7:
        case 0xE8:
        case 0xE9:
        case 0xEA:
        case 0xEB:
        case 0xEC:
        case 0xED:
        case 0xEE:
        case 0xEF:
        case 0xFE:
            __THPInfo->c += (__THPInfo->c[0] << 8 | __THPInfo->c[1]);
            break;
        case 0xD8:
            break;
        default:
            goto errUnsupportedMarker;
        }

        if (allDone) {
            break;
        }
    }

    buffer = (THPCoeff*)ROUND_UP((u32)__THPWorkArea, 32);
    __THPMCUBuffer[0] = buffer;
    __THPMCUBuffer[1] = buffer + 64;
    __THPMCUBuffer[2] = buffer + 64 * 2;
    __THPMCUBuffer[3] = buffer + 64 * 3;
    __THPMCUBuffer[4] = buffer + 64 * 4;
    __THPMCUBuffer[5] = buffer + 64 * 5;

    __THPDecompressYUV(tileY, tileU, tileV);
    return 0;

errNoInput:
    return 25;
errNoOutput:
    return 27;
errNoWork:
    return 26;
errUnsupportedMarker:
    return 11;
errBadSyntax:
    return 3;
errBadStatus:
    return status;
errLCNotEnabled:
    return 28;
errNotInitialized:
    return 29;
}

static u8 __THPReadFrameHeader(void) {
    u8 i;
    u8 value;

    __THPInfo->c += 2;

    value = *(__THPInfo->c)++;
    if (value != 8) {
        return 10;
    }

    __THPInfo->yPixelSize = (u16)(__THPInfo->c[0] << 8 | __THPInfo->c[1]);
    __THPInfo->c += 2;
    __THPInfo->xPixelSize = (u16)(__THPInfo->c[0] << 8 | __THPInfo->c[1]);
    __THPInfo->c += 2;

    value = *(__THPInfo->c)++;
    if (value != 3) {
        return 12;
    }

    for (i = 0; i < 3; i++) {
        __THPInfo->c += 1;
        value = *(__THPInfo->c)++;
        if ((i == 0 && value != 0x22) || (i > 0 && value != 0x11)) {
            return 19;
        }
        __THPInfo->components[i].quantizationTableSelector = *(__THPInfo->c)++;
    }

    return 0;
}

static u8 __THPReadScaneHeader(void) {
    u8 i;
    u8 value;

    __THPInfo->c += 2;

    value = *(__THPInfo->c)++;
    if (value != 3) {
        return 12;
    }

    for (i = 0; i < 3; i++) {
        __THPInfo->c += 1;
        value = *(__THPInfo->c)++;
        __THPInfo->components[i].DCTableSelector = (u8)(value >> 4);
        __THPInfo->components[i].ACTableSelector = (u8)(value & 15);

        if ((__THPInfo->validHuffmanTabs & (1 << (value >> 4))) == 0) {
            return 15;
        }
        if ((__THPInfo->validHuffmanTabs & (1 << ((value & 15) + 1))) == 0) {
            return 15;
        }
    }

    __THPInfo->c += 3;
    __THPInfo->xMCU = (u16)((__THPInfo->xPixelSize + 15) / 16);
    __THPInfo->components[0].predDC = 0;
    __THPInfo->components[1].predDC = 0;
    __THPInfo->components[2].predDC = 0;

    return 0;
}

static u8 __THPReadQuantizationTable(void) {
    u16 length;
    u16 id;
    u16 i;
    u16 row;
    u16 col;
    f32 q[64];

    length = (u16)(__THPInfo->c[0] << 8 | __THPInfo->c[1]);
    __THPInfo->c += 2;
    length -= 2;

    for (;;) {
        id = *(__THPInfo->c)++;

        for (i = 0; i < 64; i++) {
            q[__THPJpegNaturalOrder[i]] = (f32)(*(__THPInfo->c)++);
        }

        i = 0;
        for (row = 0; row < 8; row++) {
            for (col = 0; col < 8; col++) {
                __THPInfo->quantTabs[id][i] = (f32)((f64)q[i] * __THPAANScaleFactor[row] * __THPAANScaleFactor[col]);
                i++;
            }
        }

        length -= 65;
        if (length == 0) {
            break;
        }
    }

    return 0;
}

static u8 __THPReadHuffmanTableSpecification(void) {
    u8 tClass;
    u8 id;
    u8 i;
    u8 tabIndex;
    u16 length;
    u16 numVij;

    __THPHuffmanSizeTab = __THPWorkArea;
    __THPHuffmanCodeTab = (u16*)((u32)__THPWorkArea + 256 + 1);
    length = (u16)(__THPInfo->c[0] << 8 | __THPInfo->c[1]);
    __THPInfo->c += 2;
    length -= 2;

    for (;;) {
        i = *(__THPInfo->c)++;
        id = (u8)(i & 15);
        tClass = (u8)(i >> 4);
        __THPHuffmanBits = __THPInfo->c;
        tabIndex = (u8)((id << 1) + tClass);

        numVij = 0;
        for (i = 0; i < 16; i++) {
            numVij += *(__THPInfo->c)++;
        }

        __THPInfo->huffmanTabs[tabIndex].Vij = __THPInfo->c;
        __THPInfo->c += numVij;

        __THPHuffGenerateSizeTable();
        __THPHuffGenerateCodeTable();
        __THPHuffGenerateDecoderTables(tabIndex);
        __THPInfo->validHuffmanTabs |= 1 << tabIndex;
        length -= 17 + numVij;

        if (length == 0) {
            break;
        }
    }

    return 0;
}

static void __THPHuffGenerateSizeTable(void) {
    s32 p = 0;
    s32 l;
    s32 i;

    for (l = 1; l <= 16; l++) {
        i = __THPHuffmanBits[l - 1];
        while (i--) {
            __THPHuffmanSizeTab[p++] = (u8)l;
        }
    }

    __THPHuffmanSizeTab[p] = 0;
}

static void __THPHuffGenerateCodeTable(void) {
    u8 si;
    u16 p = 0;
    u16 code = 0;

    si = __THPHuffmanSizeTab[0];

    while (__THPHuffmanSizeTab[p]) {
        while (__THPHuffmanSizeTab[p] == si) {
            __THPHuffmanCodeTab[p++] = code;
            code++;
        }

        code <<= 1;
        si++;
    }
}

static void __THPHuffGenerateDecoderTables(u8 tabIndex) {
    s32 p;
    s32 l;
    THPHuffmanTab* h;

    p = 0;
    h = &__THPInfo->huffmanTabs[tabIndex];

    for (l = 1; l <= 16; l++) {
        if (__THPHuffmanBits[l - 1]) {
            h->valPtr[l] = p - __THPHuffmanCodeTab[p];
            p += __THPHuffmanBits[l - 1];
            h->maxCode[l] = __THPHuffmanCodeTab[p - 1];
        } else {
            h->maxCode[l] = -1;
            h->valPtr[l] = -1;
        }
    }

    h->maxCode[17] = 0xFFFFF;
}

static void __THPPrepBitStream(void) {
    u32* ptr;
    u32 offset;
    u32 i;
    u32 j;
    u32 k;

    ptr = (u32*)((u32)__THPInfo->c & 0xFFFFFFFC);
    offset = (u32)__THPInfo->c & 3;

    if (__THPInfo->cnt != 33) {
        __THPInfo->cnt -= (3 - offset) * 8;
    } else {
        __THPInfo->cnt = (offset * 8) + 1;
    }

    __THPInfo->c = (u8*)ptr;
    __THPInfo->currByte = *ptr;

    for (i = 0; i < 4; i++) {
        if (__THPInfo->validHuffmanTabs & (1 << i)) {
            for (j = 0; j < 32; j++) {
                __THPInfo->huffmanTabs[i].quick[j] = 0xFF;

                for (k = 0; k < 5; k++) {
                    s32 code = j >> (4 - k);

                    if (code <= __THPInfo->huffmanTabs[i].maxCode[k + 1]) {
                        __THPInfo->huffmanTabs[i].quick[j] =
                            __THPInfo->huffmanTabs[i].Vij[code + __THPInfo->huffmanTabs[i].valPtr[k + 1]];
                        __THPInfo->huffmanTabs[i].increment[j] = (u8)(k + 1);
                        k = 99;
                    }
                }
            }
        }
    }

    {
        s32 YdcTab;
        s32 UdcTab;
        s32 VdcTab;
        s32 YacTab;
        s32 UacTab;
        s32 VacTab;

        YdcTab = __THPInfo->components[0].DCTableSelector << 1;
        UdcTab = __THPInfo->components[1].DCTableSelector << 1;
        VdcTab = __THPInfo->components[2].DCTableSelector << 1;

        YacTab = (__THPInfo->components[0].ACTableSelector << 1) + 1;
        UacTab = (__THPInfo->components[1].ACTableSelector << 1) + 1;
        VacTab = (__THPInfo->components[2].ACTableSelector << 1) + 1;

        Ydchuff = &__THPInfo->huffmanTabs[YdcTab];
        Udchuff = &__THPInfo->huffmanTabs[UdcTab];
        Vdchuff = &__THPInfo->huffmanTabs[VdcTab];

        Yachuff = &__THPInfo->huffmanTabs[YacTab];
        Uachuff = &__THPInfo->huffmanTabs[UacTab];
        Vachuff = &__THPInfo->huffmanTabs[VacTab];
    }
}

// The original also saves GQR5 and GQR6, sets them to 0x00070007 and 0x3D043D04 and restores them at the end, with
// assembly language that is not here.
static void __THPDecompressYUV(void* tileY, void* tileU, void* tileV) {
    u16 currentY;
    u16 targetY;

    __THPInfo->dLC[0] = (THPSample*)tileY;
    __THPInfo->dLC[1] = (THPSample*)tileU;
    __THPInfo->dLC[2] = (THPSample*)tileV;

    currentY = __THPInfo->decompressedY;
    targetY = __THPInfo->yPixelSize;

    __THPPrepBitStream();

    if (__THPInfo->xPixelSize == 512 && targetY == 448) {
        while (currentY < targetY) {
            __THPDecompressiMCURow512x448();
            currentY += 16;
        }
    } else if (__THPInfo->xPixelSize == 640 && targetY == 480) {
        while (currentY < targetY) {
            __THPDecompressiMCURow640x480();
            currentY += 16;
        }
    } else {
        while (currentY < targetY) {
            __THPDecompressiMCURowNxN();
            currentY += 16;
        }
    }
}

static void __THPDecompressiMCURow512x448(void) {
    u8 num;
    u32 xPos;
    THPComponent* comp;

    LCQueueWait(3);

    for (num = 0; num < __THPInfo->xMCU; num++) {
        __THPHuffDecodeDCTCompY(__THPInfo, __THPMCUBuffer[0]);
        __THPHuffDecodeDCTCompY(__THPInfo, __THPMCUBuffer[1]);
        __THPHuffDecodeDCTCompY(__THPInfo, __THPMCUBuffer[2]);
        __THPHuffDecodeDCTCompY(__THPInfo, __THPMCUBuffer[3]);
        __THPHuffDecodeDCTCompU(__THPInfo, __THPMCUBuffer[4]);
        __THPHuffDecodeDCTCompV(__THPInfo, __THPMCUBuffer[5]);

        comp = &__THPInfo->components[0];
        Gbase = __THPLCWork512[0];
        xPos = (u32)(num * 16);
        Gwid = 512;
        Gq = __THPInfo->quantTabs[comp->quantizationTableSelector];
        __THPInverseDCTNoYPos(__THPMCUBuffer[0], xPos);
        __THPInverseDCTNoYPos(__THPMCUBuffer[1], xPos + 8);
        __THPInverseDCTY8(__THPMCUBuffer[2], xPos);
        __THPInverseDCTY8(__THPMCUBuffer[3], xPos + 8);

        comp = &__THPInfo->components[1];
        Gbase = __THPLCWork512[1];
        xPos /= 2;
        Gwid = 256;
        Gq = __THPInfo->quantTabs[comp->quantizationTableSelector];
        __THPInverseDCTNoYPos(__THPMCUBuffer[4], xPos);

        comp = &__THPInfo->components[2];
        Gbase = __THPLCWork512[2];
        Gq = __THPInfo->quantTabs[comp->quantizationTableSelector];
        __THPInverseDCTNoYPos(__THPMCUBuffer[5], xPos);

        if (__THPInfo->RST != 0) {
            if ((--__THPInfo->currMCU) == 0) {
                __THPInfo->currMCU = __THPInfo->nMCU;
                __THPInfo->cnt = 1 + ((__THPInfo->cnt + 6) & 0xFFFFFFF8);

                if (__THPInfo->cnt > 33) {
                    __THPInfo->cnt = 33;
                }

                __THPInfo->components[0].predDC = 0;
                __THPInfo->components[1].predDC = 0;
                __THPInfo->components[2].predDC = 0;
            }
        }
    }

    LCStoreData(__THPInfo->dLC[0], __THPLCWork512[0], 0x2000);
    LCStoreData(__THPInfo->dLC[1], __THPLCWork512[1], 0x800);
    LCStoreData(__THPInfo->dLC[2], __THPLCWork512[2], 0x800);

    __THPInfo->dLC[0] += 0x2000;
    __THPInfo->dLC[1] += 0x800;
    __THPInfo->dLC[2] += 0x800;
}

static void __THPDecompressiMCURow640x480(void) {
    u8 num;
    u32 xPos;
    THPComponent* comp;

    LCQueueWait(3);

    for (num = 0; num < __THPInfo->xMCU; num++) {
        __THPHuffDecodeDCTCompY(__THPInfo, __THPMCUBuffer[0]);
        __THPHuffDecodeDCTCompY(__THPInfo, __THPMCUBuffer[1]);
        __THPHuffDecodeDCTCompY(__THPInfo, __THPMCUBuffer[2]);
        __THPHuffDecodeDCTCompY(__THPInfo, __THPMCUBuffer[3]);
        __THPHuffDecodeDCTCompU(__THPInfo, __THPMCUBuffer[4]);
        __THPHuffDecodeDCTCompV(__THPInfo, __THPMCUBuffer[5]);

        comp = &__THPInfo->components[0];
        Gbase = __THPLCWork640[0];
        xPos = (u32)(num * 16);
        Gwid = 640;
        Gq = __THPInfo->quantTabs[comp->quantizationTableSelector];
        __THPInverseDCTNoYPos(__THPMCUBuffer[0], xPos);
        __THPInverseDCTNoYPos(__THPMCUBuffer[1], xPos + 8);
        __THPInverseDCTY8(__THPMCUBuffer[2], xPos);
        __THPInverseDCTY8(__THPMCUBuffer[3], xPos + 8);

        comp = &__THPInfo->components[1];
        Gbase = __THPLCWork640[1];
        xPos /= 2;
        Gwid = 320;
        Gq = __THPInfo->quantTabs[comp->quantizationTableSelector];
        __THPInverseDCTNoYPos(__THPMCUBuffer[4], xPos);

        comp = &__THPInfo->components[2];
        Gbase = __THPLCWork640[2];
        Gq = __THPInfo->quantTabs[comp->quantizationTableSelector];
        __THPInverseDCTNoYPos(__THPMCUBuffer[5], xPos);

        if (__THPInfo->RST != 0) {
            __THPInfo->currMCU--;
            if (__THPInfo->currMCU == 0) {
                __THPInfo->currMCU = __THPInfo->nMCU;
                __THPInfo->cnt = 1 + ((__THPInfo->cnt + 6) & 0xFFFFFFF8);

                if (__THPInfo->cnt > 32) {
                    __THPInfo->cnt = 33;
                }

                __THPInfo->components[0].predDC = 0;
                __THPInfo->components[1].predDC = 0;
                __THPInfo->components[2].predDC = 0;
            }
        }
    }

    LCStoreData(__THPInfo->dLC[0], __THPLCWork640[0], 0x2800);
    LCStoreData(__THPInfo->dLC[1], __THPLCWork640[1], 0xA00);
    LCStoreData(__THPInfo->dLC[2], __THPLCWork640[2], 0xA00);

    __THPInfo->dLC[0] += 0x2800;
    __THPInfo->dLC[1] += 0xA00;
    __THPInfo->dLC[2] += 0xA00;
}

static void __THPDecompressiMCURowNxN(void) {
    u8 num;
    u32 xPos;
    u32 width;
    THPComponent* comp;

    width = __THPInfo->xPixelSize;
    LCQueueWait(3);

    for (num = 0; num < __THPInfo->xMCU; num++) {
        __THPHuffDecodeDCTCompY(__THPInfo, __THPMCUBuffer[0]);
        __THPHuffDecodeDCTCompY(__THPInfo, __THPMCUBuffer[1]);
        __THPHuffDecodeDCTCompY(__THPInfo, __THPMCUBuffer[2]);
        __THPHuffDecodeDCTCompY(__THPInfo, __THPMCUBuffer[3]);
        __THPHuffDecodeDCTCompU(__THPInfo, __THPMCUBuffer[4]);
        __THPHuffDecodeDCTCompV(__THPInfo, __THPMCUBuffer[5]);

        comp = &__THPInfo->components[0];
        Gbase = __THPLCWork640[0];
        xPos = (u32)(num * 16);
        Gwid = width;
        Gq = __THPInfo->quantTabs[comp->quantizationTableSelector];
        __THPInverseDCTNoYPos(__THPMCUBuffer[0], xPos);
        __THPInverseDCTNoYPos(__THPMCUBuffer[1], xPos + 8);
        __THPInverseDCTY8(__THPMCUBuffer[2], xPos);
        __THPInverseDCTY8(__THPMCUBuffer[3], xPos + 8);

        comp = &__THPInfo->components[1];
        Gbase = __THPLCWork640[1];
        xPos /= 2;
        Gwid = width / 2;
        Gq = __THPInfo->quantTabs[comp->quantizationTableSelector];
        __THPInverseDCTNoYPos(__THPMCUBuffer[4], xPos);

        comp = &__THPInfo->components[2];
        Gbase = __THPLCWork640[2];
        Gq = __THPInfo->quantTabs[comp->quantizationTableSelector];
        __THPInverseDCTNoYPos(__THPMCUBuffer[5], xPos);

        if (__THPInfo->RST != 0) {
            __THPInfo->currMCU--;
            if (__THPInfo->currMCU == 0) {
                __THPInfo->currMCU = __THPInfo->nMCU;
                __THPInfo->cnt = 1 + ((__THPInfo->cnt + 6) & 0xFFFFFFF8);

                if (__THPInfo->cnt > 32) {
                    __THPInfo->cnt = 33;
                }

                __THPInfo->components[0].predDC = 0;
                __THPInfo->components[1].predDC = 0;
                __THPInfo->components[2].predDC = 0;
            }
        }
    }

    LCStoreData(__THPInfo->dLC[0], __THPLCWork640[0], 4 * 64 * (width / 16));
    LCStoreData(__THPInfo->dLC[1], __THPLCWork640[1], 64 * (width / 16));
    LCStoreData(__THPInfo->dLC[2], __THPLCWork640[2], 64 * (width / 16));

    __THPInfo->dLC[0] += 4 * 64 * (width / 16);
    __THPInfo->dLC[1] += 64 * (width / 16);
    __THPInfo->dLC[2] += 64 * (width / 16);
}

BOOL THPInit(void) {
    u8* base;

    OSRegisterVersion(__THPVersion);

    base = (u8*)0xE0000000;

    __THPLCWork512[0] = base;
    base += 0x2000;
    __THPLCWork512[1] = base;
    base += 0x800;
    __THPLCWork512[2] = base;

    base = (u8*)0xE0000000;
    __THPLCWork640[0] = base;
    base += 0x2A00;
    __THPLCWork640[1] = base;
    base += 0xA80;
    __THPLCWork640[2] = base;

    OSInitFastCast();

    __THPInitFlag = TRUE;
    return TRUE;
}
