#include "Em309Ghoul.h"

#include <float.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "BattleTask.h"
#include "GameScene.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "GimmickCommon.h"
#include "GimmickManager.h"
#include "PlayerManager.h"
#include "atn/Camera.h"
#include "atn/ColliBase.h"
#include "atn/Color.h"
#include "atn/Csv.h"
#include "atn/DrawHelper.h"
#include "atn/EffectManager.h"
#include "atn/Keyboard.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"
#include "atn/SE.h"
#include "atn/Sphere.h"
#include "atn/StringUtil.h"
#include "db/CharaParam.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

namespace atn {
class XscaData;
}

struct XscaCamera;  // camera animation inside an xsca file; the real type is unknown

extern "C" {
void fn_80126214(CharaPointMove* pointMove);
void fn_80127D8C(CharaPointMove* pointMove, int a, int b, int c);
void fn_8012DD70(CharaStatus* status);
void fn_801092C8(BattleTask* battle, int a, const CharaTask* chara, int b, int c);
void fn_80376254(GameTask* game, int a, int b);

// Moves a sphere through the collision objects; the entry gets the position where it stops.
int fn_8004D388(atn::ColliList* list, atn::ColliEntry* result, const atn::Vector3* start, const atn::Vector3* move,
                float radius, unsigned int mask, const atn::ColliBase* ignore, int flag);

// Debug drawing: text cross, line and circle.
void fn_80063200(atn::DrawHelper* helper, float x, float y, float z, float a, float b, int c, unsigned int color);
void fn_800638B0(atn::DrawHelper* helper, const atn::Vector3* start, const atn::Vector3* end, float a, float b,
                 unsigned int color);
void fn_80063D3C(atn::DrawHelper* helper, const atn::Vector3* position, unsigned int color, float radius, float height);

// Camera animation: the object of a file by its number and the values of its curves at a frame.
XscaCamera* fn_805BDCC0(atn::XscaData* data, unsigned int index);
void fn_805BF414(XscaCamera* anim, atn::Vector3* result, int x, int y, int z, float frame);
float fn_805BF208(XscaCamera* anim, int curve, float frame);
}

static inline float Cross(const atn::Vector2& a, const atn::Vector2& b) {
    return a.x * b.y - a.y * b.x;
}

// Rotation around y, then x, then z; atn::SetEuler has the other order.
static inline void SetEulerYXZ(atn::Matrix3x4& result, const atn::Vector3& rotation) {
    atn::SetIdentity(result);
    if (0.0f != rotation.z) {
        result = result * atn::RotMatrix('z', rotation.z);
    }
    if (0.0f != rotation.x) {
        result = result * atn::RotMatrix('x', rotation.x);
    }
    if (0.0f != rotation.y) {
        result = result * atn::RotMatrix('y', rotation.y);
    }
}

Em309Ghoul::Em309Ghoul(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mUnk14EC(0), mUnk14F0(0), mUnk14F4(0), mUnk14F8(0), mUnk14FC(0.0f),
      mUnk151C(0), mUnk1520(0), mUnk15B0(0), mUnk15B4(1000), mUnk15B8(false), mUnk15BC(0), mUnk15C4(false),
      mUnk15E4(0), mUnk15EC(0), mUnk15F0(1), mUnk1624(0), mUnk1628(1), mUnk1668(false), mUnk1669(false),
      mUnk166A(false), mDebugDisp(0), mBaseRadius(80.0f), mWaitTime(15), mStayTime(30), mChargeTime(60),
      mShakeRot(30.0f), mShakeLength(300.0f), mAllDirCharaNum(3), mUnk16B4(30.0f), mAttackLenge(40.0f),
      mDamageRollingSpeed(10.0f), mDamageRollingRot(20.0f), mAttackRollingSpeed(7.0f), mAttackRollingRot(18.0f),
      mAttackKey(0), mRollTime(1800), mAttackTime(3), mRollWait(50), mFitTime(10), mColliRadius(18.0f),
      mNoHitFrame(30), mHitLag(10), mHeadSpeareRadius(25.0f), mHeadSpeareOfs(15.0f), mJumpTgtOfsetY(12.0f),
      mUnk16F8(15) {
    mUnk1528.LoadRequest("/effect/ef_uc027a.efp");
    mUnk1534.LoadRequest("/effect/ef_uc027c.efp");
    mUnk1588.LoadRequest("/effect/ef_mb001c.eff");
    mUnk1540.LoadRequest("/effect/ef_sk030a.efp");
    mUnk154C.LoadRequest("/effect/ef_sk030b.eff");
    mUnk1558.LoadRequest("/effect/ef_sk030b.efp");
    mUnk1564.LoadRequest("/effect/ef_bu002.efp");
    mUnk1570.LoadRequest("/effect/ef_bu004.efp");
    mUnk157C.LoadRequest("/effect/ef_bu003.efp");
    mUnk1594.LoadRequest("/effect/ef_bd001.efp");
    mUnk15A0.LoadRequest("ef_bs068.efp");
    mUnk1674[0].VFunc01("camera/battle/cm000_em309_00.xsca");
    mUnk1674[1].VFunc01("camera/battle/cm000_em309_01.xsca");
    if (point->mCharaId == 301001) {
        mUnk12A5_40 = 1;
        mStatus.mUnkE8.mUnk9C |= 0x10;
    }

    atn::Csv csv(point->mUserData, strlen(point->mUserData));
    while (true) {
        const char* cell = csv.GetNextCell();
        if (cell == 0 || strcmp(cell, "") == 0) {
            break;
        }
        if (strncmp(cell, "base1=", 5) == 0) {
            mUnk1500[0] = atn::atoi(cell + 6);
        } else if (strncmp(cell, "base2=", 5) == 0) {
            mUnk1500[1] = atn::atoi(cell + 6);
        } else if (strncmp(cell, "base3=", 5) == 0) {
            mUnk1500[2] = atn::atoi(cell + 6);
        }
    }

    for (int i = 0; i < 3; i++) {
        const GameScene::Point* base = GameTask::instance_->FindPoint(mUnk1500[i]);
        if (base != 0) {
            mUnk150C[i] = base;
        } else {
            mUnk150C[i] = 0;
            mUnk1668 = true;
        }
    }
    GameScene* scene = GameTask::instance_->mUnk10D8;
    const GameScene::Point* center = scene->FindPoint(901);
    if (center != 0) {
        mUnk1600 = center;
        mUnk1608 = scene->FindPoint(901)->mPosition;
    } else {
        mUnk166A = true;
    }
    int id = 801;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            mUnk14C4[i][j] = id++;
            const GameScene::Point* wall = scene->FindPoint(mUnk14C4[i][j]);
            if (wall != 0) {
                atn::Vector3 position(wall->mPosition);
                mUnk1638[i][j].x = position.x;
                mUnk1638[i][j].y = position.z;
            } else {
                mUnk1669 = true;
            }
        }
    }
    mUnk14D4 = 1101;
    mUnk14D8 = 1102;
    mUnk14DC = 1103;
    mUnk14E0 = 1104;
    mUnk14E4 = 1105;
    mUnk14E8 = 1106;
    mUnk1604 = scene->FindPoint(1104);
    mUnk12A5_20 = 1;
    mUnk166C = db::GetCharaParam("em_dg010Boss");
    mUnk1670 = db::GetCharaParam("em_dg010Boss_B");
    mUnk1618.Set(0.0f, 0.0f, 0.0f);
    mUnk15F4.Set(0.0f, 0.0f, 0.0f);
}

Em309Ghoul::~Em309Ghoul() {}

bool Em309Ghoul::Query() {
    bool result = true;
    if (fn_8013655C()) {
        result = false;
    }
    if (mUnk1528.IsLoading() || mUnk1534.IsLoading() || mUnk1588.IsLoading() || mUnk1540.IsLoading() ||
        mUnk1564.IsLoading() || mUnk157C.IsLoading() || mUnk1570.IsLoading() || mUnk1558.IsLoading() ||
        mUnk1594.IsLoading() || mUnk15A0.IsLoading()) {
        result = false;
    }
    if (mUnk1674[0].IsLoading() || mUnk1674[1].IsLoading()) {
        result = false;
    }
    if (mUnk1438 != 0 && !mUnk1438->IsQueriedTask()) {
        result = false;
    }
    if (result) {
        fn_803057A8();
        if (mUnk1438 != 0) {
            mUnk1438->SetTaskPause(0);
            mUnk1438->FreezeTask();
        }
        if (GameTask::instance_ != 0 && GameTask::instance_->mUnk10D8 != 0) {
            mUnk1518 = mUnk150C[0];
        }
        mPointMove.mUnkA0 = 1;
        mActionMode = 0;
        SetControlMode(3);
        for (mUnk1614 = GimmickManager::instance_->GetHead(); mUnk1614 != 0; mUnk1614 = mUnk1614->mNext) {
            if (mUnk1614->mId == 2058) {
                break;
            }
        }
        mUnk56C = 0.08f;
        mStatus.mUnk18 |= 0x40;
        mStatus.mUnk18 |= 0x80;
        mStatus.mUnk18 |= 0x100;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0x1;
        mStatus.mUnk18 |= 0x10;
        mStatus.mUnk18 |= 0x4000;
        mStatus.mUnk18 |= 0x1000000;
        mStatus.mUnk18 |= 0x2000000;
        mStatus.mUnk18 |= 0x4;
        mStatus.mUnk18 |= 0x8000;
    }
    return result;
}

