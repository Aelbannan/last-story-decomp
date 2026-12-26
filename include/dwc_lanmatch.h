// Match of consoles in the same local network.
#ifndef DWC_LANMATCH_H
#define DWC_LANMATCH_H

#include "gt2.h"
#include "qr2.h"
#include "sb_serverbrowsing.h"
#include <types.h>

#ifdef __cplusplus
extern "C" {
#endif

void OSPanic(const char* file, int line, const char* fmt, ...);

// Start, callbacks, work of each frame and end of the match
void fn_806A8200(int arg0);
void fn_806A8270(void (*callback)(int player, GT2Byte* message, int size));
void fn_806A8280(void (*callback)(int size, int player));
void fn_806A8290(void);
BOOL fn_806A8D90(int playerNum, void (*callback)(int result));
void fn_806A8DB0(void);

// Number of this console or -1, number of connected players, message to a player
int fn_806A8E40(void);
int fn_806A8E70(void);
BOOL fn_806A8E80(int player, const GT2Byte* message, int size, GT2Bool reliable);

// Error callback of the socket
void cn_sockerror(GT2Socket socket);

// Callback of the server browser
void fn_806A8F40(ServerBrowser browser, SBCallbackReason reason, SBServer server, void* userData);

// Callbacks of the query and reporting library; nothing is reported.
void fn_806A8FA0(int keyId, qr2_buffer_t buffer, void* userData);
void fn_806A8FB0(int keyId, int index, qr2_buffer_t buffer, void* userData);
void fn_806A8FC0(int keyId, int index, qr2_buffer_t buffer, void* userData);
void fn_806A8FD0(qr2_key_type keyType, qr2_keybuffer_t keyBuffer, void* userData);
int fn_806A8FE0(qr2_key_type keyType, void* userData);
void fn_806A8FF0(qr2_error_t error, char* message, void* userData);

// Opens the socket for the connections between the consoles.
void fn_806A9000(u32 ip);

// Sorts addresses in ascending order.
void fn_806A97B0(u32* list, s32 left, s32 right);

#ifdef __cplusplus
}
#endif

#endif
