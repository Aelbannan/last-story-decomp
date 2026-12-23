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

void fn_806CD540(void) {
    sQueue.mHead = NULL;
    sQueue.mTotalSize = 0;
}

void fn_806CD560(void) {
    QueueEntry* entry = sQueue.mHead;

    while (entry != NULL) {
        sQueue.mHead = entry->mNext;
        fn_806A7400(4, entry->mData, entry->mSize);
        fn_806A7400(4, entry, 0);
        entry = sQueue.mHead;
    }

    fn_806CD540();
}

BOOL fn_806CD5E0(void) {
    return sQueue.mTotalSize < QUEUE_SIZE_LIMIT;
}

BOOL fn_806CD610(void) {
    return fn_806CD620(gt2Send);
}

BOOL fn_806CD620(DWCSendFunction send) {
    QueueEntry* entry;
    int retry;

    for (entry = sQueue.mHead; entry != NULL; entry = entry->mNext) {
        for (retry = 0; retry < RETRY_MAX; retry++) {
            if (send(entry->mConnection, entry->mData, entry->mSize, GT2True) == GT2Success) {
                sQueue.mTotalSize -= entry->mSize;
                fn_806A7400(4, entry->mData, entry->mSize);
                entry->mData = NULL;
                entry->mSize = 0;
                entry->mConnection = NULL;
                break;
            }
        }

        if (retry == RETRY_MAX) {
            fn_806A76B0(DWC_TRANSPORT, "DWCi_ProcessReliableQueue() retry count exceeded!\n");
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
        fn_806A7400(4, entry, 0);
        entry = sQueue.mHead;
    }

    return entry == NULL;
}

BOOL fn_806CD740(GT2Connection connection, const void* data, int size) {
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

    *link = fn_806A72E0(4, sizeof(QueueEntry));
    if (*link == NULL) {
        return FALSE;
    }

    (*link)->mData = fn_806A72E0(4, size);
    if ((*link)->mData == NULL) {
        fn_806A7400(4, *link, sizeof(QueueEntry));
        *link = NULL;
        return FALSE;
    }

    (*link)->mConnection = connection;
    (*link)->mSize = size;
    (*link)->mNext = NULL;
    fn_806A9CA0((*link)->mData, data, size);
    sQueue.mTotalSize += size;
    return TRUE;
}