void Em309Ghoul::LoopExecute() {
    fn_802FF6C4();
    mUnk14F4++;
    mUnk15EC++;
    if (mAIData.mUnkC0 != 0) {
        mUnk1520++;
    }
    GameTask::instance_->SetUnk8A0(0);
    if (mAIData.mUnkC0 != 0 && mAIData.mTarget != 0) {
        switch (mActionMode) {
            case 1:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    mUnk14F0 = 0;
                    mUnk14F4 = 0;
                    mUnk590 = BattleTask::instance_->GetHitId();
                    mModel.ClearMotion(2, 0.0f);
                    mActionMode = 0;
                    SetControlMode(3);
                    mUnk15F0++;
                }
                if (mModel.GetMotionFrame(0) >= 35.0f && mModel.GetMotionFrame(0) <= 38.0f) {
                    fn_80144710();
                    const db::Skill* skill = db::GetSkill(1610);
                    BattleTask::instance_->Attack(this, skill, mUnk590, 0.0f, 30, -1);
                }
                if (mDebugDisp != 0) {
                    const db::Skill* skill = db::GetSkill(1610);
                    fn_80063D3C(atn::DrawHelper::instance_, &mPosition, 0xFFFF0000,
                                mStatus.mUnkE8.mUnk28 + skill->mUnk40, 0.0f);
                }
                break;
            case 7:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    mUnk14F0 = 0;
                    mUnk14F4 = 0;
                    mUnk590 = BattleTask::instance_->GetHitId();
                    mModel.ClearMotion(2, 0.0f);
                    mActionMode = 0;
                    SetControlMode(3);
                    mUnk15F0++;
                }
                if (mModel.GetMotionFrame(0) >= 35.0f && mModel.GetMotionFrame(0) <= 38.0f) {
                    fn_80144710();
                    const db::Skill* skill = db::GetSkill(1611);
                    BattleTask::instance_->Attack(this, skill, mUnk590, 0.0f, 30, -1);
                }
                if (mDebugDisp != 0) {
                    const db::Skill* skill = db::GetSkill(1611);
                    fn_80063D3C(atn::DrawHelper::instance_, &mPosition, 0xFFFF0000,
                                mStatus.mUnkE8.mUnk28 + skill->mUnk40, 0.0f);
                }
                break;
            case 2:
                vfunc57();
                break;
            case 6:
                fn_80301DDC();
                break;
            case 8:
                fn_803026F0();
                break;
            case 9:
                fn_80302B84();
                break;
            case 10:
                fn_80302F94();
                break;
            case 11:
                fn_803041C8();
                break;
            case 12:
                fn_80304718();
                break;
            case 13:
                if (mUnk14F4 > mRollWait) {
                    mUnk15EC = 0;
                    mUnk14F0 = 0;
                    mUnk14F4 = 0;
                    mUnk590 = BattleTask::instance_->GetHitId();
                    mModel.ClearMotion(2, 0.0f);
                    mActionMode = 0;
                    SetControlMode(3);
                    mUnk15F0++;
                }
                break;
            default:
                fn_802FF800();
                fn_802FFFF8();
                break;
        }
    }
    fn_8014C540();
    fn_80145334();
    if (mUnk15B8) {
        fn_80304FC0();
    }
    if (mDebugDisp != 0) {
        fn_80063D3C(atn::DrawHelper::instance_, &mPosition, 0xFFFFFF00, mBaseRadius, 0.0f);
        if (atn::Keyboard::GetInstance()->Press(atn::Keyboard::PORT_0, 'P')) {
            fn_803010BC();
        }
        if (atn::Keyboard::GetInstance()->Press(atn::Keyboard::PORT_0, 'M')) {
            fn_8030073C();
        }
        if (atn::Keyboard::GetInstance()->Press(atn::Keyboard::PORT_0, 'L')) {
            mUnk14F0 = 0;
            mUnk14F4 = 0;
            mUnk590 = BattleTask::instance_->GetHitId();
            mModel.ClearMotion(2, 0.0f);
            mActionMode = 7;
            SetControlMode(3);
            mModel.SetUnk34C(1);
            mModel.SetUnk20(0, 1.0f);
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 327, 0.0f, 0, 0, 0.1f, 1);
            wchar_t text[0x100];
            memset(text, 0, sizeof(text));
            const wchar_t* format = lbl_8087F1E4->GetText(161);
            atn::swprintf(text, format, mUnk60->mName);
            BattleTask::instance_->fn_80109828((const char*)text);
        }
        if (atn::Keyboard::GetInstance()->Press(atn::Keyboard::PORT_0, 'J')) {
            mUnk14F0 = 0;
            mUnk14F4 = 0;
            mUnk590 = BattleTask::instance_->GetHitId();
            mModel.ClearMotion(2, 0.0f);
            mActionMode = 9;
            SetControlMode(3);
            mModel.SetUnk34C(1);
            mModel.SetUnk20(0, 1.0f);
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 323, 0.0f, 0, 0, 0.1f, 1);
            wchar_t text[0x100];
            memset(text, 0, sizeof(text));
            const wchar_t* format = lbl_8087F1E4->GetText(162);
            atn::swprintf(text, format, mUnk60->mName);
            BattleTask::instance_->fn_80109828((const char*)text);
        }
        if (atn::Keyboard::GetInstance()->Press(atn::Keyboard::PORT_0, 'H')) {
            const GameScene::Point* point = mUnk150C[0];
            mPosition = point->mPosition;
            mRotation.y = point->mRotationY;
            mRotation.z = 0.0f;
            mRotation.x = 0.0f;
            mUnk14F0 = 0;
            mUnk14F4 = 0;
            mUnk590 = BattleTask::instance_->GetHitId();
            mModel.ClearMotion(2, 0.0f);
            mActionMode = 0;
            SetControlMode(3);
            mUnk15F0++;
        }
        if (!mUnk166A) {
            fn_80063200(atn::DrawHelper::instance_, mUnk1608.x, mUnk1608.y, mUnk1608.z, 1000.0f, 10.0f, 1, 0xFF0000FF);
        }
        char text[0x20];
        sprintf(text, "%3f %3f %3f", mRotation.x, mRotation.y, mRotation.z);
        atn::DrawHelper::instance_->DrawFont(100.0f, 100.0f, 1000.0f, 15.0f, 15.0f, text, 0xFF0000FF, true, 1, 0.0f,
                                             false);
        if (fn_80304B40()) {
            char mark[8];
            sprintf(mark, "!");
            atn::DrawHelper::instance_->DrawFont(300.0f, 100.0f, 1000.0f, 10.0f, 10.0f, mark, 0xFFFF0000, true, 1, 0.0f,
                                                 false);
        }
        fn_80063D3C(atn::DrawHelper::instance_, &mUnk1618, 0xFFFFFFFF, 10.0f, 1000.0f);
        atn::Vector3 end = mUnk1618 + mUnk15F4;
        fn_800638B0(atn::DrawHelper::instance_, &mUnk1618, &end, 1000.0f, -1.0f, 0xFFFFFFFF);
        if (mUnk1668) {
            fn_80063D3C(atn::DrawHelper::instance_, &mUnk1518->mPosition, 0xFF000000, mBaseRadius, 10000.0f);
        }
    }
}

