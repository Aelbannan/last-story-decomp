#pragma once
#ifndef CHR_CONTROL_MOVE_CURSOR_H
#define CHR_CONTROL_MOVE_CURSOR_H

#include "chr/ControlBase.h"

namespace chr {

// Base of the controls that move a target cursor, found in the RTTI base lists.
class ControlMoveCursor : public ControlBase {
public:
    explicit ControlMoveCursor(CharaTask* owner);  // 0x801C3414
    virtual bool VFunc20() { return mUnk24; }  // slot 20, 0x801A21A4

    // Place where the cursor is raised, in ControlCannon the queen. The name is descriptive.
    struct RaisedArea {
        atn::Vector3 mUnk00;  // +0x00
        float mUnk0C;         // +0x0C
        float mUnk10;         // +0x10
    };

    void fn_801C3458(const RaisedArea* a, float minLength, float maxLength, float sectorAngle);  // 0x801C3458, moves mUnk08
    void fn_801C346C(const RaisedArea* a, float minLength, float maxLength, float sectorAngle);  // 0x801C346C, moves mUnk08 with the stick
    void fn_801C3944(const RaisedArea* a, float minLength, float maxLength, float sectorAngle);  // 0x801C3944, moves mUnk08 with the camera
    bool fn_801C3D1C() const;                            // 0x801C3D1C, nothing is hit above the owner

    const atn::Vector3& GetUnk14() const { return mUnk14; }  // inlined, name unknown

protected:
    atn::Vector3 mUnk08;  // +0x08, position given to ControlWallSlash (0x801CAB6C)
    atn::Vector3 mUnk14;  // +0x14, read as a vector at 0x802BA6C4
    float mUnk20;         // +0x20, 0 at first (0x801C3414)
    bool mUnk24;          // +0x24
};

}  // namespace chr

#endif  // CHR_CONTROL_MOVE_CURSOR_H
