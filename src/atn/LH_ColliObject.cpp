#include "atn/LH_ColliObject.h"

#include "atn/ColliData.h"
#include "atn/LoadColliObject.h"
#include "atn/Loader.h"
#include "atn/Matrix3x4.h"
#include "atn/Vector3.h"

#include "Unk8043F5C4.h"

// Calculates the bounding sphere from the nodes.
extern "C" void fn_80472424(atn::LoadColliObject* core, atn::ColliNode* nodes, const atn::Matrix3x4& matrix,
                           const atn::Vector3& scale);
extern atn::Matrix3x4 lbl_807C7060;

namespace atn {

LoadColliObject::~LoadColliObject() {}

void LoadColliObject::VFunc01() {
    if (mState == 2) {
        Unk8043F5C4 reader(mBuffer);
        mObjectData = reader.mObjectData;
        fn_80472424(this, mObjectData->mNodes, lbl_807C7060, Vector3(1.0f, 1.0f, 1.0f));
        SetState(3);
    }
}

ColliObjectData* LH_ColliObject::fn_80472A34() const {
    return mCore != 0 ? ((LoadColliObject*)mCore)->mObjectData : 0;
}

void LH_ColliObject::VFunc01(const char* name) {
    Release();
    mCore = Loader::sInstance->Request<LoadColliObject>(name, 1);
}

Sphere* LH_ColliObject::fn_80472C90() const {
    return mCore != 0 ? &((LoadColliObject*)mCore)->mBound : 0;
}

} // namespace atn
