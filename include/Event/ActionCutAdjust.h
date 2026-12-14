// Auto-generated scaffold for Event::ActionCutAdjust
// primary vtable: 0x80794FA0  (2 virtuals)
// base:    atn::SingletonNoStatic<Event::ActionCutAdjust>
#pragma once
#ifndef SCAFFOLD_EVENT_ACTIONCUTADJUST
#define SCAFFOLD_EVENT_ACTIONCUTADJUST

#include "atn/SingletonNoStatic_Event/ActionCutAdjust_.h"

namespace Event {
struct CutAdjustParam;

class ActionCutAdjust : public atn::SingletonNoStatic_Event::ActionCutAdjust_ {
public:
    virtual bool vfunc0();  // slot 0 0x8056309C
    virtual bool vfunc1(CutAdjustParam* param, int mode);  // slot 1 0x80562FB4
};
}  // namespace Event

#endif  // SCAFFOLD_EVENT_ACTIONCUTADJUST
