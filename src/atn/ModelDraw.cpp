#include "atn/ModelDraw.h"

#include <algorithm>
#include <math.h>
#include <revolution/GX.h>
#include <revolution/MTX.h>

#include "atn/DrawHelper.h"
#include "atn/GraphicsDevice.h"
#include "atn/LayerShadow.h"
#include "atn/Light.h"
#include "atn/Material.h"
#include "atn/MatrixUtil.h"
#include "atn/ModelChunk.h"
#include "atn/ModelMaterialSet.h"
#include "atn/NodeChunk.h"
#include "atn/RenderConfig.h"
#include "atn/Scene.h"
#include "atn/Shader.h"

struct LightList;

extern "C" {
extern LightList* lbl_8087EEF8;
extern unsigned char lbl_8087EFB0;  // set while the shadow is drawn

// The most important lights of the list, for an object or for all.
atn::NearLights fn_8007A36C(const LightList* list, atn::Vector3 center, float radius, const atn::Scene* scene);
atn::NearLights fn_8007A41C(const LightList* list);
// Texture of a light of the scene that reaches the sphere, or 0.
Unk800C16C0* fn_800C258C(atn::Scene* scene, const atn::Sphere& sphere);
// 0x800D5C84: texture matrix from a scale, a rotation (sine and cosine) and a translation.
void fn_800D5C84(atn::Matrix3x4& matrix, float scaleX, float scaleY, float sine, float cosine, float transX,
                 float transY);
}

