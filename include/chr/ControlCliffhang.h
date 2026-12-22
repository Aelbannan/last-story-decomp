#pragma once
#ifndef CHR_CONTROL_CLIFFHANG_H
#define CHR_CONTROL_CLIFFHANG_H

#include "chr/ControlBase.h"

namespace chr {

// Vtable 0x8077FB68.
class ControlCliffhang : public ControlBase {
public:
    virtual int VFunc01();  // slot 1, 0x801AAC48
    virtual boost::function<void()> VFunc02() const;  // slot 2, 0x801AB294
    virtual atn::Vector3 VFunc03() const;  // slot 3, 0x801AC2FC
};

}  // namespace chr

#endif  // CHR_CONTROL_CLIFFHANG_H
