#include "atn/D2A_Frame.h"

#include "atn/DrawHelper.h"

extern "C" int fn_801EDC78(atn::D2A_Common* common);
extern "C" void fn_801ED928(atn::D2A_Common* common, atn::D2ARect* rect, atn::D2AColor* color,
                            atn::D2AParam* param, atn::D2AOutTransform* outTransform);
extern "C" void fn_8005E3E4(atn::DrawHelper* helper, unsigned int color,
                            unsigned char* globalSub, float x, float y, float z, float w,
                            float h, float field0, float field1, float field2, float field3,
                            int paramInt, int one);

namespace atn {
namespace {

inline unsigned int FloatToByte(float value) {
    unsigned int result;
    if (value >= 1.0f) {
        result = 0xFF;
    } else if (value <= 0.0f) {
        result = 0;
    } else {
        result = (unsigned int)(value * 255.0f + 0.5f);
    }
    return result;
}

inline unsigned int PackColor(D2AColor* color) {
    unsigned int r = FloatToByte(color->mField00);
    unsigned int g = FloatToByte(color->mField04);
    unsigned int b = FloatToByte(color->mField08);
    unsigned int a = FloatToByte(color->mField0C);
    return (a << 24) | (r << 16) | (g << 8) | b;
}

} // namespace

D2A_Frame::~D2A_Frame() {
}

void D2A_Frame::Draw() {
    if (!fn_801EDC78(this)) {
        return;
    }

    D2ARect rect;
    D2AOutTransform outTransform;
    D2AColor color;
    D2AColor copyColor;
    D2AParam param;
    unsigned int packedColor;
    unsigned int packedCopy;
    unsigned char* globalSub;

    rect.mField00 = 0.0f;
    rect.mField04 = 0.0f;
    rect.mField08 = 0.0f;
    rect.mField0C = 0.0f;
    rect.mField10 = 0.0f;
    param.mField00 = 0.0f;
    param.mField04 = 0;

    fn_801ED928(this, &rect, &color, &param, &outTransform);

    if (color.mField0C <= 0.0f) {
        return;
    }
    copyColor.mField00 = outTransform.mField08;
    copyColor.mField04 = outTransform.mField0C;
    copyColor.mField08 = outTransform.mField10;
    copyColor.mField0C = outTransform.mField14 * color.mField0C;
    packedColor = PackColor(&color);
    packedCopy = PackColor(&copyColor);
    globalSub = atn::DrawHelper::instance_->mUnk10;

    fn_8005E3E4(atn::DrawHelper::instance_, packedColor, globalSub, rect.mField00, rect.mField04,
                rect.mField10, rect.mField08, rect.mField0C, 0.0f, 0.0f, 1.0f, 1.0f,
                param.mField04, 1);

    if (mMode0E == 1) {
        fn_8005E3E4(atn::DrawHelper::instance_, packedCopy, globalSub,
                    rect.mField00 + outTransform.mField00, rect.mField04 + outTransform.mField04,
                    0.001f + rect.mField10, rect.mField08, rect.mField0C, 0.0f, 0.0f, 1.0f, 1.0f,
                    param.mField04, 1);
    } else if (mMode0E == 2) {
        fn_8005E3E4(atn::DrawHelper::instance_, packedCopy, globalSub,
                    rect.mField00 + outTransform.mField00, rect.mField04,
                    0.001f + rect.mField10, rect.mField08, rect.mField0C, 0.0f, 0.0f, 1.0f, 1.0f,
                    param.mField04, 1);
        fn_8005E3E4(atn::DrawHelper::instance_, packedCopy, globalSub, rect.mField00,
                    rect.mField04 + outTransform.mField04, 0.001f + rect.mField10, rect.mField08,
                    rect.mField0C, 0.0f, 0.0f, 1.0f, 1.0f, param.mField04, 1);
        fn_8005E3E4(atn::DrawHelper::instance_, packedCopy, globalSub,
                    rect.mField00 - outTransform.mField00, rect.mField04,
                    0.001f + rect.mField10, rect.mField08, rect.mField0C, 0.0f, 0.0f, 1.0f, 1.0f,
                    param.mField04, 1);
        fn_8005E3E4(atn::DrawHelper::instance_, packedCopy, globalSub, rect.mField00,
                    rect.mField04 - outTransform.mField04, 0.001f + rect.mField10, rect.mField08,
                    rect.mField0C, 0.0f, 0.0f, 1.0f, 1.0f, param.mField04, 1);
    } else if (mMode0E == 3) {
        fn_8005E3E4(atn::DrawHelper::instance_, packedCopy, globalSub,
                    rect.mField00 + outTransform.mField00, rect.mField04,
                    0.001f + rect.mField10, rect.mField08, rect.mField0C, 0.0f, 0.0f, 1.0f, 1.0f,
                    param.mField04, 1);
        fn_8005E3E4(atn::DrawHelper::instance_, packedCopy, globalSub, rect.mField00,
                    rect.mField04 + outTransform.mField04, 0.001f + rect.mField10, rect.mField08,
                    rect.mField0C, 0.0f, 0.0f, 1.0f, 1.0f, param.mField04, 1);
        fn_8005E3E4(atn::DrawHelper::instance_, packedCopy, globalSub,
                    rect.mField00 - outTransform.mField00, rect.mField04,
                    0.001f + rect.mField10, rect.mField08, rect.mField0C, 0.0f, 0.0f, 1.0f, 1.0f,
                    param.mField04, 1);
        fn_8005E3E4(atn::DrawHelper::instance_, packedCopy, globalSub, rect.mField00,
                    rect.mField04 - outTransform.mField04, 0.001f + rect.mField10, rect.mField08,
                    rect.mField0C, 0.0f, 0.0f, 1.0f, 1.0f, param.mField04, 1);
        fn_8005E3E4(atn::DrawHelper::instance_, packedCopy, globalSub,
                    rect.mField00 + outTransform.mField00, rect.mField04 + outTransform.mField04,
                    0.001f + rect.mField10, rect.mField08, rect.mField0C, 0.0f, 0.0f, 1.0f, 1.0f,
                    param.mField04, 1);
        fn_8005E3E4(atn::DrawHelper::instance_, packedCopy, globalSub,
                    rect.mField00 + outTransform.mField00, rect.mField04 - outTransform.mField04,
                    0.001f + rect.mField10, rect.mField08, rect.mField0C, 0.0f, 0.0f, 1.0f, 1.0f,
                    param.mField04, 1);
        fn_8005E3E4(atn::DrawHelper::instance_, packedCopy, globalSub,
                    rect.mField00 - outTransform.mField00, rect.mField04 - outTransform.mField04,
                    0.001f + rect.mField10, rect.mField08, rect.mField0C, 0.0f, 0.0f, 1.0f, 1.0f,
                    param.mField04, 1);
        fn_8005E3E4(atn::DrawHelper::instance_, packedCopy, globalSub,
                    rect.mField00 - outTransform.mField00, rect.mField04 + outTransform.mField04,
                    0.001f + rect.mField10, rect.mField08, rect.mField0C, 0.0f, 0.0f, 1.0f, 1.0f,
                    param.mField04, 1);
    }
}

} // namespace atn
