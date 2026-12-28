#ifndef ATN_LH_EFFECT_H
#define ATN_LH_EFFECT_H

#include "atn/LoadHandle.h"

namespace atn {

struct EffectSub;

class LH_Effect : public LoadHandle {
public:
    virtual void LoadRequest(const char* name);

    EffectSub* fn_804738C4() const;  // 0x804738C4
};

} // namespace atn

#endif // ATN_LH_EFFECT_H
