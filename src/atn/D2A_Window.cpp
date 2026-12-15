#include "atn/D2A_Window.h"

extern "C" void fn_801ED928(atn::D2A_Common* common, atn::D2ARect* rect, atn::D2AColor* color,
                            atn::D2AParam* param, atn::D2AOutTransform* outTransform);
extern "C" void fn_801FF740(atn::D2ARect* rect);
extern "C" void fn_80041B8C(atn::D2AColor* color);
extern "C" void fn_801FF75C(atn::D2AParam* param);
extern "C" void fn_801FF8EC(atn::D2AOutTransform* outTransform);
extern "C" void fn_800D8BB4(atn::D2AColor* dst, float* src);
extern "C" atn::D2ADrawCallback fn_801FF770(atn::D2ACommonData* data);
extern "C" unsigned int fn_801FF778(atn::D2AColor* color);
extern "C" unsigned int fn_800F8348(atn::D2AColor* color);
extern "C" void fn_801FF8F0(atn::D2A_Window* window, atn::D2AWindowResource* resource,
                            unsigned int color, float x, float y, float z, float w, float h,
                            int paramInt);

namespace atn {

D2A_Window::~D2A_Window() {
}

void D2A_Window::Draw() {
    if (!CheckRange()) {
        return;
    }

    D2ARect rect;
    D2AOutTransform outTransform;
    D2AColor color;
    D2AColor copyColor;
    D2AParam param;

    fn_801FF740(&rect);
    fn_80041B8C(&color);
    fn_801FF75C(&param);
    fn_801FF8EC(&outTransform);

    fn_801ED928(this, &rect, &color, &param, &outTransform);

    fn_800D8BB4(&copyColor, &outTransform.mField08);

    if (fn_801FF770(mData) != 0) {
        if (mMode0E == 0) {
            fn_801FF770(mData)(this, &color, 0);
        } else {
            fn_801FF770(mData)(this, &color, &copyColor);
        }
    }

    if (color.mField0C <= 0.0f) {
        return;
    }

    copyColor.mField0C = copyColor.mField0C * color.mField0C;

    fn_801FF8F0(this, mResource, fn_801FF778(&color), rect.mField00, rect.mField04,
                rect.mField10, rect.mField08, rect.mField0C, param.mField04);

    if (mMode0E == 1) {
        fn_801FF8F0(this, mResource, fn_800F8348(&copyColor),
                    rect.mField00 + outTransform.mField00, rect.mField04 + outTransform.mField04,
                    0.001f + rect.mField10, rect.mField08, rect.mField0C, param.mField04);
    } else if (mMode0E == 2) {
        fn_801FF8F0(this, mResource, fn_800F8348(&copyColor),
                    rect.mField00 + outTransform.mField00, rect.mField04,
                    0.001f + rect.mField10, rect.mField08, rect.mField0C, param.mField04);
        fn_801FF8F0(this, mResource, fn_800F8348(&copyColor), rect.mField00,
                    rect.mField04 + outTransform.mField04, 0.001f + rect.mField10, rect.mField08,
                    rect.mField0C, param.mField04);
        fn_801FF8F0(this, mResource, fn_800F8348(&copyColor),
                    rect.mField00 - outTransform.mField00, rect.mField04,
                    0.001f + rect.mField10, rect.mField08, rect.mField0C, param.mField04);
        fn_801FF8F0(this, mResource, fn_800F8348(&copyColor), rect.mField00,
                    rect.mField04 - outTransform.mField04, 0.001f + rect.mField10, rect.mField08,
                    rect.mField0C, param.mField04);
    } else if (mMode0E == 3) {
        fn_801FF8F0(this, mResource, fn_800F8348(&copyColor),
                    rect.mField00 + outTransform.mField00, rect.mField04,
                    0.001f + rect.mField10, rect.mField08, rect.mField0C, param.mField04);
        fn_801FF8F0(this, mResource, fn_800F8348(&copyColor), rect.mField00,
                    rect.mField04 + outTransform.mField04, 0.001f + rect.mField10, rect.mField08,
                    rect.mField0C, param.mField04);
        fn_801FF8F0(this, mResource, fn_800F8348(&copyColor),
                    rect.mField00 - outTransform.mField00, rect.mField04,
                    0.001f + rect.mField10, rect.mField08, rect.mField0C, param.mField04);
        fn_801FF8F0(this, mResource, fn_800F8348(&copyColor), rect.mField00,
                    rect.mField04 - outTransform.mField04, 0.001f + rect.mField10, rect.mField08,
                    rect.mField0C, param.mField04);
        fn_801FF8F0(this, mResource, fn_800F8348(&copyColor),
                    rect.mField00 + outTransform.mField00, rect.mField04 + outTransform.mField04,
                    0.001f + rect.mField10, rect.mField08, rect.mField0C, param.mField04);
        fn_801FF8F0(this, mResource, fn_800F8348(&copyColor),
                    rect.mField00 + outTransform.mField00, rect.mField04 - outTransform.mField04,
                    0.001f + rect.mField10, rect.mField08, rect.mField0C, param.mField04);
        fn_801FF8F0(this, mResource, fn_800F8348(&copyColor),
                    rect.mField00 - outTransform.mField00, rect.mField04 - outTransform.mField04,
                    0.001f + rect.mField10, rect.mField08, rect.mField0C, param.mField04);
        fn_801FF8F0(this, mResource, fn_800F8348(&copyColor),
                    rect.mField00 - outTransform.mField00, rect.mField04 + outTransform.mField04,
                    0.001f + rect.mField10, rect.mField08, rect.mField0C, param.mField04);
    }
}

} // namespace atn
