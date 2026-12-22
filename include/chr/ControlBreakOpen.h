#pragma once
#ifndef CHR_CONTROL_BREAK_OPEN_H
#define CHR_CONTROL_BREAK_OPEN_H

#include "chr/ControlBase.h"

class GimmickCommon;

namespace chr {

// Vtable 0x8077CC88.
class ControlBreakOpen : public ControlBase {
public:
    ControlBreakOpen(CharaTask* owner, GimmickCommon* gimmick);  // 0x80187D04
    virtual int VFunc01();  // slot 1, 0x80187E2C
    virtual void VFunc05();  // slot 5, 0x80187FF4

private:
    int mUnk08;               // +0x08, step: 0, 1, 2
    GimmickCommon* mGimmick;  // +0x0C
    int mUnk10;               // +0x10, timer, starts at 20
};

}  // namespace chr

#endif  // CHR_CONTROL_BREAK_OPEN_H
