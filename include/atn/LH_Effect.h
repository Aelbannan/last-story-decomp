#ifndef ATN_LH_EFFECT_H
#define ATN_LH_EFFECT_H

#include "atn/LoadHandle.h"

namespace atn {

class LH_Effect : public LoadHandle {
public:
    virtual ~LH_Effect() {}
    virtual void VFunc01(const char* name);
};

} // namespace atn

#endif // ATN_LH_EFFECT_H
