#pragma once
#ifndef EVENT_MOVIEDATA_H
#define EVENT_MOVIEDATA_H

#include "Event/CommonData.h"
#include "atn/VideoTHP.h"

namespace Event {

class MovieTask : public atn::Task {
public:
    MovieTask(atn::Task* parent) : atn::Task(parent), mType(2), mSubObj(0) { mBuffer[0] = 0; }
    virtual ~MovieTask();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual void DeleteCallBack(atn::Task* task);

    int mType;
    atn::VideoTHP* mSubObj;
    char mBuffer[0x20];
};

class MovieData : public CommonData {
public:
    virtual void load();
    virtual void release();
    virtual int check() const;

    atn::VideoTHP* GetPlayer() const { return mObject->mSubObj; }

private:
    MovieTask* mObject;
};

}  // namespace Event

#endif  // EVENT_MOVIEDATA_H
