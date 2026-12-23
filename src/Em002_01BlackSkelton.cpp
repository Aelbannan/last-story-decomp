#include "Em002_01BlackSkelton.h"

#include <math.h>

#include "BattleTask.h"
#include "FriendManager.h"
#include "GameTask.h"
#include "GimmickCommon.h"
#include "GimmickManager.h"
#include "PlayerTask.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "chr/ControlBase.h"
#include "db/CharaParam.h"

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
void fn_80105BD8(BattleTask* battle, atn::Model* model);
void fn_801092C8(BattleTask* battle, int message, CharaTask* chara, int a, int b);
void fn_80126214(CharaPointMove* pointMove);
void fn_8012D8B8(CharaStatus* status);
void fn_80170F20(CharaTask* chara, const atn::Vector3* position, int a, float b, float c);
void fn_8017547C(CharaTask* chara, CharaTask* target);
void fn_80175A38(CharaTask* chara);
}

// Local flag that is set to the id of the character. The names are descriptive.
struct CharaFlag {
    int mFlag;     // +0x00
    int mCharaId;  // +0x04
};

static const CharaFlag lbl_807433F0[3][6] = {
    {{200, 100401}, {201, 100201}, {202, 0}, {203, 101101}, {204, 100601}, {205, 0}},
    {{200, 0}, {201, 100401}, {202, 100201}, {203, 0}, {204, 101101}, {205, 100601}},
    {{200, 100601}, {201, 0}, {202, 100401}, {203, 100201}, {204, 0}, {205, 101101}},
};

static inline atn::Vector3 GetRotation(const atn::Vector3& direction) {
    atn::Vector3 rotation(direction);
    atn::DirectionToRotation(rotation);
    return rotation;
}

// Turns a vector around the y axis.
static inline void RotateY(atn::Vector3& v, float angle) {
    atn::Matrix3x4 matrix = atn::RotMatrix('y', angle);
    PSMTXMultVec(matrix.m, (const Vec*)&v, (Vec*)&v);
}

inline void Em002_01BlackSkelton::ChangeAction(int action) {
    mUnk14B0 = 0;
    mUnk14B4 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mActionMode = action;
}

inline void Em002_01BlackSkelton::StartWait() {
    ChangeAction(0);
    mUnk12A6_80 = 1;
    mUnk12A4_02 = 1;
    mUnk14CC = 60;
}

Em002_01BlackSkelton::Em002_01BlackSkelton(atn::Task* parent, int charaId)
    : EnemyTask(parent, charaId), mUnk14B8(0), mUnk14CC(0) {
    mUnk14BC.clear();
    mUnk14D0.LoadRequest("/effect/ef_uc023.efp");
}

Em002_01BlackSkelton::~Em002_01BlackSkelton() {}

bool Em002_01BlackSkelton::Query() {
    if (!fn_8013655C() && !mUnk14D0.IsLoading()) {
        StartWait();
        mUnk14A8_04 = 0;
        mUnk14BC.clear();
        mStatus.mUnk18 |= 0x40;
        mStatus.mUnk18 |= 0x80;
        mStatus.mUnk18 |= 0x100;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0x1;
        mStatus.mUnk18 |= 0x4000;
        mStatus.mUnk18 |= 0x8000;
        mStatus.mUnk18 |= 0x1000000;
        mStatus.mUnk18 |= 0x2000000;
        mUnk54C |= 0x1000000;
        return true;
    }
    return false;
}

