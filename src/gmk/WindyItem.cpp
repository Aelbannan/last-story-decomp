#include "gmk/WindyItem.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "GameTask.h"
#include "GameUI.h"
#include "GimmickManager.h"
#include "Inventory.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "PopupTask.h"
#include "Random.h"
#include "atn/ColliBase.h"
#include "atn/ColliUtil.h"
#include "atn/Csv.h"
#include "atn/D2A_Task.h"
#include "atn/DrawHelper.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderManager.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "db/Item.h"
#include "db/MapTable.h"
#include "db/RandomItemTable.h"
#include "db/TreasureTable.h"
#include "gmk/Leaf.h"

// Functions that are not decompiled yet, called through their current symbols.
extern "C" {
GimmickCommon* fn_803EEE10(GimmickManager* manager, int id, int no);           // finds a gimmick
PopupTask::Unk94* fn_8054E52C(PopupTask* task, CharaTask* chara);              // the popup with an animation, stops it
void fn_8054E100(PopupTask* task, const PopupTask::Unk50& param);
int fn_80450B60(int itemId);
}

namespace gmk {

static const char* const SE_NAMES[] = {"SE_UICOM_011", "SE_UICOM_008", "SE_TWGIM_022", 0};

static inline float GetDistance(const atn::Vector3& a, const atn::Vector3& b) { return (a - b).fn_8000D3A4(); }

// Is there nothing between the point and the sphere?
static inline bool IsVisible(const atn::Vector3& start, const atn::Vector3& end, float radius) {
    atn::ColliSegment line;
    line.mStart = start;
    line.mEnd = end;
    float length = GetDistance(line.mEnd, line.mStart);
    if (!(atn::fn_80011220(length) < FLT_EPSILON)) {
        line.mEnd -= line.mStart;
        line.mEnd.fn_800F7FF0();
        line.mEnd *= length - radius;
        line.mEnd += line.mStart;
    }
    return lbl_8087EE98->fn_8004ECC0(0, line.mStart, line.mEnd, 0x80000010, 0, 0) == 0;
}

// Does the camera show what the player looks at?
static inline bool CanCatch(const GameCamera& camera) {
    return camera.mMode == 1 || camera.mMode == 3 || camera.mMode == 4;
}

// Sphere around the first player, or around the camera if there is none.
static inline atn::Sphere GetPlayerSphere() {
    atn::Sphere sphere;
    PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
    if (player != 0) {
        sphere.mCenter = player->mUnk614;
        sphere.mRadius = player->mUnk620;
    } else {
        sphere.mCenter = atn::RenderManager::instance_->mCamera.GetPosition();
        sphere.mRadius = 5.0f;
    }
    return sphere;
}

static inline atn::Vector3 GetNearestPoint(const atn::Vector3& start, const atn::Vector3& end, const atn::Vector3& point) {
    atn::Vector3 direction = end - start;
    float squareLength = direction.GetSquareLength();
    if (atn::fn_80011220(squareLength) < FLT_EPSILON) {
        return start;
    }
    float rate = -direction.fn_801A03E8(start - point) / squareLength;
    rate = MIN(MAX(rate, 0.0f), 1.0f);
    return start + direction * rate;
}

WindyItem* WindyItem::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) WindyItem(parent, id, no);
    }
    return 0;
}

WindyItem::WindyItem(atn::Task* parent, int id, int no)
    : GimmickCommon(parent, id, no),
      mUnkEC8(0),
      mUnkECC(5),
      mUnkED0(2),
      mUnkED4(-1),
      mUnkED8(0),
      mUnkEDC(300),
      mUnkEE0(90),
      mUnkEE4(0),
      mUnkEE8(5),
      mUnkEEC(0),
      mUnkEF0(1500),
      mUnkEF4(10.0f),
      mUnkEF8(0),
      mUnkEFC(0),
      mUnkF00(300),
      mUnkF04(10),
      mUnkF08(0) {
    mState = 0;
    for (int i = 0; i < 8; i++) {
        mUnk288[i].mUnk90.fn_8044D9BC(this);
    }
}

WindyItem::~WindyItem() {}

inline void WindyItem::WindBox::Update() {
    mDirection.Set(0.0f, 0.0f, 1.0f);
    mDirection.fn_80011410(atn::RotMatrix('y', mRotation));
    mBound.mHalfSize.Set(mWidth * 0.5f, mHeight * 0.5f, mDepth * 0.5f);
    mBound.mMatrix.SetIdentity();
    mBound.mMatrix.fn_80149624(mRotation);
    mBound.mMatrix.SetTranslation(mPosition + mDirection * mDepth * 0.5f + atn::Vector3(0.0f, mHeight * 0.5f, 0.0f));
}

