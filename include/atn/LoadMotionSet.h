#ifndef ATN_LOADMOTIONSET_H
#define ATN_LOADMOTIONSET_H

#include "atn/LoadCore.h"
#include "atn/Motion.h"
#include "atn/SimpleArray.h"

namespace atn {

struct MotionSetRef;

struct MotionSetRefHolder {
    MotionSetRef* mPtr; // +0x00

    MotionSetRefHolder() : mPtr(0) {}
    ~MotionSetRefHolder();
};

} // namespace atn

extern "C" void fn_80470528(atn::MotionSetRefHolder* holder);
// 0x80470364: shares the pack file, reads it if nobody has it yet. The meaning of the three numbers is unknown.
extern "C" void fn_80470364(atn::MotionSetRefHolder* holder, const char* name, int a, int b, int c);

namespace atn {

inline MotionSetRefHolder::~MotionSetRefHolder() {
    fn_80470528(this);
}

// sizeof 0x10. The name is descriptive.
struct MotionSetEntry {
    int mMotionNo;   // +0x00
    Motion mMotion;  // +0x04
};

class LoadMotionSet : public LoadCore {
public:
    explicit LoadMotionSet(const char* name) : LoadCore(name), mLoadParam(0), mFlag68(0), mUnk70(0) {}
    virtual ~LoadMotionSet();
    virtual void VFunc01();

    SimpleArray<MotionSetEntry> mEntries; // +0x5C
    int (*mLoadParam)(const char* name);  // +0x64
    unsigned int mFlag68;              // +0x68
    MotionSetRefHolder mRefHolder;     // +0x6C
    int mUnk70;                        // +0x70: set by 0x80477694, which does not share the file
};

} // namespace atn

#endif // ATN_LOADMOTIONSET_H
