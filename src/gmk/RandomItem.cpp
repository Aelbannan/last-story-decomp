#include "gmk/RandomItem.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "GameScene.h"
#include "GameTask.h"
#include "GameUI.h"
#include "GameUIInline.h"
#include "Inventory.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "PopupTask.h"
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
#include "gmk/Visibility.h"

namespace gmk {

static const char* const SE_NAMES[] = {"SE_UICOM_011", "SE_UICOM_008"};

// Does the camera show what the player looks at?
static inline bool CanCatch(const GameCamera& camera) {
    int mode = camera.GetMode();
    return mode == 1 || mode == 3 || mode == 4;
}


RandomItem* RandomItem::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) RandomItem(parent, id, no);
    }
    return 0;
}

RandomItem::RandomItem(atn::Task* parent, int id, int no)
    : GimmickCommon(parent, id, no),
      mUnk118(0),
      mUnk11C(0),
      mUnk120(10.0f),
      mUnk124(0),
      mUnk128(0),
      mUnk144(0),
      mUnk148(0),
      mUnk14C(0),
      mUnk150(0),
      mUnk154(0.0f, 0.0f, 0.0f),
      mUnk160(0),
      mUnk164(5),
      mUnk168(0),
      mUnk260(0) {
    mState = 0;
    mUnk16C.Create(this);
}

RandomItem::~RandomItem() {}

bool RandomItem::Query() {
    return CheckCommonState() == 0;
}

void RandomItem::Slot8() {
    mState = 1;
    GameScene* scene = GameTask::instance_ != 0 ? GameTask::instance_->GetScene() : 0;
    if (scene == 0) {
        return;
    }
    int num = scene->mMovePointNum;
    for (unsigned int i = 0; i < mUnk138.size(); i++) {
        ItemArea& area = mUnk138[i];
        for (int no = 1; no <= num; no++) {
            const gs::MovePoint& point = scene->mMovePointList[no - 1];
            atn::Sphere sphere;
            sphere.mCenter = point.mPosition;
            sphere.mRadius = 0.5f * point.mRadius;
            for (unsigned int j = 0; j < area.mUnk08.size(); j++) {
                const LocBox& box = area.mUnk08[j];
                atn::ColliBoxBound bound;
                bound.mMatrix.SetIdentity();
                bound.mMatrix.RotateY(box.mRotation);
                bound.mMatrix.SetTranslation(box.mPosition + atn::Vector3(0.0f, box.mHalfSize.y, 0.0f));
                bound.mHalfSize = box.mHalfSize;
                if (atn::IsOverlap(sphere, bound)) {
                    area.mUnk14.push_back(&point);
                    break;
                }
            }
        }
    }
}

void RandomItem::LoopExecute() {
    if (mState == 0) {
        mUnk118 = 0;
        if (mUnk11C != 0) {
            SetState(0);
        }
        return;
    }
    FindPlayerArea();
    UpdateItem();
}

void RandomItem::Draw() {
    if (mUnk128 == 0) {
        return;
    }
    if (mUnk11C == 2 || mUnk11C == 3) {
        atn::DrawHelper::instance_->DrawLineSphere(mUnk154, 3.0f, 0.0f, 0xFFFFFF00);
    }
    for (unsigned int i = 0; i < mUnk138.size(); i++) {
        ItemArea& area = mUnk138[i];
        unsigned int color = 0xFFFFAA00;
        if (&area != mUnk144) {
            color = 0x66FFAA00;
        }
        for (unsigned int j = 0; j < area.mUnk08.size(); j++) {
            LocBox& box = area.mUnk08[j];
            atn::Matrix3x4 matrix;
            matrix.SetIdentity();
            matrix.RotateY(box.mRotation);
            matrix.SetTranslation(box.mPosition + atn::Vector3(0.0f, box.mHalfSize.y, 0.0f));
            atn::DrawHelper::instance_->DrawBox(atn::constant::VEC3_ZERO, box.mHalfSize, 0.0f, color, &matrix);
        }
    }
}

bool RandomItem::Slot5() {
    if (mEfp.IsLoading() || mEfpItem.IsLoading() || mEfpGet.IsLoading()) {
        return true;
    }
    return mUnk16C.IsLoading() != 0;
}

