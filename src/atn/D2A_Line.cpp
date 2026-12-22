#include "atn/D2A_Line.h"

#include "atn/DrawHelper.h"

extern "C" void fn_801ED928(atn::D2A_Common* common, atn::D2ARect* rect, atn::D2AColor* color,
                            atn::D2AParam* param, atn::D2AOutTransform* outTransform);
extern "C" void fn_8006144C(atn::DrawHelper* helper, unsigned int color, float x0, float y0,
                            float x1, float y1, float z);

extern "C" float lbl_80882C3C;
extern "C" float lbl_80882C30;
extern "C" float lbl_80882C38;
extern "C" float lbl_80882C34;

namespace atn {
namespace {

inline unsigned int FloatToByte(float value) {
    unsigned int result;
    if (value >= lbl_80882C3C) {
        result = 0xFF;
    } else if (value <= lbl_80882C30) {
        result = 0;
    } else {
        result = (unsigned int)(lbl_80882C38 * value + lbl_80882C34);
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

D2A_Line::~D2A_Line() {
}

void D2A_Line::Draw() {
    if (!CheckRange()) {
        return;
    }

    D2ARect rect;
    D2AOutTransform outTransform;
    D2AColor color;
    D2AParam param;

    rect.mField00 = lbl_80882C30;
    rect.mField04 = lbl_80882C30;
    rect.mField08 = lbl_80882C30;
    rect.mField0C = lbl_80882C30;
    rect.mField10 = lbl_80882C30;
    param.mField00 = lbl_80882C30;
    param.mField04 = 0;

    fn_801ED928(this, &rect, &color, &param, &outTransform);

    float x0 = rect.mField00;
    float y0 = rect.mField04;
    float x1 = x0 + rect.mField08;
    float y1 = y0 + rect.mField0C;

    unsigned int packed = PackColor(&color);
    fn_8006144C(atn::DrawHelper::instance_, packed, x0, y0, x1, y1, rect.mField10);
}

} // namespace atn
