#include "revoex/NHTTPPrivate.h"

// Queue of the waiting requests. The name of the file is descriptive.

// 0x8069A768
void fn_8069A768(NHTTPListInfo* info) {
    info->queue = NULL;
    info->nextId = 0;
}

// 0x8069A778
int fn_8069A778(NHTTPListInfo* info, NHTTPRequest* request) {
    int id = -1;
    NHTTPQueueItem* item = (NHTTPQueueItem*)fn_8069A100(sizeof(NHTTPQueueItem), 4);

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
BOOL fn_8069A844(NHTTPListInfo* info, NHTTPMutexInfo* mutexInfo, int id) {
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
        connection = fn_806A0DA4(mutexInfo, item->request);
        fn_8069B9B0(mutexInfo, item->request);
        fn_8069A15C(item);
        if (connection != NULL) {
            connection->error = NHTTP_ERROR_CANCELED;
            fn_806A117C(mutexInfo, connection);
        }
        result = TRUE;
    }
    return result;
}

// 0x8069A960
void fn_8069A960(NHTTPListInfo* info, NHTTPMutexInfo* mutexInfo) {
    while (info->queue != NULL) {
        fn_8069A844(info, mutexInfo, info->queue->id);
    }
}

// 0x8069A9B4
NHTTPQueueItem* fn_8069A9B4(NHTTPListInfo* info) {
    return (NHTTPQueueItem*)fn_8069A574((NHTTPField**)&info->queue);
}
