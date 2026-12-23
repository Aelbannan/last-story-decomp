#pragma once
#ifndef ATN_SOFTKEYBOARDBASE_H
#define ATN_SOFTKEYBOARDBASE_H

#include "atn/Vector2.h"
#include "atn/static_string.h"
#include "boost/function.h"
#include <boost/function.hpp>

namespace atn {

// Grid of keys with a cursor and a text buffer. The only instance is <wchar_t, 0>, sizeof 0x24B4 (member of
// MP::SoftKeyboard at +0xF8), constructor 0x800C62B4, primary vtable 0x807794D8. The meaning of the second
// template argument is unknown.
template <typename T, int N>
class SoftKeyboardBase {
public:
    // sizeof 0x1C, constructor 0x80503AB0.
    struct Key {
        Key() : mEnabled(0) {}

        bool fn_800C79DC(const Vector2& position) const;  // is the pointer on it

        int mEnabled;  // +0x00: set by SetKey
        T mCode;       // +0x04: the character, 0 if the place is empty
        Vector2 mMin;  // +0x08: area for the pointer (0x800C79DC)
        Vector2 mMax;  // +0x10
        int mUnk18;    // +0x18
    };

    // Rows, columns and keys before and after the cursor has moved.
    typedef boost::function<void(int, int, Key*, int, int, Key*)> MoveCallback;
    typedef boost::function<void(int, int, Key*)> KeyCallback;
    typedef boost::function<void()> Callback;
    // The last argument is true for the key under the cursor.
    typedef boost::function<void(int, int, Key*, int)> DrawCallback;

    SoftKeyboardBase();
    virtual ~SoftKeyboardBase();  // slot 0, 0x800C63D8
    virtual void Execute();       // slot 1, 0x800C65F0, name descriptive
    virtual void Draw();          // slot 2, 0x800C6CD4, name descriptive

    // Inlined in 0x804AF520 and 0x804B0A78; the names are descriptive.
    void SetText(const T* text) { mText = text; }
    const T* GetText() const { return mText.c_str(); }

    void fn_800C6E60(T code);  // adds a character to the text
    void fn_800C6ED8();        // deletes the last character

    // Keys of the pad that were pressed in this frame.
    bool fn_800C6F28() const;  // up
    bool fn_800C6FB4() const;  // down
    bool fn_800C7040() const;  // KEY_2, to the previous column
    bool fn_800C70CC() const;  // KEY_3, to the next column
    bool fn_800C7158() const;  // decide
    bool fn_800C71D0() const;  // the other state of the same key
    bool fn_800C7248() const;
    bool fn_800C72C0() const;  // delete
    bool fn_800C7338() const;  // cancel

    void fn_800C73B0();                                      // starts it and puts the cursor on the first key
    void fn_800C755C();                                      // ends it
    void fn_800C7568(int row, int column);                   // moves the cursor

private:
    static_string<0x400, T> mText;  // +0x0004
    Key mKeys[8][32];           // +0x0804
    int mUnk2404;               // +0x2404: 1, the pad can be used
    int mUsePointer;            // +0x2408: 1, the cursor follows the pointer
    int mUseKeyboard;           // +0x240C: 1, the cursor follows the keys that are pressed (0x800C6128)
    int mUnk2410;               // +0x2410: 0
    int mActive;                // +0x2414: 0, Execute does nothing until it is set
    int mCursorRow;             // +0x2418: -1
    int mCursorColumn;          // +0x241C: -1
    int mMaxLength;             // +0x2420: 0x400, set by 0x80503B08
    Key* mPressedKey;           // +0x2424
    MoveCallback mOnMove;       // +0x2428: set by 0x80503B10
    KeyCallback mUnk243C;       // +0x243C: set by 0x80503D3C
    KeyCallback mUnk2450;       // +0x2450: set by 0x80503F68
    Callback mUnk2464;          // +0x2464: set by 0x80504194
    Callback mUnk2478;          // +0x2478: set by 0x805043C0, otherwise 0x800C6ED8 is called
    Callback mUnk248C;          // +0x248C: set by 0x805045EC
    DrawCallback mOnDraw;       // +0x24A0: set by 0x80504818
};

}  // namespace atn

#endif  // ATN_SOFTKEYBOARDBASE_H