void Em309Ghoul::Damaged(AttackInfo& info, int a) {
    if ((info.mUnk40 == 1 && mActionMode != 10) || info.mSkill->mId == 308) {
        if (info.mUnk40 == 1) {
            fn_80376254(GameTask::instance_, 3, 5);
        }
        info.mUnk0C |= 0x800;
        if (info.mSkill->mId == 308) {
            GameTask::instance_->SetLocalFlag(6, 1);
        }
        if (mActionMode == 1 || (mActionMode == 6 && mUnk14F0 == 1) || mActionMode == 7 || mActionMode == 8 ||
            mActionMode == 10 || mActionMode == 12) {
            info.mUnk10 *= 0.0f;
        }
        fn_80151448(info);
        DamagedSub(info);
        if ((mStatus.mUnk0C & 0x20) == 0x20) {
            return;
        }
        if (mActionMode != 10 && mActionMode != 11 && mActionMode != 12) {
            atn::Vector3 direction = mPosition - info.mAttacker->mPosition;
            direction.y = 0.0f;
            direction.fn_800F7FF0();
            if (mUnk1518 != 0) {
                // Turns the direction towards the line between the current point and the centre.
                atn::Vector3 line = mUnk1608 - mUnk1518->mPosition;
                line.y = 0.0f;
                line.fn_800F7FF0();
                float dot = line.fn_801A03E8(direction);
                if (atn::fn_80011220(dot) < 0.70710677f) {
                    direction = direction * 1.2f + line * (dot >= 0.0f ? 1.0f : -1.0f);
                    direction.fn_800F7FF0();
                }
            }
            mUnk15CC = atn::fn_80011034(direction);
            mUnk15CC.x = 0.0f;
            mUnk15CC.z = 0.0f;
            mUnk15CC.y = atn::NormalizeAngle(mUnk15CC.y);
            fn_80300AD8();
        }
        atn::EffectManager::instance_->PlayEfp(mUnk1594, &mModel, 1.0f);
        mUnk14F8 = 1;
    } else {
        if (mActionMode == 12 && (mUnk14F0 == 0 || (mUnk14F0 == 1 && mModel.GetMotionFrame(0) < 40.0f))) {
            info.mUnk0C |= 0x80;
            info.mUnk10 *= 0.0f;
            mModel.SetUnk34C(2);
            mModel.SetUnk20(1, 1.0f);
            mModel.SetMotionSpeed(1, 1.0f);
            mModel.SetMotion(1, 56, 0.0f, 0, 1, 0.1f, 1);
        } else {
            info.mUnk10 *= 0.0f;
        }
        fn_80151448(info);
        DamagedSub(info);
    }
}

void Em309Ghoul::DamagedSub(AttackInfo& info) {
    mUnk14FC += info.mUnk64.mUnk04;
    if (mCtrlMode == 6 && mUnk560 == 22 && (mActionMode == 1 || mActionMode == 6 || mActionMode == 8)) {
        mActionMode = 0;
        mUnk14F0 = 0;
        mUnk14F4 = 0;
    }
    if ((mStatus.mUnk0C & 0x20) == 0x20) {
        if (mActionMode == 12) {
            SetDead();
            mUnk14F0 = 0;
            mUnk14F4 = 0;
            mUnk590 = BattleTask::instance_->GetHitId();
            mModel.ClearMotion(2, 0.0f);
            mActionMode = 2;
            SetControlMode(3);
            mModel.SetUnk34C(1);
            mModel.SetUnk20(0, 1.0f);
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 55, 0.0f, 0, 0, 0.1f, 1);
            mUnk1684 = true;
            mUnk1688 = 0.0f;
            GameTask::instance_->SetGlobalFlag(0xD0, 1, 0);
            atn::EffectManager::instance_->GroupClear(this, 0x131, 1);
            fn_800EB7A0();
        } else {
            atn::EffectManager::instance_->GroupClear(this, 0x190, 1);
            SetDead();
            mUnk14F0 = 0;
            mUnk14F4 = 0;
            mUnk590 = BattleTask::instance_->GetHitId();
            mModel.ClearMotion(2, 0.0f);
            mActionMode = 2;
            SetControlMode(3);
            mModel.SetUnk34C(1);
            mModel.SetUnk20(0, 1.0f);
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 46, 0.0f, 0, 0, 0.1f, 1);
            mUnk1684 = false;
            mUnk1688 = 0.0f;
            GameTask::instance_->SetGlobalFlag(0xD0, 1, 0);
            fn_800EB7A0();
        }
    }
}

void Em309Ghoul::InitDamageSphere() {
    DamageSphere sphere;
    sphere.mRadius = 10.0f;
    sphere.mPosition = mPosition + mUnk5A4;
    sphere.mPosition.y += sphere.mRadius;
    sphere.mUnk00 = 4;
    mDamageSpheres.push_back(sphere);

    sphere.mRadius = mHeadSpeareRadius;
    sphere.mPosition = mModel.GetNodeMatrix("spine1")->GetTranslation();
    sphere.mPosition.y += mHeadSpeareOfs;
    sphere.mUnk00 = 2;
    sphere.mUnk00 |= 9;
    mDamageSpheres.push_back(sphere);

    sphere.mRadius = 0.7f * mHeadSpeareRadius;
    sphere.mPosition = mModel.GetNodeMatrix("spine1")->GetTranslation();
    sphere.mPosition.y += 0.7f * mHeadSpeareOfs;
    sphere.mUnk00 = 1;
    sphere.mUnk00 |= 12;
    mDamageSpheres.push_back(sphere);
    mUnk12A8_20 = 0;
}

void Em309Ghoul::UpdateDamageSphere() {
    if (mDamageSpheres.size() != 0) {
        mDamageSpheres[0].mRadius = 10.0f;
        mDamageSpheres[0].mPosition = mPosition + mUnk5A4;
        mDamageSpheres[0].mPosition.y += mDamageSpheres[0].mRadius;
        mDamageSpheres[1].mRadius = mHeadSpeareRadius;
        mDamageSpheres[1].mPosition = mModel.GetNodeMatrix("spine1")->GetTranslation();
        mDamageSpheres[1].mPosition.y += mHeadSpeareOfs;
        mDamageSpheres[2].mRadius = 0.7f * mHeadSpeareRadius;
        mDamageSpheres[2].mPosition = mModel.GetNodeMatrix("spine1")->GetTranslation();
        mDamageSpheres[2].mPosition.y += 0.5f * mHeadSpeareOfs;
    }
    if (mDebugDisp != 0) {
        fn_80063D3C(atn::DrawHelper::instance_, &mDamageSpheres[1].mPosition, 0xFFFF00FF, 20.0f, 1000.0f);
    }
}

atn::Vector3 Em309Ghoul::GetTargetPosition(int a) const {
    atn::Vector3 position(mPosition);
    if (a == 0) {
        position = mPosition;
    } else if (GameTask::instance_->GetLocalFlag(0xA1) == 0) {
        position = mPosition;
    } else {
        position = mDamageSpheres[1].mPosition;
    }
    return position;
}

void Em309Ghoul::SetDead() {
    ClearConditionEffect();
    fn_8012DD70(&mStatus);
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    mUnkFC0 = 0;
    mUnk1434 = 80;
    mUnk15B0 = 30;
    if (GameTask::instance_ != 0 && GameTask::instance_->fn_80375184() && mType == 2) {
        fn_801092C8(BattleTask::instance_, 6, this, 0, 0);
    }
}

void Em309Ghoul::UpdateCollision() {
    mUnk620 = mUnk5B0;
    mUnk614 = mPosition + mUnk5A4;
    mUnk614.y += mUnk620;
    atn::Vector3 start(mPosition.x, mPosition.y, mPosition.z);
    atn::Vector3 end;
    end = start;
    end.y += 1.5f * mUnk5B0;
    mColliCapsule.Set(start, end, mUnk5B0);
}

void Em309Ghoul::fn_802FF6C4() {
    mAIData.mPrevTarget = mAIData.mTarget;
    if (fn_80304B40()) {
        mUnk1524++;
    } else {
        mUnk1524 = 0;
    }
    PlayerTask* leader = PlayerManager::instance_->GetHead();
    if (mUnk1524 >= mUnk16F8) {
        mUnk1454 = 0;
        mUnk14EC = leader;
    } else {
        mUnk1454 = 1;
        mUnk14EC = mAIData.mTarget;
    }
    BattleTask::HateStruct* hate = BattleTask::instance_->GetHateStruct(this);
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        int index = hate->fn_80108378(player);
        if (index >= 0) {
            if (mUnk1524 >= mUnk16F8) {
                hate->mUnk128[index] = player == leader ? 1.0f : 0.0f;
            } else {
                hate->mUnk128[index] = 1.0f;
            }
        }
    }
    mAIData.mTarget = mUnk14EC;
}

void Em309Ghoul::fn_802FF800() {
    float speed = 0.0f;
    float moveSpeed = 1.0f;
    int isTurn = 0;
    atn::Vector3 rotation(mRotation);
    atn::Vector3 position(mPosition);
    atn::Vector3 target;
    target = mUnk14EC->mPosition;
    atn::Vector3 difference = target - mPosition;
    float distance = difference.fn_8000D3A4();
    if (mCtrlMode == 7) {
        fn_80126214(&mPointMove);
        atn::Vector3 move(mPointMove.GetUnk58());
        speed = move.fn_8000D3A4();
        if (speed > 0.0001f) {
            float limit = -100.0f;
            if (mUnk14F8 == 2) {
                limit = 25.0f;
            }
            if (distance < limit) {
                speed = 0.0f;
                rotation = atn::fn_80011034(difference.GetNormalize());
                fn_80127D8C(&mPointMove, 0, 0, 0);
            } else {
                rotation = atn::fn_80011034(move.GetNormalize());
                if (atn::fn_80011220(rotation.y - mRotation.y) > (float)M_PI / 10.0f && speed < 0.0001f) {
                    speed = 1.0f;
                    isTurn = 1;
                }
            }
        } else {
            rotation = mRotation;
        }
    } else if (mCtrlMode == 3) {
        if (mActionMode == 0) {
            rotation = atn::fn_80011034(difference.GetNormalize());
            if (atn::fn_80011220(rotation.y - mRotation.y) > (float)M_PI / 10.0f && speed < 0.0001f) {
                speed = 1.0f;
                isTurn = 1;
            }
        }
    } else if (mCtrlMode == 6) {
        fn_8013A258();
        return;
    }
    fn_8013CB68(speed, rotation, moveSpeed, 1);
    if (isTurn) {
        mPosition = position;
    }
}