inline void WindyItem::ResetTimer() {
    mUnkEEC = 0;
    mUnkEFC = mUnkF00;
    if (mUnkF04 > 0) {
        mUnkEFC += rand() % mUnkF04;
    }
}

inline void WindyItem::ClearUnit(Unk288& unit) {
    if (unit.mUnk00 != 0) {
        unit.mUnk00 = 0;
        if (atn::EffectManager::instance_ != 0 && atn::EffectManager::instance_->GroupCheck(&unit, 0)) {
            atn::EffectManager::instance_->GroupClear(&unit, 0, 0);
        }
        mUnkEC8--;
    }
}

bool WindyItem::Query() {
    return CheckCommonState() == 0;
}

void WindyItem::Slot8() {
    mState = 1;
    ResetTimer();
    mUnkEFC = mUnkF00 / 2 + rand() % (mUnkF00 / 2 + 1);
    for (unsigned int i = 0; i < mUnkF4.size(); i++) {
        mUnkF4[i].Update();
    }
}

void WindyItem::LoopExecute() {
    if (mState == 0) {
        if (mUnkEC8 > 0) {
            for (int i = 0; i < 8; i++) {
                Unk288& unit = mUnk288[i];
                ClearUnit(unit);
            }
        }
        if (mUnkEEC > 0) {
            ResetTimer();
        }
        return;
    }
    mUnkEF8 = 0;
    atn::Sphere playerSphere = GetPlayerSphere();
    for (unsigned int i = 0; i < mUnkF4.size(); i++) {
        WindBox& box = mUnkF4[i];
        if (atn::fn_80051CD8(playerSphere, box.mBound)) {
            mUnkEF8 = &box;
            break;
        }
    }
    if (mUnkEF8 == 0 && mUnkEC8 <= 0) {
        return;
    }
    if (mUnkEFC > 0) {
        mUnkEFC--;
        if (mUnkEFC <= 0) {
            mUnkEEC = mUnkEF0;
            mUnkEE4 = 0;
            mUnkED8 = 1;
        }
    }
    if (mUnkEEC > 0) {
        if (mUnkED8 > 0) {
            mUnkED8--;
            if (mUnkED8 <= 0) {
                fn_804392C0();
            }
        }
        mUnkEEC--;
        if (mUnkEEC <= 0 || mUnkEE4 >= mUnkEE8) {
            ResetTimer();
        }
    }
    for (int i = 0; i < 8; i++) {
        fn_8043A08C(&mUnk288[i]);
    }
    PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
    GameTask* game = GameTask::instance_;
    if (game != 0 && player != 0 && CanCatch(game->mCamera)) {
        float range = 600.0f;
        if (mUnkEF8 != 0 && mUnkEF8->mDirection.fn_801A03E8(player->fn_8014052C()) < 0.0f) {
            range = 200.0f;
        }
        for (int i = 0; i < 8; i++) {
            Unk288& unit = mUnk288[i];
            if (unit.mUnk00 != 2) {
                continue;
            }
            atn::ColliSegment line;
            line.mStart = game->mCamera.mCamera.GetPosition();
            line.mEnd = game->mCamera.mCamera.GetTarget();
            line.mEnd -= line.mStart;
            line.mEnd.fn_800F7FF0();
            line.mEnd *= range;
            line.mEnd += line.mStart;
            atn::Sphere target;
            target.mCenter = unit.mPath.GetPosition(unit.mUnk84);
            target.mRadius = mUnkEF4;
            atn::Sphere sphere = target;
            float distance = GetDistance(sphere.mCenter, game->mCamera.mCamera.GetPosition());
            atn::Vector3 corner0(-target.mRadius, -target.mRadius, 0.0f);
            atn::Vector3 corner1(target.mRadius, target.mRadius, 0.0f);
            atn::Matrix3x4 matrix = atn::GetRotationMatrix(game->mCamera.mCamera.mInverseViewMtx);
            corner0.fn_80011410(matrix);
            corner1.fn_80011410(matrix);
            atn::Vector3 screen0 = target.mCenter + corner0;
            screen0 = atn::RenderManager::instance_->GetScreenPosition(screen0);
            atn::Vector3 screen1 = target.mCenter + corner1;
            screen1 = atn::RenderManager::instance_->GetScreenPosition(screen1);
            atn::Vector2 center(0.5f * (screen0.x + screen1.x), 0.5f * (screen0.y + screen1.y));
            atn::Vector2 size(0.5f * atn::fn_80011220(screen0.x - screen1.x), 0.5f * atn::fn_80011220(screen0.y - screen1.y));
            size.x += 12.0f;
            size.y += 12.0f;
            if (mUnkEEC <= 0) {
                continue;
            }
            if (mUnkED0 == 2 && atn::fn_80051B70(line, sphere) && IsVisible(line.mStart, sphere.mCenter, sphere.mRadius)) {
                mUnkED0 = 0;
                mUnkED4 = i;
                player->mModel.SetMotion(3, 100, 0.0f, 0, 0, 0.1f, 1);
                player->mModel.SetMotionSpeed(3, 1.5f);
            }
            if (distance < 600.0f && IsVisible(line.mStart, sphere.mCenter, sphere.mRadius)) {
                atn::Vector3 screen(center.x, center.y, screen0.z);
                GameUI::instance_->fn_803E3050(target.mCenter, screen, size, distance);
            }
        }
    }
    if (mUnkED0 == 2) {
        return;
    }
    atn::Model& model = player->mModel;
    if (mUnkED0 == 0) {
        if (model.GetMotionFrame(3) >= 12.0f || model.GetMotionNo(3) != 100) {
            mUnkED0 = 1;
            mUnkEE4++;
            Unk288& unit = mUnk288[mUnkED4];
            if (lbl_8087F8A8 != 0) {
                PopupTask::Unk50 param;
                param.mUnk10 = 9;
                param.mUnk94 = fn_8054E52C(lbl_8087F8A8, player);
                if (mUnkEE4 >= 5) {
                    param.mUnk84 = 100;
                }
                param.mUnk04 = param.mUnk94->mUnk04->GetLastFrame();
                param.mUnk60 = unit.mPath.GetPosition(unit.mUnk84);
                param.mUnk84 = mUnkEE4;
                fn_8054E100(lbl_8087F8A8, param);
            }
            const WindyItemTable* table = fn_8021D990(GameTask::instance_->mSceneNo);
            char name[16];
            memset(name, 0, sizeof(name));
            int treasure;
            int itemId;
            int num;
            if (table != 0 && fn_8021D9D4(table, &treasure, name, mUnkEE4 - 1) && treasure > 0 &&
                fn_8021E4E4(&itemId, &num, treasure, 1)) {
                int isUnk = fn_80450B60(itemId);
                if (Inventory::instance_ != 0) {
                    int mapType = -1;
                    int mapNo = -1;
                    int subNo = -1;
                    if (db::GetMapIdFromName(name, mapType, mapNo, subNo)) {
                        Inventory::instance_->SetMap(1, mapType, mapNo, subNo);
                    }
                    Inventory::instance_->fn_80445130(itemId, num, 0);
                    Inventory::instance_->SetMap(0, -1, -1, -1);
                }
                const db::Item* item = db::GetItem(itemId);
                if (item != 0) {
                    int isRare = 0;
                    int rate = Inventory::instance_->fn_80448F9C(itemId);
                    if (rate > rand() % 100) {
                        isRare = 1;
                    }
                    unit.mUnk90.fn_8044E418(unit.mPath.GetPosition(unit.mUnk84), 25, 25, item, num, isRare, 0);
                    if (unit.mUnk90.fn_8044E610()) {
                        if (isUnk) {
                            unit.mUnk90.fn_8044E644();
                        } else {
                            unit.mUnk90.fn_8044F2D4();
                        }
                    }
                    unit.mUnk00 = 3;
                    if (atn::EffectManager::instance_ != 0 && atn::EffectManager::instance_->GroupCheck(&unit, 0)) {
                        atn::EffectManager::instance_->GroupClear(&unit, 0, 0);
                    }
                }
            }
        }
    } else if (mUnkED0 == 1) {
        if (model.GetMotionFrame(3) >= model.GetMotionEndFrame(3) || model.GetMotionNo(3) != 100) {
            model.SetMotionSpeed(3, 1.0f);
            model.ClearMotion(3, 0.0f);
            mUnkED0 = 2;
        }
    }
}

