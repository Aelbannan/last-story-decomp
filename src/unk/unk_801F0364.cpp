#include "atn/D2A_Var.h"

// The name of this file is unknown. In the link order it stands between D2A_Frame.cpp and D2A_Line.cpp.

namespace atn {

namespace d2a {

// Value between two keys, inlined in the three versions of GetKeyValue; the name is descriptive. Texts are not mixed.
static inline void Interpolate(int& value, const KeyInt* previous, const KeyInt* next, int frame) {
    value = 0;
    if (previous != 0 && next == 0) {
        value = previous->mValue;
    } else if (previous == 0 && next != 0) {
        value = next->mValue;
    } else if (previous != 0 && next != 0) {
        float rate = (float)(frame - previous->mFrame) / (float)(next->mFrame - previous->mFrame);
        value = previous->mValue + (int)(rate * (next->mValue - previous->mValue));
    }
}

static inline void Interpolate(float& value, const KeyFloat* previous, const KeyFloat* next, int frame) {
    value = 0.0f;
    if (previous != 0 && next == 0) {
        value = previous->mValue;
    } else if (previous == 0 && next != 0) {
        value = next->mValue;
    } else if (previous != 0 && next != 0) {
        float rate = (float)(frame - previous->mFrame) / (float)(next->mFrame - previous->mFrame);
        value = previous->mValue + rate * (next->mValue - previous->mValue);
    }
}

static inline void Interpolate(std::wstring& value, const KeyWstr* previous, const KeyWstr* next, int frame) {
    value.clear();
    if (previous != 0) {
        value = previous->mValue;
    } else if (next != 0) {
        value = next->mValue;
    }
}

template <typename T, typename Key>
void KeyList<T, Key>::SetKeyValue(int frame, T value, int arg2) {
    for (int i = 0; i < mSize; i++) {
        if (frame == mKeys[i].mFrame) {
            mKeys[i].mValue = value;
            break;
        }
    }
}

template <typename T, typename Key>
T KeyList<T, Key>::GetKeyValue(int frame) {
    if (mSize == 0) {
        return T();
    }
    if (mSize <= 1 || frame <= mKeys[0].mFrame) {
        return mKeys[0].mValue;
    }

    Key* previous = 0;
    Key* next = &mKeys[0];
    bool found = false;
    for (int i = 0; i < mSize; i++) {
        previous = next;
        next = &mKeys[i];
        if (frame <= next->mFrame) {
            found = true;
            break;
        }
    }
    if (!found) {
        return next->mValue;
    }

    T value;
    Interpolate(value, previous, next, frame);
    return value;
}

template class KeyList<int, KeyInt>;
template class KeyList<float, KeyFloat>;
template class KeyList<std::wstring, KeyWstr>;

}  // namespace d2a

}  // namespace atn
