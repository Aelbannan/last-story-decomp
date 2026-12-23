#include "atn/D2A_Frame.h"

#include "atn/DrawHelper.h"

extern "C" void fn_8005E3E4(atn::DrawHelper* helper, unsigned int color,
                            unsigned char* globalSub, float x, float y, float z, float w,
                            float h, float field0, float field1, float field2, float field3,
                            int paramInt, int one);

namespace atn {
D2A_Frame::~D2A_Frame() {
}

void D2A_Frame::Draw() {
    if (!CheckRange()) {
        return;
    }

    D2ARect rect;
    D2AOutTransform outTransform;
    Color color;
    Color copyColor;
    D2AParam param;
    unsigned int packedColor;
    unsigned int packedCopy;
    unsigned char* globalSub;

    fn_801ED928(&rect, &color, &param, &outTransform);

    if (color.a <= 0.0f) {
        return;
    }
    copyColor.r = outTransform.mField08;
    copyColor.g = outTransform.mField0C;
    copyColor.b = outTransform.mField10;
    copyColor.a = outTransform.mField14 * color.a;
    packedColor = color.ToArgb();
    packedCopy = copyColor.ToArgb();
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
