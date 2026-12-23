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
    virtual void DeleteCallBack(Task* task) {}  // 0x80013CAC

    void DeleteTask();
    void FreezeTask() { mFlags |= 4; }  // out of line at 0x80244CAC
    void MeltTask() { mFlags &= ~4; }
    bool IsFreezeTask() const { return (mFlags & 4) == 4; }
    // The name is descriptive. CharaTask::IsUnkA only gets the registers of 0x80311364, 0x80311BB8 and 0x803123D0 when
    // it tests both flags through functions.
    bool IsDeletedTask() const { return (mFlags & 1) == 1; }
    bool IsQueriedTask() const { return (mFlags & 2) == 2; }
    // Inlined in 0x800FAB80; the name is descriptive.
    bool IsDeleteRequestedTask() const { return (mFlags & 0xDEAD0000) == 0xDEAD0000; }
    bool IsChildTaskAllQueried();
    void SetTaskPause(int pause);
    unsigned int GetFlags() const { return mFlags; }
    Task* GetRoot() const { return mRoot; }  // inlined in 0x801F64D0, name descriptive
    Task* GetNextSibling() const { return mNextSibling; }  // inlined in 0x80499CCC, name descriptive
    Task* GetParent() const { return mParent; }  // inlined in 0x80424AD4, name descriptive

protected:
    Task* mFirstChild;   // +0x18
    Task* mNextSibling;  // +0x1C
    Task* mParent;       // +0x20
    Task* mRoot;         // +0x24
    TaskBase* mDeleteCallBackTask;       // +0x28, gets DeleteCallBack(this) when this task is destroyed (0x800D2398)
    // +0x2C is alignment padding; nothing writes it.
    unsigned long long mDeleteCallBackId;  // +0x30, mId of that task; the call is skipped if it changed
    unsigned int mFlags;                 // +0x38 (root init = 0x52; high half 0xDEAD = delete requested)
    unsigned int mChildCount;            // +0x3C
    unsigned int mUnk40;                 // +0x40, set to 1 by a delete request (0x800D2338)
    void (*mUnk44)(Task* task);          // +0x44, called instead of the virtual destructor when set (0x800D2398)
};

} // namespace atn

// The names are unknown, and so is whether these are members: they take a task that may be null.
// 1 if the reference is not null and points to a living task (see TaskBase::mKey).
extern "C" int fn_800D56C4(const atn::TaskBase* task);
// Runs the delete callback of a task and destroys it.
extern "C" void fn_800D2398(atn::Task* task);
// The same for all children and siblings.
extern "C" void fn_800D3B74(atn::Task* task);

#endif // ATN_TASK_H
