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
#include "db/TreasureBoxParam.h"
#include "gmk/Leaf.h"
#include "gmk/Visibility.h"

namespace gmk {

static const char* const SE_NAMES[] = {"SE_UICOM_011", "SE_UICOM_008", "SE_TWGIM_022", 0};

// Does the camera show what the player looks at?
static inline bool CanCatch(int mode) {
    return mode == 1 || mode == 3 || mode == 4;
}

// Sphere around the first player, or around the camera if there is none.
static inline atn::Sphere GetPlayerSphere() {
    atn::Sphere sphere;
    PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetCharaTop() : 0;
    if (player != 0) {
        sphere = player->mColliSphere;
    } else {
        sphere.mCenter = atn::RenderManager::Order()->GetCamera().GetPosition();
        sphere.mRadius = 5.0f;
    }
    return sphere;
}

WindyItem* WindyItem::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) WindyItem(parent, id, no);
    }
    return 0;
}

WindyItem::WindyItem(atn::Task* parent, int id, int no)
    : GimmickCommon(parent, id, no),
      mUnitNum(0),
      mGustItemNum(5),
      mCatchState(2),
      mCatchIndex(-1),
      mGustTimer(0),
      mGustInterval(300),
      mGustIntervalAdd(90),
      mCatchNum(0),
      mCatchNumMax(5),
      mWindTimer(0),
      mWindTime(1500),
      mItemRadius(10.0f),
      mWindBox(0),
      mWindWaitTimer(0),
      mWindWaitTime(300),
      mWindWaitTimeRand(10),
      mDrawDebug(0) {
    mState = 0;
    for (int i = 0; i < 8; i++) {
        mUnits[i].mItemSlot.Create(this);
    }
}

WindyItem::~WindyItem() {}

inline void WindyItem::WindBox::Update() {
    mDirection.Set(0.0f, 0.0f, 1.0f);
    mDirection.Transform(atn::RotMatrix('y', mRotation));
    mBound.mHalfSize.Set(mWidth / 2.0f, mHeight / 2.0f, mDepth / 2.0f);
    mBound.mMatrix.SetIdentity();
    mBound.mMatrix.RotateY(mRotation);
    mBound.mMatrix.SetTranslation(mPosition + mDirection * mDepth / 2.0f + atn::Vector3(0.0f, mHeight / 2.0f, 0.0f));
}

inline void WindyItem::ResetTimer() {
    mWindTimer = 0;
    mWindWaitTimer = mWindWaitTime;
    if (mWindWaitTimeRand > 0) {
        mWindWaitTimer += rand() % mWindWaitTimeRand;
    }
}

inline void WindyItem::ClearUnit(FlyingItem& unit) {
    if (unit.mState != 0) {
        unit.mState = 0;
        if (atn::EffectManager::instance_ != 0 && atn::EffectManager::instance_->GroupCheck(&unit, 0)) {
            atn::EffectManager::instance_->GroupClear(&unit, 0, 0);
        }
        mUnitNum--;
    }
}

bool WindyItem::Query() {
    return CheckCommonState() == 0;
}

void WindyItem::Start() {
    mState = 1;
    ResetTimer();
    mWindWaitTimer = mWindWaitTime / 2 + rand() % (mWindWaitTime / 2 + 1);
    for (unsigned int i = 0; i < mLoc.size(); i++) {
        mLoc[i].Update();
    }
}

inline void WindyItem::ClearUnits() {
    for (int i = 0; i < 8; i++) {
        FlyingItem& unit = mUnits[i];
        ClearUnit(unit);
    }
}

inline void WindyItem::UpdateUnits() {
    for (int i = 0; i < 8; i++) {
        UpdateUnit(&mUnits[i]);
    }
}