namespace atn {

static unsigned char sShadowAlphaTest;  // 0x8087EF28: the shadow of the material needs its texture
static unsigned char sDepthPass;        // 0x8087EF29: only the depth is drawn, before the model itself
static const Material* sMaterial;       // 0x8087EF2C: the last one that was set

static inline bool TestFlag(unsigned int value, unsigned int flag) { return (value & flag) == flag; }

// Texture of the material for a slot of the shader; both lists are sorted by type. The index goes on from the last call.
static inline const MaterialTexture* FindTexture(const Material* material, const Shader::Slot& slot, int& index) {
    int type = slot.mType;
    while (index < material->mTextureNum && material->mTextures[index].mType < type) {
        index++;
    }
    if (index < material->mTextureNum && type == material->mTextures[index].mType) {
        return &material->mTextures[index++];
    }
    return slot.mDefault;
}

// Texture matrix of a texture.
static inline void GetTextureMatrix(Matrix3x4& matrix, const MaterialTexture* texture) {
    float scaleX = texture->GetScaleX();
    float scaleY = texture->GetScaleY();
    float transX = texture->GetTransX();
    float transY = texture->GetTransY();
    float rotate = texture->GetRotate();
    if (0.0f != rotate) {
        fn_800D5C84(matrix, scaleX, scaleY, sinf(rotate), cosf(rotate), transX, transY);
    } else {
        matrix.m[0][0] = scaleX;
        matrix.m[0][1] = 0.0f;
        matrix.m[0][2] = 0.0f;
        matrix.m[0][3] = scaleX * -transX;
        matrix.m[1][0] = 0.0f;
        matrix.m[1][1] = scaleY;
        matrix.m[1][2] = 0.0f;
        matrix.m[1][3] = scaleY * (transY - 1.0f) + 1.0f;
        matrix.m[2][0] = 0.0f;
        matrix.m[2][1] = 0.0f;
        matrix.m[2][2] = 1.0f;
        matrix.m[2][3] = 0.0f;
    }
}

// The same for its indirect stage.
static inline void GetIndirectMatrix(Matrix3x4& matrix, const MaterialTexture* texture) {
    float scaleX = texture->GetIndScaleX();
    float scaleY = texture->GetIndScaleY();
    float transX = texture->GetIndTransX();
    float transY = texture->GetIndTransY();
    float rotate = texture->GetIndRotate();
    if (0.0f != rotate) {
        fn_800D5C84(matrix, scaleX, scaleY, sinf(rotate), cosf(rotate), transX, transY);
    } else {
        matrix.m[0][0] = scaleX;
        matrix.m[0][1] = 0.0f;
        matrix.m[0][2] = 0.0f;
        matrix.m[0][3] = scaleX * -transX;
        matrix.m[1][0] = 0.0f;
        matrix.m[1][1] = scaleY;
        matrix.m[1][2] = 0.0f;
        matrix.m[1][3] = scaleY * (transY - 1.0f) + 1.0f;
        matrix.m[2][0] = 0.0f;
        matrix.m[2][1] = 0.0f;
        matrix.m[2][2] = 1.0f;
        matrix.m[2][3] = 0.0f;
    }
}

void ModelDraw::fn_8009B93C() {
    Matrix3x4 view = RenderManager::instance_->mCamera.mViewMtx;
    if ((mAttributes & ModelBase::ATTRIBUTE_20000) && !lbl_8087EFB0) {
        sDepthPass = 1;
        fn_8009E448(mChunk->mNodes[0]);
        sDepthPass = 0;
    }
    fn_8009E448(mChunk->mNodes[0]);
}

// Loads the matrices of a part of a mesh, those that are not loaded already.
void fn_8009B9E8(const Material* material, const MeshChunk* mesh, const SubMeshChunk* subMesh,
                        const Matrix3x4* matrices, int* loaded) {
    if (mesh->mMatrixNo != -1) {
        matrices += mesh->mMatrixNo;
        GXLoadPosMtxImm(matrices->m, GX_PNMTX0);
        Matrix3x4 normal;
        PSMTXInvXpose(matrices->m, normal.m);
        normal.fn_8010F668();
        GXLoadNrmMtxImm(normal.m, GX_PNMTX0);
        GXLoadPosMtxImm(normal.m, GX_PNMTX1);
        GXSetCurrentMtx(GX_PNMTX0);
    } else if ((!sShadowAlphaTest && lbl_8087EFB0) || RenderConfig::instance_->mShowMips) {
        for (int i = 0; i < 10; i++) {
            int no = subMesh->mMatrixNo[i];
            if (no == -1) {
                break;
            }
            if (no != loaded[i]) {
                loaded[i] = no;
                GXLoadPosMtxImm(matrices[no].m, i * 3);
            }
        }
    } else {
        for (int i = 0; i < 10; i++) {
            int no = subMesh->mMatrixNo[i];
            if (no == -1) {
                break;
            }
            if (no != loaded[i]) {
                loaded[i] = no;
                const Matrix3x4& matrix = matrices[no];
                GXLoadPosMtxImm(matrix.m, i * 3);
                Matrix3x4 normal;
                PSMTXInvXpose(matrix.m, normal.m);
                normal.fn_8010F668();
                GXLoadNrmMtxImm(normal.m, i * 3);
                GXLoadTexMtxImm(normal.m, i * 3 + GX_TEXMTX0, GX_MTX_3x4);
            }
        }
    }
}

// Loads the texture matrices.
void fn_8009BB9C(const Material* material, const MeshChunk* mesh, const Matrix3x4* matrices) {
    const MaterialChunk* chunk = material->mShader->mChunk;
    int postMtx = GX_PTTEXMTX0;
    for (int i = 0; i < chunk->mTexCoordNum; i++) {
        const MaterialChunk::TexMatrix* texMatrix = chunk->mTexMatrices[i];
        const MaterialChunk::TexCoordGen* gen = chunk->mTexCoordGens[i];
        const Shader* shader = material->mShader;
        const Shader::Slot& slot = shader->mSlots[shader->mSlotNo[i]];
        int index = 0;
        const MaterialTexture* texture = FindTexture(material, slot, index);
        Matrix3x4 matrix;
        GetTextureMatrix(matrix, texture);
        int kind = texMatrix->mKind;
        bool hasMatrices = mesh->mMatrixNo == -1;
        int matrixNo = mesh->mMatrixNo;
        switch (texMatrix->mKind) {
        case 0:
            if (!hasMatrices) {
                GXLoadTexMtxImm(matrix.m, gen->mMatrix, GX_MTX_2x4);
            } else {
                GXLoadTexMtxImm(matrix.m, postMtx, GX_MTX_3x4);
                postMtx += 3;
            }
            break;
        case 1:
        case 2:
        case 3:
        case 4: {
            if (!hasMatrices) {
                if (kind != 4) {
                    Matrix3x4 normal = matrices[matrixNo];
                    normal.fn_8010F668();
                    GXLoadTexMtxImm(normal.m, gen->mMatrix, GX_MTX_3x4);
                } else {
                    GXLoadTexMtxImm(matrices[matrixNo].m, gen->mMatrix, GX_MTX_3x4);
                }
            }
            Matrix3x4 view = RenderManager::instance_->fn_800C0900(texMatrix->mKind, texMatrix->mUnk14[0],
                                                                  texMatrix->mUnk14[1], 0);
            // The calculated coordinates have the translation in the third column.
            std::swap(matrix.m[0][2], matrix.m[0][3]);
            std::swap(matrix.m[1][2], matrix.m[1][3]);
            Matrix3x4 result;
            PSMTXConcat(matrix.m, view.m, result.m);
            GXLoadTexMtxImm(result.m, postMtx, GX_MTX_3x4);
            postMtx += 3;
            break;
        }
        }
    }
}

void fn_8009C508(const Material* material);
void fn_8009C688(const Material* material);
void fn_8009C84C(const Material* material);
void fn_8009DCE0(const Material* material);

// Multiplies matColor by color, and the ambient light by matAmbient into outAmbient. Inline asm: the original reads and
// writes the bytes of the colors through GQR6, the same in both copies (0x8009C05C, 0x8009C2F8). The name is descriptive.
static inline void MultiplyColors(register const Color* matAmbient, register GXColor* matColor,
                                  register GXColor* outAmbient, register const Color* color,
                                  register const Color* ambient) {
    register u32 gqr = 0x00040004;  // bytes, without a scale
    asm {
        mtspr GQR6, gqr
    }
    register float toFloat = 1.0f / 255.0f;
    register float toByte = 255.0f;
    asm {
        psq_l f2, 0(matColor), 0, 6
        psq_l f3, 2(matColor), 0, 6
        ps_muls0 f2, f2, toFloat
        psq_l f4, 0(color), 0, 0
        ps_muls0 f3, f3, toFloat
        psq_l f5, 8(color), 0, 0
        psq_l f6, 0(ambient), 0, 0
        ps_mul f2, f2, f4
        psq_l f8, 0(matAmbient), 0, 0
        ps_mul f3, f3, f5
        psq_l f7, 8(ambient), 0, 0
        psq_l f9, 8(matAmbient), 0, 0
        ps_mul f6, f6, f8
        ps_muls0 f2, f2, toByte
        ps_mul f7, f7, f9
        ps_muls0 f3, f3, toByte
        ps_muls0 f6, f6, toByte
        ps_muls0 f7, f7, toByte
        psq_st f2, 0(matColor), 0, 6
        psq_st f3, 2(matColor), 0, 6
        psq_st f6, 0(outAmbient), 0, 6
        psq_st f7, 2(outAmbient), 0, 6
    }
}

// Colors that depend on the scene and on the model.
static inline void SetSceneColors(const Material* material, const Scene* scene, const Color& color) {
    GXColor matColor = material->GetUnk18();
    GXColor ambColor;
    Color matAmbient(material->GetUnk1C());
    MultiplyColors(&matAmbient, &matColor, &ambColor, &color, &scene->mAmbient);
    GXSetChanMatColor(GX_COLOR0A0, matColor);
    if (material->mMatSrc == 1) {
        GXSetTevKColor(GX_KCOLOR1, matColor);
    } else {
        GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
        GXSetTevKColor(GX_KCOLOR1, white);
    }
    GXSetTevKColor(GX_KCOLOR2, scene->mUnk01C.ToGXColor());
    GXSetChanAmbColor(GX_COLOR0A0, ambColor);
    if (material->mLighting != 0) {
        GraphicsDevice* device = GraphicsDevice::instance_;
        device->fn_8007642C(0, scene->GetLight(0));
    }
}

// Colors that depend on the material alone. An inline function of the original: its locals lie between those of the two
// uses of SetSceneColors on the stack (0x8009C1C4). The name is descriptive.
static inline void SetMaterialColors(const Material* material) {
    const MaterialChunk* chunk = material->mShader->mChunk;
    sMaterial = material;
    GXSetChanMatColor(GX_COLOR1A1, material->mUnk20);
    GXSetChanAmbColor(GX_COLOR1A1, chunk->mAmbColor);
    GXColor konst = material->mShader->mChunk->mUnk054;
    u8 red = material->mReflectivity;
    u8 green = material->mUnk40;
    konst.r = red;
    konst.g = green;
    GXSetTevKColor(GX_KCOLOR0, konst);
    GXSetTevColor(GX_TEVREG0, material->mRegColor[0]);
    GXSetTevColor(GX_TEVREG1, material->mRegColor[1]);
    GXSetTevColor(GX_TEVREG2, material->mRegColor[2]);
}

void fn_8009BF3C(const MeshChunk* mesh, const Material* material, const Scene* scene, const Color& color) {
    if (material == 0) {
        sMaterial = 0;
        return;
    }
    if (material->mState.mFog) {
        RenderManager::instance_->fn_800C06B0(scene->mFog);
    } else {
        RenderManager::instance_->fn_800C08B0();
    }
    if (material == sMaterial && RenderConfig::instance_->mMaterialDelta) {
        fn_8009DCE0(material);
        SetSceneColors(material, scene, color);
        return;
    }
    SetMaterialColors(material);
    SetSceneColors(material, scene, color);
    fn_8009C508(material);
    fn_8009C688(material);
    fn_8009C84C(material);
    GraphicsDevice* device = GraphicsDevice::instance_;
    device->fn_80076A28(material->mState);
    GXSetTevSwapModeTable(GX_TEV_SWAP3, (GXTevColorChan)material->GetChannel().r,
                          (GXTevColorChan)material->GetChannel().g, (GXTevColorChan)material->GetChannel().b,
                          (GXTevColorChan)material->GetChannel().a);
    // The reflection turns the triangles around.
    if (RenderManager::instance_->mKind == 4 && material->mState.mCullBack == 1) {
        device->SetRenderState(STATE_TYPE_6, 2);
    }
    GraphicsDevice::instance_->fn_800761A8();
}

// Sets the color channels and their lights.
void fn_8009C508(const Material* material) {
    const MaterialChunk* chunk = material->mShader->mChunk;
    for (int i = 0; i < chunk->mChannelNum; i++) {
        const MaterialChunk::Channel& channel = chunk->mChannels[i];
        GXAttnFn attenuation = GX_AF_SPOT;
        if (channel.mAttenuation == 0) {
            attenuation = GX_AF_SPEC;
        }
        int lights = GX_LIGHT0;
        bool isLit = false;
        int lighting = material->mLighting;
        if (lighting == -1 || channel.mChannel == GX_ALPHA0 || channel.mChannel == GX_ALPHA1) {
            isLit = channel.mIsLit != 0;
        } else if (lighting == 3) {
            isLit = true;
        } else if (attenuation == GX_AF_SPEC && (lighting & 2)) {
            isLit = true;
        }
        if (RenderConfig::instance_->mForceLightingOff) {
            isLit = false;
        }
        if (isLit) {
            const NearLights& nearLights = fn_8007A41C(lbl_8087EEF8);
            for (int j = 0; j < nearLights.mCount; j++) {
                lights |= 1 << (j + 2);
                GraphicsDevice::instance_->fn_8007642C(j + 2, nearLights.mLights[j]);
            }
        }
        int matSrc;
        int ambSrc;
        if ((channel.mChannel & 1) == 0) {
            matSrc = material->mMatSrc;
            ambSrc = material->mAmbSrc;
        } else {
            matSrc = material->mSpecSrc;
            ambSrc = material->mUnk51;
        }
        GXSetChanCtrl(channel.mChannel, isLit, (GXColorSrc)ambSrc, (GXColorSrc)matSrc,
                      (GXLightID)(attenuation != GX_AF_SPEC ? lights : GX_LIGHT1), (GXDiffuseFn)channel.mDiffuse,
                      attenuation);
    }
}

// Sets the textures.
void fn_8009C688(const Material* material) {
    const Shader* shader = material->mShader;
    int index = 0;
    unsigned int num = shader->mSlots.size();
    for (int i = 0; i < num; i++) {
        const Shader::Slot& slot = shader->mSlots[i];
        const Texture* texture = 0;
        int type = slot.mType;
        switch (type) {
        case 0x14:
            texture = &RenderManager::instance_->fn_800C0A8C();
            break;
        case 0x16:
            texture = &RenderManager::instance_->fn_800C0A98();
            break;
        case 0x15:
            texture = &RenderManager::instance_->mFrameBuffer;
            break;
        default: {
            const MaterialTexture* materialTexture = FindTexture(material, shader->mSlots[i], index);
            if (materialTexture != 0) {
                if (materialTexture->mTexture != 0 && materialTexture->mTexture->IsValid()) {
                    texture = materialTexture->mTexture;
                } else if (shader->mSlots[i].mDefault != 0) {
                    texture = shader->mSlots[i].mDefault->mTexture;
                }
            }
            break;
        }
        }
        if (type == 0xB && RenderConfig::instance_->mDisableLightMap) {
            texture = &DrawHelper::instance_->mGray;
        }
        if (texture == 0) {
            texture = &DrawHelper::instance_->mWhite;
        }
        GraphicsDevice::instance_->fn_800763C0(shader->mSlots[i].mMap, texture);
    }
}

// Sets the matrices of the indirect textures.
void fn_8009C84C(const Material* material) {
    const Shader* shader = material->mShader;
    const MaterialChunk* chunk = shader->mChunk;
    for (int i = 0; i < chunk->mIndMatrixNum; i++) {
        MaterialChunk::IndStage stage = chunk->mIndStages[i];
        const Shader::Slot& slot = material->mShader->mSlots[shader->mSlotNo[stage.mTexture]];
        int index = 0;
        const MaterialTexture* texture = FindTexture(material, slot, index);
        Matrix3x4 matrix;
        GetIndirectMatrix(matrix, texture);
        float indMatrix[2][3];
        indMatrix[0][0] = matrix.m[0][0];
        indMatrix[0][1] = matrix.m[0][1];
        indMatrix[0][2] = matrix.m[0][2];
        indMatrix[1][0] = matrix.m[1][0];
        indMatrix[1][1] = matrix.m[1][1];
        indMatrix[1][2] = matrix.m[1][2];
        // GX takes values from -1 to 1 and an exponent.
        int scale = 0;
        bool isFirst = true;
        bool isScaled;
        do {
            isScaled = false;
            float max = indMatrix[0][0];
            for (int row = 0; row < 2; row++) {
                for (int column = 0; column < 3; column++) {
                    max = std::max(max, indMatrix[row][column]);
                }
            }
            if (max >= 1.0f || max < -1.0f) {
                for (int row = 0; row < 2; row++) {
                    for (int column = 0; column < 3; column++) {
                        indMatrix[row][column] *= 0.5f;
                    }
                }
                isScaled = true;
                if (!isFirst) {
                    scale++;
                }
                isFirst = false;
            }
        } while (isScaled);
        GXSetIndTexMtx((GXIndTexMtxID)(i + GX_ITM_0), indMatrix, scale);
    }
}

// Sets the material for the shadow, a color that gets lighter with the distance.
void fn_8009CC28(const MeshChunk* mesh, const Material* material, const Shader* shader, bool isOpaque,
                        float distance) {
    static float sFadeStart = 0.8f;  // 0x8087D818

    RenderManager::instance_->fn_800C08B0();
    Color color = RenderConfig::instance_->mShadow.mColor;
    int kind = RenderConfig::instance_->mShadow.mUnk04;
    if (RenderManager::instance_->mScene->mUnk234) {
        color = RenderManager::instance_->mScene->mShadow.mColor;
        kind = RenderManager::instance_->mScene->mShadow.mUnk04;
    }
    float end = RenderConfig::instance_->mShadow.mUnk08;
    float start = end * sFadeStart;
    float rate = 0.0f;
    if (distance > start) {
        rate = (distance - start) / (end - start);
    }
    color.r = (1.0f - color.r) * (1.0f - rate);
    color.g = (1.0f - color.g) * (1.0f - rate);
    color.b = (1.0f - color.b) * (1.0f - rate);
    if (kind == 1) {
        color.r = 1.0f - color.r;
        color.g = 1.0f - color.g;
        color.b = 1.0f - color.b;
        color.a = 1.0f;
    }
    GXColor matColor = color.ToGXColor();
    int alphaTest = !isOpaque;
    if (alphaTest) {
        alphaTest = material->IsAlphaTest();
    }
    sShadowAlphaTest = alphaTest != 0;
    GXSetChanMatColor(GX_COLOR0A0, matColor);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GraphicsDevice* device = GraphicsDevice::instance_;
    if (alphaTest) {
        device->SetRenderState(STATE_TYPE_3, 1);
        device->SetRenderState(STATE_TYPE_0, 1);
        device->SetRenderState(STATE_TYPE_1, GX_GREATER);
        device->SetRenderState(STATE_TYPE_2, 0x40);
        device->fn_800761A8();
        const MaterialTexture* texture = material->fn_80080528(3);
        if (texture == 0) {
            texture = material->fn_80080528(0);
        }
        device->fn_800763C0(0, texture->mTexture);
        Matrix3x4 matrix;
        GetTextureMatrix(matrix, texture);
        bool hasMatrices = mesh->mMatrixNo == -1;
        GXSetNumTevStages(1);
        GXSetNumTexGens(1);
        GXSetTevSwapModeTable(GX_TEV_SWAP3, (GXTevColorChan)material->GetChannel().r,
                              (GXTevColorChan)material->GetChannel().g, (GXTevColorChan)material->GetChannel().b,
                              (GXTevColorChan)material->GetChannel().a);
        GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP3);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        if (!hasMatrices) {
            GXLoadTexMtxImm(matrix.m, GX_TEXMTX0, GX_MTX_2x4);
            GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
        } else {
            GXLoadTexMtxImm(matrix.m, GX_PTTEXMTX0, GX_MTX_3x4);
            GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTTEXMTX0);
        }
    } else {
        device->SetRenderState(STATE_TYPE_3, 0);
        device->SetRenderState(STATE_TYPE_0, 0);
        device->fn_800761A8();
        GXSetNumTevStages(1);
        GXSetNumTexGens(0);
        GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
        GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    }
}

