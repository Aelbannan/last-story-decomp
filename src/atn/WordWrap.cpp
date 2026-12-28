#include "atn/WordWrap.h"

#include "atn/Font.h"
#include "atn/LineBreak.h"

std::wstring fn_800DFB40(const wchar_t* text, float width, float size, bool proportional, int arg4, float spacing,
                         atn::WordWrapWidthCallback callback, bool oneCharacter) {
    std::wstring result;
    const wchar_t* line = text;
    const wchar_t* next = text;
    float x = 0.0f;
    do {
        wchar_t c = *next++;
        if (c == 0) {
            break;
        }
        if (c == L'\r') {
            continue;
        }
        if (c == L'\n') {
            int end = next - text;
            for (int i = line - text; i < end; i++) {
                wchar_t copy = text[i];
                result.append(&copy, 1);
            }
            line = next;
            x = 0.0f;
        } else if (c == L'\\' && *next == L'n') {
            int end = next - text;
            for (int i = line - text; i < end; i++) {
                if (i == end - 1) {
                    wchar_t copy = L'\n';
                    result.append(&copy, 1);
                } else {
                    wchar_t copy = text[i];
                    result.append(&copy, 1);
                }
            }
            next++;
            line = next;
            x = 0.0f;
        } else {
            if (callback != 0) {
                float charWidth = callback(c, &next, size);
                if (charWidth < 0.0f) {
                    charWidth = atn::Font::instance_->GetFontSizeUnicode(size, c, proportional, arg4);
                }
                x += charWidth;
            } else {
                x += atn::Font::instance_->GetFontSizeUnicode(size, c, proportional, arg4);
            }
            x += spacing;
            if (x > width) {
                if (!oneCharacter) {
                    const wchar_t* current = next - 1;
                    while (--next > line) {
                        if (fn_800DF22C(next, line)) {
                            break;
                        }
                        if (*next == L' ' && next[-1] == L'.') {
                            break;
                        }
                    }
                    if (next <= line) {
                        if (current > line) {
                            next = current - 1;
                        } else {
                            next = current;
                        }
                    }
                } else {
                    next--;
                    if (!fn_800DF22C(next, line)) {
                        next++;
                    }
                }
                int end = next - text;
            for (int i = line - text; i < end; i++) {
                    wchar_t copy = text[i];
                    result.append(&copy, 1);
                }
                wchar_t lineFeed = L'\n';
                result.append(&lineFeed, 1);
                next = fn_800DFADC(next);
                line = next;
                x = 0.0f;
            }
        }
    } while (next != 0);
    if (line != 0) {
        result += line;
    }
    return result;
}

void fn_800E0000(std::vector<std::wstring>& lines, const wchar_t* text, float width, float size, bool proportional,
                 int arg5, float spacing, atn::WordWrapWidthCallback callback) {
    std::wstring wrapped = fn_800DFB40(text, width, size, proportional, arg5, spacing, callback, false);
    std::wstring::size_type start = 0;
    for (;;) {
        std::wstring::size_type end = wrapped.find(L'\n', start);
        if (end == std::wstring::npos) {
            break;
        }
        lines.push_back(wrapped.substr(start, end - start));
        start = end + 1;
    }
    lines.push_back(wrapped.substr(start));
}
