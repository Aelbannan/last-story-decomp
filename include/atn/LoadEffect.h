#ifndef ATN_LOADEFFECT_H
#define ATN_LOADEFFECT_H

#include "atn/LoadCore.h"

namespace atn {

struct EffectSub {
    unsigned int mField00; // +0x00
};

struct EffectEntry {
    virtual ~EffectEntry();

    unsigned char mPad04[0x2C]; // +0x04..+0x2F
    unsigned int mSub30;        // +0x30
    unsigned char mPad34[0xD0]; // +0x34..+0x103
    unsigned int mType104;      // +0x104
    unsigned char mPad108[0x30]; // +0x108..+0x137
};

class LoadEffect : public LoadCore {
public:
    virtual ~LoadEffect();
    virtual void VFunc01();

    EffectSub mSub;                  // +0x5C
    unsigned int mPad60;             // +0x60
    unsigned int mCount;             // +0x64
    EffectEntry* mEntries;           // +0x68
    unsigned char mPad6C[0x24];      // +0x6C..+0x8F
    EffectEntry** mResults;          // +0x90
};

} // namespace atn

#endif // ATN_LOADEFFECT_H