void Em309Ghoul::fn_802FFFF8() {
    if (mCtrlMode == 6 && mUnk560 == 22) {
        return;
    }
    GameTask::GetInstance()->GetScene();  // the result is not used
    PlayerTask* leader = PlayerManager::GetInstance()->GetHead();
    float targetPointDistance = 1e16f;
    float pointDistance = 1e16f;
    float targetDistance = 1e16f;
    float targetAngle = 1e16f;
    float leaderDistance = 1e16f;
    float leaderAngle = 1e16f;
    if (mUnk150C != 0 && mUnk14EC != 0) {
        if (mUnk1518 != 0) {
            atn::Vector3 difference = mUnk14EC->GetPosition() - mUnk1518->mPosition;
            difference.y = 0.0f;
            targetPointDistance = difference.fn_8000D3A4();
            pointDistance = (mPosition - mUnk1518->mPosition).fn_801C3910();
        }
        if (mUnk14EC != 0) {
            atn::Vector3 difference = mUnk14EC->GetPosition() - mPosition;
            targetDistance = difference.fn_801C3910();
            targetAngle = atn::NormalizeAngle(atn::fn_80011034(difference).y - mRotation.y);
        }
        if (leader != 0) {
            atn::Vector3 difference = leader->GetPosition() - mPosition;
            leaderDistance = difference.fn_801C3910();
            leaderAngle = atn::NormalizeAngle(atn::fn_80011034(difference).y - mRotation.y);
        }
    }
    if (mUnk14F8 == 0) {
        if (mUnk1520 > mStayTime) {
            mUnk14F8 = 1;
            return;
        }
    } else if (pointDistance < 10.0f) {
        mUnk14F8 = 2;
    } else if (mUnk15F0 > mAttackTime) {
        mUnk14F8 = 1;
    }

    int move;
    if (mUnk1668) {
        move = 0;
    } else if (mUnk14F8 == 0) {
        if (pointDistance > 15.0f) {
            move = 2;
        } else {
            move = 3;
        }
    } else if (mUnk14F8 == 1) {
        int isSame = 0;
        float distance1 = (mUnk150C[1]->mPosition - mUnk14EC->GetPosition()).fn_8000D3A4();
        float distance2 = (mUnk150C[2]->mPosition - mUnk14EC->GetPosition()).fn_8000D3A4();
        if (distance1 < distance2) {
            if (mUnk1518->mId == mUnk150C[1]->mId && pointDistance < 70.0f) {
                isSame = 1;
                mUnk1518 = mUnk150C[1];
                mUnk151C++;
            } else {
                mUnk151C = 0;
                mUnk1518 = mUnk150C[1];
            }
        } else {
            if (mUnk1518->mId == mUnk150C[2]->mId && pointDistance < 70.0f) {
                isSame = 1;
                mUnk1518 = mUnk150C[2];
                mUnk151C++;
            } else {
                mUnk151C = 0;
                mUnk1518 = mUnk150C[2];
            }
        }
        if (isSame) {
            move = 3;
        } else {
            move = 2;
        }
    } else {
        move = mUnk14F8 == 2;
    }

    int attack = 0;
    if (mUnk14F8 == 0) {
        if (mUnk14F4 > mWaitTime && pointDistance < 20.0f) {
            if (targetDistance < 0.7f * db::GetSkill(1610)->mUnk58) {
                attack = 1;
            } else if (atn::fn_80013404(targetAngle)) {
                attack = 3;
            }
        }
    } else if (fn_80304B40()) {
        if (mUnk14EC == leader) {
            if (leaderDistance < 40.0f && atn::fn_80013404(leaderAngle) < atn::math::DegreeToRadian(60.0f)) {
                attack = 2;
            }
        } else if (leaderDistance < 50.0f && atn::fn_80013404(leaderAngle) < atn::math::DegreeToRadian(60.0f)) {
            attack = 2;
        } else if (targetPointDistance < mBaseRadius) {
            if (targetDistance < 0.7f * db::GetSkill(1610)->mUnk58 &&
                atn::fn_80013404(targetAngle) < db::GetSkill(1610)->mUnk50) {
                attack = 1;
            }
        } else if (atn::fn_80013404(targetAngle) < atn::math::DegreeToRadian(30.0f)) {
            attack = 3;
        }
    } else if (mUnk14F4 > mWaitTime) {
        if (targetPointDistance < mBaseRadius) {
            if (targetDistance < 0.7f * db::GetSkill(1610)->mUnk58 &&
                atn::fn_80013404(targetAngle) < db::GetSkill(1610)->mUnk50) {
                attack = 1;
            }
        } else if (atn::fn_80013404(targetAngle) < atn::math::DegreeToRadian(30.0f)) {
            attack = 3;
        }
    }

    if (attack == 0 && (mCtrlMode < 6 || mCtrlMode > 7)) {
        if (move == 0) {
            fn_80127D8C(&mPointMove, 0, 0, 0);
        } else if (move == 1) {
            fn_80170A20(mUnk14EC, -1.0f, 0);
        } else if (move == 2) {
            fn_8017039C(mUnk1518->mId, 0);
        } else if (move == 3) {
            fn_8017039C(mUnk1518->mId, 0);
        }
    }
    if (attack > 0) {
        SetControlMode(3);
    }
    if (attack == 1) {
        fn_80300654();
    } else if (attack == 2) {
        fn_803009F4();
    } else if (attack == 3) {
        fn_8030073C();
    }
}

void Em309Ghoul::fn_80300654() {
    mUnk14F0 = 0;
    mUnk14F4 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mModel.ClearMotion(2, 0.0f);
    mActionMode = 1;
    SetControlMode(3);
    mModel.SetUnk34C(1);
    mModel.SetUnk20(0, 1.0f);
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 342, 0.0f, 0, 0, 0.1f, 1);
    wchar_t text[0x100];
    memset(text, 0, sizeof(text));
    atn::swprintf(text, lbl_8087F1E4->GetText(160), mUnk60->mName);
    BattleTask::instance_->fn_80109828((const char*)text);
}

void Em309Ghoul::fn_8030073C() {
    mUnk14F0 = 0;
    mUnk14F4 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mModel.ClearMotion(2, 0.0f);
    mActionMode = 6;
    SetControlMode(3);
    mModel.SetUnk34C(1);
    mModel.SetUnk20(0, 1.0f);
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 325, 0.0f, 0, 0, 0.1f, 1);
    if (mUnk14EC != 0) {
        mRotation = atn::fn_80011034(mUnk14EC->mPosition - mPosition);
    }
}

void Em309Ghoul::fn_803009F4() {
    mUnk14F0 = 0;
    mUnk14F4 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mModel.ClearMotion(2, 0.0f);
    mActionMode = 9;
    SetControlMode(3);
    mModel.SetUnk34C(1);
    mModel.SetUnk20(0, 1.0f);
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 323, 0.0f, 0, 0, 0.1f, 1);
    wchar_t text[0x100];
    memset(text, 0, sizeof(text));
    atn::swprintf(text, lbl_8087F1E4->GetText(162), mUnk60->mName);
    BattleTask::instance_->fn_80109828((const char*)text);
}

void Em309Ghoul::fn_80300AD8() {
    mUnk14F0 = 0;
    mUnk14F4 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mModel.ClearMotion(2, 0.0f);
    mActionMode = 10;
    SetControlMode(3);
    mModel.SetUnk34C(1);
    mModel.SetUnk20(0, 1.0f);
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 330, 0.0f, 0, 0, 0.1f, 1);
    mUnk15D8.Set(0.0f, 0.0f, mDamageRollingSpeed);
    atn::Matrix3x4 matrix = atn::EulerMatrix(mUnk15CC);
    mUnk15D8.fn_80011410(matrix);
    mRotation = mUnk15CC;
    mUnk15C8 = 1;
    GameTask::instance_->SetLocalFlag(0xA4, 1);
    wchar_t text[0x100];
    memset(text, 0, sizeof(text));
    atn::swprintf(text, lbl_8087F1E4->GetText(163), mUnk60->mName);
    BattleTask::instance_->fn_80109828((const char*)text);
    if (mUnk12A5_40) {
        GameTask::instance_->SetLocalFlag(0xA7, 1);
    }
    fn_80232B7C(this, 0x190);
    atn::EffectManager::instance_->PlayEfp(mUnk15A0, &mModel, 1.0f);
}