void WindyItem::Draw() {
    if (mUnkF08 == 0) {
        return;
    }
    for (unsigned int i = 0; i < mUnkF4.size(); i++) {
        mUnkF4[i].Update();
    }
    for (unsigned int i = 0; i < 8; i++) {
        Unk288& unit = mUnk288[i];
        if (unit.mUnk00 == 2) {
            atn::DrawHelper::instance_->DrawLineSphere(unit.mUnk04.GetTranslation(), 1.0f, 0.0f, 0xFFFF8800);
            for (float rate = 0.0f; rate < 1.0f; rate += 0.01f) {
                atn::DrawHelper::instance_->DrawLine(unit.mPath.GetPosition(rate), unit.mPath.GetPosition(rate + 0.01f), 0.0f,
                                                     0x5500FFFF);
            }
        }
    }
    for (unsigned int i = 0; i < mUnkF4.size(); i++) {
        atn::DrawHelper::instance_->fn_800629F0(lbl_807C7030, mUnkF4[i].mBound.mHalfSize, 0.0f, 0xFFFFFF00,
                                                &mUnkF4[i].mBound.mMatrix);
    }
}

bool WindyItem::Slot5() {
    if (mUnkF0C.IsLoading() || mUnkF18.IsLoading()) {
        return true;
    }
    for (int i = 0; i < 8; i++) {
        Unk288& unit = mUnk288[i];
        if (unit.mUnk90.fn_8044E1BC()) {
            return true;
        }
    }
    return false;
}

