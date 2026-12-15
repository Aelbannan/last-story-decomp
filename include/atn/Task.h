#ifndef ATN_TASK_H
#define ATN_TASK_H

#include "atn/TaskBase.h"

namespace atn {

// Verified sizeof(atn::Task) == 0x48 from __ct__Q23atn4TaskFPQ23atn4Task (0x800D1D3C)
// and Init (0x800D1D94). Derived task fields begin at +0x48.
// Confirmed RSO methods (docs/lastworld_tools_symbols.txt):
//   Task(Task* parent), ~Task(), Query(), LoopExecute(), Draw(), DeleteCallBack(Task*),
//   DeleteTask(), FreezeTask(), MeltTask(), IsFreezeTask() const, IsQueriedTask() const,
//   IsChildTaskAllQueried(), SetTaskPause(int)
class Task : public TaskBase {
public:
    explicit Task(Task* parent);
    virtual ~Task();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual void DeleteCallBack(Task* task);

    void DeleteTask();
    void FreezeTask();
    void MeltTask();
    bool IsFreezeTask() const;
    bool IsQueriedTask() const;
    bool IsChildTaskAllQueried();
    void SetTaskPause(int pause);
    unsigned int GetFlags() const { return mFlags; }

protected:
    Task* mFirstChild;   // +0x18
    Task* mNextSibling;  // +0x1C
    Task* mParent;       // +0x20
    Task* mRoot;         // +0x24
    unsigned int mUnk28;          // +0x28
    unsigned int mUnk2C;          // +0x2C
    unsigned int mUnk30;          // +0x30
    unsigned int mUnk34;          // +0x34
    unsigned int mFlags;          // +0x38 (root init = 0x52)
    unsigned int mChildCount;     // +0x3C
    unsigned int mUnk40;          // +0x40
    unsigned int mUnk44;          // +0x44
};

} // namespace atn

#endif // ATN_TASK_H
