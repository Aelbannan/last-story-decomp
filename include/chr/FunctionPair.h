#pragma once
#ifndef CHR_FUNCTION_PAIR_H
#define CHR_FUNCTION_PAIR_H

#include <boost/function.hpp>

namespace chr {

// Calls two functions one after the other, sizeof 0x28. Used by the VFunc02 at 0x8019C234 and 0x801AEA04.
// The name is descriptive.
class FunctionPair {
public:
    // 0x8019C8A8, next to its first user 0x8019C234; never inlined.
    FunctionPair(const boost::function<void()>& first, const boost::function<void()>& second);

    void operator()() const {
        mFirst();
        mSecond();
    }

private:
    boost::function<void()> mFirst;   // +0x00
    boost::function<void()> mSecond;  // +0x14
};

}  // namespace chr

#endif  // CHR_FUNCTION_PAIR_H
