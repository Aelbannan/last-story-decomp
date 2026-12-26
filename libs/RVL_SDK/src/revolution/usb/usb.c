#include <revolution/IPC.h>
#include <revolution/OS.h>
#include <revolution/USB.h>

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#define IUSB_HEAP_SIZE 0x4000
#define IUSB_ALIGN 32
#define IUSB_MAX_CLEAN 8

// USB is little endian
#define USB_SWAP16(x) (((x) & 0xFF) << 8 | ((x) & 0xFF00) >> 8)

// Types of the vectored requests to the USB drivers of IOS
#define IUSB_IOCTLV_CTRL_MSG 0
#define IUSB_IOCTLV_BLK_MSG 1
#define IUSB_IOCTLV_INTR_MSG 2
#define IUSB_IOCTLV_LONG_BLK_MSG 10

typedef struct IUSBRequest {
    USBCallback callback;        // at 0x0
    USBISOCallback isoCallback;  // at 0x4
    void* callbackArg;           // at 0x8
    void* isoCallbackArg;        // at 0xC
    char unk10[0x14 - 0x10];     //
    void* clean[IUSB_MAX_CLEAN]; // at 0x14
    u32 nclean;                  // at 0x34
    char unk38[0x40 - 0x38];     //
    union {
        char path[64];
        struct {
            void* buffer;
            u16 length;
        };
    }; // at 0x40
} IUSBRequest;

s32 lbl_8087EBA8 = -1;   // heap handle
u8 lbl_8087EBAC = TRUE;  // error output on
u8 lbl_808801F8;         // log output on
void* lbl_808801F4;      // end of the IPC arena
void* lbl_808801F0;      // start of the heap in the IPC arena

void USB_LOG(const char* msg, ...) {
    va_list list;

    if (lbl_808801F8) {
        OSReport("USB: ");
        va_start(list, msg);
        vprintf(msg, list);
        va_end(list);
    }
}

void USB_ERR(const char* msg, ...) {
    va_list list;

    if (lbl_8087EBAC) {
        OSReport("USB ERR: ");
        va_start(list, msg);
        vprintf(msg, list);
        va_end(list);
    }
}

static inline void* iusbAlloc(u32 size) {
    void* block = iosAllocAligned(lbl_8087EBA8, size, IUSB_ALIGN);

    if (block == NULL) {
        USB_ERR("iosAllocAligned(%d, %u) failed: %d\n", lbl_8087EBA8, size, block);
    }
    return block;
}

static inline void iusbFree(void* block) {
    if (block != NULL) {
        s32 error = iosFree(lbl_8087EBA8, block);

        if (error < 0) {
            USB_ERR("iosFree(%d, 0x%x) failed: %d\n", lbl_8087EBA8, block, error);
        }
    }
}

IPCResult IUSB_OpenLib(void) {
    s32 result = IPC_RESULT_OK;
    BOOL enabled = OSDisableInterrupts();

    if (lbl_8087EBA8 != -1) {
        USB_LOG("Library is already initialized. Heap Id = %d\n", lbl_8087EBA8);
        goto out;
    }

    if (lbl_808801F0 == NULL) {
        lbl_808801F0 = IPCGetBufferLo();
        lbl_808801F4 = IPCGetBufferHi();

        USB_LOG("iusb size: %d lo: %x hi: %x\n", sizeof(IUSBRequest), lbl_808801F0,
                lbl_808801F4);

        if ((u8*)lbl_808801F0 + IUSB_HEAP_SIZE > (u8*)lbl_808801F4) {
            USB_ERR("Not enough IPC arena\n");
            result = IPC_RESULT_ALLOC_FAILED;
            goto out;
        }

        IPCSetBufferLo((u8*)lbl_808801F0 + IUSB_HEAP_SIZE);
    }

    lbl_8087EBA8 = iosCreateHeap(lbl_808801F0, IUSB_HEAP_SIZE);
    if (lbl_8087EBA8 < 0) {
        USB_ERR("Not enough heaps\n");
        result = IPC_RESULT_ALLOC_FAILED;
    }

out:
    OSRestoreInterrupts(enabled);
    return result;
}

IPCResult IUSB_CloseLib(void) {
    return IPC_RESULT_OK;
}

