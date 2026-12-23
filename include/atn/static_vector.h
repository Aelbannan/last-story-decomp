#pragma once
#ifndef ATN_STATIC_VECTOR_H
#define ATN_STATIC_VECTOR_H

#include <new>

namespace atn {

// Fixed-capacity vector: the count comes first, then N elements in place.
// Names from LastWorld_tools.rso: atn::static_vector<T, N>.
template <typename T, int N>
class static_vector {
public:
    static_vector() : mSize(0) {}

    unsigned int size() const { return mSize; }
    bool empty() const { return mSize == 0; }
    bool full() const { return mSize >= N; }
    T* begin() { return &mItems[0]; }
    T* end() { return &mItems[mSize]; }
    const T* begin() const { return &mItems[0]; }
    const T* end() const { return &mItems[mSize]; }
    // The one in LastWorld_tools.rso (static_vector<int, 10>). Loops with an unsigned index need it: 0x80445130.
    // Only with an unsigned index, as named in LastWorld_tools.rso: __vc__Q23atn19static_vector<i,10>FUi. An int index is
    // converted and added again at every use (0x80520638), an unsigned one becomes a moving pointer (0x80445130).
    T& operator[](unsigned int index) { return mItems[index]; }
    const T& operator[](unsigned int index) const { return mItems[index]; }

    T& back() { return *(end() - 1); }

    // Does not check the capacity (0x8018374C); the version in LastWorld_tools.rso reports an overflow.
    void push_back(const T& value) {
        new (&mItems[mSize]) T(value);
        mSize++;
    }
    // Makes room at the position (inlined in CharaTask::EquipArms). Does not check the capacity either.
    void insert(T* position, const T& value) {
        unsigned int index = position - begin();
        for (unsigned int i = mSize; i > index; i--) {
            mItems[i] = mItems[i - 1];
        }
        mItems[index] = value;
        mSize++;
    }
    // Closes the gap (inlined in CharaStatus::fn_80133E24 and fn_8013407C).
    void erase(T* position) {
        for (int i = position - begin(); i < mSize - 1; i++) {
            mItems[i] = mItems[i + 1];
        }
        mSize--;
    }
    void pop_back() { mSize--; }  // inlined in 0x804E67A0
    void clear() { mSize = 0; }
    void resize(unsigned int size) { mSize = size; }  // inlined in 0x804E4860, 0x80508DA0 and 0x8050B228

private:
    unsigned int mSize;  // +0x00
    T mItems[N];         // +0x04
};

}  // namespace atn

#endif  // ATN_STATIC_VECTOR_H