void Em309Ghoul::fn_80300DF4() {
    mUnk14F0 = 0;
    mUnk14F4 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mModel.ClearMotion(2, 0.0f);
    mActionMode = 11;
    SetControlMode(3);
    mModel.SetUnk34C(1);
    mModel.SetUnk20(0, 1.0f);
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 330, 0.0f, 0, 0, 0.1f, 1);
    mUnk15D8.Set(0.0f, 0.0f, 0.0f);
    atn::Matrix3x4 matrix = atn::EulerMatrix(mRotation);
    mUnk15D8.fn_80011410(matrix);
    mUnk15CC = mRotation;
    mUnk15C8 = 0;
    mUnk15C4 = false;
    GameTask::instance_->SetLocalFlag(0xA4, 1);
    GameTask::instance_->SetLocalFlag(0xA5, 1);
    fn_80232B7C(this, 0x190);
    atn::EffectManager::instance_->PlayEfp(mUnk15A0, &mModel, 1.0f);
}

void Em309Ghoul::fn_803010BC() {
    mUnk14F0 = 0;
    mUnk14F4 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mModel.ClearMotion(2, 0.0f);
    mActionMode = 12;
    SetControlMode(3);
    mModel.SetUnk34C(1);
    mModel.SetUnk20(0, 1.0f);
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 333, 0.0f, 0, 0, 0.1f, 1);
    fn_8017A300(mUnk1670);
    wchar_t text[0x100];
    memset(text, 0, sizeof(text));
    atn::swprintf(text, lbl_8087F1E4->GetText(164), mUnk60->mName);
    BattleTask::instance_->fn_80109828((const char*)text);
    atn::swprintf(text, lbl_8087F1E4->GetText(165), mUnk60->mName);
    BattleTask::instance_->fn_80109828((const char*)text);
    if (mUnk12A5_40) {
        GameTask::instance_->SetLocalFlag(0xA8, 1);
    }
}

void Em309Ghoul::fn_80301200() {
    mUnk14F0 = 0;
    mUnk14F4 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mModel.ClearMotion(2, 0.0f);
    mActionMode = 13;
    SetControlMode(3);
    mModel.SetUnk34C(1);
    mModel.SetUnk20(0, 1.0f);
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 2, 0.0f, 1, 0, 0.1f, 1);
    GameTask::instance_->SetLocalFlag(0xA3, 1);
}

void Em309Ghoul::vfunc57() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mColliCapsule.ClearFlags(1);
        mUnk12A4_02 = 1;
        if (mUnk1434 > 0) {
            mUnk1434--;
            if (mUnk1434 == 60) {
                atn::EffectManager::instance_->GroupClear(this, 0x12C, 1);
                if (db::GetSkill(4002) != 0) {
                    fn_80232B7C(0, 0);
                    atn::EffectManager::instance_->PlayEfp(mUnk1534, &mModel, 1.0f);
                    atn::SE::Play("SE_EM309_001", mPosition, 1.0f, 0, -1);
                    BattleTask::instance_->GetHitId();
                }
            } else if (mUnk1434 == 50) {
                fn_8016E4C4(0);
            }
        } else {
            GameTask::instance_->SetGlobalFlag(0xD0, 0, 0);
            atn::RenderConfig::instance_->mFrameStep = 1.0f;
            mUnk12A6_80 = 1;
            fn_801765D8();
            fn_800EE360();
        }
    } else {
        atn::RenderConfig::instance_->mFrameStep = 0.5f;
        if (mUnk15B0 > 0) {
            mUnk15B0--;
            if (mUnk15B0 == 0) {
                fn_80232B7C(this, 0x12C);
                atn::EffectManager::instance_->PlayEfp(mUnk1528, &mModel, 1.0f);
            }
        }
        if (mUnk1684) {
            if (mModel.GetMotionFrame(0) >= 16.0f && mModel.GetMotionFrame(0) < 17.0f) {
                fn_80232B7C(this, 0x12D);
                atn::EffectManager::instance_->PlayEfp(mUnk157C, mPosition, lbl_807C7030, 1.0f);
            }
        } else {
            mPosition.z = -30.0f;
            mPosition.y = 0.0f;
            if (mPosition.x < 750.0f) {
                mRotation.y = (float)M_PI / 2.0f;
            } else if (mPosition.x > 880.0f) {
                mRotation.y = -(float)M_PI / 2.0f;
            } else if (atn::NormalizeAngle((float)M_PI / 2.0f - mRotation.y) <
                       atn::NormalizeAngle(-(float)M_PI / 2.0f - mRotation.y)) {
                mRotation.y = (float)M_PI / 2.0f;
            } else {
                mRotation.y = -(float)M_PI / 2.0f;
            }
            mRotation.x = 0.0f;
            mRotation.z = 0.0f;
            fn_80144710();
        }
    }

    // Camera of the scene, relative to the model.
    XscaCamera* anim = fn_805BDCC0(mUnk1674[mUnk1684].GetXsca(), 0);
    atn::Camera camera(GameTask::GetInstance()->mCamera.mUnk1F4);
    atn::Matrix3x4 matrix;
    atn::Vector3 position;
    atn::Vector3 target;
    fn_805BF414(anim, &position, 1, 2, 3, mUnk1688);
    fn_805BF414(anim, &target, 7, 8, 9, mUnk1688);
    matrix = mModel.mUnk008.mMtx;
    if (mUnk1684) {
        matrix = matrix * atn::RotMatrix('y', (float)M_PI);
    }
    position.fn_80011410(matrix);
    target.fn_80011410(matrix);
    atn::ColliEntry entry;
    if (fn_8004ED34(lbl_8087EE98, &entry, &target, &position, 0x80000008, 0, 0)) {
        position = entry.mUnk04;
    } else if (mModel.GetMotionFrame(0) > mModel.GetMotionFrame(0)) {
        float step = atn::RenderConfig::instance_->mFrameStep;
        mUnk1688 += 0.5f * step;
    } else {
        float step = atn::RenderConfig::instance_->mFrameStep;
        mUnk1688 += step;
    }
    camera.SetPosition(position);
    camera.SetTarget(target);
    float angle = atn::math::DegreeToRadian(fn_805BF208(anim, 0, mUnk1688));
    float aspectRate = camera.mAspectRate;
    camera.SetAngleOfView(2.0f * (float)atan((float)tan(0.5f * angle) / aspectRate));
    atn::Vector3 rotation;
    atn::Vector3 up(0.0f, 1.0f, 0.0f);
    fn_805BF414(anim, &rotation, 4, 5, 6, mUnk1688);
    up.fn_80011410(atn::RotMatrix('z', atn::math::DegreeToRadian(rotation.z)));
    camera.SetUpVector(up);
    camera.CalcMatrix();
    atn::RenderManager::instance_->SetCamera(camera);
}

void Em309Ghoul::fn_80301DDC() {
    if (mUnk14F0 == 0) {
        if (mUnk14F4 > mChargeTime) {
            mUnk14F4 = 0;
            mUnk14F0 = 1;
            mModel.SetUnk34C(1);
            mModel.SetUnk20(0, 1.0f);
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 327, 0.0f, 0, 0, 0.1f, 1);
            fn_80232B7C(this, 0x12E);
            atn::EffectManager::instance_->PlayEfp(mUnk1540, &mModel, 1.0f);
            fn_80232B7C(this, 0x140);
            atn::EffectManager::instance_->PlayEfp(mUnk1558, &mModel, 1.0f);
            wchar_t text[0x100];
            memset(text, 0, sizeof(text));
            atn::swprintf(text, lbl_8087F1E4->GetText(166), mUnk60->mName);
            BattleTask::instance_->fn_80109828((const char*)text);
        }
        if (mModel.mMotionSets[0].mMotionNo == 325 && mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mModel.SetUnk34C(1);
            mModel.SetUnk20(0, 1.0f);
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 326, 0.0f, 1, 0, 0.1f, 1);
        }
    } else if (mUnk14F0 == 1) {
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mUnk14F0 = 0;
            mUnk14F4 = 0;
            mUnk590 = BattleTask::instance_->GetHitId();
            mModel.ClearMotion(2, 0.0f);
            mActionMode = 0;
            SetControlMode(3);
            mUnk15F0++;
        }
        if (mUnk14F4 == 40) {
            mUnk15B8 = true;
        }
        if (mDebugDisp != 0) {
            atn::Vector3 left(0.0f, 0.0f, mShakeLength);
            left.fn_80011410(atn::EulerMatrix(mRotation));
            left.fn_80011410(atn::RotMatrix('y', atn::math::DegreeToRadian(-mShakeRot / 2.0f)));
            atn::Vector3 right(0.0f, 0.0f, mShakeLength);
            right.fn_80011410(atn::EulerMatrix(mRotation));
            right.fn_80011410(atn::RotMatrix('y', atn::math::DegreeToRadian(mShakeRot / 2.0f)));
            atn::DrawHelper::instance_->DrawLine(mPosition, left + mPosition, 100.0f,
                                                 atn::Color(1.0f, 1.0f, 1.0f, 1.0f).ToArgb());
            atn::DrawHelper::instance_->DrawLine(mPosition, right + mPosition, 100.0f,
                                                 atn::Color(1.0f, 1.0f, 1.0f, 1.0f).ToArgb());
        }
    }
}

