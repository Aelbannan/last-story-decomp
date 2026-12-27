#include "atn/Rain.h"

#include "Random.h"
#include "atn/ColliBase.h"
#include "atn/GraphicsDevice.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/RenderManager.h"

#include <macros.h>
#include <revolution/GX.h>
#include <revolution/MTX.h>

static int sUnk8087D878 = 1;

static inline float Min(float a, float b) {
    return a <= b ? a : b;
}

static inline float Max(float a, float b) {
    return a >= b ? a : b;
}

namespace atn {

Rain::Rain()
    : mDirection(0.25f, -1.0f, 0.0f), mColor(0.2f, 0.3f, 0.4f, 0.5f), mCount(-1), mSpeed(3.0f), mUnk50(5.0f),
      mSize(2.5f), mLength(2.5f), mLengthV(1.0f) {}

Rain::~Rain() {}

void Rain::DebugDraw() {
    RenderManager::instance_->AddRender(this, 8, -1.0f);
}

void Rain::Render(RenderManager* render) {
    if (render->mKind != 8) {
        return;
    }
    fn_800B1C44(render);
}

void Rain::fn_800B1C44(RenderManager* render) {
    if (mCount <= 0) {
        return;
    }

    GraphicsDevice* device = GraphicsDevice::instance_;
    device->SetZMode(1, 2, false);
    device->SetRenderState(STATE_TYPE_6, 0);
    device->fn_800761A8();

    GXClearVtxDesc();
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);

    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT0, GX_DF_NONE, GX_AF_NONE);
    GXSetChanMatColor(GX_COLOR0A0, mColor.ToGXColor());
    GXSetChanAmbColor(GX_COLOR0A0, Color(1.0f, 1.0f, 1.0f, 1.0f).ToGXColor());

    GXSetCurrentMtx(GX_PNMTX0);
    Matrix3x4 viewMtx = render->mCamera.mViewMtx;
    GXLoadPosMtxImm(viewMtx.m, GX_PNMTX0);
    Matrix3x4 nrmMtx = viewMtx;
    PSMTXInverse(nrmMtx.m, nrmMtx.m);
    PSMTXTranspose(nrmMtx.m, nrmMtx.m);
    GXLoadNrmMtxImm(nrmMtx.m, GX_PNMTX0);

    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetNumIndStages(0);
    GXSetTevKColor(GX_KCOLOR0, mColor.ToGXColor());
    GXSetTevKColorSel(GX_TEVSTAGE0, GX_TEV_KCSEL_K0);
    GXSetTevKAlphaSel(GX_TEVSTAGE0, GX_TEV_KASEL_K0_A);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);

    u8 size = (u8)Max(0.0f, Min(255.0f, 6.0f * mSize));
    GXSetPointSize(size, 4);
    GXSetLineWidth(size, 4);
    GXEnableTexOffsets(GX_TEXCOORD0, GX_FALSE, GX_TRUE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_COPY);

    if (sUnk8087D878 == 0) {
        GXBegin(GX_POINTS, GX_VTXFMT0, mCount);
        for (unsigned int i = 0; i < (unsigned int)mCount; i++) {
            GXPosition3f32(mUnk08[i].mPosition.x, mUnk08[i].mPosition.y, mUnk08[i].mPosition.z);
        }
    } else {
        GXBegin(GX_LINES, GX_VTXFMT0, mCount * 2);
        for (unsigned int i = 0; i < (unsigned int)mCount; i++) {
            Vector3 p0 = mUnk08[i].mPosition;
            Vector3 p1 = p0 + mDirection * mLength;
            GXPosition3f32(p0.x, p0.y, p0.z);
            GXPosition3f32(p1.x, p1.y, p1.z);
        }
    }
}

void Rain::fn_800B2180() {
    mUnk08.resize(mCount, MEMORY_TAG_6);
    for (int i = 0; i < mCount; i++) {
        fn_800B257C(&mUnk08[i], true);
    }
}

