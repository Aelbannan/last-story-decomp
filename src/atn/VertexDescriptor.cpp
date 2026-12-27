#include "atn/GraphicsDevice.h"

namespace atn {

VertexDescriptor::VertexDescriptor(const GXVtxDescList* types, const GXVtxAttrFmtList* formats) {
    SetFormats(formats);
    SetTypes(types);
}

int VertexDescriptor::fn_80071088(const VertexDescriptor* other) const {
    for (int i = 0; i < GX_VA_MAX_ATTR + 1; i++) {
        if (mFormats[i].attr != other->mFormats[i].attr || mFormats[i].compCnt != other->mFormats[i].compCnt ||
            mFormats[i].compType != other->mFormats[i].compType || mFormats[i].shift != other->mFormats[i].shift) {
            return 0;
        }
    }
    for (int i = 0; i < GX_VA_MAX_ATTR + 1; i++) {
        if (mTypes[i].attr != other->mTypes[i].attr || mTypes[i].type != other->mTypes[i].type) {
            return 0;
        }
    }
    return 1;
}

}  // namespace atn