static s32 _intrBlkCtrlIsoCb(s32 result, void* arg) {
    u32 i;
    IUSBRequest* req = arg;

    USB_LOG("_intrBlkCtrlIsoCb returned: %d\n", result);
    USB_LOG("_intrBlkCtrlIsoCb: nclean = %d\n", req->nclean);

    if (req->nclean != 2 && req->nclean != 3 && req->nclean != 4 &&
        req->nclean != 7 && req->nclean != 0) {
        USB_ERR("__intrBlkCtrlIsoCb: got invalid nclean\n");
    } else {
        for (i = 0; i < req->nclean; i++) {
            USB_LOG("Freeing clean[%d] = %x\n", i, req->clean[i]);
            iusbFree(req->clean[i]);
        }

        req->nclean = 0;
    }

    USB_LOG("cb = %x cbArg = %x\n", req->callback, req->callbackArg);

    if (req->callback != NULL) {
        req->callback(result, req->callbackArg);
    } else if (req->isoCallback != NULL) {
        USB_LOG("calling iso callback\n");
        req->isoCallback(result, req->isoCallbackArg, req->callbackArg);
    }

    iusbFree(req);
    return result;
}

IPCResult IUSB_OpenDeviceIds(const char* interface, u16 vid, u16 pid,
                             IPCResult* resultOut) {
    s32 result;
    IUSBRequest* req = NULL;

    if (resultOut == NULL) {
        result = IPC_RESULT_INVALID_INTERNAL;
        goto out;
    }

    req = iusbAlloc(sizeof(IUSBRequest));
    if (req == NULL) {
        USB_ERR("OpenDeviceIds: Not enough memory\n");
        result = IPC_RESULT_ALLOC_FAILED;
        goto out;
    }

    memset(req, 0, sizeof(IUSBRequest));
    snprintf(req->path, sizeof(req->path), "/dev/usb/%s/%x/%x", interface, vid,
             pid);
    USB_LOG("OpenDevice - %s\n", req->path);

    result = IOS_Open(req->path, IPC_OPEN_NONE);
    USB_LOG("OpenDevice returned: %d\n", result);
    *resultOut = result;

out:
    iusbFree(req);
    return result;
}

IPCResult IUSB_CloseDeviceAsync(s32 fd, USBCallback callback,
                                void* callbackArg) {
    s32 result;
    IUSBRequest* req;

    USB_LOG("CloseDevice\n");

    req = iusbAlloc(sizeof(IUSBRequest));
    if (req == NULL) {
        USB_ERR("CloseDeviceAsync: Not enough memory\n");
        result = IPC_RESULT_ALLOC_FAILED;
        goto out;
    }

    memset(req, 0, sizeof(IUSBRequest));
    req->callback = callback;
    req->callbackArg = callbackArg;
    req->nclean = 0;

    result = IOS_CloseAsync(fd, _intrBlkCtrlIsoCb, req);
    USB_LOG("CloseDevice returned: %d\n", result);
    if (result < 0) {
        iusbFree(req);
    }

out:
    return result;
}

static s32 __LongBlkMsgInt(s32 fd, u32 endpoint, u32 length, void* buffer,
                           USBCallback callback, void* callbackArg, u8 async) {
    s32 result;
    IPCIOVector* vectors;
    u8* endpointArg;
    u32* lengthArg;
    IUSBRequest* req;

    vectors = iusbAlloc(3 * IUSB_ALIGN);
    endpointArg = iusbAlloc(IUSB_ALIGN);
    lengthArg = iusbAlloc(IUSB_ALIGN);

    if (vectors == NULL || endpointArg == NULL || lengthArg == NULL) {
        USB_ERR("__LongBlkMsgInt: Not enough memory\n");
        result = IPC_RESULT_ALLOC_FAILED;
        goto out;
    }

    *endpointArg = endpoint;
    *lengthArg = length;

    vectors[0].base = endpointArg;
    vectors[0].length = sizeof(u8);
    vectors[1].base = lengthArg;
    vectors[1].length = sizeof(u32);
    vectors[2].base = buffer;
    vectors[2].length = length;

    DCFlushRange(endpointArg, IUSB_ALIGN);
    DCFlushRange(lengthArg, IUSB_ALIGN);
    DCFlushRange(vectors, 3 * IUSB_ALIGN);

    if (!async) {
        result = IOS_Ioctlv(fd, IUSB_IOCTLV_LONG_BLK_MSG, 2, 1, vectors);
        USB_LOG("Long bulk ioctl returned: %d\n", result);
        goto out;
    }

    req = iusbAlloc(sizeof(IUSBRequest));
    if (req == NULL) {
        USB_ERR("LongBlkMsgInt (async): Not enough memory\n");
        result = IPC_RESULT_ALLOC_FAILED;
        goto out;
    }

    memset(req, 0, sizeof(IUSBRequest));
    req->callback = callback;
    req->callbackArg = callbackArg;
    USB_LOG("longblkmsg: cb = 0x%x cbArg = 0x%x\n", callback, callbackArg);
    req->nclean = 3;
    req->clean[0] = endpointArg;
    req->clean[1] = lengthArg;
    req->clean[2] = vectors;
    req->buffer = buffer;
    req->length = length;

    result = IOS_IoctlvAsync(fd, IUSB_IOCTLV_LONG_BLK_MSG, 2, 1, vectors,
                             _intrBlkCtrlIsoCb, req);
    if (result >= 0) {
        goto done;
    }

    if (result == IPC_RESULT_ALLOC_FAILED) {
        OSReport("%s: IoctlvAsync returned error %d\n", __FUNCTION__, result);
    }
    iusbFree(req);

out:
    iusbFree(endpointArg);
    iusbFree(lengthArg);
    iusbFree(vectors);

done:
    return result;
}

