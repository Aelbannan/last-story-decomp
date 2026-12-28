#include "revoex/NHTTPPrivate.h"

// Queue of the waiting requests. The name of the file is descriptive.

// 0x8069A768
void NHTTPi_InitListInfo(NHTTPListInfo* info) {
    info->queue = NULL;
    info->nextId = 0;
}

// 0x8069A778
int NHTTPi_setReqQueue(NHTTPListInfo* info, NHTTPRequest* request) {
    int id = -1;
    NHTTPQueueItem* item = (NHTTPQueueItem*)NHTTPi_alloc(sizeof(NHTTPQueueItem), 4);

    if (item != NULL) {
        if (info->queue != NULL) {
            item->prev = info->queue->prev;
            item->next = info->queue;
            info->queue->prev->next = item;
            info->queue->prev = item;
        } else {
            item->prev = item;
            item->next = item;
            info->queue = item;
        }
        item->id = info->nextId++;
        item->request = request;
        item->socket = -1;
        id = item->id;
        if (info->nextId < 0) {
            info->nextId = 0;
        }
    }
    return id;
}

static NHTTPQueueItem* FindItem(NHTTPListInfo* info, int id) {
    NHTTPQueueItem* first = info->queue;
    NHTTPQueueItem* item;
    NHTTPQueueItem* result = NULL;

    if (first != NULL) {
        if (first->id == id) {
            result = first;
        } else {
            for (item = first->next; item != first; item = item->next) {
                if (item->id == id) {
                    result = item;
                    break;
                }
            }
        }
    }
    return result;
}

// 0x8069A844
BOOL NHTTPi_freeReqQueue(NHTTPListInfo* info, NHTTPMutexInfo* mutexInfo, int id) {
    BOOL result = FALSE;
    NHTTPQueueItem* item = FindItem(info, id);

    if (item != NULL) {
        NHTTPConnection* connection;

        if (info->queue != info->queue->prev) {
            item->prev->next = item->next;
            item->next->prev = item->prev;
            if (info->queue == item) {
                info->queue = item->next;
            }
        } else {
            info->queue = NULL;
        }
        connection = NHTTPi_Request2Connection(mutexInfo, item->request);
        NHTTPi_destroyRequestObject(mutexInfo, item->request);
        NHTTPi_free(item);
        if (connection != NULL) {
            connection->error = NHTTP_ERROR_CANCELED;
            NHTTPi_CompleteCallback(mutexInfo, connection);
        }
        result = TRUE;
    }
    return result;
}

// 0x8069A960
void NHTTPi_allFreeReqQueue(NHTTPListInfo* info, NHTTPMutexInfo* mutexInfo) {
    while (info->queue != NULL) {
        NHTTPi_freeReqQueue(info, mutexInfo, info->queue->id);
    }
}

// 0x8069A9B4
NHTTPQueueItem* NHTTPi_getReqFromReqQueue(NHTTPListInfo* info) {
    return (NHTTPQueueItem*)NHTTPi_getHdrFromList((NHTTPField**)&info->queue);
}