void WindyItem::LoopExecute() {
    if (mState == 0) {
        if (mUnitNum > 0) {
            ClearUnits();
        }
        if (mWindTimer > 0) {
            ResetTimer();
        }
        return;
    }
    mWindBox = 0;
    atn::Sphere playerSphere = GetPlayerSphere();
    for (unsigned int i = 0; i < mLoc.size(); i++) {
        WindBox& box = mLoc[i];
        if (atn::IsOverlap(playerSphere, box.mBound)) {
            mWindBox = &box;
            break;
        }
    }
    if (mWindBox == 0 && mUnitNum <= 0) {
        return;
    }
    if (mWindWaitTimer > 0) {
        mWindWaitTimer--;
        if (mWindWaitTimer <= 0) {
            mWindTimer = mWindTime;
            mCatchNum = 0;
            mGustTimer = 1;
        }
    }
    if (mWindTimer > 0) {
        if (mGustTimer > 0) {
            mGustTimer--;
            if (mGustTimer <= 0) {
                StartGust();
            }
        }
        mWindTimer--;
        if (mWindTimer <= 0 || mCatchNum >= mCatchNumMax) {
            ResetTimer();
        }
    }
    UpdateUnits();
    PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetCharaTop() : 0;
    GameTask* game = GameTask::instance_;
    if (game != 0 && player != 0 && CanCatch(game->mCamera.GetMode())) {
        float range = 600.0f;
        if (mWindBox != 0 && mWindBox->mDirection.Dot(player->GetFront()) < 0.0f) {
            range = 200.0f;
        }
        for (int i = 0; i < 8; i++) {
            FlyingItem& unit = mUnits[i];
            if (unit.mState != 2) {
                continue;
            }
            atn::ColliSegment line;
            line.mStart = game->mCamera.mCamera.GetPosition();
            line.mEnd = game->mCamera.mCamera.GetTarget();
            line.mEnd -= line.mStart;
            line.mEnd.Normalize();
            line.mEnd *= range;
            line.mEnd += line.mStart;
            atn::Sphere target;
            target.mCenter = unit.mPath.GetPosition(unit.mPathRate);
            target.mRadius = mItemRadius;
            atn::Sphere sphere = target;
            float distance = sphere.mCenter.GetDistance(game->mCamera.mCamera.GetPosition());
            atn::Vector3 corner0(-target.mRadius, -target.mRadius, 0.0f);
            atn::Vector3 corner1(target.mRadius, target.mRadius, 0.0f);
            atn::Matrix3x4 matrix = atn::GetRotationMatrix(game->mCamera.mCamera.mInverseViewMtx);
            corner0.Transform(matrix);
            corner1.Transform(matrix);
            atn::Vector3 screen0 = target.mCenter + corner0;
            screen0 = atn::RenderManager::instance_->GetScreenPosition(screen0);
            atn::Vector3 screen1 = target.mCenter + corner1;
            screen1 = atn::RenderManager::instance_->GetScreenPosition(screen1);
            atn::Vector2 center(0.5f * (screen0.x + screen1.x), 0.5f * (screen0.y + screen1.y));
            atn::Vector2 size(0.5f * atn::Abs(screen0.x - screen1.x), 0.5f * atn::Abs(screen0.y - screen1.y));
            size.x += 12.0f;
            size.y += 12.0f;
            if (mWindTimer <= 0) {
                continue;
            }
            if (mCatchState == 2 && atn::IsOverlap(line, sphere) && IsVisible(line.mStart, sphere.mCenter, sphere.mRadius)) {
                mCatchState = 0;
                mCatchIndex = i;
                player->mModel.SetMotion(3, 100, 0.0f, 0, 0, 0.1f, 1);
                player->mModel.SetMotionSpeed(3, 1.5f);
            }
            if (distance < 600.0f && IsVisible(line.mStart, sphere.mCenter, sphere.mRadius)) {
                atn::Vector3 screen(center.x, center.y, screen0.z);
                GameUI::instance_->AddTargetLock(target.mCenter, screen, size, distance);
            }
        }
    }
    if (mCatchState == 2) {
        return;
    }
    atn::Model& model = player->mModel;
    if (mCatchState == 0) {
        if (model.GetMotionFrame(3) >= 12.0f || model.GetMotionNo(3) != 100) {
            mCatchState = 1;
            mCatchNum++;
            FlyingItem& unit = mUnits[mCatchIndex];
            if (lbl_8087F8A8 != 0) {
                PopupTask::Unk50 param;
                param.mType = 9;
                param.mCombo = lbl_8087F8A8->TakeComboLayout(player, mCatchNum);
                if (mCatchNum >= 5) {
                    param.mComboNum = 100;
                }
                param.mEndFrame = param.mCombo->mTask->GetLastFrame();
                param.mPosition = unit.mPath.GetPosition(unit.mPathRate);
                param.mComboNum = mCatchNum;
                lbl_8087F8A8->AddText(param);
            }
            const WindyItemTable* table = GetWindyItemTable(GameTask::instance_->mSceneNo);
            char name[16];
            memset(name, 0, sizeof(name));
            int treasure;
            int itemId;
            int num;
            if (table != 0 && DrawRandomItem(table, &treasure, name, mCatchNum - 1) && treasure > 0 &&
                GetTreasureBoxItem(&itemId, &num, treasure, 1)) {
                int isUnk = ItemSlot::IsRandomItemId(itemId);
                if (Inventory::instance_ != 0) {
                    int mapType = -1;
                    int mapNo = -1;
                    int subNo = -1;
                    if (db::GetMapIdFromName(name, mapType, mapNo, subNo)) {
                        Inventory::instance_->SetMap(1, mapType, mapNo, subNo);
                    }
                    Inventory::instance_->CheckRandomDropItem(itemId, num, 0);
                    Inventory::instance_->SetMap(0, -1, -1, -1);
                }
                const db::Item* item = db::GetItem(itemId);
                if (item != 0) {
                    int isRare = 0;
                    int rate = Inventory::instance_->GetWeaponRate(itemId);
                    if (rate > rand() % 100) {
                        isRare = 1;
                    }
                    unit.mItemSlot.SetItem(unit.mPath.GetPosition(unit.mPathRate), 25, 25, item, num, isRare, 0);
                    if (unit.mItemSlot.HasItem()) {
                        if (isUnk) {
                            unit.mItemSlot.StartSlot();
                        } else {
                            unit.mItemSlot.ShowTakenItem();
                        }
                    }
                    unit.mState = 3;
                    if (atn::EffectManager::instance_ != 0 && atn::EffectManager::instance_->GroupCheck(&unit, 0)) {
                        atn::EffectManager::instance_->GroupClear(&unit, 0, 0);
                    }
                }
            }
        }
    } else if (mCatchState == 1) {
        if (model.GetMotionFrame(3) >= model.GetMotionEndFrame(3) || model.GetMotionNo(3) != 100) {
            model.SetMotionSpeed(3, 1.0f);
            model.ClearMotion(3, 0.0f);
            mCatchState = 2;
        }
    }
}

