#include "atn/LoadColliObject.h"

#include "atn/ColliData.h"
#include "atn/Matrix3x4.h"
#include "atn/Vector3.h"

namespace atn {

struct ColliObjectBuilder {
    unsigned int mPad00[8];          // +0x00
    ColliObjectData* mObjectData;    // +0x20
    unsigned int mPad24[4];          // +0x24
};

} // namespace atn

extern "C" void fn_8043F5C4(atn::ColliObjectBuilder* builder, char* buffer);
extern "C" void fn_8043F63C(atn::ColliObjectBuilder* builder, int flag);
// Calculates the bounding sphere from the nodes.
extern "C" void fn_80472424(atn::LoadColliObject* core, atn::ColliNode* nodes, const atn::Matrix3x4& matrix,
                           const atn::Vector3& scale);
extern atn::Matrix3x4 lbl_807C7060;

namespace atn {

LoadColliObject::~LoadColliObject() {}

void LoadColliObject::VFunc01() {
    if (mState == 2) {
        ColliObjectBuilder builder;
        fn_8043F5C4(&builder, mBuffer);
        mObjectData = builder.mObjectData;
        fn_80472424(this, mObjectData->mNodes, lbl_807C7060, Vector3(1.0f, 1.0f, 1.0f));
        SetState(3);
        fn_8043F63C(&builder, -1);
    }
}

} // namespace atn
