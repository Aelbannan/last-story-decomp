#pragma once
#ifndef ATN_STATIC_STRING_H
#define ATN_STATIC_STRING_H

#include <algorithm>
#include <string.h>

namespace std {
template <typename C>
struct char_traits;
}

namespace atn {

// Character buffer of N elements; the default constructor writes only the first one (0x80042740).
// Names from LastWorld_tools.rso: atn::static_string<32, char, std::char_traits<char> >.
template <int N, typename C, typename Traits = std::char_traits<C> >
class static_string {
public:
    static_string() { mText[0] = 0; }
    static_string(const C* text) { *this = text; }  // 0x80185B2C
    ~static_string() {}

    // Inlined in 0x80183FFC: skips the copy when the source is this string itself.
    static_string& operator=(const C* text) {
        if (text != mText) {
            memcpy(mText, text, (strlen(text) + 1) * sizeof(C));
        }
        return *this;
    }

    // Inlined in 0x80206F44.
    static_string& operator=(const static_string& other) { return *this = other.mText; }

    // Inlined in 0x80444828.
    bool operator==(const static_string& other) const {
        size_t length = strlen(mText);
        return other.mText[length] == 0 && std::equal(mText, mText + length, other.mText);
    }

    // Name from LastWorld_tools.rso; inlined in 0x8047E5DC.
    void clear() { mText[0] = 0; }
    const C* c_str() const { return mText; }

private:
    C mText[N];  // +0x00
};

}  // namespace atn

#endif  // ATN_STATIC_STRING_H
