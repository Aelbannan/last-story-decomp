#pragma once
#ifndef ATN_SEQUENCEHOLDER_SEQUENCEUNIT_H
#define ATN_SEQUENCEHOLDER_SEQUENCEUNIT_H

#include "atn/SequenceHolder/SequenceUnitBase.h"

namespace atn {
namespace SequenceHolder {

class SequenceUnit : public atn::SequenceHolder::SequenceUnitBase {
public:
    virtual ~SequenceUnit();
    virtual void vfunc1();

private:
    unsigned char mPad0[0x44];
    FunctionObject mFunction;
};

}  // namespace SequenceHolder
}  // namespace atn

#endif  // ATN_SEQUENCEHOLDER_SEQUENCEUNIT_H
