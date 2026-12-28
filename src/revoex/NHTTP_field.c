#include "revoex/NHTTPPrivate.h"

// Header fields and POST values of a request. The name of the file is descriptive.

const char lbl_80767260[] = "--t9Sf4yfjf1RtvDu3AA";

// 0x8069A438
BOOL addHdrList(NHTTPField** list, NHTTPBgnEndInfo* info, const char* name, const char* value) {
    BOOL found = FALSE;
    NHTTPField* field = *list;

    if (field != NULL) {
        if (NHTTPi_compareToken(name, field->name) != 0) {
            for (field = field->next; field != *list; field = field->next) {
                if (NHTTPi_compareToken(name, field->name) == 0) {
                    found = TRUE;
                    break;
                }
            }
        } else {
            found = TRUE;
        }
    }
    if (found) {
        field->value = value;
    } else {
        field = (NHTTPField*)NHTTPi_alloc(sizeof(NHTTPField), 4);
        if (field == NULL) {
            printf("failed to allocate memory\n");
            NHTTPi_SetError(info, NHTTP_ERROR_ALLOC);
            return FALSE;
        }
        field->name = name;
        field->value = value;
        field->length = 0;
        field->isBinary = 0;
        if (*list != NULL) {
            field->prev = (*list)->prev;
            field->next = *list;
            (*list)->prev->next = field;
            (*list)->prev = field;
        } else {
            field->next = field;
            field->prev = field;
            *list = field;
        }
    }
    return TRUE;
}

// 0x8069A574
NHTTPField* NHTTPi_getHdrFromList(NHTTPField** list) {
    NHTTPField* field = *list;

    if (field != NULL) {
        if (field != field->prev) {
            field->prev->next = field->next;
            field->next->prev = field->prev;
            *list = field->next;
        } else {
            *list = NULL;
        }
    }
    return field;
}

// 0x8069A5BC
BOOL NHTTP_AddHeaderField(NHTTPRequest* request, NHTTPBgnEndInfo* info, const char* name, const char* value) {
    if (request->isStarted) {
        return FALSE;
    }
    return addHdrList(&request->headers, info, name, value);
}

static inline u8 GetNextBoundaryChar(u8 c) {
    c++;
    if (c == 'z' + 1) {
        c = '0';
    } else if (c == 'Z' + 1) {
        c = 'a';
    } else if (c == '9' + 1) {
        c = 'A';
    }
    return c;
}

// Changes the boundary until the value does not contain it.
static inline BOOL MakeBoundary(NHTTPRequest* request, const char* value, int length) {
    int i;

    if (NHTTPi_memfind(value, length, &request->boundary[2], 18) < 0) {
        return TRUE;
    }
    for (i = 19; i >= 2; i--) {
        char c = request->boundary[i];
        char last = lbl_80767260[i];

        while (TRUE) {
            c = GetNextBoundaryChar(c);
            request->boundary[i] = c;
            if (c == last) {
                break;
            }
            if (NHTTPi_memfind(value, length, &request->boundary[2], 18) < 0) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

// 0x8069A5DC
BOOL NHTTP_AddPostDataAscii(NHTTPRequest* request, NHTTPBgnEndInfo* info, const char* name, const char* value) {
    BOOL result = FALSE;
    int length = 0;

    if (request->isStarted) {
        return FALSE;
    }
    if (request->isRawPost) {
        printf("already called NHTTPAddPostDataRaw (exclusive fucntion)\n");
        return FALSE;
    }
    if (value != NULL) {
        length = NHTTPi_strlen(value);
    }
    if (MakeBoundary(request, value, length)) {
        result = addHdrList(&request->postData, info, name, value);
        if (result) {
            request->postData->prev->length = length;
        }
    }
    return result;
}

// Removed by the linker. Reconstructed from the name NHTTPAddPostDataBinary at 0x807BC780, whose helper this is, and from
// isBinary, which nothing else sets; the name and body are not proven. The sister is NHTTP_AddPostDataAscii.
BOOL NHTTPi_AddPostDataBinary(NHTTPRequest* request, NHTTPBgnEndInfo* info, const char* name, const char* value,
                              int length) {
    BOOL result = FALSE;

    if (request->isStarted) {
        return FALSE;
    }
    if (request->isRawPost) {
        printf("already called NHTTPAddPostDataRaw (exclusive fucntion)\n");
        return FALSE;
    }
    if (MakeBoundary(request, value, length)) {
        result = addHdrList(&request->postData, info, name, value);
        if (result) {
            request->postData->prev->length = length;
            request->postData->prev->isBinary = TRUE;
        }
    }
    return result;
}