void WindyItem::Draw() {
    if (mDrawDebug == 0) {
        return;
    }
    for (unsigned int i = 0; i < mLoc.size(); i++) {
        mLoc[i].Update();
    }
    for (unsigned int i = 0; i < 8; i++) {
        FlyingItem& unit = mUnits[i];
        if (unit.mState == 2) {
            atn::DrawHelper::instance_->DrawLineSphere(unit.mMatrix.GetTranslation(), 1.0f, 0.0f, 0xFFFF8800);
            for (float rate = 0.0f; rate < 1.0f; rate += 0.01f) {
                atn::Vector3 start = unit.mPath.GetPosition(rate);
                atn::Vector3 end = unit.mPath.GetPosition(rate + 0.01f);
                atn::DrawHelper::instance_->DrawLine(start, end, 0.0f, 0x5500FFFF);
            }
        }
    }
    for (unsigned int i = 0; i < mLoc.size(); i++) {
        atn::DrawHelper::instance_->DrawBox(atn::constant::VEC3_ZERO, mLoc[i].mBound.mHalfSize, 0.0f, 0xFFFFFF00,
                                            &mLoc[i].mBound.mMatrix);
    }
}

bool WindyItem::IsLoadingResource() {
    if (mEfp.IsLoading() || mEff.IsLoading()) {
        return true;
    }
    for (int i = 0; i < 8; i++) {
        FlyingItem& unit = mUnits[i];
        if (unit.mItemSlot.IsLoading()) {
            return true;
        }
    }
    return false;
}

