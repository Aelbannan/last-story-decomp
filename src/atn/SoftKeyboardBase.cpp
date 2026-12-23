#include "atn/SoftKeyboardBase.h"

namespace atn {

template <typename T, int N>
SoftKeyboardBase<T, N>::SoftKeyboardBase()
    : mUnk2404(1), mUsePointer(1), mUseKeyboard(1), mUnk2410(0), mActive(0), mCursorRow(-1), mCursorColumn(-1),
      mMaxLength(0x400), mPressedKey(0) {
    mText[0] = 0;
}

template <typename T, int N>
SoftKeyboardBase<T, N>::~SoftKeyboardBase() {}

template SoftKeyboardBase<wchar_t, 0>::SoftKeyboardBase();
template SoftKeyboardBase<wchar_t, 0>::~SoftKeyboardBase();

}  // namespace atn
