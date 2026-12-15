#include "atn/LoadColliObject.h"

namespace atn {

struct ColliObjectData {
    unsigned int mPad00[3]; // +0x00
    unsigned int mField0C;  // +0x0C
};

struct ColliObjectBuilder {
    unsigned int mPad00[8];          // +0x00
    ColliObjectData* mObjectData;    // +0x20
    unsigned int mPad24[4];          // +0x24
};

} // namespace atn

extern "C" void fn_80473104(atn::LoadCore* core, int state);
extern "C" void fn_8043F5C4(atn::ColliObjectBuilder* builder, char* buffer);
extern "C" void fn_8043F63C(atn::ColliObjectBuilder* builder, int flag);
extern "C" void fn_80472424(atn::LoadColliObject* core, unsigned int field, float* dest, float* scale);
extern "C" float lbl_807C7060[];
extern "C" float lbl_80886EEC;

namespace atn {

LoadColliObject::~LoadColliObject() {}

void LoadColliObject::VFunc01() {
    if (mState == 2) {
        float scale[3];
        ColliObjectBuilder builder;
        fn_8043F5C4(&builder, mBuffer);
        mObjectData = builder.mObjectData;
        scale[0] = lbl_80886EEC;
        scale[1] = lbl_80886EEC;
        scale[2] = lbl_80886EEC;
        fn_80472424(this, builder.mObjectData->mField0C, lbl_807C7060, scale);
        fn_80473104(this, 3);
        fn_8043F63C(&builder, -1);
    }
}

} // namespace atn
