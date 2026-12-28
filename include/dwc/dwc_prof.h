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

// Starts a check: writes one byte for each word (1: forbidden) and the number of forbidden words.
BOOL fn_806D42F0(const wchar_t** words, int wordNum, const void* unused, int timeout, u8* results, int* badWordNum,
                 char region);
int DWC_CheckProfanityProcess(void); // process, returns the state
BOOL DWC_CheckProfanityAsync(const wchar_t** words, int wordNum, const void* unused, int timeout, u8* results, int* badWordNum);

#ifdef __cplusplus
}
#endif

#endif