void Em309Ghoul::fn_803026F0() {
    if (mUnk14F0 == 0) {
        if (mUnk14F4 > mChargeTime) {
            mUnk14F4 = 0;
            mUnk14F0 = 1;
            mModel.SetUnk34C(1);
            mModel.SetUnk20(0, 1.0f);
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 327, 0.0f, 0, 0, 0.1f, 1);
        }
        if (mModel.mMotionSets[0].mMotionNo == 325 && mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mModel.SetUnk34C(1);
            mModel.SetUnk20(0, 1.0f);
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 326, 0.0f, 1, 0, 0.1f, 1);
        }
    } else if (mUnk14F0 == 1) {
        atn::Vector3 direction(0.0f, 0.0f, 5.0f);
        atn::Matrix3x4 matrix = atn::EulerMatrix(mRotation);
        direction.fn_80011410(matrix);
        if ((float)mUnk14F4 > 30.0f) {
            mUnk14F4 = 0;
            atn::EffectManager::instance_->GroupClear(this, mUnk15B4, 0);
            mUnk15B4 = 1000;
            mUnk14F0 = 0;
            mUnk14F4 = 0;
            mUnk590 = BattleTask::instance_->GetHitId();
            mModel.ClearMotion(2, 0.0f);
            mActionMode = 0;
            SetControlMode(3);
            mUnk15F0++;
        } else {
            BattleTask* battle = BattleTask::instance_;
            battle->Explode(this, db::GetSkill(1612), battle->GetHitId(), mPosition + direction * mUnk14F4, mRotation,
                            0.0f, 0, 30, -1, -1, 1.0f);
            atn::EffectManager::instance_->GroupClear(this, mUnk15B4, 0);
            fn_80232B7C(this, ++mUnk15B4);
            atn::EffectManager::instance_->PlayEfp(mUnk1558, mPosition + direction * mUnk14F4, mRotation, 1.0f);
        }
    }
}

void Em309Ghoul::fn_80302B84() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk14F0 = 0;
        mUnk14F4 = 0;
        mUnk590 = BattleTask::instance_->GetHitId();
        mModel.ClearMotion(2, 0.0f);
        mActionMode = 0;
        SetControlMode(3);
        mUnk15F0++;
    }
    if (mModel.GetMotionFrame(0) >= 32.0f && mModel.GetMotionFrame(0) <= 45.0f) {
        atn::Vector3 hand = mModel.GetNodeMatrix("righthand")->GetTranslation();
        hand.y -= mJumpTgtOfsetY;
        atn::Vector3 difference = hand - PlayerManager::instance_->GetHead()->mPosition;
        float distance = difference.fn_801C3910();
        atn::Vector3 rotation(PlayerManager::instance_->GetHead()->mRotation);
        float angle = atn::NormalizeAngle(rotation.y - mRotation.y);
        atn::Vector3 offset(0.0f, 0.0f, 0.0f);
        if (atn::fn_80011220(angle) > (float)M_PI / 2.0f) {
            offset.x = 5.0f;
        } else {
            offset.x = -5.0f;
        }
        atn::Matrix3x4 matrix;
        SetEulerYXZ(matrix, rotation);
        offset.fn_80011410(matrix);
        if (distance < 20.0f) {
            BattleTask* battle = BattleTask::instance_;
            battle->Explode(this, db::GetSkill(1614), 1000, PlayerManager::instance_->GetHead()->mPosition + offset,
                            mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
        }
        mRotation.y += atn::math::DegreeToRadian(180.0f / 28.0f);
        if (mDebugDisp != 0) {
            fn_80063D3C(atn::DrawHelper::instance_, &hand, 0xFFFF0000, 10.0f, 10000.0f);
        }
    }
}

void Em309Ghoul::fn_80302F94() {
    int isHoming = 1;
    GameTask::instance_->SetUnk8A0(this);
    float rollingRot = mDamageRollingRot;
    float speed = 0.0f;
    if (mUnk15C8 != 0) {
        rollingRot = mDamageRollingRot;
    }
    if (mUnk14F0 == 0) {
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mRotation = mUnk15CC;
            mUnk15D8.x = 0.0f;
            mUnk15D8.y = 0.0f;
            mUnk15D8.z = speed;
            atn::Matrix3x4 matrix = atn::EulerMatrix(mRotation);
            mUnk15D8.fn_80011410(matrix);
            mUnk14F0 = 0;
            mModel.SetUnk34C(1);
            mModel.SetUnk20(0, 1.0f);
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 331, 0.0f, 1, 0, 0.1f, 1);
            mUnk14F4 = 0;
        }
        float rate = 1.0f;
        if (mModel.mMotionSets[0].mMotionNo == 330) {
            // The start of the roll: turns, rises and gets faster.
            float angle = atn::NormalizeAngle(mUnk15CC.y - mRotation.y);
            if (angle > 0.0f) {
                mRotation.y -= angle / mModel.GetMotionEndFrame(0);
            } else {
                mRotation.y += angle / mModel.GetMotionEndFrame(0);
            }
            if (mRotation.y < angle / mModel.GetMotionEndFrame(0) &&
                mRotation.y > -1.0f * (angle / mModel.GetMotionEndFrame(0))) {
                mRotation.y = mUnk15CC.y;
            }
            if (mModel.GetMotionFrame(0) >= 7.99999f) {
                rate = (mModel.GetMotionFrame(0) - 8.0f) / (mModel.GetMotionEndFrame(0) - 8.0f);
            } else {
                rate = 0.0f;
            }
            if (speed < 10.0f) {
                speed += 10.0f / mModel.GetMotionEndFrame(0);
            } else {
                speed = 10.0f;
            }
        } else {
            speed = 10.0f;
        }
        mUnk15D8.x = 0.0f;
        mUnk15D8.y = 0.0f;
        mUnk15D8.z = speed;
        atn::Vector3 rotation;
        rotation.x = 0.0f;
        rotation.y = mRotation.y;
        rotation.z = 0.0f;
        atn::Matrix3x4 matrix = atn::EulerMatrix(rotation);
        mUnk15D8.fn_80011410(matrix);

        int isHit = 0;
        atn::ColliEntry entry;
        atn::Sphere sphere;
        sphere.mCenter = mPosition;
        sphere.mCenter.y += 16.0f * (1.0f - rate);
        sphere.mRadius = mColliRadius;
        if (fn_8004D388(lbl_8087EE98, &entry, &sphere.mCenter, &mUnk15D8, sphere.mRadius, 0x80000000, &mColliCapsule,
                        0) &&
            (entry.mUnk3C & 0x20) == 0x20) {
            // Bounces off a wall, more and more towards the centre.
            atn::SE::Play("SE_EM309_016", entry.mPosition, 1.0f, 0, -1);
            atn::Vector3 direction;
            atn::Vector3 end = sphere.mCenter + mUnk15D8.GetNormalize() * 50.0f;
            atn::ColliEntry wall;
            if (fn_8004ED34(lbl_8087EE98, &wall, &sphere.mCenter, &end, 0x80000000, 0, 0)) {
                direction = mUnk15D8;
                direction.y = 0.0f;
                direction.fn_80011410(atn::RotMatrix(wall.mUnk28, (float)M_PI));
                direction = -direction;
                direction.fn_800F7FF0();
            } else {
                atn::Vector3 next = sphere.mCenter + mUnk15D8;
                direction = entry.mPosition - next;
                direction.y = 0.0f;
                direction.fn_800F7FF0();
            }
            mPosition = entry.mPosition;
            mPosition.y -= 16.0f * (1.0f - rate);
            isHit = 1;
            atn::Vector3 homing = mUnk1608 - mPosition;
            homing.y = 0.0f;
            homing.fn_800F7FF0();
            if (mUnk15E4 >= 5) {
                float dot = homing.fn_801A03E8(direction);
                if (dot > 0.9659258f) {
                    direction = homing;
                } else if (dot < 0.0f) {
                    direction = atn::Lerp(direction, -homing, (mUnk15E4 - 5) / 5.0f);
                } else {
                    direction = atn::Lerp(direction, homing, (mUnk15E4 - 5) / 5.0f);
                }
            }
            mUnk15CC.y = atn::fn_80011034(direction).y;
            mRotation = mUnk15CC;
            mUnk15CC.y = mRotation.y;
            atn::Vector3 rotation;
            rotation.x = 0.0f;
            rotation.y = mRotation.y;
            rotation.z = 0.0f;
            atn::Matrix3x4 matrix = atn::EulerMatrix(rotation);
            mUnk15D8.x = 0.0f;
            mUnk15D8.y = 0.0f;
            mUnk15D8.z = 25.0f + speed;
            mUnk15D8.fn_80011410(matrix);
            mUnk1618 = entry.mPosition;
            mUnk15F4 = mUnk15D8;
            GameTask::GetInstance()->GetCamera().SetShake(1, 0.5f, 0.5f);
            mUnk15E4++;
        }
        if (mUnk15E4 > 5 && isHoming) {
            atn::Vector3 difference = mUnk1608 - mPosition;
            float distance = difference.fn_801C3910();
            if (distance < 30.0f) {
                mUnk14F4 = 0;
                atn::Vector3 target;
                target = mUnk1608;
                atn::Vector3 targetRotation(0.0f, 0.0f, 0.0f);
                if (mUnk1600 != 0) {
                    targetRotation.x = 0.0f;
                    targetRotation.y = (float)M_PI + targetRotation.y;
                    targetRotation.z = 0.0f;
                }
                mUnk15CC = targetRotation - mRotation;
                mUnk15CC.y = atn::NormalizeAngle(mUnk15CC.y);
                mUnk15D8 = (target - mPosition) / 21.0f;
                mUnk15D8.y = 0.0f;
                mUnk14F0 = 1;
                GameTask::GetInstance()->GetCamera().SetShake(30, 1.0f, 0.8f);
                mUnk14F4 = 0;
                mUnk15E4 = 0;
            } else {
                if (!isHit) {
                    mPosition += mUnk15D8;
                }
                mRotation.x += atn::math::DegreeToRadian(rollingRot);
            }
        } else {
            if (!isHit) {
                mPosition += mUnk15D8;
            }
            mRotation.x += atn::math::DegreeToRadian(rollingRot);
        }
        mPosition.y = 16.0f * rate;
        if (mModel.mMotionSets[0].mMotionNo == 330) {
            mRotation.x = 0.0f;
        }
        if (mUnk14F4 > mNoHitFrame) {
            atn::Vector3 hips = mModel.GetNodeMatrix("hips")->GetTranslation();
            BattleTask* battle = BattleTask::instance_;
            battle->Explode(this, db::GetSkill(1613), 1000, hips, mRotation, 0.0f, 0, mHitLag, -1, -1, 1.0f);
        }
    } else if (mUnk14F0 == 1) {
        mRotation.y = (float)M_PI + mUnk1600->mRotationY;
        mRotation.x = 0.0f;
        mRotation.z = 0.0f;
        mPosition = mUnk1608;
        mPosition.y += 16.0f;
        fn_803010BC();
        atn::EffectManager::instance_->GroupClear(this, 0x190, 1);
        fn_80232B7C(this, 0x130);
        atn::EffectManager::instance_->PlayEfp(mUnk1564, mUnk1614->GetCurrentModel(), 1.0f);
        GameTask::instance_->SetLocalFlag(0xA4, 0);
    }
}