static s32 __IntrBlkMsgInt(s32 fd, u32 endpoint, u32 length, void* buffer,
                           s32 type, USBCallback callback, void* callbackArg,
                           u8 async) {
    s32 result;
    IPCIOVector* vectors;
    u8* endpointArg;
    u16* lengthArg;
    IUSBRequest* req;

    vectors = iusbAlloc(3 * IUSB_ALIGN);
    endpointArg = iusbAlloc(IUSB_ALIGN);
    lengthArg = iusbAlloc(IUSB_ALIGN);

    if (vectors == NULL || endpointArg == NULL || lengthArg == NULL) {
        USB_ERR("__IntrBlkMsgInt: Not enough memory\n");
        result = IPC_RESULT_ALLOC_FAILED;
        goto out;
    }

    *endpointArg = endpoint;
    *lengthArg = length;

    vectors[0].base = endpointArg;
    vectors[0].length = sizeof(u8);
    vectors[1].base = lengthArg;
    vectors[1].length = sizeof(u16);
    vectors[2].base = buffer;
    vectors[2].length = length;

    DCFlushRange(endpointArg, IUSB_ALIGN);
    DCFlushRange(lengthArg, IUSB_ALIGN);
    DCFlushRange(vectors, 3 * IUSB_ALIGN);

    if (!async) {
        result = IOS_Ioctlv(fd, type, 2, 1, vectors);
        USB_LOG("intr/blk ioctl returned: %d\n", result);
        goto out;
    }

    req = iusbAlloc(sizeof(IUSBRequest));
    if (req == NULL) {
        USB_ERR("IntBlkMsgInt (async): Not enough memory\n");
        result = IPC_RESULT_ALLOC_FAILED;
        goto out;
    }

    memset(req, 0, sizeof(IUSBRequest));
    req->callback = callback;
    req->callbackArg = callbackArg;
    USB_LOG("intrblkmsg: cb = 0x%x cbArg = 0x%x\n", callback, callbackArg);
    req->nclean = 3;
    req->clean[0] = endpointArg;
    req->clean[1] = lengthArg;
    req->clean[2] = vectors;
    req->buffer = buffer;
    req->length = length;

    result =
        IOS_IoctlvAsync(fd, type, 2, 1, vectors, _intrBlkCtrlIsoCb, req);
    if (result >= 0) {
        goto done;
    }

    if (result == IPC_RESULT_ALLOC_FAILED) {
        OSReport("%s: IoctlvAsync returned error %d\n", __FUNCTION__, result);
    }
    iusbFree(req);

out:
    iusbFree(endpointArg);
    iusbFree(lengthArg);
    iusbFree(vectors);

done:
    return result;
}

IPCResult IUSB_ReadIntrMsgAsync(s32 fd, u32 endpoint, u32 length, void* buffer,
                                USBCallback callback, void* callbackArg) {
    DCInvalidateRange(buffer, length);
    return __IntrBlkMsgInt(fd, endpoint, length, buffer, IUSB_IOCTLV_INTR_MSG,
                           callback, callbackArg, TRUE);
}

IPCResult IUSB_ReadBlkMsgAsync(s32 fd, u32 endpoint, u32 length, void* buffer,
                               USBCallback callback, void* callbackArg) {
    DCInvalidateRange(buffer, length);

    if (length <= 0xFFFF) {
        return __IntrBlkMsgInt(fd, endpoint, length, buffer,
                               IUSB_IOCTLV_BLK_MSG, callback, callbackArg,
                               TRUE);
    }

    return __LongBlkMsgInt(fd, endpoint, length, buffer, callback, callbackArg,
                           TRUE);
}

IPCResult IUSB_WriteBlkMsgAsync(s32 fd, u32 endpoint, u32 length,
                                const void* buffer, USBCallback callback,
                                void* callbackArg) {
    DCFlushRange(buffer, length);

    if (length <= 0xFFFF) {
        return __IntrBlkMsgInt(fd, endpoint, length, (void*)buffer,
                               IUSB_IOCTLV_BLK_MSG, callback, callbackArg,
                               TRUE);
    }

    return __LongBlkMsgInt(fd, endpoint, length, (void*)buffer, callback,
                           callbackArg, TRUE);
}

