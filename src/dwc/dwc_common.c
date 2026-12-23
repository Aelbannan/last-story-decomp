#include "dwc/dwc_common.h"

#include "dwc/dwc_random.h"

#include <revolution/OS.h>
#include <stdio.h>
#include <string.h>

#define KEY_VALUE_MAX 0x1000

// Hardware address of the console (6 bytes).
void fn_80698A28(u8* address);

static DWCRandContext sRandContext;

int fn_806AB920(const char* key, const char* value, char* buffer, char separator) {
    snprintf(buffer, KEY_VALUE_MAX, "%c%s%c%s", separator, key, separator, value);
    return strlen(buffer);
}

int fn_806AB980(const char* key, const char* value, char* buffer, char separator) {
    char* end = strchr(buffer, '\0');

    snprintf(end, KEY_VALUE_MAX, "%c%s%c%s", separator, key, separator, value);
    strlen(end);
    return strlen(buffer);
}

int fn_806ABA10(const char* key, char* value, const char* buffer, char separator) {
    const char* begin;
    const char* end;
    int length;

    begin = strchr(buffer, separator);
    if (begin == NULL) {
        return -1;
    }

    // the keys are every second entry
    while (TRUE) {
        if (strncmp(begin + 1, key, strlen(key)) == 0 && separator == begin[strlen(key) + 1]) {
            break;
        }

        begin = strchr(begin + 1, separator);
        if (begin == NULL) {
            return -1;
        }
        begin = strchr(begin + 1, separator);
        if (begin == NULL) {
            return -1;
        }
    }

    begin = strchr(begin + 1, separator);
    if (begin == NULL) {
        return -1;
    }

    end = strchr(begin + 1, separator);
    if (end != NULL) {
        length = end - (begin + 1);
    } else {
        length = strlen(begin + 1);
    }

    if (value == NULL) {
        return length;
    }

    strncpy(value, begin + 1, length);
    value[length] = '\0';
    return length;
}

u32 fn_806ABB70(u32 max) {
    if (sRandContext.mValue == 0 && sRandContext.mMul == 0 && sRandContext.mAdd == 0) {
        u64 seed;
        s64 time;

        fn_80698A28((u8*)&seed);
        time = OSGetTime();
        seed = (time << 24) | ((seed >> 24) & 0xFFFFFF);
        DWCi_InitRand(&sRandContext, seed);
    }

    return DWCi_Rand(&sRandContext, max);
}

int _StrLenW(const u16* text) {
    int length = 0;

    while (*text != 0) {
        text++;
        length++;
    }

    return length;
}
