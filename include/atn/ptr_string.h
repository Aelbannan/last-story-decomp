#pragma once
#ifndef ATN_PTR_STRING_H
#define ATN_PTR_STRING_H

namespace atn {

// Refers to a text that something else owns. The name is in the typeinfo of the vtables 0x80782FF0
// (wchar_t) and 0x807835B8 (char); the meaning of the number is unknown.
template <typename C, int N>
class ptr_string_base {
public:
    ptr_string_base() : mText(0) {}   // 0x8020C4B0, 0x8021FB40
    virtual ~ptr_string_base() {}     // 0x8020C07C, 0x8021FB58

    const C* c_str() const { return mText != 0 ? mText : &nullChar_; }  // inlined in 0x8021FD7C and 0x8021BE98

    const C* mText;  // +0x04

private:
    static const C nullChar_;  // <wchar_t, 0>: 0x808813D0; the name is in LastWorld_tools.rso
};

}  // namespace atn

#endif  // ATN_PTR_STRING_H
