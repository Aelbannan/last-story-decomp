#include "chr/ControlBase.h"

extern "C" float lbl_80882030;  // 25.0f
extern "C" float lbl_80881FCC;  // 0.0f
extern "C" float lbl_80881FBC;  // 1.0f
extern "C" float lbl_808820E0;  // 0.33f

extern "C" void PSMTXRotRad(float* mtx, int axis, float rad);
extern "C" void PSMTXMultVec(float* mtx, chr::Vec3* src, chr::Vec3* dst);

namespace chr {

class ControlMatHoldRelease : public ControlBase {
public:
    ~ControlMatHoldRelease();
    int OnUpdate();
    CharaTaskView* GetOwner() { return (CharaTaskView*)mOwner; }
};

int ControlMatHoldRelease::OnUpdate() {
    CondState* cond = &GetOwner()->mCond;
    float value = cond->mEntry0.mValue;
    if (value < lbl_80882030) {
        float mtx[12];
        Vec3 v;
        v.x = lbl_80881FCC;
        v.y = lbl_80881FCC;
        v.z = lbl_80881FBC;
        PSMTXRotRad(mtx, 121, GetOwner()->mVec534.y);
        PSMTXMultVec(mtx, &v, &v);
        Vec3 neg = {-v.x, -v.y, -v.z};
        float scale = lbl_808820E0;
        Vec3 out = {neg.x * scale, neg.y * scale, neg.z * scale};
        GetOwner()->mVec6B8 = out;
    }
    value = cond->mEntry0.mValue;
    if (value >= fn_80097D7C(cond, 0)) {
        return 1;
    }
    return 0;
}

ControlMatHoldRelease::~ControlMatHoldRelease() {}

}  // namespace chr
