#include "atn/SoftKeyboardBase.h"

#include "atn/Keyboard.h"
#include "atn/Pad.h"
#include "atn/WiiPad.h"

#include <wchar.h>

namespace atn {

// Was this key of the USB keyboard pressed in this frame.
bool fn_800C6128(wchar_t code) {
    Keyboard* keyboard = Keyboard::GetInstance();
    return keyboard != 0 ? keyboard->Press(Keyboard::PORT_0, code) : false;
}

// Place of the pointer, outside of all keys if there is none.
Vector2 fn_800C6190() {
    WiiPad* pad = WiiPad::GetInstance();
    if (pad != 0 && pad->mPointerEnabled != 0) {
        return pad->fn_800DF154(0);
    }
    return Vector2(-1.0f, -1.0f);
}

// The same questions to the pad, which may not exist yet.
inline bool IsPadPress(Pad::Key key) {
    Pad* pad = Pad::GetInstance();
    return (pad != 0 ? pad->Press(Pad::PORT_0, key) : 0) != 0;
}
inline bool IsPadRepeat(Pad::Key key) {
    Pad* pad = Pad::GetInstance();
    return (pad != 0 ? pad->Repeat(Pad::PORT_0, key) : 0) != 0;
}
inline bool IsPadOther(Pad::Key key) {
    Pad* pad = Pad::GetInstance();
    return (pad != 0 ? pad->fn_800A5584(Pad::PORT_0, key) : 0) != 0;
}

// Removed by the linker. Reconstructed from the weak test and destructor of boost::function<void()> (0x800C61C0 and
// 0x800C622C) before the constructor, as the keyboard calls its functions; the name and body are not proven.
void CallCallback(const boost::function<void()>& function) {
    if (function) {
        boost::function<void()> callback(function);  // the function may be replaced while it runs
        callback();
    }
}

template <typename T, int N>
SoftKeyboardBase<T, N>::SoftKeyboardBase()
    : mUnk2404(1), mUsePointer(1), mUseKeyboard(1), mUnk2410(0), mActive(0), mCursorRow(-1), mCursorColumn(-1),
      mMaxLength(0x400), mPressedKey(0) {}

template <typename T, int N>
SoftKeyboardBase<T, N>::~SoftKeyboardBase() {}

template <typename T, int N>
void SoftKeyboardBase<T, N>::Execute() {
    if (mActive == 0) {
        return;
    }

    // The cursor skips empty places and the other parts of a large key.
    if (fn_800C6F28()) {
        T code = mKeys[mCursorRow][mCursorColumn].mCode;
        int row = mCursorRow;
        do {
            mCursorRow--;
            if (mCursorRow < 0) {
                mCursorRow = 7;
            }
            if (mCursorRow == row) {
                break;
            }
        } while (mKeys[mCursorRow][mCursorColumn].mEnabled == 0 || mKeys[mCursorRow][mCursorColumn].mCode == 0 ||
                 code == mKeys[mCursorRow][mCursorColumn].mCode);
        if (mOnMove) {
            mOnMove(row, mCursorColumn, mKeys[row][mCursorColumn], mCursorRow, mCursorColumn,
                    mKeys[mCursorRow][mCursorColumn]);
        }
    }
    if (fn_800C6FB4()) {
        T code = mKeys[mCursorRow][mCursorColumn].mCode;
        int row = mCursorRow;
        do {
            mCursorRow++;
            if (mCursorRow >= 8) {
                mCursorRow = 0;
            }
            if (mCursorRow == row) {
                break;
            }
        } while (mKeys[mCursorRow][mCursorColumn].mEnabled == 0 || mKeys[mCursorRow][mCursorColumn].mCode == 0 ||
                 code == mKeys[mCursorRow][mCursorColumn].mCode);
        if (mOnMove) {
            mOnMove(row, mCursorColumn, mKeys[row][mCursorColumn], mCursorRow, mCursorColumn,
                    mKeys[mCursorRow][mCursorColumn]);
        }
    }
    if (fn_800C7040()) {
        T code = mKeys[mCursorRow][mCursorColumn].mCode;
        int column = mCursorColumn;
        do {
            mCursorColumn--;
            if (mCursorColumn < 0) {
                mCursorColumn = 31;
            }
            if (mCursorColumn == column) {
                break;
            }
        } while (mKeys[mCursorRow][mCursorColumn].mEnabled == 0 || mKeys[mCursorRow][mCursorColumn].mCode == 0 ||
                 code == mKeys[mCursorRow][mCursorColumn].mCode);
        if (mOnMove) {
            mOnMove(mCursorRow, column, mKeys[mCursorRow][column], mCursorRow, mCursorColumn,
                    mKeys[mCursorRow][mCursorColumn]);
        }
    }
    if (fn_800C70CC()) {
        T code = mKeys[mCursorRow][mCursorColumn].mCode;
        int column = mCursorColumn;
        do {
            mCursorColumn++;
            if (mCursorColumn >= 32) {
                mCursorColumn = 0;
            }
            if (mCursorColumn == column) {
                break;
            }
        } while (mKeys[mCursorRow][mCursorColumn].mEnabled == 0 || mKeys[mCursorRow][mCursorColumn].mCode == 0 ||
                 code == mKeys[mCursorRow][mCursorColumn].mCode);
        if (mOnMove) {
            mOnMove(mCursorRow, column, mKeys[mCursorRow][column], mCursorRow, mCursorColumn,
                    mKeys[mCursorRow][mCursorColumn]);
        }
    }

    if (mUseKeyboard != 0) {
        bool isFound = false;
        for (int row = 0; row < 8; row++) {
            for (int column = 0; column < 32; column++) {
                Key* key = &mKeys[row][column];
                if (key->mEnabled != 0 && key->mCode != 0 && fn_800C6128(key->mCode)) {
                    if (mOnMove) {
                        mOnMove(mCursorRow, mCursorColumn, mKeys[mCursorRow][mCursorColumn], row, column, *key);
                    }
                    mCursorRow = row;
                    mCursorColumn = column;
                    isFound = true;
                }
            }
            if (isFound) {
                break;
            }
        }
    }

    if (mUsePointer != 0) {
        bool isFound = false;
        Vector2 position = fn_800C6190();
        for (int row = 0; row < 8; row++) {
            for (int column = 0; column < 32; column++) {
                Key* key = &mKeys[row][column];
                if (key->mEnabled != 0 && key->mCode != 0 && key->fn_800C79DC(position)) {
                    if (mCursorRow != row || mCursorColumn != column) {
                        if (mOnMove) {
                            mOnMove(mCursorRow, mCursorColumn, mKeys[mCursorRow][mCursorColumn], row, column,
                                    mKeys[row][column]);
                        }
                        mCursorRow = row;
                        mCursorColumn = column;
                    }
                    isFound = true;
                    break;
                }
            }
            if (isFound) {
                break;
            }
        }
    }

    if (fn_800C7158()) {
        T code = mKeys[mCursorRow][mCursorColumn].mCode;
        if (mUnk243C) {
            mUnk243C(mCursorRow, mCursorColumn, mKeys[mCursorRow][mCursorColumn]);
        } else {
            fn_800C6E60(code);
        }
    } else if (fn_800C71D0()) {
        if (mUnk2450) {
            mUnk2450(mCursorRow, mCursorColumn, mKeys[mCursorRow][mCursorColumn]);
        }
    } else if (fn_800C7248()) {
        if (mUnk2464) {
            mUnk2464();
        }
    } else if (fn_800C72C0()) {
        if (mUnk2478) {
            mUnk2478();
        } else {
            fn_800C6ED8();
        }
    } else if (fn_800C7338()) {
        if (mUnk248C) {
            mUnk248C();
        }
    }
    mPressedKey = &mKeys[mCursorRow][mCursorColumn];
}

template <typename T, int N>
void SoftKeyboardBase<T, N>::Draw() {
    if (mOnDraw.empty()) {
        return;
    }
    for (int row = 0; row < 8; row++) {
        for (int column = 0; column < 32; column++) {
            Key* key = &mKeys[row][column];
            if (key->mEnabled != 0 && key->mCode != 0) {
                mOnDraw(row, column, *key, mPressedKey == key);
            }
        }
    }
}

template <typename T, int N>
void SoftKeyboardBase<T, N>::fn_800C6E60(T code) {
    if (wcslen(mText.c_str()) < mMaxLength - 1 && wcslen(mText.c_str()) < 0x400 - 2) {
        T* end = &mText[wcslen(mText.c_str())];
        end[0] = code;
        end[1] = 0;
    }
}

template <typename T, int N>
void SoftKeyboardBase<T, N>::fn_800C6ED8() {
    if (wcslen(mText.c_str()) != 0) {
        T* end = &mText[wcslen(mText.c_str())];
        end[-1] = 0;
    }
}

template <typename T, int N>
bool SoftKeyboardBase<T, N>::fn_800C6F28() const {
    bool result = mUnk2404 != 0;
    if (result) {
        result = IsPadRepeat(Pad::KEY_0);
        if (!result) {
            result = IsPadRepeat(Pad::KEY_26);
        }
    }
    return result;
}

template <typename T, int N>
bool SoftKeyboardBase<T, N>::fn_800C6FB4() const {
    bool result = mUnk2404 != 0;
    if (result) {
        result = IsPadRepeat(Pad::KEY_1);
        if (!result) {
            result = IsPadRepeat(Pad::KEY_25);
        }
    }
    return result;
}

template <typename T, int N>
bool SoftKeyboardBase<T, N>::fn_800C7040() const {
    bool result = mUnk2404 != 0;
    if (result) {
        result = IsPadRepeat(Pad::KEY_2);
        if (!result) {
            result = IsPadRepeat(Pad::KEY_23);
        }
    }
    return result;
}

template <typename T, int N>
bool SoftKeyboardBase<T, N>::fn_800C70CC() const {
    bool result = mUnk2404 != 0;
    if (result) {
        result = IsPadRepeat(Pad::KEY_3);
        if (!result) {
            result = IsPadRepeat(Pad::KEY_24);
        }
    }
    return result;
}

template <typename T, int N>
bool SoftKeyboardBase<T, N>::fn_800C7158() const {
    bool result = mUnk2404 != 0;
    if (!result) {
        result = mUsePointer != 0;
    }
    if (result) {
        result = IsPadPress(Pad::KEY_4);
    }
    return result;
}

template <typename T, int N>
bool SoftKeyboardBase<T, N>::fn_800C71D0() const {
    bool result = mUnk2404 != 0;
    if (!result) {
        result = mUsePointer != 0;
    }
    if (result) {
        result = IsPadOther(Pad::KEY_4);
    }
    return result;
}

template <typename T, int N>
bool SoftKeyboardBase<T, N>::fn_800C7248() const {
    bool result = mUnk2404 != 0;
    if (!result) {
        result = mUsePointer != 0;
    }
    if (result) {
        result = IsPadOther(Pad::KEY_14);
    }
    return result;
}

template <typename T, int N>
bool SoftKeyboardBase<T, N>::fn_800C72C0() const {
    bool result = mUnk2404 != 0;
    if (!result) {
        result = mUsePointer != 0;
    }
    if (result) {
        result = IsPadPress(Pad::KEY_15);
    }
    return result;
}

template <typename T, int N>
bool SoftKeyboardBase<T, N>::fn_800C7338() const {
    bool result = mUnk2404 != 0;
    if (!result) {
        result = mUsePointer != 0;
    }
    if (result) {
        result = IsPadPress(Pad::KEY_5);
    }
    return result;
}

template <typename T, int N>
void SoftKeyboardBase<T, N>::fn_800C73B0() {
    mActive = 1;
    if (mCursorRow >= 0 && mCursorColumn >= 0) {
        return;
    }
    for (int row = 0; row < 8; row++) {
        for (int column = 0; column < 32; column++) {
            Key* key = &mKeys[row][column];
            if (key->mEnabled != 0 && key->mCode != 0) {
                mCursorRow = row;
                mCursorColumn = column;
                break;
            }
        }
        if (mCursorRow >= 0 && mCursorColumn >= 0) {
            break;
        }
    }
}

template <typename T, int N>
void SoftKeyboardBase<T, N>::fn_800C755C() {
    mActive = 0;
}

template <typename T, int N>
void SoftKeyboardBase<T, N>::fn_800C7568(int row, int column) {
    if (row >= 0 && row < 8 && column >= 0 && column < 32 && mKeys[row][column].mEnabled != 0) {
        int oldRow = mCursorRow;
        int oldColumn = mCursorColumn;
        mCursorRow = row;
        mCursorColumn = column;
        if (mOnMove) {
            mOnMove(oldRow, oldColumn, mKeys[oldRow][oldColumn], mCursorRow, mCursorColumn,
                    mKeys[mCursorRow][mCursorColumn]);
        }
    }
}

template <typename T, int N>
bool SoftKeyboardBase<T, N>::Key::fn_800C79DC(const Vector2& position) const {
    return mMin.x <= position.x && position.x < mMax.x && mMin.y <= position.y && position.y < mMax.y;
}

template class SoftKeyboardBase<wchar_t, 0>;

}  // namespace atn