// Sets a texture that shows the level of the mipmaps instead of the material.
void fn_8009D1A4(const Material* material) {
    GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    GXSetChanMatColor(GX_COLOR0A0, white);
    GXSetChanMatColor(GX_COLOR1A1, white);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
    GXSetNumTexGens(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);

    static int isLoaded = 0;
    static Texture mip64;
    static Texture mip128;
    static Texture mip256;
    static Texture mip512;
    static Texture mip1024;
    if (!isLoaded) {
        isLoaded = 1;
        mip64.fn_800D594C("common/mip64.texture");
        mip128.fn_800D594C("common/mip128.texture");
        mip256.fn_800D594C("common/mip256.texture");
        mip512.fn_800D594C("common/mip512.texture");
        mip1024.fn_800D594C("common/mip1024.texture");
    }
    int width = 0;
    for (int i = 0; i < material->mShader->mChunk->mTexMapNum; i++) {
        const MaterialTexture* texture = material->GetTexture(i);
        if (texture->mType == 0) {
            if (texture->mTexture->IsValid()) {
                width = GXGetTexObjWidth(&texture->mTexture->mTexObj);
            }
            break;
        }
    }
    Texture* texture;
    if (width > 512) {
        texture = &mip1024;
    } else if (width > 256) {
        texture = &mip512;
    } else if (width > 128) {
        texture = &mip256;
    } else if (width > 64) {
        texture = &mip128;
    } else {
        texture = &mip64;
    }
    int anisotropy = RenderConfig::instance_->mTexAnisotropy;
    int edgeLod = 0;
    if (anisotropy != 0) {
        edgeLod = RenderConfig::instance_->mTexEdgeLod;
    }
    float lodBias = RenderConfig::instance_->mTexLodBias;
    int maxLod = texture->GetNumMipLevels() - 1;
    GXInitTexObjLOD(&texture->mTexObj, GX_LIN_MIP_LIN, GX_LINEAR, 0.0f, maxLod, lodBias, GX_FALSE, edgeLod,
                    (GXAnisotropy)anisotropy);
    GraphicsDevice::instance_->fn_800763C0(0, texture);
}