void RandomItem::Slot6() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    do {
        const char* token = csv.GetNextCell();
        if (token[0] == ';') {
            continue;
        }
        if (strcmp(token, "EFP") == 0) {
            mEfp.LoadRequest(csv.GetNextCell());
        } else if (strcmp(token, "EFP_ITEM") == 0) {
            mEfpItem.LoadRequest(csv.GetNextCell());
        } else if (strcmp(token, "EFP_GET") == 0) {
            mEfpGet.LoadRequest(csv.GetNextCell());
        } else if (strcmp(token, "DROP") == 0) {
            mUnk120 = atn::atof(csv.GetNextCell());
            mUnk124 = atoi(csv.GetNextCell());
        } else if (strcmp(token, "ITEM") == 0) {
            ItemArea area;
            area.mUnk00 = atoi(csv.GetNextCell());
            area.mUnk04 = atoi(csv.GetNextCell());
            area.mUnk818 = atn::atof(csv.GetNextCell());
            area.mUnk81C = atoi(csv.GetNextCell());
            area.mUnk820 = atoi(csv.GetNextCell());
            area.mUnk824 = atoi(csv.GetNextCell());
            area.mUnk828 = atoi(csv.GetNextCell());
            area.mUnk82C = atoi(csv.GetNextCell());
            mUnk138.push_back(area);
        } else if (strcmp(token, "LOC") == 0) {
            int no = atoi(csv.GetNextCell());
            for (unsigned int i = 0; i < mUnk138.size(); i++) {
                ItemArea& area = mUnk138[i];
                if (no == area.mUnk00) {
                    LocBox box;
                    box.mPosition.x = atn::atof(csv.GetNextCell());
                    box.mPosition.y = atn::atof(csv.GetNextCell());
                    box.mPosition.z = atn::atof(csv.GetNextCell());
                    box.mRotation = atn::math::DegreeToRadian(atn::atof(csv.GetNextCell()));
                    box.mHalfSize.x = atn::atof(csv.GetNextCell());
                    box.mHalfSize.y = atn::atof(csv.GetNextCell());
                    box.mHalfSize.z = atn::atof(csv.GetNextCell());
                    area.mUnk08.push_back(box);
                    break;
                }
            }
        }
    } while (csv.NextLine());
}

int RandomItem::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    mState = param->mState;
    return mState;
}

void RandomItem::Slot26(int state) {
    ScriptParam param(state);
    ScriptTrigger(&param);
}

void RandomItem::FindPlayerArea() {
    if (PlayerManager::instance_ == 0 || PlayerManager::instance_->GetCharaTop() == 0) {
        return;
    }
    if (mState == 0 || (mUnk11C == 2 && mUnk168 != 0) || mUnk11C == 3) {
        return;
    }
    PlayerTask* player = PlayerManager::instance_->GetCharaTop();
    atn::Sphere sphere;
    sphere = player->mColliSphere;
    ItemArea* prevArea = mUnk144;
    mUnk144 = 0;
    for (unsigned int i = 0; i < mUnk138.size(); i++) {
        ItemArea& area = mUnk138[i];
        for (unsigned int j = 0; j < area.mUnk08.size(); j++) {
            const LocBox& box = area.mUnk08[j];
            atn::ColliBoxBound bound;
            bound.mMatrix.SetIdentity();
            bound.mMatrix.RotateY(box.mRotation);
            bound.mMatrix.SetTranslation(box.mPosition + atn::Vector3(0.0f, box.mHalfSize.y, 0.0f));
            bound.mHalfSize = box.mHalfSize;
            if (atn::IsOverlap(sphere, bound)) {
                mUnk144 = &area;
                break;
            }
        }
        if (mUnk144 != 0) {
            break;
        }
    }
    if (prevArea == mUnk144) {
        return;
    }
    if (mUnk144 != 0) {
        if (mUnk11C != 4) {
            SetState(1);
        }
    } else if (mUnk11C != 0) {
        SetState(0);
    }
}

