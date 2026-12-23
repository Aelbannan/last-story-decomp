#include "MiniMapTask.h"

#include "CharaTask.h"
#include "Config.h"
#include "GameTask.h"
#include "PlayerManager.h"
#include "atn/Csv.h"
#include "atn/DrawHelper.h"
#include "atn/DrawHelper/ComDrawTextureMask.h"
#include "atn/GraphicsDevice.h"
#include "atn/IRenderLayer.h"
#include "atn/Material.h"
#include "atn/MatrixUtil.h"
#include "atn/PostFxManager.h"
#include "atn/RenderManager.h"
#include "atn/StringUtil.h"

#include <macros.h>
#include <math.h>
#include <revolution/GX.h>
#include <string.h>

// Functions and data without a declaration in the shared headers; the names are unknown.
extern "C" {
extern atn::Matrix3x4 lbl_807C7060;  // identity

// Draw a texture, one with a mask, and the same two rotated around the center.
void fn_8005E3E4(atn::DrawHelper* helper, unsigned int color, atn::Texture* texture, float x, float y, float z,
                 float w, float h, float u, float v, float uWidth, float vHeight, int arg12, int arg13);
void fn_8005E7F4(atn::DrawHelper* helper, unsigned int color, atn::Texture* texture, atn::Texture* mask, float x,
                 float y, float z, float w, float h, float u, float v, float uWidth, float vHeight);
void fn_8005EDF0(atn::DrawHelper* helper, unsigned int color, atn::Texture* texture, float x, float y, float z,
                 float w, float h, float angle, float u, float v, float uWidth, float vHeight, int arg13, int arg14);
void fn_8005EE38(atn::DrawHelper* helper, unsigned int color, atn::Texture* texture, atn::Texture* mask, float x,
                 float y, float z, float w, float h, float angle, float u, float v, float uWidth, float vHeight,
                 float maskU, float maskV, float maskWidth, float maskHeight, int arg18);

float fn_80076FF8(atn::GraphicsDevice* device);  // screen width / height, corrected for 4:3 and 16:9
void fn_80071D68(atn::GraphicsDevice* device, const atn::Matrix4x4& matrix);  // sets a perspective projection
void fn_80071D74(atn::GraphicsDevice* device, const atn::Matrix4x4& matrix);  // sets an orthographic projection
void fn_80071E04(atn::GraphicsDevice* device);                                // resets the render states
void fn_800760BC(atn::GraphicsDevice* device, int x, int y, int width, int height);  // sets the scissor box
void fn_800760D0(atn::GraphicsDevice* device);                                       // back to its default
void fn_800BFB70(atn::RenderManager* manager);
void fn_800C0508(atn::RenderManager* manager, int clear);  // copies the frame buffer into a texture
unsigned char* fn_800A96AC(atn::PostFxManager* manager, int width, int height, int format);  // temporary buffer
void fn_80093D98(atn::ModelBase* model, const char* materialName, int visible);
void fn_80093E30(atn::ModelBase* model, unsigned int crc, int visible);
void fn_8007FAF0(atn::Material* material, int blendMode);
}

MiniMapTask* MiniMapTask::fn_804A7EA4(atn::Task* parent, const char* name) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) MiniMapTask(parent, name);
    }
    return 0;
}

MiniMapTask::MiniMapTask(atn::Task* parent, const char* name)
    : atn::Task(parent), mEnable(1), mModel(0xA00001, 0x20), mCameraLength(3000.0f), mDrawAll(0) {
    mTable.VFunc01(name);
    mBaseMask.LoadRequest("common/mmap_base_mask.texture");
    mPointTexture.LoadRequest("common/mmap_circle01.texture");
    mPointMask.LoadRequest("common/mmap_circle01_mask.texture");
    mArrowTexture.LoadRequest("common/mmap_triangle01.texture");
    mArrowMask.LoadRequest("common/mmap_triangle01_mask.texture");
    mPointShine.LoadRequest("common/mmap_shine_circle.texture");
    mArrowShine.LoadRequest("common/mmap_shine_triangle.texture");
    mPlayerTexture.LoadRequest("data/texture/mmap_arrow.texture");
    mModel.LoadRequest("data/model/radar.model", 0);
    mLayout = atn::D2A_Task::SetTask(this, "mmap_arrow.d2a", 0);
    mLayout->SetTaskPause(1);

    atn::MindowsFolder* folder = mFolder.CreateFolder("Minimap");
    folder->AddBool("Enable", &mEnable, 0, 0);
    folder->AddFloat("CamLength", &mCameraLength, 0.0f, 1000000.0f, 1.0f, 0, 0);
    folder->AddBool("DrawAll", &mDrawAll, 0, 0);
}

