#pragma once
#ifndef ATN_STATIC_DEQUE_H
#define ATN_STATIC_DEQUE_H

namespace atn {

// Fixed-capacity ring buffer: the count, N elements in place, then the index of the first element.
// Names from LastWorld_tools.rso: atn::static_deque<T, N>; the game has <int, 8> and <BattleTask::AttackLog, 32>.
template <typename T, int N>
class static_deque {
public:
    static_deque() : mSize(0), mHead(0) {}

    unsigned int size() const { return mSize; }
    bool empty() const { return mSize == 0; }
    bool full() const { return mSize >= N; }
    void clear() { mSize = 0; }

    // Appends without an overflow check; the caller tests full() (0x80376374).
    void push_back(const T& value) {
        mItems[(mHead + mSize) % N] = value;
        mSize++;
    }

    // Inlined at 0x8032F764; does not check the size.
    void pop_front() {
        mHead = (mHead + 1) % N;
        mSize--;
    }
    T& front() { return mItems[mHead]; }  // inlined in 0x80372964, no modulo
    T& operator[](int index) { return mItems[(mHead + index) % N]; }

private:
    unsigned int mSize;  // +0x00
    T mItems[N];         // +0x04
    unsigned int mHead;  // +0x04 + N * sizeof(T)
};

}  // namespace atn

#endif  // ATN_STATIC_DEQUE_H
