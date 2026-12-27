#include "atn/D2A_Frame.h"

#include "atn/DrawHelper.h"

namespace atn {

D2A_Frame::D2A_Frame(D2A_Data* data, int index) : D2A_Common(data, index) {
    mField08 = 2;
}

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
    Texture* white;

    fn_801ED928(&rect, &color, &param, &outTransform);

    if (color.a <= 0.0f) {
        return;
    }
    copyColor.r = outTransform.mColor.r;
    copyColor.g = outTransform.mColor.g;
    copyColor.b = outTransform.mColor.b;
    copyColor.a = outTransform.mColor.a * color.a;
    packedColor = color.ToArgb();
    packedCopy = copyColor.ToArgb();
    white = &DrawHelper::instance_->mWhite;

    DrawHelper::instance_->fn_8005E3E4(rect.mField00, rect.mField04, rect.mField10, rect.mField08, rect.mField0C,
        0.0f, 0.0f, 1.0f, 1.0f, packedColor, white, param.mField04, 1);

    if (mMode0E == 1) {
        DrawHelper::instance_->fn_8005E3E4(rect.mField00 + outTransform.mField00, rect.mField04 +
            outTransform.mField04, 0.001f + rect.mField10, rect.mField08, rect.mField0C, 0.0f, 0.0f, 1.0f,
            1.0f, packedCopy, white, param.mField04, 1);
    } else if (mMode0E == 2) {
        DrawHelper::instance_->fn_8005E3E4(rect.mField00 + outTransform.mField00, rect.mField04, 0.001f +
            rect.mField10, rect.mField08, rect.mField0C, 0.0f, 0.0f, 1.0f, 1.0f, packedCopy, white,
            param.mField04, 1);
        DrawHelper::instance_->fn_8005E3E4(rect.mField00, rect.mField04 + outTransform.mField04, 0.001f +
            rect.mField10, rect.mField08, rect.mField0C, 0.0f, 0.0f, 1.0f, 1.0f, packedCopy, white,
            param.mField04, 1);
        DrawHelper::instance_->fn_8005E3E4(rect.mField00 - outTransform.mField00, rect.mField04, 0.001f +
            rect.mField10, rect.mField08, rect.mField0C, 0.0f, 0.0f, 1.0f, 1.0f, packedCopy, white,
            param.mField04, 1);
        DrawHelper::instance_->fn_8005E3E4(rect.mField00, rect.mField04 - outTransform.mField04, 0.001f +
            rect.mField10, rect.mField08, rect.mField0C, 0.0f, 0.0f, 1.0f, 1.0f, packedCopy, white,
            param.mField04, 1);
    } else if (mMode0E == 3) {
        DrawHelper::instance_->fn_8005E3E4(rect.mField00 + outTransform.mField00, rect.mField04, 0.001f +
            rect.mField10, rect.mField08, rect.mField0C, 0.0f, 0.0f, 1.0f, 1.0f, packedCopy, white,
            param.mField04, 1);
        DrawHelper::instance_->fn_8005E3E4(rect.mField00, rect.mField04 + outTransform.mField04, 0.001f +
            rect.mField10, rect.mField08, rect.mField0C, 0.0f, 0.0f, 1.0f, 1.0f, packedCopy, white,
            param.mField04, 1);
        DrawHelper::instance_->fn_8005E3E4(rect.mField00 - outTransform.mField00, rect.mField04, 0.001f +
            rect.mField10, rect.mField08, rect.mField0C, 0.0f, 0.0f, 1.0f, 1.0f, packedCopy, white,
            param.mField04, 1);
        DrawHelper::instance_->fn_8005E3E4(rect.mField00, rect.mField04 - outTransform.mField04, 0.001f +
            rect.mField10, rect.mField08, rect.mField0C, 0.0f, 0.0f, 1.0f, 1.0f, packedCopy, white,
            param.mField04, 1);
        DrawHelper::instance_->fn_8005E3E4(rect.mField00 + outTransform.mField00, rect.mField04 +
            outTransform.mField04, 0.001f + rect.mField10, rect.mField08, rect.mField0C, 0.0f, 0.0f, 1.0f,
            1.0f, packedCopy, white, param.mField04, 1);
        DrawHelper::instance_->fn_8005E3E4(rect.mField00 + outTransform.mField00, rect.mField04 -
            outTransform.mField04, 0.001f + rect.mField10, rect.mField08, rect.mField0C, 0.0f, 0.0f, 1.0f,
            1.0f, packedCopy, white, param.mField04, 1);
        DrawHelper::instance_->fn_8005E3E4(rect.mField00 - outTransform.mField00, rect.mField04 -
            outTransform.mField04, 0.001f + rect.mField10, rect.mField08, rect.mField0C, 0.0f, 0.0f, 1.0f,
            1.0f, packedCopy, white, param.mField04, 1);
        DrawHelper::instance_->fn_8005E3E4(rect.mField00 - outTransform.mField00, rect.mField04 +
            outTransform.mField04, 0.001f + rect.mField10, rect.mField08, rect.mField0C, 0.0f, 0.0f, 1.0f,
            1.0f, packedCopy, white, param.mField04, 1);
    }
}

} // namespace atn
