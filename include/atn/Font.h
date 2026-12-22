#pragma once
#ifndef ATN_FONT_H
#define ATN_FONT_H

namespace atn {

// Allocated size 0x34AA4. No member is known yet.
class Font {
public:
    // Width of a text in pixels.
    float GetFontSizeUnicode(float size, const wchar_t* text, bool proportional, int arg3, float arg4);  // 0x8006EF48

    static Font* instance_;  // 0x8087EEC8
};

}  // namespace atn

#endif  // ATN_FONT_H
