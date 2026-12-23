#pragma once
#ifndef ATN_WORDWRAP_H
#define ATN_WORDWRAP_H

#include "std/basic_string.h"
#include "std/vector.h"

namespace atn {

// Width of a character that is not in the font, for example an icon; negative if the font has it. The text continues
// behind the character and may be moved on (0x801F1418).
typedef float (*WordWrapWidthCallback)(wchar_t c, const wchar_t** text, float size);

}  // namespace atn

// Text broken into lines that are not wider than the given width.
std::wstring fn_800DFB40(const wchar_t* text, float width, float size, bool proportional, int arg4, float spacing,
                         atn::WordWrapWidthCallback callback, bool oneCharacter);
// The same with one string for each line.
extern "C" void fn_800E0000(std::vector<std::wstring>& lines, const wchar_t* text, float width, float size,
                            bool proportional, int arg5, float spacing, atn::WordWrapWidthCallback callback);

#endif  // ATN_WORDWRAP_H
