#ifndef ATN_LOADEFP_H
#define ATN_LOADEFP_H

#include "atn/EffFile.h"
#include "atn/LoadCore.h"
#include "atn/SimpleArray.h"

namespace atn {

// Contents of an effect set file, sizeof 0x14. All names are descriptive.
class EfpData {
public:
    // sizeof 0x54.
    struct Entry {
        unsigned char mUnk00[0x48];  // +0x00
        EffFile mFile;               // +0x48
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
