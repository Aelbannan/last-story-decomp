#pragma once
#ifndef CHR_CONTROL_MOVE_CURSOR_H
#define CHR_CONTROL_MOVE_CURSOR_H

#include "chr/ControlBase.h"

namespace chr {

// Base of the controls that move a target cursor, found in the RTTI base lists.
// Vtable not located.
class ControlMoveCursor : public ControlBase {
public:
    virtual bool VFunc20() { return mUnk24; }  // slot 20, 0x801A21A4

protected:
    int mUnk08[7];  // +0x08, not recovered
    bool mUnk24;    // +0x24
};

}  // namespace chr

#endif  // CHR_CONTROL_MOVE_CURSOR_H
