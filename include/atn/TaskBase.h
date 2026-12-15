#ifndef ATN_TASK_BASE_H
#define ATN_TASK_BASE_H

namespace atn {

class Task;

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
    // +0x04..+0x14 (0x14 bytes before atn::Task::mFirstChild at +0x18)
    unsigned int mBaseUnk04;
    unsigned int mBaseUnk08;
    unsigned int mBaseUnk0C;
    unsigned int mBaseUnk10;
    unsigned int mBaseUnk14;
};

} // namespace atn

#endif // ATN_TASK_BASE_H