MiniMapTask::~MiniMapTask() {}

bool MiniMapTask::Query() {
    bool loading = false;
    if (mTable.IsLoading() || mUnk58.IsLoading() || mArrowTexture.IsLoading() || mPointTexture.IsLoading() ||
        mBaseMask.IsLoading() || mArrowMask.IsLoading() || mPointMask.IsLoading() || mArrowShine.IsLoading() ||
        mPointShine.IsLoading() || mPlayerTexture.IsLoading() || !IsChildTaskAllQueried() || mModel.IsLoading()) {
        loading = true;
    }
    if (!loading) {
        mLayout->SetTaskPause(0);
        mLayout->SetLoop(1);
        mLayout->FreezeTask();
        fn_804AA490();
        return true;
    }
    return false;
}

void MiniMapTask::LoopExecute() {
    for (unsigned int i = 0; i < mCharaIcons.size(); i++) {
        int iconNo = mCharaIcons[i].mIconNo;
        mIcons[iconNo].mPosition = mCharaIcons[i].mChara->mPosition;
        if (mCharaIcons[i].mChara->IsUnkD()) {
            mIcons[iconNo].mVisible = 1;
        } else {
            mIcons[iconNo].mVisible = 0;
        }
    }
    mModel.fn_80316E38(lbl_807C7060);
    mModel.fn_8000D430(atn::Model::MotionCallback());
}

// Fades one material of the map.
static void SetMaterialAlpha(atn::ModelBase& model, const char* name, float alpha) {
    atn::Material* material = model.fn_80092954(name);
    if (material != 0) {
        atn::Color color(material->GetUnk18());
        color.a = alpha;
        material->SetUnk18(color.ToGXColor());
        if (alpha < 0.99f) {
            fn_8007FAF0(material, 3);
            model.fn_804A893C(0x10);
        } else {
            fn_8007FAF0(material, 1);
        }
    }
}