void WindyItem::Slot6() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    do {
        const char* token = csv.GetNextCell();
        if (token[0] == ';') {
            continue;
        }
        if (strcmp(token, "LOC") == 0) {
            WindBox box;
            box.mPosition.x = atn::atof(csv.GetNextCell());
            box.mPosition.y = atn::atof(csv.GetNextCell());
            box.mPosition.z = atn::atof(csv.GetNextCell());
            box.mRotation = atn::math::DegreeToRadian(atn::atof(csv.GetNextCell()));
            box.mWidth = atn::atof(csv.GetNextCell());
            box.mHeight = atn::atof(csv.GetNextCell());
            box.mDepth = atn::atof(csv.GetNextCell());
            mUnkF4.push_back(box);
        } else if (strcmp(token, "PARAM") == 0) {
            mUnkECC = atoi(csv.GetNextCell());
            mUnkEF4 = atn::atof(csv.GetNextCell());
            mUnkF00 = atoi(csv.GetNextCell());
            mUnkF04 = atoi(csv.GetNextCell());
            mUnkEDC = atoi(csv.GetNextCell());
            mUnkEE0 = atoi(csv.GetNextCell());
            mUnkEF0 = atoi(csv.GetNextCell());
            mUnkEE8 = atoi(csv.GetNextCell());
        } else if (strcmp(token, "EFP") == 0) {
            mUnkF0C.LoadRequest(csv.GetNextCell());
        } else if (strcmp(token, "EFF") == 0) {
            mUnkF18.LoadRequest(csv.GetNextCell());
        }
    } while (csv.NextLine());
}

int WindyItem::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    mState = param->mState;
    return mState;
}

void WindyItem::Slot26(int state) {
    ScriptParam param(state);
    ScriptTrigger(&param);
}

void WindyItem::fn_804392C0() {
    if (mUnkEF8 == 0) {
        return;
    }
    mUnkED8 = mUnkEDC + mUnkEE0 * mUnkEE4;
    if (atn::EffectManager::instance_ != 0) {
        atn::Sphere sphere = GetPlayerSphere();
        atn::Vector3 position = sphere.mCenter;
        position.y = mUnkEF8->mPosition.y;
        atn::Vector3 rotation(0.0f, (float)M_PI + mUnkEF8->mRotation, 0.0f);
        atn::EffectManager::instance_->GroupClear(this, 0, 1);
        atn::eff::nbEffGroup(this, 0);
        atn::EffectManager::instance_->PlayEfp(mUnkF0C, position, rotation, 1.0f);
    }
    for (int i = 1; i <= 16; i++) {
        Leaf* leaf = static_cast<Leaf*>(GimmickManager::instance_ != 0 ? fn_803EEE10(GimmickManager::instance_, 11001, i) : 0);
        if (leaf != 0) {
            leaf->SetGust(7.0f, 0.8f * mUnkED8);
        }
    }
    atn::SoundHandle sound = atn::SE::Play(SE_NAMES[2], 1.0f, 0, -1);
    sound.FadeIn(30);
    int num = MAX(mUnkECC - mUnkEC8 - mUnkEE4, 1);
    for (int i = 0; i < 8; i++) {
        Unk288& unit = mUnk288[i];
        if (unit.mUnk00 == 0) {
            fn_80439574(&unit);
            num--;
            if (num <= 0) {
                break;
            }
        }
    }
}

