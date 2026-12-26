#ifndef ATN_WAITCALLBACK_H
#define ATN_WAITCALLBACK_H

#include "atn/SimpleVector.h"
#include "boost/function.h"

namespace atn {

// Functions that are called while the game waits, one object at 0x8087EE94. The names are unknown. sizeof 0xC
class Unk8087EE94 {
public:
    // Inlined in 0x8047A4C8, with two empty strings of its own at 0x8087E078.
    static void Create();
    // 0x8047AEBC, only called by 0x8047A4C8.
    void fn_8047AEBC(boost::function<void()> callback) { mCallbacks.push_back(callback); }
    // Inlined in 0x80046228, 0x80473FCC and main. Descriptive name.
    void CallAll() {
        for (unsigned int i = 0; i < mCallbacks.size(); i++) {
            mCallbacks[i]();
        }
    }

private:
    SimpleVector<boost::function<void()> > mCallbacks;  // +0x00
};

} // namespace atn

extern "C" atn::Unk8087EE94* lbl_8087EE94;

namespace atn {

inline void Unk8087EE94::Create() {
    if (lbl_8087EE94 == 0) {
        lbl_8087EE94 = new (MEMORY_TAG_1, "", "", 0) Unk8087EE94;
    }
}

} // namespace atn

#endif // ATN_WAITCALLBACK_H