void MiniMapTask::Draw() {
    mLayout->SetFlag4();
    if (!mEnable) {
        return;
    }
    if (PlayerManager::instance_ == 0 || PlayerManager::instance_->GetHead() == 0) {
        return;
    }
    atn::Vector3 position = PlayerManager::instance_->GetHead()->mPosition;

    mLowerLayer.mAlpha = mLowerLayer.IsInside(position) ? MAX(0.2f, mLowerLayer.mAlpha - 0.05f)
                                                        : MIN(1.0f, mLowerLayer.mAlpha + 0.05f);
    mModel.mAttributes &= ~0x10;
    SetMaterialAlpha(mModel, "m_house_alpha", mLowerLayer.mAlpha);
    SetMaterialAlpha(mModel, "m_line_alpha", mLowerLayer.mAlpha);
    SetMaterialAlpha(mModel, "m_road_alpha", mLowerLayer.mAlpha);

    if (GetDrawAll()) {
        fn_804A9EB4();
        return;
    }

    const atn::Vector3 center(mParam.mX + 0.5f * mParam.mWidth, mParam.mY + 0.5f * mParam.mHeight, 0.0f);
    float radius = mParam.mUnk18 * (mParam.mWidth / 128.0f);
    float arrowSize = mParam.mArrowSize;
    float pointSize = mParam.mPointSize;
    float arrowShineSize = mParam.mArrowShineSize;
    float pointShineSize = mParam.mPointShineSize;

    for (unsigned int i = 0; i < mOffAreas.size(); i++) {
        if (position.x > mOffAreas[i].x && position.x < mOffAreas[i].x + mOffAreas[i].z &&
            position.z > mOffAreas[i].y && position.z < mOffAreas[i].y + mOffAreas[i].w) {
            return;
        }
    }

    position.y = 0.0f;
    float angle = 0.0f;
    switch (Config::instance_->mUnk5A8) {
    case 1:
        angle = PlayerManager::instance_->GetHead()->mRotation.y - M_PI;
        break;
    case 2: {
        const atn::RenderManager* render = atn::RenderManager::instance_;
        angle = -atn::fn_80011034((render->mCamera.GetTarget() - render->mCamera.GetPosition()).GetNormalize()).y - M_PI;
        break;
    }
    }
    atn::Matrix3x4 matrix = atn::RotMatrix('y', angle);
    atn::Vector3 front(0.0f, 0.0f, -1.0f);
    front.fn_80011410(matrix);
    atn::Vector3 rotation(front.x, 0.0f, -front.z);
    atn::DirectionToRotation(rotation);

    fn_8005EE38(atn::DrawHelper::instance_, 0xFF395A83, &atn::DrawHelper::instance_->mUnk10, &mPlayerTexture,
                mParam.mX + 0.5f * mParam.mWidth, mParam.mY + 0.5f * mParam.mHeight, 10.0f, 12.0f, 12.0f,
                -(PlayerManager::instance_->GetHead()->mRotation.y - M_PI), 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f,
                1.0f, 0);

    for (unsigned int i = 0; i < ICON_MAX; i++) {
        if (mIcons[i].mVisible == 1 &&
            (mIcons[i].mGlobalFlag == -1 || GameTask::instance_->GetGlobalFlag(mIcons[i].mGlobalFlag))) {
            atn::Vector3 icon(mIcons[i].mPosition.x, 0.0f, mIcons[i].mPosition.z);
            atn::Vector3 distance = icon - position;
            distance.fn_8000D3A4();  // the original does not use the length
            atn::Vector3 point = distance / mParam.mRange * radius;
            point.fn_80011410(matrix);
            bool inside = false;
            if (point.x > 0.5f * -mParam.mWidth + 3.0f && point.x < 0.5f * mParam.mWidth - 3.0f &&
                point.z > 0.5f * -mParam.mHeight + 3.0f && point.z < 0.5f * mParam.mHeight - 3.0f) {
                inside = true;
            }
            if (!inside) {
                if (!mIcons[i].mShowOutside) {
                    continue;
                }
                point.x = MAX(0.5f * -mParam.mWidth + 3.0f, MIN(0.5f * mParam.mWidth - 3.0f, point.x));
                point.z = MAX(0.5f * -mParam.mHeight + 3.0f, MIN(0.5f * mParam.mHeight - 3.0f, point.z));
                atn::Vector3 edge = distance.GetNormalize() * radius;
                edge.fn_80011410(matrix);
                atn::Vector3 arrow(edge.x, 0.0f, -edge.z);
                atn::DirectionToRotation(arrow);
                float arrowAngle = arrow.y;
                fn_8005EDF0(atn::DrawHelper::instance_, mParam.mArrowColor.ToArgb(), &mArrowShine, center.x + point.x,
                            center.y + point.z, 10.0f, arrowShineSize * mIcons[i].mScale,
                            arrowShineSize * mIcons[i].mScale, arrowAngle, 0.0f, 0.0f, 1.0f, 1.0f, 1, 1);
                fn_8005EE38(atn::DrawHelper::instance_, mIcons[i].mColor.ToArgb(), &mArrowTexture, &mArrowMask,
                            center.x + point.x, center.y + point.z, 10.0f, arrowSize * mIcons[i].mScale,
                            arrowSize * mIcons[i].mScale, arrowAngle, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0);
            } else {
                fn_8005E3E4(atn::DrawHelper::instance_, mParam.mPointColor.ToArgb(), &mPointShine,
                            center.x + point.x - 0.5f * pointShineSize * mIcons[i].mScale,
                            center.y + point.z - 0.5f * pointShineSize * mIcons[i].mScale, 10.0f,
                            pointShineSize * mIcons[i].mScale, pointShineSize * mIcons[i].mScale, 0.0f, 0.0f, 1.0f,
                            1.0f, 1, 1);
                fn_8005E7F4(atn::DrawHelper::instance_, mIcons[i].mColor.ToArgb(), &mPointTexture, &mPointMask,
                            center.x + point.x - 0.5f * pointSize * mIcons[i].mScale,
                            center.y + point.z - 0.5f * pointSize * mIcons[i].mScale, 10.0f,
                            pointSize * mIcons[i].mScale, pointSize * mIcons[i].mScale, 0.0f, 0.0f, 1.0f, 1.0f);
            }
        }
    }

    mCamera.SetProjection(atn::Camera::CAM_PROJECTION_1);
    mCamera.SetPosition(position.x, 100.0f, position.z);
    mCamera.SetTarget(position.x, 0.0f, position.z);
    mCamera.SetUpVector(0.0f, 0.0f, -1.0f);
    float size = mParam.mRange * atn::GraphicsDevice::instance_->mHeight / radius * (mParam.mHeight / 256.0f);
    float aspect = (float)atn::GraphicsDevice::instance_->mWidth / atn::GraphicsDevice::instance_->mHeight;
    mCamera.SetTop(0.5f * size);
    mCamera.SetBottom(0.5f * -size);
    mCamera.SetLeft(0.5f * -size * aspect);
    mCamera.SetRight(0.5f * size * aspect);
    mCamera.CalcMatrix();

    atn::RenderManager::instance_->AddRender(this, 2, 0.0f);
    atn::RenderManager::instance_->AddRender(this, 0x10, 0.0f);
}

