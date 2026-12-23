#ifndef DWC_HASH_H
#define DWC_HASH_H

#include <types.h>

#ifdef __cplusplus
extern "C" {
#endif

// SHA-1 of a buffer; writes the digest of 20 bytes.
void fn_806AA7E0(u32* digest, const u8* data, int length);

// MD5 of a buffer; writes the digest of 16 bytes.
void fn_806AB8B0(u8* digest, const void* data, u32 length);

#ifdef __cplusplus
}
#endif

#endif