void WindyItem::ParseFile() {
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
            mLoc.push_back(box);
        } else if (strcmp(token, "PARAM") == 0) {
            mGustItemNum = atoi(csv.GetNextCell());
            mItemRadius = atn::atof(csv.GetNextCell());
            mWindWaitTime = atoi(csv.GetNextCell());
            mWindWaitTimeRand = atoi(csv.GetNextCell());
            mGustInterval = atoi(csv.GetNextCell());
            mGustIntervalAdd = atoi(csv.GetNextCell());
            mWindTime = atoi(csv.GetNextCell());
            mCatchNumMax = atoi(csv.GetNextCell());
        } else if (strcmp(token, "EFP") == 0) {
            mEfp.LoadRequest(csv.GetNextCell());
        } else if (strcmp(token, "EFF") == 0) {
            mEff.LoadRequest(csv.GetNextCell());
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

void WindyItem::SetGimmickState(int state) {
    ScriptParam param(state);
    ScriptTrigger(&param);
}

void WindyItem::StartGust() {
    if (mWindBox == 0) {
        return;
    }
    mGustTimer = mGustInterval + mGustIntervalAdd * mCatchNum;
    if (atn::EffectManager::instance_ != 0) {
        atn::Sphere sphere = GetPlayerSphere();
        atn::Vector3 position = sphere.mCenter;
        position.y = mWindBox->mPosition.y;
        atn::Vector3 rotation(0.0f, (float)M_PI + mWindBox->mRotation, 0.0f);
        atn::EffectManager::instance_->GroupClear(this, 0, 1);
        atn::eff::nbEffGroup(this, 0);
        atn::EffectManager::instance_->PlayEfp(mEfp, position, rotation, 1.0f);
    }
    for (int i = 1; i <= 16; i++) {
        Leaf* leaf = static_cast<Leaf*>(
            GimmickManager::instance_ != 0 ? GimmickManager::instance_->FindGimmick(11001, i) : 0);
        if (leaf != 0) {
            leaf->SetGust(7.0f, 0.8f * mGustTimer);
        }
    }
    atn::SoundHandle sound = atn::SE::Play(SE_NAMES[2], 1.0f, 0, -1);
    sound.FadeIn(30);
    int num = MAX(mGustItemNum - mUnitNum - mCatchNum, 1);
    for (int i = 0; i < 8; i++) {
        FlyingItem& unit = mUnits[i];
        if (unit.mState == 0) {
            StartUnit(&unit);
            num--;
            if (num <= 0) {
                break;
            }
        }
    }
}

void WindyItem::StartUnit(FlyingItem* unit) {
    if (unit->mState != 0) {
        return;
    }
    float width = mWindBox->mWidth;
    float height = mWindBox->mHeight;
    float depth = mWindBox->mDepth;
    atn::Matrix3x4 matrix = atn::RotMatrix('y', mWindBox->mRotation);
    unit->mState = 1;
    unit->mWindBox = mWindBox;
    unit->mWaitTimer = rand() % 5 * 30 - 75;
    atn::Vector3 playerPosition;
    PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetCharaTop() : 0;
    if (player != 0) {
        playerPosition = player->mPosition;
    } else {
        playerPosition = atn::RenderManager::Order()->GetCamera().GetPosition();
    }
    atn::ColliSegment line;
    line.mStart = mWindBox->mPosition;
    line.mEnd = line.mStart + mWindBox->mDirection * depth;
    atn::Vector3 nearest = atn::GetNearestPoint(line.mStart, line.mEnd, playerPosition);
    atn::Vector3 start = nearest - mWindBox->mDirection * 500.0f;
    int count = rand() % 6 + 6;
    atn::Vector3 points[12];
    for (int i = 0; i < count; i++) {
        points[i] = start + mWindBox->mDirection * (1000.0f / count) * i;
        atn::Vector3 offset(width * RANDOM_RATE() - 0.5f * width, height * RANDOM_RATE() + 5.0f, 0.0f);
        offset.Transform(matrix);
        points[i] += offset;
    }
    unit->mPath.fn_8032AF90(count, points);
    unit->mMatrix.SetIdentity();
    unit->mMatrix.SetTranslation(unit->mPath.GetPosition(0.0f));
    unit->mPathRateStep = 1.0f / 390.0f;
    if (unit->mWaitTimer >= 0) {
        unit->mPathRate = 0.0f;
    } else {
        unit->mPathRate = unit->mPathRateStep * -unit->mWaitTimer;
    }
    mUnitNum++;
}

void WindyItem::UpdateUnit(FlyingItem* unit) {
    switch (unit->mState) {
    case 1:
        if (unit->mWaitTimer > 0) {
            unit->mWaitTimer--;
        }
        if (unit->mWaitTimer <= 0) {
            unit->mState = 2;
            unit->mWaitTimer = 0;
            if (atn::EffectManager::instance_ != 0) {
                atn::eff::nbEffGroup(unit, 0);
                atn::EffectManager::instance_->PlayEx(&mEff, -1, 5, &unit->mMatrix, 0, 0, 1.0f, 0, 0, -1, 1);
            }
        }
        break;
    case 2:
        if (unit->mWindBox != 0 && unit->mPathRate < 1.0f) {
            unit->mPathRate += unit->mPathRateStep;
            unit->mMatrix.SetIdentity();
            unit->mMatrix.SetTranslation(unit->mPath.GetPosition(unit->mPathRate));
        } else {
            unit->mState = 4;
        }
        break;
    case 3:
        unit->mItemSlot.Update();
        if (!unit->mItemSlot.IsRollingOrPop()) {
            atn::SoundHandle sound = atn::SE::Play(SE_NAMES[1], 1.0f, 0, -1);
            float pitch = 1.0f;
            for (int i = mCatchNum - 1; i > 0; i--) {
                pitch *= 1.122462f;  // two semitones
            }
            sound.SetPitch(MIN(pitch, 2.0f), 0);
            unit->mItemSlot.GiveItem();
            unit->mState = 4;
        }
        break;
    case 4:
        unit->mItemSlot.Update();
        if (unit->mItemSlot.IsFinished()) {
            ClearUnit(*unit);
        }
        break;
    }
}

int WindyItem::GetVisibleItemNum() const {
    if (mUnitNum <= 0 || mWindTimer <= 0) {
        return 0;
    }
    PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetCharaTop() : 0;
    if (player == 0) {
        return 0;
    }
    atn::Vector3 position = player->GetCapsuleCenter();
    int num = 0;
    for (int i = 0; i < 8; i++) {
        const FlyingItem& unit = mUnits[i];
        if ((unit.mState == 1 && unit.mWaitTimer < 90) || unit.mState == 2) {
            if (IsVisible(position, unit.mMatrix.GetTranslation(), mItemRadius)) {
                num++;
            }
        }
    }
    return num;
}

}  // namespace gmk