void MiniMapTask::fn_804A9EB4() {
    float scale = 52.0f / mParam.mRange;
    float aspect = fn_80076FF8(atn::GraphicsDevice::instance_);
    int width = atn::GraphicsDevice::instance_->mWidth;
    int height = atn::GraphicsDevice::instance_->mHeight;
    aspect = 1.0f / (aspect / ((float)width / height));
    PlayerTask* player = PlayerManager::instance_->GetHead();

    atn::Vector3 position = player->mPosition;
    float rotation = player->mRotation.y - M_PI;
    position.x = (position.x + -50.0f) * aspect * scale;
    position.y = 0.0f * scale;
    position.z = (position.z + 70.0f) * scale;
    position.x = 0.5f * width + position.x;
    position.z = 0.5f * height + position.z;
    mLayout->ClearFlag4();
    atn::D2ARect rect;
    rect.mField00 = position.x;
    rect.mField04 = position.z;
    rect.mField08 = 1.0f;
    rect.mField0C = 1.0f;
    rect.mField10 = 10.0f;
    mLayout->fn_801F4728("basePos", rect);
    mLayout->GetVars().SetVariableFloat("rot01", atn::RadToDeg(-rotation));
    mLayout->GetVars().SetVariableFloat("rot02", atn::RadToDeg(-rotation));
    mLayout->GetVars().SetVariableFloat("rot03", atn::RadToDeg(-rotation));

    for (unsigned int i = 0; i < ICON_MAX; i++) {
        const Icon& icon = mIcons[i];
        if (icon.mVisible == 1 &&
            (icon.mGlobalFlag == -1 || GameTask::instance_->GetGlobalFlag(icon.mGlobalFlag))) {
            atn::Vector3 point;
            point.x = (icon.mPosition.x + -50.0f) * aspect * scale;
            point.y = 0.0f * scale;
            point.z = (icon.mPosition.z + 70.0f) * scale;
            point.x = 0.5f * atn::GraphicsDevice::instance_->mWidth + point.x;
            point.z = 0.5f * atn::GraphicsDevice::instance_->mHeight + point.z;
            fn_8005E3E4(atn::DrawHelper::instance_, mParam.mPointColor.ToArgb(), &mPointShine,
                        point.x - 0.5f * mParam.mPointShineSize * icon.mScale,
                        point.z - 0.5f * mParam.mPointShineSize * icon.mScale, 10.0f,
                        mParam.mPointShineSize * icon.mScale, mParam.mPointShineSize * icon.mScale, 0.0f,
                        0.0f, 1.0f, 1.0f, 1, 1);
            fn_8005E7F4(atn::DrawHelper::instance_, icon.mColor.ToArgb(), &mPointTexture, &mPointMask,
                        point.x - 0.5f * mParam.mPointSize * icon.mScale,
                        point.z - 0.5f * mParam.mPointSize * icon.mScale, 10.0f,
                        mParam.mPointSize * icon.mScale, mParam.mPointSize * icon.mScale, 0.0f, 0.0f, 1.0f,
                        1.0f);
        }
    }

    atn::RenderManager::instance_->AddRender(this, 2, 0.0f);
    atn::RenderManager::instance_->AddRender(this, 0x10, 0.0f);
}