void WindyItem::fn_80439574(Unk288* unit) {
    if (unit->mUnk00 != 0) {
        return;
    }
    float width = mUnkEF8->mWidth;
    float height = mUnkEF8->mHeight;
    float depth = mUnkEF8->mDepth;
    atn::Matrix3x4 matrix = atn::RotMatrix('y', mUnkEF8->mRotation);
    unit->mUnk00 = 1;
    unit->mUnk184 = mUnkEF8;
    unit->mUnk8C = rand() % 5 * 30 - 75;
    atn::Vector3 playerPosition;
    PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
    if (player != 0) {
        playerPosition = player->mPosition;
    } else {
        playerPosition = atn::RenderManager::instance_->mCamera.GetPosition();
    }
    atn::ColliSegment line;
    line.mStart = mUnkEF8->mPosition;
    line.mEnd = line.mStart + mUnkEF8->mDirection * depth;
    atn::Vector3 nearest = GetNearestPoint(line.mStart, line.mEnd, playerPosition);
    atn::Vector3 start = nearest - mUnkEF8->mDirection * 500.0f;
    int count = rand() % 6 + 6;
    atn::Vector3 points[12];
    for (int i = 0; i < count; i++) {
        points[i] = start + mUnkEF8->mDirection * (1000.0f / count) * i;
        float y = height * RANDOM_RATE() + 5.0f;
        atn::Vector3 offset(width * RANDOM_RATE() - 0.5f * width, y, 0.0f);
        offset.fn_80011410(matrix);
        points[i] += offset;
    }
    unit->mPath.fn_8032AF90(points, count);
    unit->mUnk04.SetIdentity();
    unit->mUnk04.SetTranslation(unit->mPath.GetPosition(0.0f));
    unit->mUnk88 = 1.0f / 390.0f;
    if (unit->mUnk8C >= 0) {
        unit->mUnk84 = 0.0f;
    } else {
        unit->mUnk84 = unit->mUnk88 * -unit->mUnk8C;
    }
    mUnkEC8++;
}

void WindyItem::fn_8043A08C(Unk288* unit) {
    switch (unit->mUnk00) {
    case 1:
        if (unit->mUnk8C > 0) {
            unit->mUnk8C--;
        }
        if (unit->mUnk8C <= 0) {
            unit->mUnk00 = 2;
            unit->mUnk8C = 0;
            if (atn::EffectManager::instance_ != 0) {
                atn::eff::nbEffGroup(unit, 0);
                atn::EffectManager::instance_->PlayEx(&mUnkF18, -1, 5, &unit->mUnk04, 0, 0, 1.0f, 0, 0, -1, 1);
            }
        }
        break;
    case 2:
        if (unit->mUnk184 != 0 && unit->mUnk84 < 1.0f) {
            unit->mUnk84 += unit->mUnk88;
            unit->mUnk04.SetIdentity();
            unit->mUnk04.SetTranslation(unit->mPath.GetPosition(unit->mUnk84));
        } else {
            unit->mUnk00 = 4;
        }
        break;
    case 3:
        unit->mUnk90.fn_8044F434();
        if (!unit->mUnk90.IsUnkB()) {
            atn::SoundHandle sound = atn::SE::Play(SE_NAMES[1], 1.0f, 0, -1);
            float pitch = 1.0f;
            for (int i = mUnkEE4 - 1; i > 0; i--) {
                pitch *= 1.122462f;  // two semitones
            }
            sound.SetPitch(MIN(pitch, 2.0f), 0);
            unit->mUnk90.fn_80450778();
            unit->mUnk00 = 4;
        }
        break;
    case 4:
        unit->mUnk90.fn_8044F434();
        if (unit->mUnk90.fn_8044EEC0()) {
            ClearUnit(*unit);
        }
        break;
    }
}

int WindyItem::fn_8043A530() {
    if (mUnkEC8 <= 0 || mUnkEEC <= 0) {
        return 0;
    }
    PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
    if (player == 0) {
        return 0;
    }
    atn::Vector3 position = player->fn_801781B0();
    int num = 0;
    for (int i = 0; i < 8; i++) {
        Unk288& unit = mUnk288[i];
        if ((unit.mUnk00 == 1 && unit.mUnk8C < 90) || unit.mUnk00 == 2) {
            if (IsVisible(position, unit.mUnk04.GetTranslation(), mUnkEF4)) {
                num++;
            }
        }
    }
    return num;
}

}  // namespace gmk
