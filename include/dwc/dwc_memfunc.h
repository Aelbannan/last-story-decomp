#ifndef DWC_MEMFUNC_H
#define DWC_MEMFUNC_H

#include <types.h>

#ifdef __cplusplus
extern "C" {
#endif

// Copies a buffer; faster than memcpy when both addresses are aligned alike.
void DWCi_Np_CPUCopyFast(void* dst, const void* src, u32 size);

#ifdef __cplusplus
}
#endif

#endif
