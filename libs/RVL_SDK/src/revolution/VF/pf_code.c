#include <revolution/VF/VFInternal.h>

// 0x806A5DA0: combines the widths of a character in both codes
s32 fn_806A5DA0(u32 oemWidth, u32 unicodeWidth) {
    return (oemWidth << 16) + unicodeWidth;
}

// 0x806A5DB0: the reverse of fn_806A5DA0
void fn_806A5DB0(u32 widths, s16* oemWidth, s16* unicodeWidth) {
    *oemWidth = widths >> 16;
    *unicodeWidth = widths;
}
