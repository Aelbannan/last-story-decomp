#pragma once
#ifndef ATN_STATIC_DEQUE_H
#define ATN_STATIC_DEQUE_H

namespace atn {

// Fixed-capacity ring buffer: the count, N elements in place, then the index of the first element.
// Names from LastWorld_tools.rso: atn::static_deque<T, N>; the game has <int, 8> and <BattleTask::AttackLog, 32>.
template <typename T, int N>
class static_deque {
public:
    // Inlined in BattleTask::LoopExecute (0x800F3EF4) and 0x8047EA34.
    class iterator {
    public:
        iterator(static_deque* deque, unsigned int index) : mDeque(deque), mIndex(index) {}
        T& operator*() const { return (*mDeque)[mIndex]; }
        T* operator->() const {
            unsigned int index = (mDeque->mHead + mIndex) % N;
            return &mDeque->mItems[index];
        }
        iterator& operator++() {
            ++mIndex;
            return *this;
        }
        iterator operator++(int) {
            return iterator(mDeque, mIndex++);
        }
        bool operator==(const iterator& other) const { return mIndex == other.mIndex; }
        bool operator!=(const iterator& other) const { return !(*this == other); }

    private:
        friend class static_deque;
        static_deque* mDeque;
        unsigned int mIndex;
    };

    static_deque() : mSize(0), mHead(0) {}

    iterator begin() { return iterator(this, 0); }
    iterator end() { return iterator(this, mSize); }
    T& operator[](unsigned int index) { return mItems[(mHead + index) % N]; }

    unsigned int size() const { return mSize; }
    bool empty() const { return mSize == 0; }
    bool full() const { return mSize >= N; }
    void clear() { mSize = 0; }

    // Appends without an overflow check; the caller tests full() (0x80376374).
    void push_back(const T& value) {
        mItems[(mHead + mSize) % N] = value;
        mSize++;
    }
    // Inlined in BattleTask::Explode (0x800FAB80) and at 0x8032F764; does not check the size.
    void pop_front() {
        mHead = (mHead + 1) % N;
        mSize--;
    }

    // Closes the gap; returns the position of the element after it.
    iterator erase(iterator position) {
        for (unsigned int i = position.mIndex; i < mSize - 1; i++) {
            (*this)[i] = (*this)[i + 1];
        }
        mSize--;
        return position;
    }

    T& front() { return mItems[mHead]; }  // weak at 0x80487C08, inlined in 0x80372964; no modulo
    T& back() { return mItems[(mHead + mSize - 1) % N]; }  // inlined in 0x8032F828

private:
    unsigned int mSize;  // +0x00
    T mItems[N];         // +0x04
    unsigned int mHead;  // +0x04 + N * sizeof(T)
};

}  // namespace atn

#endif  // ATN_STATIC_DEQUE_H