static s32 __CtrlMsgInt(s32 fd, u8 requestType, u8 request, u16 value,
                        u16 index, u16 length, void* buffer,
                        USBCallback callback, void* callbackArg, u8 async) {
    s32 result;
    IPCIOVector* vectors;
    u8* requestTypeArg;
    u8* requestArg;
    u8* unkArg;
    u16* valueArg;
    u16* indexArg;
    u16* lengthArg;
    IUSBRequest* req;

    if ((buffer == NULL && length != 0) || (u32)buffer % IUSB_ALIGN != 0) {
        result = IPC_RESULT_INVALID_INTERNAL;
        USB_ERR("ctrlmsg: bad data buffer\n");
        goto done;
    }

    vectors = iusbAlloc(7 * IUSB_ALIGN);
    requestTypeArg = iusbAlloc(IUSB_ALIGN);
    requestArg = iusbAlloc(IUSB_ALIGN);
    unkArg = iusbAlloc(IUSB_ALIGN);
    valueArg = iusbAlloc(IUSB_ALIGN);
    indexArg = iusbAlloc(IUSB_ALIGN);
    lengthArg = iusbAlloc(IUSB_ALIGN);

    if (requestTypeArg == NULL || requestArg == NULL || unkArg == NULL ||
        valueArg == NULL || indexArg == NULL || lengthArg == NULL ||
        vectors == NULL) {
        USB_ERR("Ctrl Msg: Not enough memory\n");
        result = IPC_RESULT_ALLOC_FAILED;
        goto out;
    }

    *requestTypeArg = requestType;
    *requestArg = request;
    *valueArg = USB_SWAP16(value);
    *indexArg = USB_SWAP16(index);
    *lengthArg = USB_SWAP16(length);
    *unkArg = 0;

    vectors[0].base = requestTypeArg;
    vectors[0].length = sizeof(u8);
    vectors[1].base = requestArg;
    vectors[1].length = sizeof(u8);
    vectors[2].base = valueArg;
    vectors[2].length = sizeof(u16);
    vectors[3].base = indexArg;
    vectors[3].length = sizeof(u16);
    vectors[4].base = lengthArg;
    vectors[4].length = sizeof(u16);
    vectors[5].base = unkArg;
    vectors[5].length = sizeof(u8);
    vectors[6].base = buffer;
    vectors[6].length = length;

    DCFlushRange(requestTypeArg, IUSB_ALIGN);
    DCFlushRange(requestArg, IUSB_ALIGN);
    DCFlushRange(unkArg, IUSB_ALIGN);
    DCFlushRange(valueArg, IUSB_ALIGN);
    DCFlushRange(indexArg, IUSB_ALIGN);
    DCFlushRange(lengthArg, IUSB_ALIGN);
    DCFlushRange(vectors, 7 * IUSB_ALIGN);

    if (!async) {
        result = IOS_Ioctlv(fd, IUSB_IOCTLV_CTRL_MSG, 6, 1, vectors);
        goto out;
    }

    req = iusbAlloc(sizeof(IUSBRequest));
    if (req == NULL) {
        USB_ERR("CtrlMsgInt (async): Not enough memory\n");
        result = IPC_RESULT_ALLOC_FAILED;
        goto out;
    }

    memset(req, 0, sizeof(IUSBRequest));
    req->callback = callback;
    req->callbackArg = callbackArg;
    USB_LOG("ctrlmsgint: cb = 0x%x cbArg = 0x%x\n", callback, callbackArg);
    req->nclean = 7;
    req->clean[0] = requestTypeArg;
    req->clean[1] = requestArg;
    req->clean[2] = valueArg;
    req->clean[3] = indexArg;
    req->clean[4] = lengthArg;
    req->clean[5] = unkArg;
    req->clean[6] = vectors;
    req->buffer = buffer;
    req->length = length;

    result = IOS_IoctlvAsync(fd, IUSB_IOCTLV_CTRL_MSG, 6, 1, vectors,
                             _intrBlkCtrlIsoCb, req);
    USB_LOG("Ctrl Msg async returned: %d\n", result);
    if (result >= 0) {
        goto done;
    }
    iusbFree(req);

out:
    iusbFree(requestTypeArg);
    iusbFree(requestArg);
    iusbFree(valueArg);
    iusbFree(indexArg);
    iusbFree(lengthArg);
    iusbFree(unkArg);
    iusbFree(vectors);

done:
    return result;
}

IPCResult IUSB_WriteCtrlMsgAsync(s32 fd, u8 requestType, u8 request, u16 value,
                                 u16 index, u16 length, void* buffer,
                                 USBCallback callback, void* callbackArg) {
    DCFlushRange(buffer, length);
    return __CtrlMsgInt(fd, requestType, request, value, index, length, buffer,
                        callback, callbackArg, TRUE);
}
