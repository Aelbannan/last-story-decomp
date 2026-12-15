#ifndef ATN_SEQUENCEHOLDER_SEQUENCEUNITBASE_H
#define ATN_SEQUENCEHOLDER_SEQUENCEUNITBASE_H

namespace atn {
namespace SequenceHolder {

class SequenceUnitBase {
public:
    virtual ~SequenceUnitBase() {}
    virtual int GetPriority();
};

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

}  // namespace SequenceHolder
}  // namespace atn

#endif  // ATN_SEQUENCEHOLDER_SEQUENCEUNITBASE_H
