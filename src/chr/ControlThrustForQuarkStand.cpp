#include "chr/ControlBase.h"

extern "C" float lbl_80881FBC;

namespace chr {

struct StateViewExt {
    unsigned char pad000[0x240];
    int mField240;  // +0x240
};

class ControlThrustForQuarkStand : public ControlBase {
public:
    void VFunc05();
};

void ControlThrustForQuarkStand::VFunc05() {
    lbl_8087EFA8->mDeltaTime = lbl_80881FBC;
    ((StateViewExt*)lbl_8087EFA8)->mField240 = 0;
}

}  // namespace chr