void RandomItem::UpdateItem() {
    if (mUnk144 == 0 || mState == 0) {
        if (mUnk11C != 0) {
            SetState(0);
        }
        return;
    }
    GameCamera& camera = GameTask::instance_->mCamera;
    if (!CanCatch(camera)) {
        camera.mTurnOnly = 0;
        camera.mIsTurning = 0;
    }
    switch (mUnk11C) {
    case 1:
        mUnk148--;
        if (mUnk148 <= 0) {
            SetState(2);
        }
        break;
    case 2:
        if (mUnk168 == 0) {
            SetState(2);
            break;
        }
        if (CanCatch(camera)) {
            atn::ColliSegment line;
            line.mStart = camera.mCamera.GetPosition();
            line.mEnd = camera.mCamera.GetTarget();
            line.mEnd -= line.mStart;
            line.mEnd.Normalize();
            line.mEnd *= 800.0f;
            line.mEnd += line.mStart;
            atn::Sphere target;
            target.mCenter = mUnk154;
            target.mRadius = mUnk120;
            atn::Sphere sphere = target;
            float distance = sphere.mCenter.GetDistance(camera.mCamera.GetPosition());
            atn::Vector3 corner0(-target.mRadius, -target.mRadius, 0.0f);
            atn::Vector3 corner1(target.mRadius, target.mRadius, 0.0f);
            atn::Matrix3x4 matrix = atn::GetRotationMatrix(camera.mCamera.mInverseViewMtx);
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
            bool isFound = false;
            if (atn::IsOverlap(line, sphere) && IsVisible(line.mStart, sphere.mCenter, sphere.mRadius)) {
                isFound = true;
                GameUI::instance_->StartAspectEvent(target.mCenter + corner0, target.mCenter + corner1);
                GameUI::Order()->OpenMessage(GameTask::instance_->GetScene()->GetMessage(mUnk124 + rand() % 4), 0, 0.0f);
                atn::SE::Play(SE_NAMES[0], 1.0f, 0, -1);
                camera.fn_8037F6D8(mUnk154);
                SetState(3);
            }
            if (!isFound && distance < 800.0f && IsVisible(line.mStart, sphere.mCenter, sphere.mRadius)) {
                atn::Vector3 screen(center.x, center.y, screen0.z);
                GameUI::instance_->AddTargetLock(target.mCenter, screen, size, distance);
            }
        }
        mUnk14C--;
        if (mUnk14C <= 0) {
            SetState(4);
        }
        break;
    case 3:
        if (PlayerManager::instance_ != 0 && GameTask::instance_ != 0 && Inventory::instance_ != 0 &&
            BattleTask::instance_ != 0) {
            PlayerTask* player = PlayerManager::instance_->GetCharaTop();
            if ((mUnk154 - player->mPosition).GetSquareLength() < 7.5f * 7.5f) {
                mUnk168 = 0;
                mUnk160++;
                atn::Vector3 position = mUnk154 + atn::Vector3(0.0f, 13.0f, 0.0f);
                atn::eff::nbEffGroup(this, 1);
                atn::EffectManager::instance_->PlayEfp(mEfpGet, mUnk154, atn::constant::VEC3_ZERO, 1.0f);
                if (lbl_8087F8A8 != 0) {
                    PopupTask::Unk50 param;
                    param.mType = 9;
                    param.mCombo = lbl_8087F8A8->TakeComboLayout(player, mUnk160);
                    if (mUnk160 >= mUnk164) {
                        param.mComboNum = 100;
                    }
                    param.mEndFrame = param.mCombo->mTask->GetLastFrame();
                    param.mPosition = position;
                    param.mComboNum = mUnk160;
                    lbl_8087F8A8->AddText(param);
                }
                const RandomItemTable* table = GetRandomItemTable(GameTask::instance_->mSceneNo, mUnk144->mUnk04);
                char name[16];
                memset(name, 0, sizeof(name));
                int treasure;
                int itemId;
                int num;
                if (table != 0 && DrawRandomItem(table, &treasure, name, mUnk160 - 1) && treasure > 0 &&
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
                        mUnk16C.SetItem(position, 25, 25, item, num, isRare, 0);
                        if (mUnk16C.HasItem() && isUnk) {
                            mUnk16C.StartSlot();
                        }
                        mUnk260 = 1;
                    }
                }
                if (mUnk160 < mUnk164) {
                    SetState(2);
                } else {
                    SetState(4);
                }
            }
        }
        mUnk150--;
        if (mUnk150 <= 0) {
            SetState(4);
        }
        break;
    }
    if (mUnk16C.IsUnkB() || mUnk16C.IsUnkD()) {
        mUnk16C.Update();
    }
    if (mUnk260 != 0 && !mUnk16C.IsUnkB()) {
        mUnk16C.GiveItem();
        if (GameUI::instance_ != 0) {
            GameUI::Order()->StartItemGet(mUnk16C.GetItemId(), mUnk16C.mNum, mUnk16C.mUnkEC_40);
        }
        mUnk260 = 0;
        atn::SoundHandle sound = atn::SE::Play(SE_NAMES[1], 1.0f, 0, -1);
        float pitch = 1.0f;
        for (int i = mUnk160 - 1; i > 0; i--) {
            pitch *= 1.122462f;  // two semitones
        }
        sound.SetPitch(MIN(pitch, 2.0f), 0);
    }
    mUnk118 = camera.mMode;
}

