#include "atn/D2A_Texture.h"

#include "atn/D2A_Data.h"
#include "atn/DrawHelper.h"
#include "atn/File.h"
#include "atn/MatrixUtil.h"
#include "atn/ParseFormula.h"
#include "std/basic_string.h"

#include <stdio.h>
#include <string.h>

namespace atn {

D2A_Texture::D2A_Texture(D2A_Data* data, int index) : D2A_Common(data, index) {
    char name[32];
    mField08 = 0;

    sprintf(name, "uv%04d\0", index);
    mUv.mCrc = crc32(name);
    mUv.mKeys[0].SetKeyValue(0, 0.0f, 1);
    mUv.mKeys[1].SetKeyValue(0, 0.0f, 1);
    mUv.mKeys[2].SetKeyValue(0, 1.0f, 1);
    mUv.mKeys[3].SetKeyValue(0, 1.0f, 1);
    mUv.Update(0);

    sprintf(name, "mask_uv%04d\0", index);
    mMaskUv.mCrc = crc32(name);
    mMaskUv.mKeys[0].SetKeyValue(0, 0.0f, 1);
    mMaskUv.mKeys[1].SetKeyValue(0, 0.0f, 1);
    mMaskUv.mKeys[2].SetKeyValue(0, 1.0f, 1);
    mMaskUv.mKeys[3].SetKeyValue(0, 1.0f, 1);
    mMaskUv.Update(0);
}

D2A_Texture::~D2A_Texture() {
    mTexture.Release();
    mMask.Release();
    if (mData != 0) {
        mData->mVars.RemoveVariable(&mUv);
        mData->mVars.RemoveVariable(&mMaskUv);
    }
}

void D2A_Texture::AddVariables() {
    AddCommonVariables();
    if (mData == 0) {
        return;
    }
    mData->mVars.AddVariable(&mUv);
    mData->mVars.AddVariable(&mMaskUv);
}

void D2A_Texture::Slot3() {}

void D2A_Texture::GetRect(Vector4* uv, Vector4* maskUv) {
    uv->x = mUv.mValues[0];
    uv->y = mUv.mValues[1];
    uv->z = mUv.mValues[2];
    uv->w = mUv.mValues[3];
    maskUv->x = mMaskUv.mValues[0];
    maskUv->y = mMaskUv.mValues[1];
    maskUv->z = mMaskUv.mValues[2];
    maskUv->w = mMaskUv.mValues[3];
    if (mUvFormulas[0].mCode != 0) uv->x = ParseFormula::Calculate(mUvFormulas[0].mCode, uv->x);
    if (mUvFormulas[1].mCode != 0) uv->y = ParseFormula::Calculate(mUvFormulas[1].mCode, uv->y);
    if (mUvFormulas[2].mCode != 0) uv->z = ParseFormula::Calculate(mUvFormulas[2].mCode, uv->z);
    if (mUvFormulas[3].mCode != 0) uv->w = ParseFormula::Calculate(mUvFormulas[3].mCode, uv->w);
    if (mMaskUvFormulas[0].mCode != 0) maskUv->x = ParseFormula::Calculate(mMaskUvFormulas[0].mCode, maskUv->x);
    if (mMaskUvFormulas[1].mCode != 0) maskUv->y = ParseFormula::Calculate(mMaskUvFormulas[1].mCode, maskUv->y);
    if (mMaskUvFormulas[2].mCode != 0) maskUv->z = ParseFormula::Calculate(mMaskUvFormulas[2].mCode, maskUv->z);
    if (mMaskUvFormulas[3].mCode != 0) maskUv->w = ParseFormula::Calculate(mMaskUvFormulas[3].mCode, maskUv->w);
}

void D2A_Texture::Draw() {
    if (!CheckRange()) {
        return;
    }
    if (mTexture.IsLoading() != 0) {
        return;
    }
    if ((mField10 & 8) == 8 && mMask.IsLoading() != 0) {
        return;
    }

    D2ARect rect;
    D2AOutTransform transform;
    Color color;
    Vector4 uv;
    Vector4 maskUv;
    D2AParam param;
    CalcPlacement(&rect, &color, &param, &transform);
    GetRect(&uv, &maskUv);
    Color shadowColor = transform.mColor;
    if (mData->mTextureCallback != 0) {
        if (mMode0E == 0) {
            mData->mTextureCallback(this, &color, 0);
        } else {
            mData->mTextureCallback(this, &color, &shadowColor);
        }
    }
    if (color.a <= 0.0f) {
        return;
    }
    shadowColor.a = shadowColor.a * color.a;
    unsigned int argb = color.ToArgb();
    unsigned int shadowArgb = shadowColor.ToArgb();
    Texture* white = DrawHelper::instance_->GetWhiteTexture();

    if ((mField10 & 1) != 1) {
        if ((mField10 & 8) != 8) {
            if (param.mField04 >= 0) {
                DrawHelper::instance_->DrawD2UV(rect.mField00, rect.mField04, rect.mField10, rect.mField08,
                                                rect.mField0C, uv.x, uv.y, uv.z, uv.w, argb, &mTexture, param.mField04,
                                                1);
                if (mMode0E == 1) {
                    DrawHelper::instance_->DrawD2UV(rect.mField00 + transform.mField00, rect.mField04 +
                                                    transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                    rect.mField0C, uv.x, uv.y, uv.z, uv.w, shadowArgb, white,
                                                    param.mField04, 1);
                } else if (mMode0E == 2) {
                    DrawHelper::instance_->DrawD2UV(rect.mField00 + transform.mField00, rect.mField04, 0.001f +
                                                    rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                    shadowArgb, white, param.mField04, 1);
                    DrawHelper::instance_->DrawD2UV(rect.mField00, rect.mField04 + transform.mField04, 0.001f +
                                                    rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                    shadowArgb, white, param.mField04, 1);
                    DrawHelper::instance_->DrawD2UV(rect.mField00 - transform.mField00, rect.mField04, 0.001f +
                                                    rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                    shadowArgb, white, param.mField04, 1);
                    DrawHelper::instance_->DrawD2UV(rect.mField00, rect.mField04 - transform.mField04, 0.001f +
                                                    rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                    shadowArgb, white, param.mField04, 1);
                } else if (mMode0E == 3) {
                    DrawHelper::instance_->DrawD2UV(rect.mField00 + transform.mField00, rect.mField04, 0.001f +
                                                    rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                    shadowArgb, white, param.mField04, 1);
                    DrawHelper::instance_->DrawD2UV(rect.mField00, rect.mField04 + transform.mField04, 0.001f +
                                                    rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                    shadowArgb, white, param.mField04, 1);
                    DrawHelper::instance_->DrawD2UV(rect.mField00 - transform.mField00, rect.mField04, 0.001f +
                                                    rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                    shadowArgb, white, param.mField04, 1);
                    DrawHelper::instance_->DrawD2UV(rect.mField00, rect.mField04 - transform.mField04, 0.001f +
                                                    rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                    shadowArgb, white, param.mField04, 1);
                    DrawHelper::instance_->DrawD2UV(rect.mField00 + transform.mField00, rect.mField04 +
                                                    transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                    rect.mField0C, uv.x, uv.y, uv.z, uv.w, shadowArgb, white,
                                                    param.mField04, 1);
                    DrawHelper::instance_->DrawD2UV(rect.mField00 + transform.mField00, rect.mField04 -
                                                    transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                    rect.mField0C, uv.x, uv.y, uv.z, uv.w, shadowArgb, white,
                                                    param.mField04, 1);
                    DrawHelper::instance_->DrawD2UV(rect.mField00 - transform.mField00, rect.mField04 -
                                                    transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                    rect.mField0C, uv.x, uv.y, uv.z, uv.w, shadowArgb, white,
                                                    param.mField04, 1);
                    DrawHelper::instance_->DrawD2UV(rect.mField00 - transform.mField00, rect.mField04 +
                                                    transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                    rect.mField0C, uv.x, uv.y, uv.z, uv.w, shadowArgb, white,
                                                    param.mField04, 1);
                }
            } else {
                DrawHelper::instance_->DrawD2MonoUV(rect.mField00, rect.mField04, rect.mField10, rect.mField08,
                                                    rect.mField0C, uv.x, uv.y, uv.z, uv.w, argb, &mTexture);
                if (mMode0E == 1) {
                    DrawHelper::instance_->DrawD2MonoUV(rect.mField00 + transform.mField00, rect.mField04 +
                                                        transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                        rect.mField0C, uv.x, uv.y, uv.z, uv.w, shadowArgb, white);
                } else if (mMode0E == 2) {
                    DrawHelper::instance_->DrawD2MonoUV(rect.mField00 + transform.mField00, rect.mField04, 0.001f +
                                                        rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                        shadowArgb, white);
                    DrawHelper::instance_->DrawD2MonoUV(rect.mField00, rect.mField04 + transform.mField04, 0.001f +
                                                        rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                        shadowArgb, white);
                    DrawHelper::instance_->DrawD2MonoUV(rect.mField00 - transform.mField00, rect.mField04, 0.001f +
                                                        rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                        shadowArgb, white);
                    DrawHelper::instance_->DrawD2MonoUV(rect.mField00, rect.mField04 - transform.mField04, 0.001f +
                                                        rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                        shadowArgb, white);
                } else if (mMode0E == 3) {
                    DrawHelper::instance_->DrawD2MonoUV(rect.mField00 + transform.mField00, rect.mField04, 0.001f +
                                                        rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                        shadowArgb, white);
                    DrawHelper::instance_->DrawD2MonoUV(rect.mField00, rect.mField04 + transform.mField04, 0.001f +
                                                        rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                        shadowArgb, white);
                    DrawHelper::instance_->DrawD2MonoUV(rect.mField00 - transform.mField00, rect.mField04, 0.001f +
                                                        rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                        shadowArgb, white);
                    DrawHelper::instance_->DrawD2MonoUV(rect.mField00, rect.mField04 - transform.mField04, 0.001f +
                                                        rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                        shadowArgb, white);
                    DrawHelper::instance_->DrawD2MonoUV(rect.mField00 + transform.mField00, rect.mField04 +
                                                        transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                        rect.mField0C, uv.x, uv.y, uv.z, uv.w, shadowArgb, white);
                    DrawHelper::instance_->DrawD2MonoUV(rect.mField00 + transform.mField00, rect.mField04 -
                                                        transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                        rect.mField0C, uv.x, uv.y, uv.z, uv.w, shadowArgb, white);
                    DrawHelper::instance_->DrawD2MonoUV(rect.mField00 - transform.mField00, rect.mField04 -
                                                        transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                        rect.mField0C, uv.x, uv.y, uv.z, uv.w, shadowArgb, white);
                    DrawHelper::instance_->DrawD2MonoUV(rect.mField00 - transform.mField00, rect.mField04 +
                                                        transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                        rect.mField0C, uv.x, uv.y, uv.z, uv.w, shadowArgb, white);
                }
            }
        } else {
            if (param.mField04 >= 0) {
                DrawHelper::instance_->DrawD2UVMask(rect.mField00, rect.mField04, rect.mField10, rect.mField08,
                                                    rect.mField0C, uv.x, uv.y, uv.z, uv.w, maskUv.x, maskUv.y, maskUv.z,
                                                    maskUv.w, argb, &mTexture, &mMask, param.mField04);
                if (mMode0E == 1) {
                    DrawHelper::instance_->DrawD2UVMask(rect.mField00 + transform.mField00, rect.mField04 +
                                                        transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                        rect.mField0C, uv.x, uv.y, uv.z, uv.w, maskUv.x, maskUv.y, maskUv.z,
                                                        maskUv.w, shadowArgb, white, &mMask, param.mField04);
                } else if (mMode0E == 2) {
                    DrawHelper::instance_->DrawD2UVMask(rect.mField00 + transform.mField00, rect.mField04, 0.001f +
                                                        rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                        maskUv.x, maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask,
                                                        param.mField04);
                    DrawHelper::instance_->DrawD2UVMask(rect.mField00, rect.mField04 + transform.mField04, 0.001f +
                                                        rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                        maskUv.x, maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask,
                                                        param.mField04);
                    DrawHelper::instance_->DrawD2UVMask(rect.mField00 - transform.mField00, rect.mField04, 0.001f +
                                                        rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                        maskUv.x, maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask,
                                                        param.mField04);
                    DrawHelper::instance_->DrawD2UVMask(rect.mField00, rect.mField04 - transform.mField04, 0.001f +
                                                        rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                        maskUv.x, maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask,
                                                        param.mField04);
                } else if (mMode0E == 3) {
                    DrawHelper::instance_->DrawD2UVMask(rect.mField00 + transform.mField00, rect.mField04, 0.001f +
                                                        rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                        maskUv.x, maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask,
                                                        param.mField04);
                    DrawHelper::instance_->DrawD2UVMask(rect.mField00, rect.mField04 + transform.mField04, 0.001f +
                                                        rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                        maskUv.x, maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask,
                                                        param.mField04);
                    DrawHelper::instance_->DrawD2UVMask(rect.mField00 - transform.mField00, rect.mField04, 0.001f +
                                                        rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                        maskUv.x, maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask,
                                                        param.mField04);
                    DrawHelper::instance_->DrawD2UVMask(rect.mField00, rect.mField04 - transform.mField04, 0.001f +
                                                        rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                        maskUv.x, maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask,
                                                        param.mField04);
                    DrawHelper::instance_->DrawD2UVMask(rect.mField00 + transform.mField00, rect.mField04 +
                                                        transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                        rect.mField0C, uv.x, uv.y, uv.z, uv.w, maskUv.x, maskUv.y, maskUv.z,
                                                        maskUv.w, shadowArgb, white, &mMask, param.mField04);
                    DrawHelper::instance_->DrawD2UVMask(rect.mField00 + transform.mField00, rect.mField04 -
                                                        transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                        rect.mField0C, uv.x, uv.y, uv.z, uv.w, maskUv.x, maskUv.y, maskUv.z,
                                                        maskUv.w, shadowArgb, white, &mMask, param.mField04);
                    DrawHelper::instance_->DrawD2UVMask(rect.mField00 - transform.mField00, rect.mField04 -
                                                        transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                        rect.mField0C, uv.x, uv.y, uv.z, uv.w, maskUv.x, maskUv.y, maskUv.z,
                                                        maskUv.w, shadowArgb, white, &mMask, param.mField04);
                    DrawHelper::instance_->DrawD2UVMask(rect.mField00 - transform.mField00, rect.mField04 +
                                                        transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                        rect.mField0C, uv.x, uv.y, uv.z, uv.w, maskUv.x, maskUv.y, maskUv.z,
                                                        maskUv.w, shadowArgb, white, &mMask, param.mField04);
                }
            } else {
                DrawHelper::instance_->DrawD2MonoUVMask(rect.mField00, rect.mField04, rect.mField10, rect.mField08,
                                                        rect.mField0C, uv.x, uv.y, uv.z, uv.w, maskUv.x, maskUv.y, maskUv.z,
                                                        maskUv.w, argb, &mTexture, &mMask);
                if (mMode0E == 1) {
                    DrawHelper::instance_->DrawD2MonoUVMask(rect.mField00 + transform.mField00, rect.mField04 +
                                                            transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                            rect.mField0C, uv.x, uv.y, uv.z, uv.w, maskUv.x, maskUv.y, maskUv.z,
                                                            maskUv.w, shadowArgb, white, &mMask);
                } else if (mMode0E == 2) {
                    DrawHelper::instance_->DrawD2MonoUVMask(rect.mField00 + transform.mField00, rect.mField04, 0.001f +
                                                            rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                            maskUv.x, maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask);
                    DrawHelper::instance_->DrawD2MonoUVMask(rect.mField00, rect.mField04 + transform.mField04, 0.001f +
                                                            rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                            maskUv.x, maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask);
                    DrawHelper::instance_->DrawD2MonoUVMask(rect.mField00 - transform.mField00, rect.mField04, 0.001f +
                                                            rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                            maskUv.x, maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask);
                    DrawHelper::instance_->DrawD2MonoUVMask(rect.mField00, rect.mField04 - transform.mField04, 0.001f +
                                                            rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                            maskUv.x, maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask);
                } else if (mMode0E == 3) {
                    DrawHelper::instance_->DrawD2MonoUVMask(rect.mField00 + transform.mField00, rect.mField04, 0.001f +
                                                            rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                            maskUv.x, maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask);
                    DrawHelper::instance_->DrawD2MonoUVMask(rect.mField00, rect.mField04 + transform.mField04, 0.001f +
                                                            rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                            maskUv.x, maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask);
                    DrawHelper::instance_->DrawD2MonoUVMask(rect.mField00 - transform.mField00, rect.mField04, 0.001f +
                                                            rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                            maskUv.x, maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask);
                    DrawHelper::instance_->DrawD2MonoUVMask(rect.mField00, rect.mField04 - transform.mField04, 0.001f +
                                                            rect.mField10, rect.mField08, rect.mField0C, uv.x, uv.y, uv.z, uv.w,
                                                            maskUv.x, maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask);
                    DrawHelper::instance_->DrawD2MonoUVMask(rect.mField00 + transform.mField00, rect.mField04 +
                                                            transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                            rect.mField0C, uv.x, uv.y, uv.z, uv.w, maskUv.x, maskUv.y, maskUv.z,
                                                            maskUv.w, shadowArgb, white, &mMask);
                    DrawHelper::instance_->DrawD2MonoUVMask(rect.mField00 + transform.mField00, rect.mField04 -
                                                            transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                            rect.mField0C, uv.x, uv.y, uv.z, uv.w, maskUv.x, maskUv.y, maskUv.z,
                                                            maskUv.w, shadowArgb, white, &mMask);
                    DrawHelper::instance_->DrawD2MonoUVMask(rect.mField00 - transform.mField00, rect.mField04 -
                                                            transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                            rect.mField0C, uv.x, uv.y, uv.z, uv.w, maskUv.x, maskUv.y, maskUv.z,
                                                            maskUv.w, shadowArgb, white, &mMask);
                    DrawHelper::instance_->DrawD2MonoUVMask(rect.mField00 - transform.mField00, rect.mField04 +
                                                            transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                            rect.mField0C, uv.x, uv.y, uv.z, uv.w, maskUv.x, maskUv.y, maskUv.z,
                                                            maskUv.w, shadowArgb, white, &mMask);
                }
            }
        }
    } else {
        if ((mField10 & 8) != 8) {
            if (param.mField04 >= 0) {
                DrawHelper::instance_->DrawD2UVRotate(rect.mField00, rect.mField04, rect.mField10, rect.mField08,
                                                      rect.mField0C, mCenterX, mCenterY, math::DegreeToRadian(param.mField00), uv.x,
                                                      uv.y, uv.z, uv.w, argb, &mTexture, param.mField04, 1);
                if (mMode0E == 1) {
                    DrawHelper::instance_->DrawD2UVRotate(rect.mField00 + transform.mField00, rect.mField04 +
                                                          transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                          rect.mField0C, mCenterX, mCenterY, math::DegreeToRadian(param.mField00),
                                                          uv.x, uv.y, uv.z, uv.w, shadowArgb, white, param.mField04, 1);
                } else if (mMode0E == 2) {
                    DrawHelper::instance_->DrawD2UVRotate(rect.mField00 + transform.mField00, rect.mField04, 0.001f +
                                                          rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                          math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, shadowArgb,
                                                          white, param.mField04, 1);
                    DrawHelper::instance_->DrawD2UVRotate(rect.mField00, rect.mField04 + transform.mField04, 0.001f +
                                                          rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                          math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, shadowArgb,
                                                          white, param.mField04, 1);
                    DrawHelper::instance_->DrawD2UVRotate(rect.mField00 - transform.mField00, rect.mField04, 0.001f +
                                                          rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                          math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, shadowArgb,
                                                          white, param.mField04, 1);
                    DrawHelper::instance_->DrawD2UVRotate(rect.mField00, rect.mField04 - transform.mField04, 0.001f +
                                                          rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                          math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, shadowArgb,
                                                          white, param.mField04, 1);
                } else if (mMode0E == 3) {
                    DrawHelper::instance_->DrawD2UVRotate(rect.mField00 + transform.mField00, rect.mField04, 0.001f +
                                                          rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                          math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, shadowArgb,
                                                          white, param.mField04, 1);
                    DrawHelper::instance_->DrawD2UVRotate(rect.mField00, rect.mField04 + transform.mField04, 0.001f +
                                                          rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                          math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, shadowArgb,
                                                          white, param.mField04, 1);
                    DrawHelper::instance_->DrawD2UVRotate(rect.mField00 - transform.mField00, rect.mField04, 0.001f +
                                                          rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                          math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, shadowArgb,
                                                          white, param.mField04, 1);
                    DrawHelper::instance_->DrawD2UVRotate(rect.mField00, rect.mField04 - transform.mField04, 0.001f +
                                                          rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                          math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, shadowArgb,
                                                          white, param.mField04, 1);
                    DrawHelper::instance_->DrawD2UVRotate(rect.mField00 + transform.mField00, rect.mField04 +
                                                          transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                          rect.mField0C, mCenterX, mCenterY, math::DegreeToRadian(param.mField00),
                                                          uv.x, uv.y, uv.z, uv.w, shadowArgb, white, param.mField04, 1);
                    DrawHelper::instance_->DrawD2UVRotate(rect.mField00 + transform.mField00, rect.mField04 -
                                                          transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                          rect.mField0C, mCenterX, mCenterY, math::DegreeToRadian(param.mField00),
                                                          uv.x, uv.y, uv.z, uv.w, shadowArgb, white, param.mField04, 1);
                    DrawHelper::instance_->DrawD2UVRotate(rect.mField00 - transform.mField00, rect.mField04 -
                                                          transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                          rect.mField0C, mCenterX, mCenterY, math::DegreeToRadian(param.mField00),
                                                          uv.x, uv.y, uv.z, uv.w, shadowArgb, white, param.mField04, 1);
                    DrawHelper::instance_->DrawD2UVRotate(rect.mField00 - transform.mField00, rect.mField04 +
                                                          transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                          rect.mField0C, mCenterX, mCenterY, math::DegreeToRadian(param.mField00),
                                                          uv.x, uv.y, uv.z, uv.w, shadowArgb, white, param.mField04, 1);
                }
            } else {
                DrawHelper::instance_->DrawD2MonoUVRotate(rect.mField00, rect.mField04, rect.mField10, rect.mField08,
                                                          rect.mField0C, mCenterX, mCenterY, math::DegreeToRadian(param.mField00), uv.x,
                                                          uv.y, uv.z, uv.w, argb, &mTexture);
                if (mMode0E == 1) {
                    DrawHelper::instance_->DrawD2MonoUVRotate(rect.mField00 + transform.mField00, rect.mField04 +
                                                              transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                              rect.mField0C, mCenterX, mCenterY, math::DegreeToRadian(param.mField00),
                                                              uv.x, uv.y, uv.z, uv.w, shadowArgb, white);
                } else if (mMode0E == 2) {
                    DrawHelper::instance_->DrawD2MonoUVRotate(rect.mField00 + transform.mField00, rect.mField04,
                                                              0.001f +
                                                              rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                              math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, shadowArgb,
                                                              white);
                    DrawHelper::instance_->DrawD2MonoUVRotate(rect.mField00, rect.mField04 + transform.mField04,
                                                              0.001f +
                                                              rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                              math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, shadowArgb,
                                                              white);
                    DrawHelper::instance_->DrawD2MonoUVRotate(rect.mField00 - transform.mField00, rect.mField04,
                                                              0.001f +
                                                              rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                              math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, shadowArgb,
                                                              white);
                    DrawHelper::instance_->DrawD2MonoUVRotate(rect.mField00, rect.mField04 - transform.mField04,
                                                              0.001f +
                                                              rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                              math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, shadowArgb,
                                                              white);
                } else if (mMode0E == 3) {
                    DrawHelper::instance_->DrawD2MonoUVRotate(rect.mField00 + transform.mField00, rect.mField04,
                                                              0.001f +
                                                              rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                              math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, shadowArgb,
                                                              white);
                    DrawHelper::instance_->DrawD2MonoUVRotate(rect.mField00, rect.mField04 + transform.mField04,
                                                              0.001f +
                                                              rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                              math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, shadowArgb,
                                                              white);
                    DrawHelper::instance_->DrawD2MonoUVRotate(rect.mField00 - transform.mField00, rect.mField04,
                                                              0.001f +
                                                              rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                              math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, shadowArgb,
                                                              white);
                    DrawHelper::instance_->DrawD2MonoUVRotate(rect.mField00, rect.mField04 - transform.mField04,
                                                              0.001f +
                                                              rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                              math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, shadowArgb,
                                                              white);
                    DrawHelper::instance_->DrawD2MonoUVRotate(rect.mField00 + transform.mField00, rect.mField04 +
                                                              transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                              rect.mField0C, mCenterX, mCenterY, math::DegreeToRadian(param.mField00),
                                                              uv.x, uv.y, uv.z, uv.w, shadowArgb, white);
                    DrawHelper::instance_->DrawD2MonoUVRotate(rect.mField00 + transform.mField00, rect.mField04 -
                                                              transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                              rect.mField0C, mCenterX, mCenterY, math::DegreeToRadian(param.mField00),
                                                              uv.x, uv.y, uv.z, uv.w, shadowArgb, white);
                    DrawHelper::instance_->DrawD2MonoUVRotate(rect.mField00 - transform.mField00, rect.mField04 -
                                                              transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                              rect.mField0C, mCenterX, mCenterY, math::DegreeToRadian(param.mField00),
                                                              uv.x, uv.y, uv.z, uv.w, shadowArgb, white);
                    DrawHelper::instance_->DrawD2MonoUVRotate(rect.mField00 - transform.mField00, rect.mField04 +
                                                              transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                              rect.mField0C, mCenterX, mCenterY, math::DegreeToRadian(param.mField00),
                                                              uv.x, uv.y, uv.z, uv.w, shadowArgb, white);
                }
            }
        } else {
            if (param.mField04 >= 0) {
                DrawHelper::instance_->DrawD2UVRotateMask(rect.mField00, rect.mField04, rect.mField10, rect.mField08,
                                                          rect.mField0C, mCenterX, mCenterY, math::DegreeToRadian(param.mField00), uv.x,
                                                          uv.y, uv.z, uv.w, maskUv.x, maskUv.y, maskUv.z, maskUv.w, argb,
                                                          &mTexture, &mMask, param.mField04);
                if (mMode0E == 1) {
                    DrawHelper::instance_->DrawD2UVRotateMask(rect.mField00 + transform.mField00, rect.mField04 +
                                                              transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                              rect.mField0C, mCenterX, mCenterY, math::DegreeToRadian(param.mField00),
                                                              uv.x, uv.y, uv.z, uv.w, maskUv.x, maskUv.y, maskUv.z, maskUv.w,
                                                              shadowArgb, white, &mMask, param.mField04);
                } else if (mMode0E == 2) {
                    DrawHelper::instance_->DrawD2UVRotateMask(rect.mField00 + transform.mField00, rect.mField04,
                                                              0.001f +
                                                              rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                              math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, maskUv.x,
                                                              maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask,
                                                              param.mField04);
                    DrawHelper::instance_->DrawD2UVRotateMask(rect.mField00, rect.mField04 + transform.mField04,
                                                              0.001f +
                                                              rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                              math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, maskUv.x,
                                                              maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask,
                                                              param.mField04);
                    DrawHelper::instance_->DrawD2UVRotateMask(rect.mField00 - transform.mField00, rect.mField04,
                                                              0.001f +
                                                              rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                              math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, maskUv.x,
                                                              maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask,
                                                              param.mField04);
                    DrawHelper::instance_->DrawD2UVRotateMask(rect.mField00, rect.mField04 - transform.mField04,
                                                              0.001f +
                                                              rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                              math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, maskUv.x,
                                                              maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask,
                                                              param.mField04);
                } else if (mMode0E == 3) {
                    DrawHelper::instance_->DrawD2UVRotateMask(rect.mField00 + transform.mField00, rect.mField04,
                                                              0.001f +
                                                              rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                              math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, maskUv.x,
                                                              maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask,
                                                              param.mField04);
                    DrawHelper::instance_->DrawD2UVRotateMask(rect.mField00, rect.mField04 + transform.mField04,
                                                              0.001f +
                                                              rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                              math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, maskUv.x,
                                                              maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask,
                                                              param.mField04);
                    DrawHelper::instance_->DrawD2UVRotateMask(rect.mField00 - transform.mField00, rect.mField04,
                                                              0.001f +
                                                              rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                              math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, maskUv.x,
                                                              maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask,
                                                              param.mField04);
                    DrawHelper::instance_->DrawD2UVRotateMask(rect.mField00, rect.mField04 - transform.mField04,
                                                              0.001f +
                                                              rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                              math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, maskUv.x,
                                                              maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask,
                                                              param.mField04);
                    DrawHelper::instance_->DrawD2UVRotateMask(rect.mField00 + transform.mField00, rect.mField04 +
                                                              transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                              rect.mField0C, mCenterX, mCenterY, math::DegreeToRadian(param.mField00),
                                                              uv.x, uv.y, uv.z, uv.w, maskUv.x, maskUv.y, maskUv.z, maskUv.w,
                                                              shadowArgb, white, &mMask, param.mField04);
                    DrawHelper::instance_->DrawD2UVRotateMask(rect.mField00 + transform.mField00, rect.mField04 -
                                                              transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                              rect.mField0C, mCenterX, mCenterY, math::DegreeToRadian(param.mField00),
                                                              uv.x, uv.y, uv.z, uv.w, maskUv.x, maskUv.y, maskUv.z, maskUv.w,
                                                              shadowArgb, white, &mMask, param.mField04);
                    DrawHelper::instance_->DrawD2UVRotateMask(rect.mField00 - transform.mField00, rect.mField04 -
                                                              transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                              rect.mField0C, mCenterX, mCenterY, math::DegreeToRadian(param.mField00),
                                                              uv.x, uv.y, uv.z, uv.w, maskUv.x, maskUv.y, maskUv.z, maskUv.w,
                                                              shadowArgb, white, &mMask, param.mField04);
                    DrawHelper::instance_->DrawD2UVRotateMask(rect.mField00 - transform.mField00, rect.mField04 +
                                                              transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                              rect.mField0C, mCenterX, mCenterY, math::DegreeToRadian(param.mField00),
                                                              uv.x, uv.y, uv.z, uv.w, maskUv.x, maskUv.y, maskUv.z, maskUv.w,
                                                              shadowArgb, white, &mMask, param.mField04);
                }
            } else {
                DrawHelper::instance_->DrawD2MonoUVRotateMask(rect.mField00, rect.mField04, rect.mField10,
                                                              rect.mField08, rect.mField0C, mCenterX, mCenterY, math::DegreeToRadian(param.mField00), uv.x,
                                                              uv.y, uv.z, uv.w, maskUv.x, maskUv.y, maskUv.z, maskUv.w, argb,
                                                              &mTexture, &mMask);
                if (mMode0E == 1) {
                    DrawHelper::instance_->DrawD2MonoUVRotateMask(rect.mField00 + transform.mField00, rect.mField04 +
                                                                  transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                                  rect.mField0C, mCenterX, mCenterY, math::DegreeToRadian(param.mField00),
                                                                  uv.x, uv.y, uv.z, uv.w, maskUv.x, maskUv.y, maskUv.z, maskUv.w,
                                                                  shadowArgb, white, &mMask);
                } else if (mMode0E == 2) {
                    DrawHelper::instance_->DrawD2MonoUVRotateMask(rect.mField00 + transform.mField00, rect.mField04,
                                                                  0.001f +
                                                                  rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                                  math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, maskUv.x,
                                                                  maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask);
                    DrawHelper::instance_->DrawD2MonoUVRotateMask(rect.mField00, rect.mField04 + transform.mField04,
                                                                  0.001f +
                                                                  rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                                  math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, maskUv.x,
                                                                  maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask);
                    DrawHelper::instance_->DrawD2MonoUVRotateMask(rect.mField00 - transform.mField00, rect.mField04,
                                                                  0.001f +
                                                                  rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                                  math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, maskUv.x,
                                                                  maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask);
                    DrawHelper::instance_->DrawD2MonoUVRotateMask(rect.mField00, rect.mField04 - transform.mField04,
                                                                  0.001f +
                                                                  rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                                  math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, maskUv.x,
                                                                  maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask);
                } else if (mMode0E == 3) {
                    DrawHelper::instance_->DrawD2MonoUVRotateMask(rect.mField00 + transform.mField00, rect.mField04,
                                                                  0.001f +
                                                                  rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                                  math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, maskUv.x,
                                                                  maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask);
                    DrawHelper::instance_->DrawD2MonoUVRotateMask(rect.mField00, rect.mField04 + transform.mField04,
                                                                  0.001f +
                                                                  rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                                  math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, maskUv.x,
                                                                  maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask);
                    DrawHelper::instance_->DrawD2MonoUVRotateMask(rect.mField00 - transform.mField00, rect.mField04,
                                                                  0.001f +
                                                                  rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                                  math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, maskUv.x,
                                                                  maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask);
                    DrawHelper::instance_->DrawD2MonoUVRotateMask(rect.mField00, rect.mField04 - transform.mField04,
                                                                  0.001f +
                                                                  rect.mField10, rect.mField08, rect.mField0C, mCenterX, mCenterY,
                                                                  math::DegreeToRadian(param.mField00), uv.x, uv.y, uv.z, uv.w, maskUv.x,
                                                                  maskUv.y, maskUv.z, maskUv.w, shadowArgb, white, &mMask);
                    DrawHelper::instance_->DrawD2MonoUVRotateMask(rect.mField00 + transform.mField00, rect.mField04 +
                                                                  transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                                  rect.mField0C, mCenterX, mCenterY, math::DegreeToRadian(param.mField00),
                                                                  uv.x, uv.y, uv.z, uv.w, maskUv.x, maskUv.y, maskUv.z, maskUv.w,
                                                                  shadowArgb, white, &mMask);
                    DrawHelper::instance_->DrawD2MonoUVRotateMask(rect.mField00 + transform.mField00, rect.mField04 -
                                                                  transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                                  rect.mField0C, mCenterX, mCenterY, math::DegreeToRadian(param.mField00),
                                                                  uv.x, uv.y, uv.z, uv.w, maskUv.x, maskUv.y, maskUv.z, maskUv.w,
                                                                  shadowArgb, white, &mMask);
                    DrawHelper::instance_->DrawD2MonoUVRotateMask(rect.mField00 - transform.mField00, rect.mField04 -
                                                                  transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                                  rect.mField0C, mCenterX, mCenterY, math::DegreeToRadian(param.mField00),
                                                                  uv.x, uv.y, uv.z, uv.w, maskUv.x, maskUv.y, maskUv.z, maskUv.w,
                                                                  shadowArgb, white, &mMask);
                    DrawHelper::instance_->DrawD2MonoUVRotateMask(rect.mField00 - transform.mField00, rect.mField04 +
                                                                  transform.mField04, 0.001f + rect.mField10, rect.mField08,
                                                                  rect.mField0C, mCenterX, mCenterY, math::DegreeToRadian(param.mField00),
                                                                  uv.x, uv.y, uv.z, uv.w, maskUv.x, maskUv.y, maskUv.z, maskUv.w,
                                                                  shadowArgb, white, &mMask);
                }
            }
        }
    }
}

void D2A_Texture::Slot2() {}

int D2A_Texture::IsLoading() {
    if (mTexture.IsLoading() != 0) {
        return 1;
    }
    if ((mField10 & 8) == 8) {
        if (mMask.IsLoading() != 0) {
            return 1;
        }
    }
    return 0;
}

int D2A_Texture::LoadTexture(const char* file, int load) {
    char path[256];
    char directory[256];  // written, never read
    char name[64];
    strcpy(path, file);
    char* separator = strrchr(path, '\\');
    if (separator == 0) {
        separator = strrchr(path, '/');
    }
    // BUG: name is not set when the path has no directory.
    if (separator != 0) {
        strcpy(name, separator + 1);
        separator[1] = '\0';
        strcpy(directory, path);

        std::string text(name);
        text = FileGetLeaf(text);
        text = FileGetNameWithoutExtension(text);
        int length = text.size();
        if (length >= 3 && text.substr(length - 3, length) == "_jp") {
            text.replace(length - 3, length - 1, "_xx");
        }
        text += ".texture";
        strcpy(name, text.c_str());
    }
    if (load == 0) {
        return 1;
    }
    mTexture.Release();
    if (name[0] == '\0') {
        mTexture.LoadRequest("/common/sys_white.texture");
    } else {
        mTexture.LoadRequest(name);
    }
    mTexture.mWrapS = 1;
    mTexture.mWrapT = 1;
    return 1;
}

int D2A_Texture::LoadMask(const char* file, int load) {
    if (file[0] == '\0') {
        return 0;
    }
    char path[256];
    char directory[256];  // written, never read
    char name[64];
    strcpy(path, file);
    char* separator = strrchr(path, '\\');
    if (separator == 0) {
        separator = strrchr(path, '/');
    }
    // BUG: name is not set when the path has no directory.
    if (separator != 0) {
        strcpy(name, separator + 1);
        separator[1] = '\0';
        strcpy(directory, path);

        std::string text(name);
        text = FileGetLeaf(text);
        text = FileGetNameWithoutExtension(text);
        int length = text.size();
        if (length >= 3 && text.substr(length - 3, length) == "_jp") {
            text.replace(length - 3, length - 1, "_xx");
        }
        text += ".texture";
        strcpy(name, text.c_str());
    }
    if (load == 0) {
        return 1;
    }
    mMask.Release();
    mMask.LoadRequest(name);
    mMask.mWrapS = 1;
    mMask.mWrapT = 1;
    return 1;
}

void D2A_Texture::Slot6() {
    Noop();
}

}  // namespace atn
