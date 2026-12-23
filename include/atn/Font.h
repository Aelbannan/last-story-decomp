#pragma once
#ifndef ATN_FONT_H
#define ATN_FONT_H

#include "atn/Matrix3x4.h"
#include "std/basic_string.h"

namespace atn {

class RenderManager;

// Allocated size 0x34AA4. The nested types and the members come from the text commands of DrawHelper; their names are
// descriptive.
class Font {
public:
    // One character of a text that fades at its sides, sizeof 0x0C (0x800678BC).
    struct Glyph {
        wchar_t mText[2];     // +0x00: the character and a terminator
        float mX;             // +0x04
        unsigned int mAlpha;  // +0x08: in the highest byte
    };
    struct GlyphList {
        int mNum;            // +0x00
        Glyph mGlyphs[512];  // +0x04
    };

    static void fn_8006C7FC();               // 0x8006C7FC: creates the instance
    static void fn_8006C858();               // 0x8006C858: destroys the instance
    void fn_8006CABC(const char* fontName);  // 0x8006CABC: loads the font

    // Width of a text in pixels.
    float GetFontSizeUnicode(float size, const wchar_t* text, bool proportional, int arg3, float arg4);  // 0x8006EF48

    // Converts Shift-JIS text; the size is the number of characters that fit. Returns the length with the
    // terminator, 0 without text or buffer.
    unsigned int ConvertUnicode(wchar_t* dest, const char* text, unsigned long size);  // 0x8006F2F0
    unsigned int fn_8006F5E8(std::string& dest, const wchar_t* text);  // 0x8006F5E8: converts to Shift-JIS
    // Converts to Shift-JIS, returns the length.
    unsigned int ConvertSjis(char* dest, const wchar_t* text, unsigned long size);  // 0x8006F420
    void fn_8006F548(std::wstring& dest, const char* text);  // 0x8006F548: converts Shift-JIS text

    // 0x8006D7B0: draws a text, the last three are the kind of outline or shadow: its color and offset.
    void fn_8006D7B0(RenderManager* renderManager, float x, float y, float width, float height, const wchar_t* text,
                     unsigned int color, unsigned int flags, int arg7, float arg8, unsigned int arg9, float arg10,
                     float arg11);
    float fn_8006F17C(float size, wchar_t code, bool proportional, int arg3);  // 0x8006F17C: width of a character

    static Font* GetInstance() { return instance_; }  // 0x803D716C, weak
    static Font* instance_;  // 0x8087EEC8

    unsigned char mUnk00[0x33268];  // +0x00000: unknown
    Matrix3x4 mMatrix;              // +0x33268: of the 3D texts, otherwise the identity
    unsigned char mUnk33298[8];     // +0x33298: unknown
    GlyphList mGlyphs;              // +0x332A0
};

}  // namespace atn

#endif  // ATN_FONT_H
