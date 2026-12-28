#ifndef ATN_LOADMOTIONCOMMANDDATA_H
#define ATN_LOADMOTIONCOMMANDDATA_H

#include "atn/LoadCore.h"
#include "atn/MotionCommandData.h"

namespace atn {

class LoadMotionCommandData : public LoadCore {
public:
    explicit LoadMotionCommandData(const char* name) : LoadCore(name), mCount(1), mCallback(0), mField64(0) {}
    virtual ~LoadMotionCommandData();
    virtual void VFunc01();

    unsigned int mCount;              // +0x5C
    MotionCommandCallback mCallback;  // +0x60
    char* mField64;                   // +0x64
    MotionCommandData mSub;           // +0x68
};

} // namespace atn

#endif // ATN_LOADMOTIONCOMMANDDATA_H
