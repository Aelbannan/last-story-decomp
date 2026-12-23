#ifndef ATN_LOADMOTIONCOMMANDDATA_H
#define ATN_LOADMOTIONCOMMANDDATA_H

#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/LoadCore.h"
#include "atn/SimpleVector.h"
#include "atn/static_string.h"

namespace atn {

struct MotionCommandSub;

typedef void (*MotionCommandCallback)(MotionCommandSub* sub, char* buffer, unsigned int size);

// Lists read from a motion command file. The names are descriptive.
struct MotionCommandSub {
    // Element of mUnk00. It has a constructor, which shows in the array header; its size is unknown.
    struct Unk00 {
        Unk00() {}

        int mUnk00;  // +0x00
    };

    int fn_800A091C();  // 0x800A091C: 1 while one of the effects is loading

    SimpleVector<Unk00> mUnk00;                    // +0x00
    SimpleVector<EffFile> mEffs;                   // +0x0C
    SimpleVector<EfpFile> mEfps;                   // +0x18
    SimpleVector<static_string<32, char> > mSeNames;  // +0x24
};

class LoadMotionCommandData : public LoadCore {
public:
    explicit LoadMotionCommandData(const char* name) : LoadCore(name), mCount(1), mCallback(0), mField64(0) {}
    virtual ~LoadMotionCommandData();
    virtual void VFunc01();

    unsigned int mCount;              // +0x5C
    MotionCommandCallback mCallback;  // +0x60
    char* mField64;                   // +0x64
    MotionCommandSub mSub;            // +0x68
};

} // namespace atn

#endif // ATN_LOADMOTIONCOMMANDDATA_H
