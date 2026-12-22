#ifndef GMK_CHARAOBJ_H
#define GMK_CHARAOBJ_H

#include "GimmickCommon.h"

namespace gmk {

class CharaObj : public GimmickCommon {
public:
    virtual ~CharaObj();
    virtual void Draw();
    virtual bool Slot5();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual bool Slot22();
};

} // namespace gmk

#endif // GMK_CHARAOBJ_H
