#ifndef GMK_GMKCHARA_H
#define GMK_GMKCHARA_H

#include "atn/Task.h"

namespace gmk {

class GmkChara : public atn::Task {
public:
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
};

} // namespace gmk

#endif // GMK_GMKCHARA_H