void Rain::fn_800B23C8(MindowsFolder* folder) {
    MindowsFolder* sub = folder->AddFolder("RainDrops");
    sub->AddInt("Count", &mCount, 0, mCount, 1, 0, 0);
    sub->AddColorRGBA("Color", &mColor, -255.0f, 255.0f, 0.1f, 0, 0);
    sub->AddVector3("Direction", &mDirection, -1.0f, 1.0f, 0.1f, 0, 0);
    sub->AddFloat("Min Spd", &mSpeed, 0.0f, 1000.0f, 0.01f, 0, 0);
    sub->AddFloat("Max Spd", &mUnk50, 0.0f, 1000.0f, 0.01f, 0, 0);
    sub->AddFloat("Size", &mSize, 1.0f, 42.0f, 1.0f / 6.0f, 0, 0);
    sub->AddFloat("Length", &mLength, 0.0f, 42.0f, 1.0f / 6.0f, 0, 0);
    sub->AddFloat("Length Var", &mLengthV, 0.0f, 42.0f, 1.0f / 6.0f, 0, 0);
    sub->AddVector3("Area Min", &mBox.mMin, -10000.0f, 10000.0f, 0.1f, 0, 0);
    sub->AddVector3("Area Max", &mBox.mMax, -10000.0f, 10000.0f, 0.1f, 0, 0);
}

void Rain::fn_800B257C(Unk08* drop, bool init) {
    float x = GetRandom(mBox.mMin.x, mBox.mMax.x);
    float y = mBox.mMax.y;
    float z = GetRandom(mBox.mMin.z, mBox.mMax.z);

    Vector3 start = Vector3(x, y, z) - mDirection * 250.0f;
    Vector3 end = Vector3(x, y, z) + mDirection * 1000.0f;
    Vector3 hit;
    if (lbl_8087EE98->fn_8004ECC0(&hit, start, end, 0x80000000, 0, 0) == 0) {
        drop->mUnk10 = mBox.mMin.y;
    } else {
        drop->mUnk10 = Max(hit.y, mBox.mMin.y);
    }

    drop->mPosition = Vector3(x, y, z);
    drop->mSpeed = GetRandom(mSpeed, mUnk50);
    drop->mLength = Max(0.0f, Min(42.0f, mLength + GetRandom(-0.5f * mLengthV, 0.5f * mLengthV)));

    if (init) {
        float range = drop->mPosition.y - drop->mUnk10;
        drop->mPosition.y += mDirection.y * (range * RANDOM_RATE());
    }
}

void Rain::fn_800B28F8(const Rain* from, const Rain* to, float rate) {
    int count = MAX(from->mCount, to->mCount);  // not used, but compared in the game
    mCount = (int)Lerp((float)from->mCount, (float)to->mCount, rate);
    mCount = mCount < (int)mUnk08.size() ? mCount : (int)mUnk08.size();
    mBox.mMin = Lerp(from->mBox.mMin, to->mBox.mMin, rate);
    mBox.mMax = Lerp(from->mBox.mMax, to->mBox.mMax, rate);
    mColor = Lerp(from->mColor, to->mColor, rate);
    mSpeed = Lerp(from->mSpeed, to->mSpeed, rate);
    mUnk50 = Lerp(from->mUnk50, to->mUnk50, rate);
    mSize = Lerp(from->mSize, to->mSize, rate);
    mLength = Lerp(from->mLength, to->mLength, rate);
    mLengthV = Lerp(from->mLengthV, to->mLengthV, rate);
    mDirection = Lerp(from->mDirection, to->mDirection, rate);
}

void Rain::fn_800B2D2C() {
    for (int i = 0; i < mCount; i++) {
        Unk08& drop = mUnk08[i];
        drop.mPosition += mDirection * drop.mSpeed;
        float dist = drop.mPosition.y - drop.mUnk10;
        if (dist < drop.mLength) {
            drop.mLength = dist;
            if (dist < 0.1f) {
                fn_800B257C(&drop, false);
            }
        }
    }
}

int Rain::VFunc03(const Matrix3x4* matrix, const Vector3* position, const Frustum* frustum, AABB* box) {
    return frustum->fn_800502A8(mBox);
}

void Rain::VFunc04(RenderManager* render) {}

}  // namespace atn