void Em002_01BlackSkelton::LoopExecute() {
    fn_8014C540();
    int visible = 0;
    if (mAIData.mUnkC0 == 0) {
        mPosition = atn::Vector3(0.0f, 1000.0f, 0.0f);
        fn_80144710();
        mActionMode = 0;
        SetControlMode(0);
        mUnk14BC.clear();
    } else if (mAIData.mUnkC0 == 1) {
        switch (mActionMode) {
        case 0:
            fn_80247DA4();
            break;
        case 1:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0) && mUnk14B8 != 0) {
                ChangeAction(2);
                fn_8017547C(this, mUnk14B8);
                switch (db::GetPlayerTypeFromCharaId(mUnk14B8->mCharaId)) {
                case 2:
                    GameTask::instance_->SetLocalFlag(240, 1);
                    break;
                case 6:
                    GameTask::instance_->SetLocalFlag(241, 1);
                    break;
                case 4:
                    GameTask::instance_->SetLocalFlag(242, 1);
                    break;
                case 11:
                    GameTask::instance_->SetLocalFlag(243, 1);
                    break;
                }
            }
            visible = 1;
            break;
        case 2:
            fn_80247FB0();
            visible = 1;
            break;
        case 3:
            fn_8024845C();
            visible = 1;
            break;
        case 4:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                mColliCapsule.ClearFlags(1);
                if (mUnk1434 > 0) {
                    mUnk1434--;
                    if (mUnk1434 == 15) {
                        fn_80105BD8(BattleTask::instance_, &mModel);
                        StopModelEfp(1);
                    }
                } else {
                    StartWait();
                }
            }
            visible = 1;
            break;
        }
    }
    mStatus.ClearCondition(0x20);
    GameTask::instance_->SetLocalFlag(7, visible);
    if (visible) {
        mUnk54C &= ~0x2000;
    } else {
        mUnk54C |= 0x2000;
    }
    std::vector<PlayerTask*>::iterator it = mUnk14BC.begin();
    while (it != mUnk14BC.end()) {
        if (((*it)->mStatus.mUnk0C & 0x20) != 0x20) {
            it = mUnk14BC.erase(it);
        } else {
            ++it;
        }
    }
    fn_80145334();
}

void Em002_01BlackSkelton::Draw() {
    if (mActionMode != 0) {
        fn_80149A30();
    }
}

void Em002_01BlackSkelton::Damaged(AttackInfo& info, int a) {
    if (mActionMode == 0 || mActionMode == 3 || mActionMode == 4) {
        return;
    }
    info.mUnk90 = 0;
    info.mUnk88 = -1;
    info.mUnk84 = 0;
    DamagedSub(info);
}

void Em002_01BlackSkelton::DamagedSub(AttackInfo& info) {
    fn_80248A4C(1);
}

void Em002_01BlackSkelton::fn_80247C68(CharaTask* chara) {
    int index = GameTask::instance_->GetLocalFlag(206);
    if (index < 0) {
        index = 0;
    }
    if (index > 2) {
        index = 2;
    }
    int charaId = chara->mCharaId;
    const CharaFlag* flags = lbl_807433F0[index];
    bool found = false;
    for (int i = 0; i < 6; i++) {
        if (charaId == flags[i].mCharaId) {
            GameTask::instance_->SetLocalFlag(flags[i].mFlag, charaId);
            found = true;
            break;
        }
    }
    if (found) {
        int count = GameTask::instance_->GetLocalFlag(35);
        if (count == 0) {
            for (int i = 0; i < 6; i++) {
                if (charaId != flags[i].mCharaId) {
                    GameTask::instance_->SetLocalFlag(flags[i].mFlag, 0);
                }
                if (flags[i].mCharaId < 0) {
                    GameTask::instance_->SetLocalFlag(flags[i].mFlag, 25);
                }
            }
        }
        GameTask::instance_->SetLocalFlag(35, count + 1);
    }
}

void Em002_01BlackSkelton::fn_80247DA4() {
    mPosition = atn::Vector3(0.0f, 1000.0f, 0.0f);
    fn_80144710();
    if (mUnk14CC > 0) {
        mUnk14CC--;
        return;
    }
    PlayerTask* target = 0;
    for (PlayerTask* chara = FriendManager::instance_->GetFriendTop(); chara != 0; chara = chara->GetNext()) {
        bool dragged = false;
        for (unsigned int i = 0; i < mUnk14BC.size(); i++) {
            if (mUnk14BC[i] == chara) {
                dragged = true;
            }
        }
        if (!dragged && chara->IsUnkA() && (chara->mUnk54C & 0x2000) != 0x2000 && chara->mUnkC54 != 0 &&
            (chara->mStatus.mUnk0C & 0x20) == 0x20 && chara->fn_8015EB2C()) {
            target = chara;
            break;
        }
    }
    if (target != 0) {
        GimmickCommon* nearest = 0;
        float nearestLength = 1.0e16f;
        for (GimmickCommon* gimmick = GimmickManager::instance_->GetHead(); gimmick != 0; gimmick = gimmick->mNext) {
            if (gimmick->Slot22() && gimmick->mKind == 29) {
                float length = (gimmick->mPosition - target->mPosition).GetSquareLength();
                if (length < nearestLength) {
                    nearest = gimmick;
                    nearestLength = length;
                }
            }
        }
        if (nearest != 0) {
            fn_80248854(target, nearest);
        }
    }
}

