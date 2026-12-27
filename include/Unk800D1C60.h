#pragma once
#ifndef UNK800D1C60_H
#define UNK800D1C60_H

#include <revolution/GX.h>

extern "C" {
GXCompare fn_800D1C60(int func);        // 0x800D1C60: comparison of the exporter to the one of the GX
GXBlendFactor fn_800D1CD4(int factor);  // 0x800D1CD4: the same for a blend factor
}

#endif  // UNK800D1C60_H
