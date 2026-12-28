// Start of the network and the hardware address. The name of the file is descriptive.
#ifndef REVOEX_NET_STARTUP_H
#define REVOEX_NET_STARTUP_H

#include <types.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 NETiGetConnectionTypeFromConfigList(u32 a, u32 b, u32 c);
s32 NETGetStartupErrorCode(s32 error);
const char* NETGetRexPPCVersionPrintable(void);
s32 NETGetWirelessMacAddress(u8* address);  // copies the 6 bytes of the address

#ifdef __cplusplus
}
#endif

#endif
