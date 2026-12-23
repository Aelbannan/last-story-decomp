#include "atn/LH_ColliObject.h"

#include "atn/Loader.h"

namespace atn {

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