void MiniMapTask::fn_804AA490() {
    atn::Csv csv(mTable.GetBuffer(), mTable.GetSize());
    do {
        const char* cell = csv.GetNextCell();
        if (strcmp(cell, "LOCATION") == 0) {
            csv.GetNextCell();
            float x = atn::atof(csv.GetNextCell());
            float y = atn::atof(csv.GetNextCell());
            float z = atn::atof(csv.GetNextCell());
            float r = atn::atof(csv.GetNextCell());
            float g = atn::atof(csv.GetNextCell());
            float b = atn::atof(csv.GetNextCell());
            float a = atn::atof(csv.GetNextCell());
            int iconNo = fn_804AABA8(atn::Vector3(x, y, z), atn::Color(r, g, b, a), 1.0f);
            mIcons[iconNo].mShowOutside = 0;
            cell = csv.GetNextCell();
            if (strcmp(cell, "") != 0) {
                mIcons[iconNo].mGlobalFlag = atn::atoi(cell);
            }
        } else if (strcmp(cell, "RADAR") == 0) {
            mParam.mRange = atn::atof(csv.GetNextCell());
            mParam.mX = atn::atof(csv.GetNextCell());
            mParam.mY = atn::atof(csv.GetNextCell());
            mParam.mWidth = atn::atof(csv.GetNextCell());
            mParam.mHeight = atn::atof(csv.GetNextCell());
            float r = atn::atof(csv.GetNextCell());
            float g = atn::atof(csv.GetNextCell());
            float b = atn::atof(csv.GetNextCell());
            float a = atn::atof(csv.GetNextCell());
            mParam.mColor = atn::Color(r, g, b, a);
            mParam.mUnk10 = atn::atof(csv.GetNextCell());
            mParam.mUnk14 = atn::atof(csv.GetNextCell());
            mParam.mUnk18 = atn::atof(csv.GetNextCell());
            mParam.mUnk1C = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "POINT") == 0) {
            mParam.mPointSize = atn::atof(csv.GetNextCell());
            mParam.mPointShineSize = atn::atof(csv.GetNextCell());
            float r = atn::atof(csv.GetNextCell());
            float g = atn::atof(csv.GetNextCell());
            float b = atn::atof(csv.GetNextCell());
            float a = atn::atof(csv.GetNextCell());
            mParam.mPointColor = atn::Color(r, g, b, a);
        } else if (strcmp(cell, "ARROW") == 0) {
            mParam.mArrowSize = atn::atof(csv.GetNextCell());
            mParam.mArrowShineSize = atn::atof(csv.GetNextCell());
            float r = atn::atof(csv.GetNextCell());
            float g = atn::atof(csv.GetNextCell());
            float b = atn::atof(csv.GetNextCell());
            float a = atn::atof(csv.GetNextCell());
            mParam.mArrowColor = atn::Color(r, g, b, a);
        } else if (strcmp(cell, "OFF_AREA") == 0) {
            atn::Vector4 area;
            area.x = atn::atof(csv.GetNextCell());
            area.y = atn::atof(csv.GetNextCell());
            area.z = atn::atof(csv.GetNextCell());
            area.w = atn::atof(csv.GetNextCell());
            mOffAreas.push_back(area);
        } else if (strcmp(cell, "LOWER_LAYER") == 0) {
            mLowerLayer.mX = atn::atof(csv.GetNextCell());
            mLowerLayer.mZ = atn::atof(csv.GetNextCell());
            mLowerLayer.mWidth = atn::atof(csv.GetNextCell());
            mLowerLayer.mDepth = atn::atof(csv.GetNextCell());
            mLowerLayer.mTop = atn::atof(csv.GetNextCell());
            mLowerLayer.mAlpha = 1.0f;
        }
    } while (csv.NextLine());
}

int MiniMapTask::fn_804AABA8(atn::Vector3 position, atn::Color color, float scale) {
    int iconNo = -1;
    for (int i = 0; i < ICON_MAX; i++) {
        if (mIcons[i].mVisible == -1) {
            iconNo = i;
            break;
        }
    }
    if (iconNo != -1) {
        mIcons[iconNo] = Icon(position, color, scale);
    }
    return iconNo;
}

void MiniMapTask::fn_804AAD54(int iconNo) {
    mIcons[iconNo].mVisible = -1;
}

