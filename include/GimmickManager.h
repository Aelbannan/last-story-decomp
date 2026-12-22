#ifndef GIMMICKMANAGER_H
#define GIMMICKMANAGER_H

#include "atn/MindowsScopePtr.h"
#include "atn/SimpleArray.h"
#include "atn/SimpleVector.h"
#include "atn/Task.h"
#include "atn/Vector3.h"
#include "atn/static_string.h"

namespace gmk {

// One row of "/database/gimmick/%s_se.csv", filled by 0x803EE7FC. sizeof 0x4C (0x803EEB38).
struct SeTable {
    SeTable();
    ~SeTable();  // 0x803EDF7C

    int mUnk00;                           // +0x00
    int mUnk04;                           // +0x04
    int mUnk08;                           // +0x08
    int mUnk0C;                           // +0x0C
    atn::static_string<32, char> mUnk10;  // +0x10
    atn::Vector3 mUnk30;                  // +0x30
    float mUnk3C;                         // +0x3C
    int mUnk40;                           // +0x40, hash
    int mUnk44;                           // +0x44, flag bits
    int mUnk48;                           // +0x48
};

}  // namespace gmk

// Stands in for GimmickCommon, whose header keeps the list link at +0x5C as a protected int.
class GimmickTaskBase : public atn::Task {
public:
    void SetFlag4() { mFlags |= 4; }

    unsigned char mPad48[0x14];
    GimmickTaskBase* mNext5C;  // +0x5C
};

// sizeof 0x90 (allocation in 0x803EDFBC). Constructor 0x803EE024, instance pointer 0x8087F4A0.
class GimmickManager : public atn::Task {
public:
    explicit GimmickManager(atn::Task* parent);
    virtual ~GimmickManager();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();

    static GimmickManager* SetTask(atn::Task* parent);     // 0x803EDFBC, creates and returns instance_
    void Start(const atn::Task* parent);                   // 0x803EE374
    void LoadSeTable(int arg0, int arg1, int arg2);     // 0x803EE5AC

    static GimmickManager* instance_;  // 0x8087F4A0

private:
    GimmickTaskBase* mHead;                        // +0x48
    unsigned int mCount;                           // +0x4C
    int mSeTableArg0;                              // +0x50, arguments of the last LoadSeTable call
    int mSeTableArg1;                              // +0x54
    int mSeTableArg2;                              // +0x58
    atn::SimpleVector<gmk::SeTable> mSeTable;      // +0x5C
    atn::Task* mLoadSeTableTask;                   // +0x68, a LoadSeTableTask (0x803EEB78)
    int mSeTableLoading;                           // +0x6C
    atn::MindowsScopePtr mFolder;                  // +0x70
    atn::MindowsFolder* mUnk74;                    // +0x74, folder returned by CreateFolder
    atn::SimpleArray<atn::MindowsFolder*> mUnk78;  // +0x78, 68 folders "gm%03d", created on demand
    GimmickTaskBase* mUnk80;                       // +0x80, gimmick with id 63000
    GimmickTaskBase* mUnk84;                       // +0x84, gimmick with id 18000
    int mState;                                    // +0x88
    int mUnk8C;                                    // +0x8C, unknown: not initialised
};

#endif  // GIMMICKMANAGER_H
