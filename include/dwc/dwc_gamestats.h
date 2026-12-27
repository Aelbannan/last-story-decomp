// Requests to the web server that keeps the statistics of a game.
#ifndef DWC_GAMESTATS_H
#define DWC_GAMESTATS_H

#include <types.h>

#ifdef __cplusplus
extern "C" {
#endif

enum DWCGamestatsServer {
    DWC_GAMESTATS_RELEASE = 0,
    DWC_GAMESTATS_DEVELOPMENT = 1,
    DWC_GAMESTATS_LOCAL = 2
};

enum DWCGamestatsState {
    DWC_GAMESTATS_STATE_IDLE = 0,
    DWC_GAMESTATS_STATE_ERROR = 1,
    DWC_GAMESTATS_STATE_NOT_INITIALIZED = 2,
    DWC_GAMESTATS_STATE_READY = 3,
    DWC_GAMESTATS_STATE_GET_TOKEN = 4,
    DWC_GAMESTATS_STATE_GETTING_TOKEN = 5,
    DWC_GAMESTATS_STATE_SEND = 6,
    DWC_GAMESTATS_STATE_SENDING = 7,
    DWC_GAMESTATS_STATE_COMPLETED = 8
};

enum DWCGamestatsResult {
    DWC_GAMESTATS_OK = 0,
    DWC_GAMESTATS_NO_MEMORY = 2,
    DWC_GAMESTATS_NO_KEY = 3
};

// Checks an answer, and may change it.
typedef BOOL (*DWCGamestatsCallback)(char* response, int size);

BOOL fn_806D2D80(const char* gameName, const char* secret, u32 mul, u32 add, u32 mod, u32 mask);
void fn_806D3BF0(int server, const char* key);
int fn_806D3D70(void); // process, returns the state
void fn_806D3F50(void);
void fn_806D3F90(void);
char* fn_806D4030(int* size); // body of the answer
int fn_806D4050(const char* path, int profileId, const void* data, int size, DWCGamestatsCallback callback,
                BOOL hasToken);
int fn_806D42D0(const char* path, int profileId, const void* data, int size, DWCGamestatsCallback callback);
int fn_806D42E0(void); // the same as fn_806D16A0

#ifdef __cplusplus
}
#endif

#endif