void MiniMapTask::fn_804AAD68(CharaTask* chara, const atn::Color& color) {
    if (chara == 0) {
        return;
    }
    for (unsigned int i = 0; i < mCharaIcons.size(); i++) {
        if (mCharaIcons[i].mChara == chara) {
            return;
        }
    }
    int iconNo = fn_804AABA8(chara->mPosition, color, 0.5f);
    if (iconNo != -1 && !mCharaIcons.full()) {
        mCharaIcons.push_back(CharaIcon(chara, iconNo));
        mIcons[iconNo].mShowOutside = 0;
    }
}

void MiniMapTask::fn_804AAFCC(CharaTask* chara) {
    for (CharaIcon* it = mCharaIcons.begin(); it != mCharaIcons.end(); ++it) {
        if (it->mChara == chara) {
            mIcons[it->mIconNo].mVisible = -1;
            mCharaIcons.erase(it);
            return;
        }
    }
}

void MiniMapTask::VFunc04(atn::RenderManager* pParam) {
    atn::Camera camera(pParam->GetCamera());
    pParam->SetCamera(mCamera);
    mModel.VFunc04(pParam);
    pParam->SetCamera(camera);
}

// Draws the map in the middle of the frame buffer, copies it and draws it again through the mask.
void MiniMapTask::Render(atn::RenderManager* pParam) {
    if (GetDrawAll()) {
        fn_804ABF84(pParam);
        return;
    }

    atn::Camera camera(pParam->GetCamera());
    pParam->SetCamera(mCamera);
    fn_80071D74(atn::GraphicsDevice::GetInstance(), mCamera.GetProjectionMtx());
    int width = atn::GraphicsDevice::GetInstance()->GetWidth();
    int height = atn::GraphicsDevice::GetInstance()->GetHeight();
    atn::IRenderLayer* layer = atn::RenderManager::GetInstance()->GetLayer(0x10);
    int flags = layer->GetUnk0C();
    fn_800C0508(pParam, 1);
    fn_800760BC(atn::GraphicsDevice::GetInstance(), (width - 0x100) / 2, (height - 0x100) / 2, 0x100, 0x100);
    layer->SetUnk0C(flags & ~2);
    mModel.Render(pParam);
    if (mModel.IsUnk004_10()) {
        layer->SetUnk0C(flags & ~1);
        mModel.Render(pParam);
    }
    atn::GraphicsDevice::GetInstance()->fn_80075DEC();
    fn_800760D0(atn::GraphicsDevice::GetInstance());

    atn::PostFxManager::GetInstance()->fn_804ABF14();
    unsigned char* buffer = fn_800A96AC(atn::PostFxManager::GetInstance(), 0x100, 0x100, GX_TF_RGB565);
    GXTexObj texObj;
    GXInitTexObj(&texObj, buffer, 0x100, 0x100, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXSetTexCopySrc((u16)(width - 0x100) / 2, (u16)(height - 0x100) / 2, 0x100, 0x100);
    GXSetTexCopyDst(0x100, 0x100, GX_TF_RGB565, GX_FALSE);
    GXCopyTex(buffer, GX_FALSE);
    GXPixModeSync();

    fn_80071E04(atn::GraphicsDevice::GetInstance());
    atn::GraphicsDevice::GetInstance()->fn_804ABF28(0);
    GXSetNumTexGens(1);
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_COPY);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    atn::GraphicsDevice::GetInstance()->fn_800763FC(pParam->fn_804ABF44().fn_804ABF40(), 0);
    fn_800BFB70(pParam);

    atn::DrawHelper::TextureVertex vertices[4];
    float min = 0.0f;
    float max = 1.0f;
    vertices[0].Set(atn::Vector3(mParam.mX, mParam.mY, 0.0f), 0xFFFFFFFF, atn::Vector4(min, min, 0.0f, 0.0f));
    vertices[1].Set(atn::Vector3(mParam.mX + mParam.mWidth, mParam.mY, 0.0f), 0xFFFFFFFF,
                    atn::Vector4(max, min, 1.0f, 0.0f));
    vertices[2].Set(atn::Vector3(mParam.mX + mParam.mWidth, mParam.mY + mParam.mHeight, 0.0f), 0xFFFFFFFF,
                    atn::Vector4(max, max, 1.0f, 1.0f));
    vertices[3].Set(atn::Vector3(mParam.mX, mParam.mY + mParam.mHeight, 0.0f), 0xFFFFFFFF,
                    atn::Vector4(min, max, 0.0f, 1.0f));
    atn::GraphicsDevice::GetInstance()->fn_804ABF28(1);
    atn::DrawHelper::ComDrawTextureMask command;
    command.mCount = 1;
    command.mVertices = vertices;
    command.mTexture = &texObj;
    command.mMask = mBaseMask.fn_804ABF40();
    command.mUnk14 = 0;
    command.mUnk18 = 0;
    command.Render(pParam);

    atn::PostFxManager::GetInstance()->fn_804ABF14();
    fn_80071E04(atn::GraphicsDevice::GetInstance());
    layer->SetUnk0C(flags);
    pParam->SetCamera(camera);
    fn_80071D68(atn::GraphicsDevice::GetInstance(), camera.GetProjectionMtx());
}