void Em002_01BlackSkelton::fn_80247FB0() {
    if (mUnk14B0 == 0) {
        if (mControl && mControl->VFunc01()) {
            mControl.reset();
        }
        if (mControl.get() == 0) {
            if (mUnk14C8 != 0 && mUnkF54 != 0) {
                mUnk14B0 = 1;
                atn::Vector3 position(0.0f, 0.0f, 5.0f);
                RotateY(position, mUnk14C8->mRotation.y);
                position += mUnk14C8->mPosition;
                fn_80170F20(this, &position, 0, -1.0f * mUnk14C8->mRotation.y, -1.0f);
            } else {
                fn_80248A4C(0);
            }
        }
    } else if (mUnk14B0 == 1) {
        atn::Vector3 rotation = mRotation;
        fn_80126214(&mPointMove);
        atn::Vector3 velocity = mPointMove.mUnk58;
        float speed = velocity.fn_8000D3A4();
        if (speed > 1.0f) {
            rotation = GetRotation(velocity.GetNormalize());
            ControlActionSub(speed, rotation, 1.0f, 0);
        } else {
            mColliCapsule.ClearFlags(1);
            ChangeAction(3);
            gmk::ScriptParam param(4);
            mUnk14C8->ScriptTrigger(&param);
        }
    }
}

void Em002_01BlackSkelton::fn_8024845C() {
    atn::Vector3 position(0.0f, 0.0f, -50.0f);
    RotateY(position, mUnk14C8->mRotation.y);
    position += mUnk14C8->mPosition;
    atn::Vector3 move(position.x - mPosition.x, 0.0f, position.z - mPosition.z);
    float length = move.fn_8000D3A4();
    if (length > 0.0001f) {
        if (length > 0.4f) {
            move.fn_800F7FF0();
            move *= 0.4f;
        }
        mPosition += move;
        mRotation = GetRotation(move.GetNormalize());
        mRotation.y += M_PI;
    } else {
        fn_8012D8B8(&mUnkF54->mStatus);
        switch (db::GetPlayerTypeFromCharaId(mUnkF54->mCharaId)) {
        case 2:
            GameTask::instance_->SetLocalFlag(30, 1);
            break;
        case 6:
            GameTask::instance_->SetLocalFlag(31, 1);
            break;
        case 4:
            GameTask::instance_->SetLocalFlag(32, 1);
            break;
        case 11:
            GameTask::instance_->SetLocalFlag(33, 1);
            break;
        }
        fn_80247C68(mUnkF54);
        fn_80248A4C(0);
    }
}

void Em002_01BlackSkelton::fn_80248854(PlayerTask* chara, GimmickCommon* gimmick) {
    if (chara == 0) {
        return;
    }
    ChangeAction(1);
    mUnk14B8 = chara;
    mUnk14C8 = gimmick;
    mColliCapsule.SetFlags(1);
    mUnk12A6_80 = 0;
    mUnk12A4_02 = 0;
    fn_8012D8B8(&mStatus);
    atn::Vector3 offset(0.0f, 0.0f, 12.0f);
    RotateY(offset, chara->mRotation.y);
    mRotation = chara->mRotation;
    mRotation.y += M_PI;
    mPosition = chara->mPosition + offset;
    fn_80145334();
    gmk::ScriptParam param(3);
    mUnk14C8->ScriptTrigger(&param);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotion(0, 43, 1.0f, 0, 0, 0.1f, 1);
    mModel.SetMotionSpeed(0, 1.0f);
    atn::EffectManager::instance_->PlayEfp(mUnk14D0, &mModel, 1.0f);
}

void Em002_01BlackSkelton::fn_80248A4C(int damaged) {
    ChangeAction(4);
    ClearConditionEffect();
    fn_80178A6C();
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    mUnkFC0 = 0;
    mUnk1434 = 30;
    if (damaged && GameTask::instance_ != 0 && GameTask::instance_->fn_80375184()) {
        fn_801092C8(BattleTask::instance_, 6, this, 0, 0);
    }
    if (mUnkF54 != 0) {
        fn_80175A38(this);
        if (mUnk14B8 != 0) {
            mUnk14BC.push_back(mUnk14B8);
        }
    }
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotion(0, 46, 0.0f, 0, 0, 0.1f, 1);
    mModel.SetMotionSpeed(0, 1.0f);
    gmk::ScriptParam param(2);
    mUnk14C8->ScriptTrigger(&param);
    mUnk14B8 = 0;
    mUnk14C8 = 0;
}
