// Check of words against the server's list of forbidden words.
#ifndef DWC_PROF_H
#define DWC_PROF_H

#include <types.h>

#ifdef __cplusplus
extern "C" {
#endif

enum DWCProfState {
    DWC_PROF_STATE_IDLE = 0,
    DWC_PROF_STATE_BUSY = 1,
    DWC_PROF_STATE_SUCCESS = 2,
    DWC_PROF_STATE_ERROR = 3
};

BOOL fn_806D42E0(void);

// Starts a check: writes one byte for each word (1: forbidden) and the number of forbidden words.
BOOL fn_806D42F0(const wchar_t** words, int wordNum, const void* unused, int timeout, u8* results, int* badWordNum,
                 char region);
int fn_806D45D0(void); // process, returns the state
BOOL fn_806D4950(const wchar_t** words, int wordNum, const void* unused, int timeout, u8* results, int* badWordNum);

#ifdef __cplusplus
}
#endif

#endif
