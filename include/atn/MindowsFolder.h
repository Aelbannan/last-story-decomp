#pragma once
#ifndef ATN_MINDOWSFOLDER_H
#define ATN_MINDOWSFOLDER_H

#include "atn/MindowsCommon.h"

namespace atn {

class MindowsFolder : public MindowsCommon {
public:
    virtual ~MindowsFolder();
    virtual void Activate();
    virtual void Draw(MindowsDrawParam* param, int indent, int* rowCounter);
    virtual int GetNodeCount();
    virtual MindowsCommon* FindByIndex(int index, int* counter);
    virtual bool RemoveChild(MindowsCommon* child);
    virtual bool IsFolder();

    MindowsCommon* mFirstChild;  // +0x58
    MindowsCommon* mLastChild;   // +0x5C
    int mOpen;                   // +0x60
    int mField64;                // +0x64
};

}  // namespace atn

#endif  // ATN_MINDOWSFOLDER_H