void ModelDraw::fn_8009D58C(const NodeChunk* node, const NodeChunk::Mesh* nodeMesh, int hasShadow) {
    int materialNo = mMaterialNo->size() != 0 ? (*mMaterialNo)[nodeMesh->mMaterialNo] : nodeMesh->mMaterialNo;
    const MeshChunk* mesh = mChunk->mMeshes[nodeMesh->mMeshNo];
    const Material* material;
    if (materialNo >= 0) {
        if (mMaterialVisible != 0 && !mMaterialVisible[materialNo]) {
            return;
        }
        material = mMaterialSet->mMaterials[materialNo];
    } else {
        material = lbl_8087EFE0->fn_800C607C(materialNo);
    }
    if (material == 0) {
        return;
    }
    if (sDepthPass && !TestFlag(material->mUnk48, 2)) {
        return;
    }
    const IRenderLayer* layer = RenderManager::instance_->GetLayer(RenderManager::instance_->mKind);
    unsigned int pass = material->mPass;
    if (!lbl_8087EFB0 && (pass & layer->GetUnk0C()) != pass) {
        return;
    }

    int flags = 0;
    if (mesh->mMatrixNo == -1) {
        flags |= 1;
    }
    const RenderConfig* config = RenderConfig::instance_;
    if (config->mForceCoverage) {
        flags |= 4;
    } else if ((TestAttribute(ModelBase::ATTRIBUTE_8) && config->mShadow.mEnabled) || config->mSelfShadow) {
        if (hasShadow) {
            if (config->mForceDepth) {
                flags |= 2;
            } else if (config->mForceProject) {
                flags |= 0x10;
            } else if (TestAttribute(ModelBase::ATTRIBUTE_8000) || TestFlag(material->mUnk48, 1)) {
                flags |= 0x10;
            } else {
                flags |= 2;
            }
        }
        if (config->mUnk134) {
            flags &= ~2;
        }
    } else if (TestAttribute(ModelBase::ATTRIBUTE_100) && config->mUnk144) {
        flags |= 4;
    }
    if (config->mCloudsEnabled) {
        // The shadow of the clouds, on characters or on the background.
        bool hasClouds = (TestFlag(mScene->mUnk0C8, 1) && TestAttribute(ModelBase::ATTRIBUTE_100)) ||
                         (TestFlag(mScene->mUnk0C8, 2) && TestAttribute(ModelBase::ATTRIBUTE_8)) ||
                         TestAttribute(ModelBase::ATTRIBUTE_100000);
        hasClouds = hasClouds && !TestAttribute(ModelBase::ATTRIBUTE_200000);
        if (hasClouds) {
            if (mScene->GetUnk074() != 0) {
                flags |= 8;
            }
        }
    }
    if (TestAttribute(ModelBase::ATTRIBUTE_80000)) {
        flags |= 0x20;
        if ((flags & 8) && (flags & 4)) {
            flags &= ~4;
        }
    }
    flags &= layer->GetUnk10();
    if (mIsUnk1C4) {
        flags |= 0x40;
    }

    const VertexArray* arrays = mesh->mType >= 2 ? mesh->mArrays : mModel->fn_8047614C(nodeMesh->mMeshNo);
    int priority = !lbl_8087EFB0 ? material->mSortPriority : 0;
    RenderElement element(flags, material, mesh, mDrawMtx, mScene, mModel->fn_80476170(nodeMesh->mMeshNo), arrays, 0,
                          *mColor, mProjection,
                          mSwapParamPack);
    element.mName = mChunk->mMaterialNames[nodeMesh->mMaterialNo];
    float distance = 0.0f;
    if (lbl_8087EFB0) {
        const LayerShadow* shadow = static_cast<const LayerShadow*>(RenderManager::instance_->mLayers[3]);
        distance = (shadow->GetCamera().GetPosition() - mSphere.mCenter).fn_8000D3A4();
    }
    if (flags & 4) {
        element.mLight = mUnk5C != 0 ? mUnk5C : fn_800C258C(mScene, mSphere);
    }
    if (RenderManager::instance_->HasQueue() &&
        (RenderConfig::instance_->mUnk398 || RenderManager::instance_->mKind == 8)) {
        RenderManager::instance_->AddElement(element);
    } else if (priority > 0) {
        RenderManager::instance_->AddElement(element);
    } else {
        fn_8009DE60(&element, distance);
    }
}