void Em309Ghoul::fn_803041C8() {
    float rollingRot = mAttackRollingRot;
    atn::Vector3 target(0.0f, 0.0f, 0.0f);
    if (mUnk1604 != 0) {
        target = mUnk1604->mPosition;
    }
    atn::Vector3 toTarget = atn::fn_80011034((target - mUnk1608).GetNormalize());
    atn::Vector3 toCenter = atn::fn_80011034((mUnk1608 - target).GetNormalize());
    if (mUnk14F0 == 0) {
        mRotation.y = mUnk1600->mRotationY;
        float rate;
        if (mModel.GetMotionFrame(0) >= 7.99999f) {
            rate = (mModel.GetMotionFrame(0) - 8.0f) / (mModel.GetMotionEndFrame(0) - 8.0f);
        } else {
            rate = 0.0f;
        }
        mPosition.y += 16.0f * rate;
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mModel.SetUnk34C(1);
            mModel.SetUnk20(0, 1.0f);
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 331, 0.0f, 1, 0, 0.1f, 1);
            atn::Vector3 rotation1 = atn::fn_80011034((target - mPosition).GetNormalize());
            atn::Vector3 rotation2 = atn::fn_80011034((mUnk1608 - mPosition).GetNormalize());
            mUnk1624 = 2;
            mRotation.y = rotation1.y;
            atn::Vector3 rotation(mRotation);
            rotation.x = 0.0f;
            mUnk15D8.Set(0.0f, 0.0f, mAttackRollingSpeed);
            atn::Matrix3x4 matrix = atn::EulerMatrix(rotation);
            mUnk15D8.fn_80011410(matrix);
            mUnk1518 = mUnk150C[mUnk1628];
            if (mUnk1628 == 1) {
                mUnk1628 = 2;
            } else {
                mUnk1628 = 1;
            }
            mPosition.y = 16.0f;
            mUnk14F0 = 1;
            GameTask::GetInstance()->GetCamera().SetShake(1, 0.5f, 0.5f);
        }
    } else if (mUnk14F0 == 1) {
        int isHit = 0;
        mPosition += mUnk15D8;
        mPosition.y = 16.0f;
        mRotation.x += atn::math::DegreeToRadian(rollingRot);
        if (mUnk1624 == 0) {
            atn::Vector3 difference = mUnk1518->mPosition - mPosition;
            if (difference.fn_801C3910() < 20.0f) {
                mPosition = mUnk1518->mPosition;
                mRotation.x = 0.0f;
                fn_80301200();
                fn_800F7FA0()->GroupClear(this, 0x190, 1);
                GameTask::GetInstance()->SetLocalFlag(0xA4, 0);
            }
        } else if (mUnk1624 == 1) {
            atn::Vector3 difference = mUnk1608 - mPosition;
            if (difference.fn_801C3910() < 20.0f) {
                mRotation.y = toTarget.y;
                mPosition = mUnk1608;
                mUnk1624 = 2;
                isHit = 1;
                mUnk15E4++;
            }
        } else if (mUnk1624 == 2) {
            atn::Vector3 difference = target - mPosition;
            if (difference.fn_801C3910() < 20.0f) {
                mRotation.y = toCenter.y;
                mPosition = target;
                mUnk1624 = 1;
                isHit = 1;
                mUnk15E4++;
            }
        }
        if (mUnk15E4 > 2) {
            atn::Vector3 difference = mUnk1518->mPosition - mPosition;
            mRotation.y = atn::fn_80011034(difference.GetNormalize()).y;
            isHit = 1;
            mUnk1624 = 0;
            mUnk15E4 = 0;
        }
        if (isHit) {
            atn::SE::Play("SE_EM309_016", mPosition, 1.0f, 0, -1);
            atn::Vector3 rotation(mRotation);
            rotation.x = 0.0f;
            mUnk15D8.Set(0.0f, 0.0f, mAttackRollingSpeed);
            atn::Matrix3x4 matrix = atn::EulerMatrix(rotation);
            mUnk15D8.fn_80011410(matrix);
            mUnk15D8.y = 0.0f;
            GameTask::GetInstance()->GetCamera().SetShake(1, 0.5f, 0.5f);
        }
        atn::Vector3 hips = mModel.GetNodeMatrix("hips")->GetTranslation();
        const db::Skill* skill = db::GetSkill(1613);
        BattleTask::GetInstance()->Explode(this, skill, 1000, hips, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
    }
}

