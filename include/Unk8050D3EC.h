#pragma once
#ifndef UNK8050D3EC_H
#define UNK8050D3EC_H

#include <types.h>

// Memory for the Wi-Fi libraries.
extern "C" {
void fn_8050D3EC();  // creates the heap
void fn_8050D488();  // and deletes it
// The two functions for fn_806A7150.
void* fn_8050D504(int name, u32 size, int align);
void fn_8050D5BC(int name, void* block, u32 size);
// The two functions for SOInit.
void* fn_8050D680(u32 name, s32 size);
void fn_8050D72C(u32 name, void* block, s32 size);
}

#endif  // UNK8050D3EC_H
