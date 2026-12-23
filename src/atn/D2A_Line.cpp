#include "atn/D2A_Line.h"

#include "atn/DrawHelper.h"

extern "C" void fn_8006144C(atn::DrawHelper* helper, unsigned int color, float x0, float y0,
                            float x1, float y1, float z);

extern "C" float lbl_80882C3C;
extern "C" float lbl_80882C30;
extern "C" float lbl_80882C38;
extern "C" float lbl_80882C34;

namespace atn {
D2A_Line::~D2A_Line() {
}

void D2A_Line::Draw() {
    if (!CheckRange()) {
        return;
    }

    D2ARect rect;
    D2AOutTransform outTransform;
    Color color;
    D2AParam param;

    fn_801ED928(&rect, &color, &param, &outTransform);

    float x0 = rect.mField00;
    float y0 = rect.mField04;
    float x1 = x0 + rect.mField08;
    float y1 = y0 + rect.mField0C;

    unsigned int packed = color.ToArgb();
    fn_8006144C(atn::DrawHelper::instance_, packed, x0, y0, x1, y1, rect.mField10);
}

} // namespace atn
