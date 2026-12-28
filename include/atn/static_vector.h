#pragma once
#ifndef ATN_STATIC_VECTOR_H
#define ATN_STATIC_VECTOR_H

#include <new>

namespace atn {

// The part that does not depend on the type: size, empty and clear are one function each for all instances (0x80372574,
// 0x803D6EDC, 0x803CF734). The name is in LastWorld_tools.rso.
class static_container_base {
public:
    static_container_base() : mSize(0) {}

    unsigned int size() const { return mSize; }
    bool empty() const { return mSize == 0; }
    void clear() { mSize = 0; }

protected:
    unsigned int mSize;  // +0x00
};

// The elements. A class of its own explains the second test for null in the destructors of the classes that have a
// static_vector (0x800CDD8C, 0x803334D0, 0x8001486C). The name is in LastWorld_tools.rso, and so is full(), which
// belongs to this class there.
template <typename T, int N>
class static_container : public static_container_base {
public:
    bool full() const { return mSize >= N; }

protected:
    T mItems[N];  // +0x04
};

// Fixed-capacity vector: the count comes first, then N elements in place.
// Names from LastWorld_tools.rso: atn::static_vector<T, N>.
template <typename T, int N>
class static_vector : public static_container<T, N> {
public:
    static_vector() {}

    T* begin() { return &mItems[0]; }
    T* end() { return &mItems[mSize]; }
    const T* begin() const { return &mItems[0]; }
    const T* end() const { return &mItems[mSize]; }
    // The one in LastWorld_tools.rso (static_vector<int, 10>). Loops with an unsigned index need it: 0x80445130.
    // Only with an unsigned index, as named in LastWorld_tools.rso: __vc__Q23atn19static_vector<i,10>FUi. An int index is
    // converted and added again at every use (0x80520638), an unsigned one becomes a moving pointer (0x80445130).
    T& operator[](unsigned int index) { return mItems[index]; }
    const T& operator[](unsigned int index) const { return mItems[index]; }

    T& back() { return mItems[mSize - 1]; }  // 0x8050C12C and 0x805A7820 load the element with an offset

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
    // Closes the gap (inlined in CharaStatus::RemoveWeaponSP and ClearBuffSP). It returns the position, as
    // in LastWorld_tools.rso (static_vector<int, 10>). The index of its own is needed in 0x803D83A8.
    T* erase(T* position) {
        int index = position - begin();
        for (int i = index; i < mSize - 1; i++) {
            mItems[i] = mItems[i + 1];
        }
        mSize--;
        return position;
    }
    // Inlined in 0x8046E410. It copies the next element whatever the number of the erased ones is.
    void erase(T* first, T* last) {
        unsigned int index = first - begin();
        unsigned int lastIndex = last - begin();
        unsigned int count = lastIndex - index;
        for (unsigned int i = index; i < mSize - 1; i++) {
            if (i + count > mSize) {
                break;
            }
            mItems[i] = mItems[i + 1];
        }
        mSize -= lastIndex - index;
    }
    void pop_back() { mSize--; }  // inlined in 0x80445F44 and 0x804E67A0
    void resize(unsigned int size) { mSize = size; }  // inlined in 0x804E4860, 0x80508DA0 and 0x8050B228
};

}  // namespace atn

#endif  // ATN_STATIC_VECTOR_H
