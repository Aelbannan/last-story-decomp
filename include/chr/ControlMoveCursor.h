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

    const atn::Vector3& GetUnk14() const { return mUnk14; }  // inlined, name unknown

protected:
    atn::Vector3 mUnk08;  // +0x08, position given to ControlWallSlash (0x801CAB6C)
    atn::Vector3 mUnk14;  // +0x14, read as a vector at 0x802BA6C4
    int mUnk20;           // +0x20, not recovered
    bool mUnk24;          // +0x24
};

}  // namespace chr

#endif  // CHR_CONTROL_MOVE_CURSOR_H
