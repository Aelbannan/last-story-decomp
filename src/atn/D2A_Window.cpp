#include "atn/D2A_Window.h"

#include "atn/D2A_Data.h"
#include "atn/D2A_Manager.h"
#include "atn/DrawHelper.h"

namespace atn {

D2A_Window::D2A_Window(D2A_Data* data, int index)
    : D2A_Common(data, index) {
    mField08 = 3;
    mResource = 0;
    mScale = Vector2(1.0f, 1.0f);
    mBorder = Vector2(0.0f, 0.0f);
}

D2A_Window::~D2A_Window() {
}

void D2A_Window::Draw() {
    if (!CheckRange()) {
        return;
    }

    D2ARect rect;
    Color color;
    D2AParam param;
    D2AOutTransform outTransform;

    fn_801ED928(&rect, &color, &param, &outTransform);

    Color copyColor(outTransform.mColor);

    if (mData->fn_801FF770() != 0) {
        if (mMode0E == 0) {
            mData->fn_801FF770()(this, &color, 0);
        } else {
            mData->fn_801FF770()(this, &color, &copyColor);
        }
    }

    if (color.a <= 0.0f) {
        return;
    }

    copyColor.a = copyColor.a * color.a;

    fn_801FF8F0(mResource, color.fn_801FF778(), rect.mField00, rect.mField04,
                rect.mField10, rect.mField08, rect.mField0C, param.mField04);

    if (mMode0E == 1) {
        fn_801FF8F0(mResource, copyColor.ToArgb(),
                    rect.mField00 + outTransform.mField00, rect.mField04 + outTransform.mField04,
                    0.001f + rect.mField10, rect.mField08, rect.mField0C, param.mField04);
    } else if (mMode0E == 2) {
        fn_801FF8F0(mResource, copyColor.ToArgb(),
                    rect.mField00 + outTransform.mField00, rect.mField04,
                    0.001f + rect.mField10, rect.mField08, rect.mField0C, param.mField04);
        fn_801FF8F0(mResource, copyColor.ToArgb(), rect.mField00,
                    rect.mField04 + outTransform.mField04, 0.001f + rect.mField10, rect.mField08,
                    rect.mField0C, param.mField04);
        fn_801FF8F0(mResource, copyColor.ToArgb(),
                    rect.mField00 - outTransform.mField00, rect.mField04,
                    0.001f + rect.mField10, rect.mField08, rect.mField0C, param.mField04);
        fn_801FF8F0(mResource, copyColor.ToArgb(), rect.mField00,
                    rect.mField04 - outTransform.mField04, 0.001f + rect.mField10, rect.mField08,
                    rect.mField0C, param.mField04);
    } else if (mMode0E == 3) {
        fn_801FF8F0(mResource, copyColor.ToArgb(),
                    rect.mField00 + outTransform.mField00, rect.mField04,
                    0.001f + rect.mField10, rect.mField08, rect.mField0C, param.mField04);
        fn_801FF8F0(mResource, copyColor.ToArgb(), rect.mField00,
                    rect.mField04 + outTransform.mField04, 0.001f + rect.mField10, rect.mField08,
                    rect.mField0C, param.mField04);
        fn_801FF8F0(mResource, copyColor.ToArgb(),
                    rect.mField00 - outTransform.mField00, rect.mField04,
                    0.001f + rect.mField10, rect.mField08, rect.mField0C, param.mField04);
        fn_801FF8F0(mResource, copyColor.ToArgb(), rect.mField00,
                    rect.mField04 - outTransform.mField04, 0.001f + rect.mField10, rect.mField08,
                    rect.mField0C, param.mField04);
        fn_801FF8F0(mResource, copyColor.ToArgb(),
                    rect.mField00 + outTransform.mField00, rect.mField04 + outTransform.mField04,
                    0.001f + rect.mField10, rect.mField08, rect.mField0C, param.mField04);
        fn_801FF8F0(mResource, copyColor.ToArgb(),
                    rect.mField00 + outTransform.mField00, rect.mField04 - outTransform.mField04,
                    0.001f + rect.mField10, rect.mField08, rect.mField0C, param.mField04);
        fn_801FF8F0(mResource, copyColor.ToArgb(),
                    rect.mField00 - outTransform.mField00, rect.mField04 - outTransform.mField04,
                    0.001f + rect.mField10, rect.mField08, rect.mField0C, param.mField04);
        fn_801FF8F0(mResource, copyColor.ToArgb(),
                    rect.mField00 - outTransform.mField00, rect.mField04 + outTransform.mField04,
                    0.001f + rect.mField10, rect.mField08, rect.mField0C, param.mField04);
    }
}

void D2A_Window::fn_801FF8F0(int resource, unsigned int color, float x, float y, float z, float w, float h, int blendMode) {
    Texture* corner = D2A_Manager::instance_->fn_801F1098(resource, 0);
    Texture* side = D2A_Manager::instance_->fn_801F1098(resource, 1);
    DrawHelper* helper = DrawHelper::instance_;
    if (corner != 0 && side != 0) {
        helper->fn_80061E2C(x, y, z, w, h, mBorder.x, mBorder.y, mScale.x, mScale.y, color, corner, side, blendMode);
    }
}

} // namespace atn
