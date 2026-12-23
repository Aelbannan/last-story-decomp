// HTTP transfers of the DWC library.
#ifndef DWC_HTTP_H
#define DWC_HTTP_H

#include <types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*DWCHttpProgressCallback)(void);
typedef void (*DWCHttpCompletedCallback)(char* buffer, int size, int error);

int fn_806A7A00(int kind);
void fn_806A7A50(void);
BOOL fn_806A7B10(void); // process
int fn_806A7CC0(const char* url, char* buffer, int size, DWCHttpProgressCallback progress,
                DWCHttpCompletedCallback completed, void* param); // below 0: error
void fn_806A7FB0(int request);                                    // abort

#ifdef __cplusplus
}
#endif

#endif
