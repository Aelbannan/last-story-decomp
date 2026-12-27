#include "atn/CompositeIntensityTintMulti.h"

#include "MemoryTag.h"
#include "atn/CompositedTexture.h"
#include "atn/TextureCompositeCopy.h"
#include "atn/TextureCompositeCopyAlpha.h"
#include "atn/TextureCompositeMaskIntensitySingle.h"

namespace atn {

CompositedTextureHandle::CompositedTextureHandle() : mTexture(0) {}

void CompositedTextureHandle::fn_800D87B0() {
    if (mTexture != 0) {
        mTexture->AddReference();
    }
}

void CompositedTextureHandle::fn_800D87C4() {
    if (mTexture != 0) {
        mTexture->Release();
        mTexture = 0;
    }
}

Texture* CompositedTextureHandle::fn_800D8808() const {
    return &mTexture->mTexture;
}

CompositeIntensityTintMulti::CompositeIntensityTintMulti(const char* name, const Mask* masks, int maskNum)
    : mComposited(0), mMaskNum(maskNum) {
    CompositedTexture* texture = CompositedTextureList::GetInstance()->Find(name, masks, maskNum);
    if (texture == 0) {
        mResult.mTexture = CompositedTextureList::GetInstance()->Create(name, masks, maskNum);
        mResult.mTexture->AddReference();
        mTexture.LoadRequest(name);
        for (int i = 0; i < mMaskNum; i++) {
            for (int j = 0; j < 3; j++) {
                mColors[i][j] = masks[i].mColors[j];
                mEnabled[i][j] = masks[i].mEnabled[j];
            }
            if (mEnabled[i][0] || mEnabled[i][1] || mEnabled[i][2]) {
                mMasks[i].LoadRequest(masks[i].mName);
            }
        }
    } else {
        mResult.mTexture = texture;
        mResult.mTexture->AddReference();
        mComposited = 1;
    }
}

CompositeIntensityTintMulti::~CompositeIntensityTintMulti() {
    mResult.fn_800D87C4();
}

int CompositeIntensityTintMulti::IsLoading() {
    if (mComposited == 0) {
        int loading = mTexture.IsLoading();
        for (int i = 0; i < mMaskNum; i++) {
            loading |= mMasks[i].IsLoading();
        }
        return loading;
    }
    return 0;
}

void CompositeIntensityTintMulti::Composite() {
    mUnk008 = 1;
    if (mComposited == 0) {
        Texture* result = mResult.fn_800D8808();
        result->fn_800D5B58(mTexture.GetWidth(), mTexture.GetHeight(), GX_TF_CMPR, mTexture.GetNumMipLevels(),
                            "CompositeTexture");

        mIntensityTexture.fn_800D5B58(mTexture.GetWidth(), mTexture.GetHeight(), GX_TF_I8, mTexture.GetNumMipLevels(),
                                      "BaseTextureIntensity");
        mIntensityComposite.Setup(&mIntensityTexture, GX_TF_I8);
        mIntensityComposite.AddCommand(new (MEMORY_TAG_6, "", "", 0)
                                           TextureCompositeCopy(&mTexture, Color(1.0f, 1.0f, 1.0f, 1.0f)));

        mSecondTexture.fn_800D5B58(mTexture.GetWidth(), mTexture.GetHeight(), GX_TF_I4, mTexture.GetNumMipLevels(),
                                   "BaseTextureIntensity");
        mSecondComposite.Setup(&mSecondTexture, GX_CTF_R4);
        mSecondComposite.AddCommand(new (MEMORY_TAG_6, "", "", 0)
                                        TextureCompositeCopyAlpha(&mTexture, Color(1.0f, 1.0f, 1.0f, 1.0f)));

        mComposite.Setup(result, -1);
        mComposite.SetAlphaTexture(&mSecondTexture);
        mComposite.AddCommand(new (MEMORY_TAG_6, "", "", 0)
                                  TextureCompositeCopy(&mTexture, Color(1.0f, 1.0f, 1.0f, 1.0f)));

        Color channels[3] = {Color(1.0f, 0.0f, 0.0f, 0.0f), Color(0.0f, 1.0f, 0.0f, 0.0f),
                             Color(0.0f, 0.0f, 1.0f, 0.0f)};
        for (int i = 0; i < mMaskNum; i++) {
            for (int j = 0; j < 3; j++) {
                if (mEnabled[i][j]) {
                    mComposite.AddCommand(new (MEMORY_TAG_6, "", "", 0) TextureCompositeMaskIntensitySingle(
                        &mTexture, &mIntensityTexture, &mMasks[i], mColors[i][j], channels[j]));
                }
            }
        }
    }
}

int CompositeIntensityTintMulti::IsComposited() {
    mComposited = mComposited || mComposite.IsFinished();
    return mComposited;
}

Color* CompositeIntensityTintMulti::GetColor(int index) {
    return &mColors[0][index];
}

}  // namespace atn
