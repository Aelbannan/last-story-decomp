#ifndef GMK_GMKCHARA_H
#define GMK_GMKCHARA_H

#include "CharaTask.h"

namespace gmk {

class GmkChara : public CharaTask {
public:
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
};

} // namespace gmk

#endif // GMK_GMKCHARA_H
