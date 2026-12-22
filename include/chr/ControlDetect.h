#pragma once
#ifndef CHR_CONTROL_DETECT_H
#define CHR_CONTROL_DETECT_H

#include "chr/ControlBase.h"

namespace chr {

// Vtable 0x807802C0.
class ControlDetect : public ControlBase {
public:
    virtual int VFunc01();  // slot 1, 0x801B07D4
    virtual bool VFunc13();  // slot 13, 0x801B0D00
};

// Vtable 0x80780248.
class ControlDetectHateAtt : public ControlBase {
public:
    virtual int VFunc01();  // slot 1, 0x801B0920
};

}  // namespace chr

#endif  // CHR_CONTROL_DETECT_H
