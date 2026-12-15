#pragma once
#ifndef ATN_MINDOWSBOOL_H
#define ATN_MINDOWSBOOL_H

#include "atn/MindowsCommon.h"

namespace atn {

class MindowsBool : public MindowsCommon {
public:
    virtual ~MindowsBool();
    virtual void Activate();
    virtual void Draw(MindowsDrawParam* param, int indent, int* rowCounter);

    int* mValue;  // +0x58
};

}  // namespace atn

#endif  // ATN_MINDOWSBOOL_H
