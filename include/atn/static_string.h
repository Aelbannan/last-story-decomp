#pragma once
#ifndef ATN_STATIC_STRING_H
#define ATN_STATIC_STRING_H

#include <algorithm>
#include <string.h>
#include <std/basic_string.h>

namespace atn {

// Character buffer of N elements; the default constructor writes only the first one (0x80042740).
// Names from LastWorld_tools.rso: atn::static_string<32, char, std::char_traits<char> >.
template <int N, typename C, typename Traits = std::char_traits<C> >
class static_string {
public:
    static_string() { mText[0] = 0; }
    static_string(const C* text);  // 0x80043130, 0x80247674
    ~static_string() {}

    // Inlined in 0x80183FFC: skips the copy when the source is this string itself.
    static_string& operator=(const C* text) {
        if (text != mText) {
            Traits::copy(mText, text, Traits::length(text) + 1);
        }
        return *this;
    }

    // Inlined in 0x80206F44.
    static_string& operator=(const static_string& other) { return *this = other.c_str(); }

    // Inlined in 0x80444828.
    bool operator==(const static_string& other) const {
        return *this == other.c_str();
    }

    // Inlined in 0x800E0F84 and 0x800E114C.
    static_string& operator+=(C c) {
        C* end = mText + strlen(mText);
        end[0] = c;
        end[1] = 0;
        return *this;
    }

    void clear() { mText[0] = 0; }  // name from LastWorld_tools.rso; inlined in 0x8047E5DC and 0x80210ACC
    // Inlined in 0x80210ACC.
    bool operator==(const C* text) const {
        size_t length = strlen(mText);
        return text[length] == 0 && std::equal(mText, mText + length, text);
    }

    C& operator[](unsigned int index) { return mText[index]; }  // inlined in 0x800C6E60

    const C* c_str() const { return mText; }  // name from LastWorld_tools.rso
    C operator[](unsigned int index) const { return mText[index]; }  // inlined in 0x80504C04
    size_t length() const { return strlen(mText); }  // name from LastWorld_tools.rso; inlined in 0x80097E80
    bool empty() const { return length() == 0; }  // name and body from LastWorld_tools.rso

private:
    C mText[N];  // +0x00
};

// Outside the class: the game has it after all the other functions of AreaEffConfig.cpp and Em001Necromancer.cpp, like
// the members of std::basic_string that are defined this way.
template <int N, typename C, typename Traits>
static_string<N, C, Traits>::static_string(const C* text) {
    *this = text;
}

}  // namespace atn

#endif  // ATN_STATIC_STRING_H
