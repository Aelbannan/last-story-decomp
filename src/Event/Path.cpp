#include "Event/Path.h"

#include "Event/Action.h"
#include "Event/Sequence.h"

namespace Event {

// Attributes of a point in the file of the sequence.
static const ActionType::Param s_PointParams[] = {
    {"pos_x", fn_800DC880("pos_x", 0), 4, ToParamDefault(0.0f)},
    {"pos_y", fn_800DC880("pos_y", 0), 5, ToParamDefault(0.0f)},
    {"pos_z", fn_800DC880("pos_z", 0), 6, ToParamDefault(0.0f)},
    {"rot_y", fn_800DC880("rot_y", 0), 3, ToParamDefault(0.0f)},
};

void Path::fn_80547EA4(Point* point) {
    mPoints.erase(mPoints.begin() + GetPointIndex(point));
    fn_80548760();
}

atn::Vector3 Path::fn_80548570(float rate) const {
    if (mPoints.size() < 2) {
        return atn::constant::VEC3_ZERO;
    }
    return mOwner->fn_80541BDC(mCurve.GetPosition(rate));
}

void Path::fn_80548760() {
    if (mPoints.size() >= 2) {
        std::vector<atn::Vector3> points(mPoints.size());
        for (int i = 0; i < (int)mPoints.size(); i++) {
            points[i] = mPoints[i].mPosition;
        }
        mCurve.fn_8032AF90(points);
    } else {
        mCurve.Clear();
    }
}

}  // namespace Event