void RandomItem::SetState(int state) {
    switch (state) {
    case 0:
        mUnk11C = state;
        mUnk168 = 0;
        if (atn::EffectManager::instance_ != 0) {
            atn::EffectManager::instance_->GroupClear(this, 0, 0);
        }
        break;
    case 1:
        mUnk11C = state;
        mUnk148 = mUnk144->mUnk81C;
        if (mUnk144->mUnk820 > 0) {
            mUnk148 += rand() % mUnk144->mUnk820;
        }
        mUnk160 = 0;
        mUnk168 = 0;
        if (atn::EffectManager::instance_ != 0) {
            atn::EffectManager::instance_->GroupClear(this, 0, 0);
        }
        break;
    case 2:
        mUnk11C = state;
        if (atn::EffectManager::instance_ != 0) {
            atn::EffectManager::instance_->GroupClear(this, 0, 0);
        }
        if (ChoosePoint()) {
            mUnk168 = 1;
            mUnk14C = mUnk144->mUnk824;
            if (atn::EffectManager::instance_ != 0) {
                atn::EffectManager::instance_->SetUnkB8(1);
                atn::eff::nbEffGroup(this, 0);
                atn::EffectManager::instance_->PlayEfp(mEfp, mUnk154, atn::constant::VEC3_ZERO, 1.0f);
                atn::EffectManager::instance_->SetUnkB8(0);
            }
        }
        break;
    case 3:
        mUnk11C = state;
        mUnk150 = mUnk144->mUnk828 - mUnk144->mUnk82C * mUnk160;
        mUnk168 = 1;
        if (atn::EffectManager::instance_ != 0) {
            atn::EffectManager::instance_->GroupClear(this, 0, 0);
            atn::EffectManager::instance_->SetUnkB8(1);
            atn::eff::nbEffGroup(this, 0);
            atn::EffectManager::instance_->PlayEfp(mEfpItem, mUnk154, atn::constant::VEC3_ZERO, 1.0f);
            atn::EffectManager::instance_->SetUnkB8(0);
        }
        break;
    case 4:
        mUnk11C = state;
        mUnk168 = 0;
        if (atn::EffectManager::instance_ != 0) {
            atn::EffectManager::instance_->GroupClear(this, 0, 0);
        }
        break;
    }
}

int RandomItem::ChoosePoint() {
    mUnk154.Set(0.0f, 0.0f, 0.0f);
    if (mUnk144 == 0 || PlayerManager::instance_ == 0 || GameTask::instance_ == 0) {
        return 0;
    }
    const RandomItemTable* table = GetRandomItemTable(GameTask::instance_->mSceneNo, mUnk144->mUnk04);
    if (table == 0) {
        return 0;
    }
    int treasure;
    if (!DrawRandomItem(table, &treasure, 0, 0)) {
        return 0;
    }
    if (treasure <= 0) {
        return 0;
    }
    PlayerTask* player = PlayerManager::instance_->GetCharaTop();
    atn::static_vector<const gs::MovePoint*, 512> points;
    for (unsigned int i = 0; i < mUnk144->mUnk14.size(); i++) {
        const gs::MovePoint* point = mUnk144->mUnk14[i];
        float squareDistance = (point->mPosition - player->mPosition).GetSquareLength();
        float range = mUnk144->mUnk818;
        if ((0.5f * range) * (0.5f * range) < squareDistance && squareDistance < range * range) {
            if (IsVisible(player->mPosition + atn::Vector3(0.0f, 3.0f, 0.0f), point->mPosition, 0.5f * point->mRadius)) {
                points.push_back(point);
            }
        }
    }
    if (!points.empty()) {
        mUnk154 = points[rand() % points.size()]->mPosition;
        return 1;
    }
    return 0;
}

int RandomItem::HasUnseenItem() const {
    if (mUnk11C == 2 && mUnk168 != 0) {
        return 1;
    }
    return 0;
}

}  // namespace gmk