void Em309Ghoul::fn_80304718() {
    if (mUnk14F0 == 0) {
        if (mModel.mMotionSets[0].mMotionNo == 333) {
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                mModel.SetUnk34C(1);
                mModel.SetUnk20(0, 1.0f);
                mModel.SetMotionSpeed(0, 1.0f);
                mModel.SetMotion(0, 334, 0.0f, 1, 0, 0.1f, 1);
                fn_80232B7C(this, 0x131);
                atn::EffectManager::instance_->PlayEfp(mUnk1570, mUnk1614->GetCurrentModel(), 1.0f);
                return;
            }
            if (mModel.GetMotionFrame(0) <= 10.0f) {
                mPosition.y -= 18.0f / 11.0f;
            }
        }
        if (mUnk14F4 > mFitTime * 30) {
            fn_8017A300(mUnk166C);
            fn_80300DF4();
            atn::EffectManager::instance_->GroupClear(this, 0x131, 1);
            GameTask::instance_->SetLocalFlag(0xA2, 1);
            mUnk14F4 = 0;
        }
    } else if (mUnk14F0 == 1) {
        if (mModel.GetMotionFrame(0) > mModel.GetMotionEndFrame(0)) {
            mPosition.y = 0.0f;
            if (mUnk15C8 == 1) {
                fn_80300DF4();
                mUnk14F8 = 2;
                mUnk15EC = 0;
            } else {
                fn_80300DF4();
            }
            mUnk15F0 = 1;
        }
        if (mModel.GetMotionFrame(0) >= 19.0f && mModel.GetMotionFrame(0) < 20.0f) {
            atn::EffectManager::instance_->GroupClear(this, 0x131, 1);
            fn_80232B7C(this, 0x132);
            atn::EffectManager::instance_->PlayEfp(mUnk157C, mUnk1614->GetCurrentModel(), 1.0f);
            fn_8017A300(db::GetCharaParam("em_dg010Boss"));
            fn_8014C540();
        }
        if (mModel.GetMotionFrame(0) >= 25.0f && mModel.GetMotionFrame(0) < 26.0f) {
            mModel.SetUnk34C(1);
            mModel.SetUnk20(0, 1.0f);
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 330, 0.0f, 0, 0, 0.1f, 1);
        }
        mRotation.y += 2.0f * (float)M_PI / (1.0f + mModel.GetMotionEndFrame(0));
        GameScene* scene = GameTask::instance_->mUnk10D8;
        atn::Vector3 move(0.0f, 0.0f, 50.0f / mModel.GetMotionEndFrame(0));
        move.fn_80011410(atn::RotMatrix('y', scene->FindPoint(901)->mRotationY));
        mPosition -= move;
    }
}

bool Em309Ghoul::fn_80304B40() {
    PlayerTask* player = PlayerManager::instance_->GetHead();
    atn::Vector2 own(mPosition.x, mPosition.z);
    atn::Vector2 target(0.0f, 0.0f);
    if (player == 0) {
        return false;
    }
    target.Set(player->mPosition.x, player->mPosition.z);
    for (int i = 0; i < 2; i++) {
        if (Cross(mUnk1638[i][1] - mUnk1638[i][0], target - mUnk1638[i][0]) *
                    Cross(mUnk1638[i][1] - mUnk1638[i][0], own - mUnk1638[i][0]) <
                0.0f &&
            Cross(target - own, mUnk1638[i][0] - own) * Cross(target - own, mUnk1638[i][1] - own) < 0.0f) {
            mUnk1658 = player;
            return true;
        }
        if (mDebugDisp != 0) {
            atn::Vector3 lines[2][2];
            for (int j = 0; j < 2; j++) {
                lines[j][0].Set(mUnk1638[j][0].x, 30.0f, mUnk1638[j][0].y);
                lines[j][1].Set(mUnk1638[j][1].x, 30.0f, mUnk1638[j][1].y);
                atn::DrawHelper::instance_->DrawLine(lines[j][0], lines[j][1], 5000.0f,
                                                     atn::Color(255.0f, 0.0f, 0.0f, 255.0f).ToArgb());
                atn::DrawHelper::instance_->DrawLine(player->mPosition, mPosition, 1000.0f,
                                                     atn::Color(0.0f, 0.0f, 255.0f, 255.0f).ToArgb());
            }
        }
    }
    return false;
}

void Em309Ghoul::fn_80304FC0() {
    if (mUnk15BC > 90) {
        mUnk15BC = 0;
        mUnk15B8 = false;
        for (int i = 1000; i < mUnk15B4; i++) {
            atn::EffectManager::instance_->GroupClear(this, i, 0);
        }
        atn::EffectManager::instance_->GroupClear(this, 0x66, 0);
        mUnk15B4 = 1000;
    } else {
        atn::Vector3 center(0.0f, 0.0f, 10.0f);
        atn::Vector3 left(0.0f, 0.0f, 10.0f);
        atn::Vector3 right(0.0f, 0.0f, 10.0f);
        atn::Matrix3x4 matrix = atn::EulerMatrix(mRotation);
        center.fn_80011410(matrix);
        atn::Vector3 leftRotation(mRotation);
        leftRotation.y += (float)M_PI / 24.0f;
        atn::Matrix3x4 leftMatrix = atn::EulerMatrix(leftRotation);
        left.fn_80011410(leftMatrix);
        atn::Vector3 rightRotation(mRotation);
        rightRotation.y += -(float)M_PI / 24.0f;
        atn::Matrix3x4 rightMatrix = atn::EulerMatrix(rightRotation);
        right.fn_80011410(rightMatrix);
        center = center * mUnk15BC;
        left = center * mUnk15BC;
        right = center * mUnk15BC;
        center.y = 10.0f;
        left.y = 10.0f;
        right.y = 10.0f;
        BattleTask::GetInstance()->Explode(this, db::GetSkill(1612), 2000, mPosition + center, mRotation, 0.0f, 0, 30, -1,
                                       -1, 1.0f);
        BattleTask::GetInstance()->Explode(this, db::GetSkill(1612), 2000, mPosition + left, leftRotation, 0.0f, 0, 30, -1,
                                       -1, 1.0f);
        BattleTask::GetInstance()->Explode(this, db::GetSkill(1612), 2000, mPosition + right, rightRotation, 0.0f, 0, 30,
                                       -1, -1, 1.0f);
        if (mUnk15BC % 2 == 0) {
            atn::EffectManager::instance_->GroupClear(this, mUnk15B4 - 3, 1);
        }
        mUnk15BC++;
    }
}

void Em309Ghoul::fn_803057A8() {
    atn::MindowsFolder* folder = mUnk168C.CreateFolder("em309_ghoul");
    folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
    folder->AddInt("WaitTime", &mWaitTime, 0, 3000, 30, 0, 0);
    folder->AddInt("StayTime", &mStayTime, 0, 299970, 30, 0, 0);
    folder->AddFloat("BaseRadius", &mBaseRadius, 10.0f, 1000.0f, 10.0f, 0, 0);
    folder->AddInt("ChargeTime", &mChargeTime, 0, 3000, 30, 0, 0);
    folder->AddFloat("ShakeRot", &mShakeRot, 0.0f, 180.0f, 10.0f, 0, 0);
    folder->AddFloat("ShakeGap", &mShakeGap, 0.0f, 180.0f, 10.0f, 0, 0);
    folder->AddFloat("ShakeLength", &mShakeLength, 0.0f, 300.0f, 10.0f, 0, 0);
    folder->AddInt("AllDirCharaNum", &mAllDirCharaNum, 0, 5, 1, 0, 0);
    folder->AddInt("AllDirCharaNum", &mAllDirCharaNum, 0, 5, 1, 0, 0);
    folder->AddFloat("AttackLenge", &mAttackLenge, 0.0f, 100.0f, 0.1f, 0, 0);
    folder->AddFloat("DamageRollingSpeed", &mDamageRollingSpeed, 0.0f, 100.0f, 0.1f, 0, 0);
    folder->AddFloat("DamageRollingRot", &mDamageRollingRot, 0.0f, 180.0f, 0.1f, 0, 0);
    folder->AddFloat("AttackRollingSpeed", &mAttackRollingSpeed, 0.0f, 100.0f, 0.1f, 0, 0);
    folder->AddFloat("AttackRollingRot", &mAttackRollingRot, 0.0f, 180.0f, 0.1f, 0, 0);
    folder->AddBool("AttackKey", &mAttackKey, 0, 0);
    folder->AddInt("RollTime", &mRollTime, 0, 9999, 1, 0, 0);
    folder->AddInt("AttackTime", &mAttackTime, 0, 9999, 1, 0, 0);
    folder->AddInt("RollWait", &mRollWait, 0, 9999, 1, 0, 0);
    folder->AddInt("FitTime", &mFitTime, 0, 99, 1, 0, 0);
    folder->AddFloat("ColliRadius", &mColliRadius, 0.0f, 100.0f, 0.1f, 0, 0);
    folder->AddInt("NoHitFrame", &mNoHitFrame, 0, 9999, 1, 0, 0);
    folder->AddInt("HitLag", &mHitLag, 0, 9999, 1, 0, 0);
    folder->AddFloat("headSpeareRadius", &mHeadSpeareRadius, 0.0f, 100.0f, 0.1f, 0, 0);
    folder->AddFloat("headSpeareOfs", &mHeadSpeareOfs, 0.0f, 100.0f, 0.1f, 0, 0);
    folder->AddFloat("JumpTgtOfsetY", &mJumpTgtOfsetY, 0.0f, 100.0f, 0.1f, 0, 0);
}

void Em309Ghoul::Draw() {
    BattleCharaTask::Draw();
    if (mDebugDisp != 0) {
        atn::Vector3 end = mUnk15D8 * 100.0f + mPosition;
        fn_800638B0(atn::DrawHelper::instance_, &mPosition, &end, 1000.0f, -1.0f, 0xFF0000FF);
        fn_80063D3C(atn::DrawHelper::instance_, &mUnk1608, 0xFFFFFFFF, mColliRadius, 1000.0f);
    }
}