void MiniMapTask::fn_804ABF84(atn::RenderManager* manager) {
    atn::Camera oldCamera(manager->GetCamera());
    atn::Camera camera(mCamera);
    float size = mParam.mRange * atn::GraphicsDevice::GetInstance()->fn_803D71CC() / 52.0f;
    float aspect = fn_80076FF8(atn::GraphicsDevice::GetInstance());
    camera.SetTop(0.5f * size);
    camera.SetBottom(0.5f * -size);
    camera.SetLeft(0.5f * -size * aspect);
    camera.SetRight(0.5f * size * aspect);
    camera.SetProjection(atn::Camera::CAM_PROJECTION_1);
    camera.SetPosition(50.0f, 100.0f, -70.0f);
    camera.SetTarget(50.0f, 0.0f, -70.0f);
    camera.SetUpVector(0.0f, 0.0f, -1.0f);
    camera.CalcMatrix();
    manager->SetCamera(camera);
    fn_80071D74(atn::GraphicsDevice::GetInstance(), camera.GetProjectionMtx());
    // The original does not use the results.
    atn::GraphicsDevice::GetInstance()->GetWidth();
    atn::GraphicsDevice::GetInstance()->GetHeight();

    atn::IRenderLayer* layer = atn::RenderManager::GetInstance()->GetLayer(0x10);
    int flags = layer->GetUnk0C();
    layer->SetUnk0C(flags & ~1);
    mModel.fn_804A893C(0x10);
    for (unsigned int i = 0; i < mModel.GetMaterialSet().mMaterials.size(); i++) {
        atn::Material* material = mModel.GetMaterialSet().mMaterials[i];
        atn::Color color(material->GetUnk18());
        color.a *= 0.6f;
        material->SetUnk18(color.ToGXColor());
        fn_8007FAF0(material, 5);
    }
    fn_80093D98(&mModel, "m_house_alpha", 0);
    fn_80093D98(&mModel, "m_line_alpha", 0);
    fn_80093D98(&mModel, "m_road_alpha", 0);
    atn::GraphicsDevice::GetInstance()->SetRenderState(atn::STATE_TYPE_11, 0);
    mModel.Render(manager);
    atn::GraphicsDevice::GetInstance()->SetRenderState(atn::STATE_TYPE_11, 3);
    mModel.Render(manager);

    for (unsigned int i = 0; i < mModel.GetMaterialSet().mMaterials.size(); i++) {
        fn_80093E30(&mModel, mModel.GetMaterialSet().mMaterials[i]->GetCrc(), 0);
    }
    fn_80093D98(&mModel, "m_house_alpha", 1);
    fn_80093D98(&mModel, "m_line_alpha", 1);
    fn_80093D98(&mModel, "m_road_alpha", 1);
    mModel.Render(manager);

    for (unsigned int i = 0; i < mModel.GetMaterialSet().mMaterials.size(); i++) {
        atn::Material* material = mModel.GetMaterialSet().mMaterials[i];
        atn::Color color(material->GetUnk18());
        color.a = 1.0f;
        material->SetUnk18(color.ToGXColor());
        fn_8007FAF0(material, 1);
        fn_80093E30(&mModel, material->GetCrc(), 1);
    }
    atn::GraphicsDevice::GetInstance()->fn_80075DEC();
    fn_800760D0(atn::GraphicsDevice::GetInstance());
    layer->SetUnk0C(flags);
    manager->SetCamera(oldCamera);
    fn_80071D68(atn::GraphicsDevice::GetInstance(), oldCamera.GetProjectionMtx());
}

int MiniMapTask::VFunc01() {
    return mModel.VFunc01();
}

void MiniMapTask::VFunc05() {
    mModel.VFunc05();
}
