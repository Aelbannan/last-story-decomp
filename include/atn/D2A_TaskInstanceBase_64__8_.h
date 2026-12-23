#ifndef ATN_D2A_TASKINSTANCEBASE_64__8__H
#define ATN_D2A_TASKINSTANCEBASE_64__8__H

#include "atn/D2A_Task.h"

struct D2A_InstanceEntryA_64__8 {
    unsigned char mType;       // +0x00
    unsigned char mFlag;       // +0x01
    unsigned char mPad02[2];   // +0x02
    int mField04;              // +0x04
    float mField08;            // +0x08
};

struct D2A_InstanceEntryB_64__8;

struct D2A_InstanceElem_64__8 {
    unsigned int mField00;     // +0x00
    unsigned int mField04;     // +0x04
    unsigned int mField08;     // +0x08
    unsigned int mField0C;     // +0x0C
    ~D2A_InstanceElem_64__8();
};

struct D2A_InstanceElemArray_64__8 {
    int mCount;                            // +0x00
    D2A_InstanceElem_64__8 mItems[8];       // +0x04
};

struct D2A_InstanceContainerB_64__8 {
    D2A_InstanceElemArray_64__8 mInner;     // +0x00
};

struct D2A_InstanceList_64__8 {
    int mField0;
    atn::D2A_Task* mTask;
    int mRefCount;
};

struct D2A_InstanceListGlobal_64__8 {
    unsigned int mCount;
    D2A_InstanceList_64__8 mEntries[256];
};

namespace atn {
class D2A_TaskInstanceTask_64__8_ : public Task {
};

class D2A_TaskInstanceBase_64__8_ : public D2A_TaskInstanceTask_64__8_ {
public:
    virtual ~D2A_TaskInstanceBase_64__8_();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();

    void fn_801F54CC();  // passes the stored variables to the task; the name is unknown

private:
    D2A_Task* volatile mTask;                                // +0x48
    unsigned char mField4C;                         // +0x4C
    unsigned char mField4D;                         // +0x4D
    unsigned char mField4E;                         // +0x4E
    unsigned char mPad4F;                           // +0x4F
    float mTimer;                                   // +0x50
    float mStep;                                    // +0x54
    unsigned int mCountA;                           // +0x58
    D2A_InstanceEntryA_64__8 mEntriesA[64];          // +0x5C
    D2A_InstanceContainerB_64__8 mContainerB;        // +0x1DC
};
}  // namespace atn

#endif  // ATN_D2A_TASKINSTANCEBASE_64__8__H
