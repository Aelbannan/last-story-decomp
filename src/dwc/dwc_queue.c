#include "dwc/dwc_queue.h"

#include "dwc/dwc_common.h"
#include "dwc/dwc_memfunc.h"

#define QUEUE_SIZE_MAX 0x8000
#define QUEUE_SIZE_LIMIT 0x6000
#define RETRY_MAX 3

typedef struct QueueEntry {
    /* 0x00 */ GT2Connection mConnection;
    /* 0x04 */ GT2Byte* mData; // NULL when it is sent
    /* 0x08 */ int mSize;
    /* 0x0C */ struct QueueEntry* mNext;
} QueueEntry;

typedef struct ReliableQueue {
    /* 0x00 */ QueueEntry* mHead;
    /* 0x04 */ int mTotalSize;
} ReliableQueue;

static ReliableQueue sQueue;

void DWCi_InitReliableQueue(void) {
    sQueue.mHead = NULL;
    sQueue.mTotalSize = 0;
}

void DWCi_CleanupReliableQueue(void) {
    QueueEntry* entry = sQueue.mHead;

    while (entry != NULL) {
        sQueue.mHead = entry->mNext;
        DWC_Free(4, entry->mData, entry->mSize);
        DWC_Free(4, entry, 0);
        entry = sQueue.mHead;
    }

    DWCi_InitReliableQueue();
}

BOOL DWCi_IsReliableQueueFree(void) {
    return sQueue.mTotalSize < QUEUE_SIZE_LIMIT;
}

BOOL DWCi_ProcessReliableQueue(void) {
    return DWCi_ProcessReliableQueueEx(gt2Send);
}

BOOL DWCi_ProcessReliableQueueEx(DWCSendFunction send) {
    QueueEntry* entry;
    int retry;

    for (entry = sQueue.mHead; entry != NULL; entry = entry->mNext) {
        for (retry = 0; retry < RETRY_MAX; retry++) {
            if (send(entry->mConnection, entry->mData, entry->mSize, GT2True) == GT2Success) {
                sQueue.mTotalSize -= entry->mSize;
                DWC_Free(4, entry->mData, entry->mSize);
                entry->mData = NULL;
                entry->mSize = 0;
                entry->mConnection = NULL;
                break;
            }
        }

        if (retry == RETRY_MAX) {
            DWC_Printf(DWC_TRANSPORT, "DWCi_ProcessReliableQueue() retry count exceeded!\n");
            break;
        }
    }

    // remove the entries that are sent
    entry = sQueue.mHead;
    while (entry != NULL) {
        if (entry->mData != NULL) {
            break;
        }
        sQueue.mHead = entry->mNext;
        DWC_Free(4, entry, 0);
        entry = sQueue.mHead;
    }

    return entry == NULL;
}

BOOL DWCi_InsertReliableQueue(GT2Connection connection, const void* data, int size) {
    QueueEntry** link;
    QueueEntry* entry;

    if (sQueue.mTotalSize + size > QUEUE_SIZE_MAX) {
        return FALSE;
    }

    link = &sQueue.mHead;
    entry = sQueue.mHead;
    while (entry != NULL) {
        link = &entry->mNext;
        entry = entry->mNext;
    }

    *link = DWC_Alloc(4, sizeof(QueueEntry));
    if (*link == NULL) {
        return FALSE;
    }

    (*link)->mData = DWC_Alloc(4, size);
    if ((*link)->mData == NULL) {
        DWC_Free(4, *link, sizeof(QueueEntry));
        *link = NULL;
        return FALSE;
    }

    (*link)->mConnection = connection;
    (*link)->mSize = size;
    (*link)->mNext = NULL;
    DWCi_Np_CPUCopyFast((*link)->mData, data, size);
    sQueue.mTotalSize += size;
    return TRUE;
}
