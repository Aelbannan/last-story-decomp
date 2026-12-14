#ifndef CHR_FAMILY_CONTROL_CDN_FAMILY_H
#define CHR_FAMILY_CONTROL_CDN_FAMILY_H

#include "chr/ControlBase.h"

namespace chr {

class ControlCdnRestoreStone : public ControlBase {
public:
    ~ControlCdnRestoreStone();
    int OnUpdate();
};

class ControlCdnRestoreParalyzed : public ControlBase {
public:
    ~ControlCdnRestoreParalyzed();
    int OnUpdate();
};

}  // namespace chr

#endif  // CHR_FAMILY_CONTROL_CDN_FAMILY_H
