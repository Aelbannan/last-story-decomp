#pragma once
#ifndef SCAFFOLD_ATN_SEQUENCEHOLDER_SEQUENCEUNITPARAM1_CONST_GAMELOADTASK_OPTION_
#define SCAFFOLD_ATN_SEQUENCEHOLDER_SEQUENCEUNITPARAM1_CONST_GAMELOADTASK_OPTION_

#include "atn/SequenceHolder/SequenceUnitBase.h"

namespace atn {
namespace SequenceHolder {

struct StoredFunctor {
    unsigned char mData[0x10];
};

struct FunctorManager {
    void (*destroy)(StoredFunctor* self, StoredFunctor* other, int mode);
};

struct FunctionObject {
    FunctorManager* mManager;
    StoredFunctor mStorage;

    ~FunctionObject();
};

namespace SequenceUnitParam1_const_GameLoadTask {
class Option_ : public atn::SequenceHolder::SequenceUnitBase {
public:
    virtual ~Option_();
    virtual void vfunc1();  // slot 1 0x80574AF0

private:
    unsigned char mPad0[0x44];
    FunctionObject mFunction;
    int mParam[17];
};
}  // namespace SequenceUnitParam1_const_GameLoadTask
}  // namespace SequenceHolder
}  // namespace atn

#endif  // SCAFFOLD_ATN_SEQUENCEHOLDER_SEQUENCEUNITPARAM1_CONST_GAMELOADTASK_OPTION_
