#ifndef ATN_LOADEFP_H
#define ATN_LOADEFP_H

#include "atn/Color.h"
#include "atn/EffFile.h"
#include "atn/LoadCore.h"
#include "atn/SimpleArray.h"
#include "atn/Vector3.h"

namespace atn {

// Contents of an effect set file, sizeof 0x14. All names are descriptive.
class EfpData {
public:
    // sizeof 0x54.
    struct Entry {
        int mUnk00;             // +0x00: 0 if it is not used (0x8023AE34)
        int mStart;             // +0x04: frame in which the effect begins
        int mEnd;               // +0x08: frame in which it ends, 0 for never
        Vector3 mPosition;      // +0x0C
        Vector3 mRotation;      // +0x18
        float mScale;           // +0x24
        Color mColor;           // +0x28
        unsigned int mType;     // +0x38: eff::Locator::Type, 4 for a node of a model
        unsigned int mNodeId;   // +0x3C: CRC of its name
        unsigned int mUnk40;    // +0x40: passed to EffectManager::PlayEx
        int mUnk44;             // +0x44: the same
        EffFile mFile;          // +0x48
    };

    EfpData() : mState(0), mUnk0C(0), mUnk10(0) {}  // out of line at 0x8024373C
    ~EfpData() { fn_802437C0(); }

    void fn_802437B4(const char* name);                // 0x802437B4: sets mState to 1; the name is not used
    void fn_802437C0();                                // 0x802437C0: frees the entries
    int fn_80243814(char* buffer, unsigned int size);  // 0x80243814: 0 once everything is loaded

    SimpleArray<Entry> mEntries;  // +0x00
    int mState;                   // +0x08: 1 = the file has to be parsed, 2 = the effects are loading, 3 = ready
    int mUnk0C;                    // +0x0C
    int mUnk10;                    // +0x10
};

class LoadEfp : public LoadCore {
public:
    explicit LoadEfp(const char* name) : LoadCore(name) { mData.fn_802437B4(mName); }
    virtual ~LoadEfp();
    virtual void VFunc01();

    EfpData mData;  // +0x5C
};

} // namespace atn

#endif // ATN_LOADEFP_H
