#pragma once
#ifndef PLACEMENTNEW_H
#define PLACEMENTNEW_H

// Placement new that returns the type of its argument.
template <typename T>
inline T* operator new(unsigned long, T* p) {
    return p;
}

#endif  // PLACEMENTNEW_H
