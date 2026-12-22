#ifndef ATN_TASK_BASE_H
#define ATN_TASK_BASE_H

namespace atn {

class Task;

// sizeof 0x18 (constructor 0x800D5618, destructor 0x800D5670).
// Base class of atn::Task and 280+ RTTI task/entity classes.
// Vtable has 5 slots (verified from build/SLSEXJ/rtti.json + LastWorld_tools.rso):
//   slot 0: virtual ~TaskBase()
//   slot 1: virtual bool Query()
//   slot 2: virtual void LoopExecute()
//   slot 3: virtual void Draw()
//   slot 4: virtual void DeleteCallBack(Task* task)
class TaskBase {
public:
    TaskBase();
    virtual ~TaskBase();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual void DeleteCallBack(Task* task);

protected:
    // +0x04 is alignment padding for the 64-bit members; nothing writes it.
    // A task reference is valid (0x800D56C4) when mKey matches the global key at
    // 0x807C75D0 and mId is not zero. The destructor clears both.
    unsigned long long mKey;  // +0x08, copy of the global key
    unsigned long long mId;   // +0x10, unique number from the counter at 0x807C75E0
};

} // namespace atn

#endif // ATN_TASK_BASE_H
