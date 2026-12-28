#pragma once
#ifndef ATN_NET_DWCALLOCATOR_H
#define ATN_NET_DWCALLOCATOR_H

#include <types.h>

// Memory for the Wi-Fi libraries.
void fn_8050D3EC();  // creates the heap
void fn_8050D488();  // and deletes it
// The two functions for DWC_Init.
void* fn_8050D504(int name, u32 size, int align);
void fn_8050D5BC(int name, void* block, u32 size);
// The two functions for SOInit.
void* fn_8050D680(u32 name, s32 size);
void fn_8050D72C(u32 name, void* block, s32 size);

#endif  // ATN_NET_DWCALLOCATOR_H