// Sets only the light map.
void fn_8009DCE0(const Material* material) {
    const Shader* shader = material->mShader;
    int index = 0;
    for (int i = 0; i < shader->mSlots.size(); i++) {
        int type = shader->mSlots[i].mType;
        int map = shader->mSlots[i].mMap;
        if (type == 0xB) {
            const MaterialTexture* materialTexture = FindTexture(material, shader->mSlots[i], index);
            const Texture* texture = 0;
            if (materialTexture != 0) {
                if (materialTexture->mTexture != 0 && materialTexture->mTexture->IsValid()) {
                    texture = materialTexture->mTexture;
                } else if (shader->mSlots[i].mDefault != 0) {
                    texture = shader->mSlots[i].mDefault->mTexture;
                }
            }
            if (type == 0xB && RenderConfig::instance_->mDisableLightMap) {
                texture = &DrawHelper::instance_->mGray;
            }
            if (texture == 0) {
                texture = &DrawHelper::instance_->mWhite;
            }
            GraphicsDevice::instance_->fn_800763C0(map, texture);
        }
    }
}

void fn_8009DE60(const RenderElement* element, float distance) {
    int flags = element->mFlags;
    const Material* material = element->mMaterial;
    const Shader* shader = material->mShader;
    const MeshChunk* mesh = element->mMesh;
    const VertexDescriptor* descriptor = element->mDescriptor;
    const VertexArray* arrays = element->mArrays;
    Scene* scene = element->mScene;
    const Matrix3x4* matrices = element->mMatrices;
    RenderManager::instance_->fn_800BDB40(scene);
    if (element->mSwapParamPack.mFunc0 != 0) {
        element->mSwapParamPack.mFunc0(element->mSwapParamPack.mInstance, element->mSwapParamPack.mModel);
    }
    if (lbl_8087EFB0) {
        fn_8009CC28(mesh, material, shader, (flags & 0x40) != 0, distance);
    } else if (RenderConfig::instance_->mShowMips) {
        fn_8009D1A4(material);
    } else {
        fn_8009BF3C(mesh, material, scene, element->mColor);
        if ((flags & 0x20) == 0x20 && (element->mProjection->mUnk00 & 2)) {
            GraphicsDevice* device = GraphicsDevice::instance_;
            device->SetRenderState(STATE_TYPE_0, 1);
            device->SetRenderState(STATE_TYPE_1, GX_GREATER);
            device->SetRenderState(STATE_TYPE_2, 0xC0);
            device->fn_800761A8();
        }
        Unk800C16C0* light = element->mLight;
        if (mesh->mUnk20 != -1) {
            RenderConfig::instance_->mSimpleProject = 0;
        } else {
            RenderConfig::instance_->mSimpleProject = 1;
        }
        GraphicsDevice::instance_->fn_80074EC8(shader->mChunk, flags, light, scene->GetUnk074(), element->mProjection);
        const MaterialChunk* chunk = shader->mChunk;
        int stage = chunk->mStageNum - 1;
        const TEVStageColor& last = chunk->mStages[stage].mColor;
        GXSetTevColorOp((GXTevStageID)stage, (GXTevOp)last.mOp, (GXTevBias)last.mBias,
                        (GXTevScale)material->mBrightness, last.mClamp, (GXTevRegID)last.mReg);
    }

    GraphicsDevice::instance_->fn_80076BE4(descriptor);
    while (arrays->mAttr != GX_VA_NULL) {
        GXSetArray(arrays->mAttr, arrays->mData, arrays->mStride);
        arrays++;
    }
    if (!lbl_8087EFB0 && !RenderConfig::instance_->mShowMips) {
        fn_8009BB9C(material, mesh, matrices);
    }
    int loaded[10];
    for (int i = 0; i < 10; i++) {
        loaded[i] = -1;
    }
    if (sDepthPass) {
        GraphicsDevice* device = GraphicsDevice::instance_;
        device->SetRenderState(STATE_TYPE_11, 0);
        device->SetZMode(1, 2, true);
        device->fn_800761A8();
        for (int i = 0; i < mesh->mSubMeshNum; i++) {
            const SubMeshChunk* subMesh = mesh->mSubMeshes[i];
            fn_8009B9E8(material, mesh, subMesh, matrices, loaded);
            GXCallDisplayList(subMesh->mDisplayList->mData, subMesh->mDisplayList->mSize);
        }
        device->fn_80076A28(material->mState);
        device->fn_800761A8();
    } else {
        for (int i = 0; i < mesh->mSubMeshNum; i++) {
            const SubMeshChunk* subMesh = mesh->mSubMeshes[i];
            fn_8009B9E8(material, mesh, subMesh, matrices, loaded);
            GXCallDisplayList(subMesh->mDisplayList->mData, subMesh->mDisplayList->mSize);
        }
    }
    if (element->mSwapParamPack.mFunc1 != 0) {
        element->mSwapParamPack.mFunc1(element->mSwapParamPack.mInstance, element->mSwapParamPack.mModel);
    }
    sShadowAlphaTest = 0;
}

