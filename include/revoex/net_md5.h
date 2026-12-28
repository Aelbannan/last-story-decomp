// MD5. The names of the types, members and the file are descriptive.
#ifndef REVOEX_NET_MD5_H
#define REVOEX_NET_MD5_H

#include <types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct MD5Context {
    u32 state[4];   // +0x00
    u64 count;      // +0x10, bytes
    u8 buffer[64];  // +0x18
} MD5Context;

void NETMD5Init(MD5Context* context);
void NETMD5Update(MD5Context* context, const void* data, u32 size);
void NETMD5GetDigest(MD5Context* context, u8* digest);

#ifdef __cplusplus
}
#endif

#endif
