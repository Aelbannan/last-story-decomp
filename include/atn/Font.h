#pragma once
#ifndef ATN_FONT_H
#define ATN_FONT_H

#include "std/basic_string.h"

namespace atn {

// Allocated size 0x34AA4. No member is known yet.
class Font {
public:
    // Width of a text in pixels.
    float GetFontSizeUnicode(float size, const wchar_t* text, bool proportional, int arg3, float arg4);  // 0x8006EF48

    // Converts Shift-JIS text; the size is the number of characters that fit. Returns the length with the
    // terminator, 0 without text or buffer.
    unsigned int ConvertUnicode(wchar_t* dest, const char* text, unsigned long size);  // 0x8006F2F0
    unsigned int fn_8006F5E8(std::string& dest, const wchar_t* text);  // 0x8006F5E8: converts to Shift-JIS
    // Converts to Shift-JIS, returns the length.
    unsigned int ConvertSjis(char* dest, const wchar_t* text, unsigned long size);  // 0x8006F420
    void fn_8006F548(std::wstring& dest, const char* text);  // 0x8006F548: converts Shift-JIS text


    static Font* GetInstance() { return instance_; }  // 0x803D716C, weak

    static Font* instance_;  // 0x8087EEC8
};

}  // namespace atn

#endif  // ATN_FONT_H