ModelDraw::ModelDraw(const LH_Model* model, const Matrix3x4* matrix, const Matrix3x4* drawMtx,
                     const Matrix3x4* nodeMtx, const Color* color, const ModelMaterialSet* materialSet,
                     const SimpleArray<int>* materialNo, Sphere sphere, const int* remap, unsigned int attributes,
                     Scene* scene, const ModelProjection* projection, SwapParamPack swapParamPack)
    : mMode(-1), mAttributes(attributes), mModel(model), mMtx(matrix), mDrawMtx(drawMtx), mNodeMtx(nodeMtx),
      mColor(color), mMaterialSet(materialSet), mMaterialNo(materialNo), mUnk28(0), mSphere(sphere), mRemap(remap),
      mNodeVisible(0), mUnk48(0), mMaterialVisible(0), mUnk50(0), mUnk54(0), mIsUnk1C4(0), mUnk5C(0), mScene(scene),
      mSwapParamPack(swapParamPack), mProjection(projection) {
    mChunk = mModel->fn_80475DF8();
    Vector3 scale = GetScale(*mMtx);
    mMaxScale = MAX(scale.x, MAX(scale.y, scale.z));
    if (mSphere.mRadius < 15.0f || TestAttribute(ModelBase::ATTRIBUTE_4)) {
        mUnk28 = 1;
    }
    mLights = fn_8007A36C(lbl_8087EEF8, mSphere.mCenter, mSphere.mRadius, mScene);
}

void ModelDraw::fn_8009E448(const NodeChunk* node) {
    int hasShadow = 1;
    if ((TestAttribute(ModelBase::ATTRIBUTE_8) && RenderConfig::instance_->mShadow.mEnabled) ||
        RenderConfig::instance_->mSelfShadow) {
        // Outside of the frustum of the shadow.
        if (RenderConfig::instance_->mCullShadowShaders && !RenderManager::instance_->mUnk318.mFrustum.fn_8004FF58(mSphere)) {
            hasShadow = 0;
        }
    }
    for (int i = 0; i < mUnk54; i++) {
        const NodeChunk* child = mChunk->mNodes[mUnk50[i]];
        int nodeNo = mRemap != 0 ? mRemap[child->mNodeNo] : child->mNodeNo;
        if (!mNodeVisible[nodeNo]) {
            continue;
        }
        if (mUnk48 && !(child->mName[0] == 'o' && child->mName[1] == 'p' && child->mName[2] == '_')) {
            continue;
        }
        for (int j = 0; j < child->mUnk70; j++) {
            fn_8009D58C(child, &child->mMeshes[j], hasShadow);
        }
    }
}

}  // namespace atn
