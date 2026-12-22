#ifndef ATN_SEQUENCECONTROL_H
#define ATN_SEQUENCECONTROL_H

#include "atn/Task.h"
#include "atn/SequenceHolder/SequenceUnitBase.h"

namespace atn {

class SequenceControl;

struct SequenceUnitList;

struct SequenceUnitHandle {
    virtual ~SequenceUnitHandle();
    virtual SequenceHolder::SequenceUnitBase* GetUnit(SequenceControl* control);
    int mField04;
    char mField08;
};

}  // namespace atn

extern atn::SequenceControl* gSequenceControl;

namespace atn {

class SequenceControl : public Task {
public:
    virtual ~SequenceControl();
    virtual int IsEnabled();
    virtual void Update();
    virtual void Release();
    virtual void ClearCurrent(SequenceHolder::SequenceUnitBase* unit);

    void SetField50(SequenceUnitHandle* handle) { mField50 = handle; }

private:
    // fields begin after atn::Task base (sizeof(Task) == 0x48)
    SequenceHolder::SequenceUnitBase* mCurrent;
    SequenceUnitList* mList;
    SequenceUnitHandle* mField50;
    SequenceUnitHandle* mField54;
    char* mField58;
};

}  // namespace atn

#endif  // ATN_SEQUENCECONTROL_H
