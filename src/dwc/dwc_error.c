#include "dwc/dwc_common.h"

// The last error of the library. It stays until DWC_ClearError clears it, a fatal error stays for good.

static int sLastError = 0;
static int sErrorCode = 0;

// 0x806A7020: returns the last error, its detailed code and what the game has to do about it
int DWC_GetLastErrorEx(int* code, u32* type) {
    if (code != NULL) {
        *code = sErrorCode;
    }

    if (type != NULL) {
        switch (sLastError) {
            case 2:
            case 3:
            case 4:
            case 5:
            case 8:
            case 14:
            case 16:
            case 18:
            case 21:
                *type = 6;
                break;
            case 6:
                *type = 3;
                break;
            case 7:
                *type = 4;
                break;
            case 13:
                *type = 5;
                break;
            case 22:
                *type = 8;
                break;
            case 10:
            case 11:
            case 12:
            case 24:
                *type = 1;
                break;
            case 15:
            case 17:
            case 19:
            case 20:
            case 23:
            case 25:
                *type = 2;
                break;
            case 1:
            case DWC_ERROR_FATAL:
                *type = 7;
                break;
            default:
                *type = 0;
                break;
        }
    }

    return sLastError;
}

void DWC_ClearError(void) {
    if (sLastError != DWC_ERROR_FATAL) {
        sLastError = 0;
        sErrorCode = 0;
    }
}

BOOL DWCi_IsError(void) {
    return sLastError != 0;
}

void DWCi_SetError(int error, int code) {
    if (sLastError != DWC_ERROR_FATAL) {
        sLastError = error;
        sErrorCode = code;
    }
}
