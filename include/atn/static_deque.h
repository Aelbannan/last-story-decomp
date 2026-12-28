#pragma once
#ifndef ATN_STATIC_DEQUE_H
#define ATN_STATIC_DEQUE_H

#include <boost/iterator/iterator_facade.hpp>

#include "atn/static_vector.h"

namespace atn {

// Fixed-capacity ring buffer: the count, N elements in place, then the index of the first element.
// Names from LastWorld_tools.rso: atn::static_deque<T, N>; the game has <int, 8> and <BattleTask::AttackLog, 32>.
// The count and the elements are those of static_vector: Event::Manager::LoopExecute calls the same empty (0x803D6EDC).
template <typename T, int N>
class static_deque : public static_container<T, N> {
public:
    // Inlined in BattleTask::LoopExecute (0x800F3EF4) and 0x8047EA34, where the code shows the casts of the facade.
    // The position is in a base class: BattleTask::Draw (0x800F5314) keeps the copy that `it++` makes. The name of the
    // base class is descriptive.
    template <typename Derived, typename U>
    class iterator_base : public boost::iterator_facade<Derived, U> {
    public:
        // Hides the operator of the facade. Inferred from the registers of BattleTask::Draw (0x800F5314) only.
        U* operator->() const { return &static_cast<const Derived*>(this)->dereference(); }

    protected:
        iterator_base(static_deque* deque, unsigned int index) : mDeque(deque), mIndex(index) {}

        friend class boost::iterator_core_access;
        friend class static_deque;
        U& dereference() const { return (*mDeque)[mIndex]; }
        void increment() { ++mIndex; }
        bool equal(const iterator_base& other) const { return mIndex == other.mIndex; }

        static_deque* mDeque;
        unsigned int mIndex;
    };
    class iterator : public iterator_base<iterator, T> {
    public:
        iterator(static_deque* deque, unsigned int index) : iterator_base<iterator, T>(deque, index) {}

    private:
        friend class boost::iterator_core_access;
        friend class static_deque;
    };

    static_deque() : mHead(0) {}

    iterator begin() { return iterator(this, 0); }
    iterator end() { return iterator(this, mSize); }
    T& operator[](unsigned int index) { return mItems[(mHead + index) % N]; }

    bool full() const { return mSize >= N; }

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
    unsigned int mHead;  // +0x04 + N * sizeof(T)
};

}  // namespace atn

#endif  // ATN_STATIC_DEQUE_H
