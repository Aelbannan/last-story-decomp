#ifndef ATN_WAITCALLBACK_H
#define ATN_WAITCALLBACK_H

#include "atn/SimpleVector.h"
#include "boost/function.h"

// 0x8087EE94: functions that are called while the game waits, made at 0x8047A5C8. The name is unknown.
extern "C" atn::SimpleVector<boost::function<void()> >* lbl_8087EE94;

namespace atn {

// Inlined in 0x80046228 and 0x80473FCC. Descriptive name.
inline void CallAll(SimpleVector<boost::function<void()> >& functions) {
    for (unsigned int i = 0; i < functions.size(); i++) {
        functions[i]();
    }
}

} // namespace atn

#endif // ATN_WAITCALLBACK_H
