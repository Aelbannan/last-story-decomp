#pragma once
#ifndef STD_MUTEX_H
#define STD_MUTEX_H

namespace std {
namespace {

// The library is built for one thread: the mutex is empty and a lock does nothing (0x8068BA70, 0x8068BA80). Not shared
// between the files: the same destructor is there twice, 0x8068BA80 and 0x80691EE4. Descriptive names.
class mutex {
public:
    mutex() {}
    void lock() {}
    void unlock() {}
};

// sizeof 0x8
class scoped_lock {
public:
    explicit scoped_lock(mutex& m) : mMutex(m), mLocked(true) { mMutex.lock(); }
    ~scoped_lock() {
        if (mLocked) {
            mMutex.unlock();
        }
    }

private:
    mutex& mMutex;  // +0x0
    bool mLocked;   // +0x4
};

}  // namespace
}  // namespace std

#endif  // STD_MUTEX_H
