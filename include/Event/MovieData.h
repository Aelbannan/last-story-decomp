#pragma once
#ifndef EVENT_MOVIEDATA_H
#define EVENT_MOVIEDATA_H

#include "Event/CommonData.h"

namespace Event {

struct MovieSubObj {
    char mPad00[4];
    int mField04;
    char mPad08[0x90];
};

class MovieTask : public atn::Task {
public:
    MovieTask(atn::Task* parent) : atn::Task(parent), mType(2), mSubObj(0) { mBuffer[0] = 0; }
    virtual ~MovieTask();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual void DeleteCallBack(atn::Task* task);

    int mType;
    MovieSubObj* mSubObj;
    char mBuffer[0x20];
};

class MovieData : public CommonData {
public:
    virtual void load();
    virtual void release();
    virtual int check() const;

private:
    MovieTask* mObject;
};

}  // namespace Event

#endif  // EVENT_MOVIEDATA_H
