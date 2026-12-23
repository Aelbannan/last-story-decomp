#include "Em314Ivy.h"

#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "GameTask.h"
#include "GameVoice.h"
#include "GimmickCommon.h"
#include "Inventory.h"
#include "PlayerManager.h"
#include "atn/Color.h"
#include "atn/Csv.h"
#include "atn/DrawHelper.h"
#include "atn/MatrixUtil.h"
#include "atn/Mindows.h"
#include "atn/MindowsFolder.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "chr/ControlCaught.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
// Draws a circle on the ground.
void fn_80062C8C(atn::DrawHelper* helper, int divisions, float x, float y, float z, float rotation, float radius,
                 float height, unsigned int color);
void fn_80097E80(atn::Model* model, int a);
// Shows the damage of a skill that hits without an attack.
void fn_800FD658(BattleTask* battle, CharaTask* attacker, CharaTask* target, const db::Skill* skill, int hitId, int a,
                 int b);
// Plays an effect by its number.
void fn_80107168(BattleTask* battle, int effect, int a, int b, const atn::ModelBase* model, const atn::Vector3& position,
                 const atn::Vector3& rotation, const atn::Color& color, float scale);
void fn_801092C8(BattleTask* battle, int message, int a, int amount, int b);  // adds a line to the LogMessageTask
void fn_8012D8B8(CharaStatus* status);
float fn_8012DB04(const CharaStatus* status);  // factor of the speed
void fn_8012DD70(CharaStatus* status);
void fn_80140588(CharaTask* chara, const atn::Vector3& rotation, float distance, float speed);
// Starts chr::ControlCaught.
void fn_801595BC(CharaTask* chara, const atn::Matrix3x4* point, int a, int motionNo, int b);
void fn_8015AC48(CharaTask* chara, int a);         // starts chr::ControlRelease
atn::Vector3 fn_801781B0(const CharaTask* chara);  // middle of the collision capsule
unsigned short fn_803CD958(const GameScene::UnkA0* route, int index);  // number at an index of the runs
void fn_8044D6AC(Inventory* inventory, int amount);                    // takes money away
}

// Rotation around x and y that points along a direction.
static inline atn::Vector3 GetRotation(const atn::Vector3& direction) {
    atn::Vector3 rotation(direction);
    atn::DirectionToRotation(rotation);
    return rotation;
}

// Action after it was hit: it hides at once if it holds nobody that has to be thrown away.
inline int Em314Ivy::GetReleaseMode() const {
    if (mUnk14E4 == 0 || (mUnk14E4->IsUnkD() && mRandomPosition)) {
        return 8;
    }
    return 13;
}

// While it hides nothing can hit it.
inline void Em314Ivy::StoreDamageSpheres() {
    if (!mDamageSpheres.empty()) {
        mUnk1510.clear();
        for (int i = 0; i < mDamageSpheres.size(); i++) {
            mUnk1510.push_back(mDamageSpheres[i]);
        }
        mDamageSpheres.clear();
    }
}

inline void Em314Ivy::RestoreDamageSpheres() {
    if (!mUnk1510.empty()) {
        mDamageSpheres.clear();
        for (int i = 0; i < mUnk1510.size(); i++) {
            mDamageSpheres.push_back(mUnk1510[i]);
        }
        mUnk1510.clear();
    }
}

inline void Em314Ivy::UpdateColliCapsule(const char* nodeName) {
    atn::Vector3 position = mPosition;
    const atn::Matrix3x4* reference = mModel.GetNodeMatrix(nodeName);
    if (reference != 0) {
        position = reference->GetTranslation();
    }
    mUnk620 = mUnk5B0;
    mUnk614 = position + mUnk5A4;
    mUnk614.y += mUnk620;
    atn::Vector3 start = mUnk614;
    atn::Vector3 end = start;
    end.y += mUnk5B4 - 2.0f * mUnk620;
    mColliCapsule.Set(start, end, mUnk620);
}

atn::SoundHandle fn_80310314(int no, const atn::Vector3& position) {
    static const char* const names[] = {"SE_EM314_004"};
    return atn::SE::Play(names[no], position, 1.0f, 0, -1);
}

Em314Ivy::Em314Ivy(atn::Task* parent, const gs::NpcSetPoint* point)
    : SpecialEnemyBase(parent, point),
      mUnk14D4(0.0f, point->mRotationY, 0.0f),
      mUnk14E0(1e16f),
      mUnk14E4(0),
      mSkillId(0),
      mHideWaitFrame(0),
      mReleaseWaitFrame(0),
      mHoldDamageInterval(0),
      mReleaseForce(0.0f),
      mAppearDistance(0.0f),
      mHideDistance(0.0f),
      mCatchDistance(0.0f),
      mUnk150C(0),
      mRandomPosition(1),
      mUnk15A4(0),
      mUnk15A8(0),
      mStrong(0),
      mDebugDisp(0) {
    char name[0x100];
    char path[0x100];
    // Both texts end with two zeros in the pool, here and in the same constructor of the other special enemies.
    if (fn_805A3D6C(name, point->mUserData)) {
        sprintf(path, "/database/chara/special/%s\0", name);
    } else {
        sprintf(path, "/database/chara/special/db_em314_00_00.csv\0");
    }
    mUnk14B4.VFunc01(path);
}

Em314Ivy::~Em314Ivy() {}

bool Em314Ivy::Query() {
    if (fn_8013655C()) {
        return false;
    }
    if (mUnk1438 != 0 && !mUnk1438->IsQueriedTask()) {
        return false;
    }
    if (mUnk14B4.IsLoading()) {
        return false;
    }
    fn_80310C64((const char*)mUnk14B4.GetBuffer(), mUnk14B4.GetSize());
    if (mUnk1438 != 0) {
        mUnk1438->SetTaskPause(0);
        mUnk1438->FreezeTask();
    }
    fn_80310C64((const char*)mUnk14B4.GetBuffer(), mUnk14B4.GetSize());
    vfunc61();

    // Collects the points of the scene that are connected with the nearest one, then the neighbours of those.
    GameScene* scene = GameTask::instance_ != 0 ? GameTask::instance_->mUnk10D8 : 0;
    if (scene != 0) {
        int no = scene->fn_803C1560(mPosition, 0, 0, mAIData.mPointMove.mUnkA0, -1.0f, 1);
        if (no > 0) {
            int count = scene->mUnk74;
            mUnk151C.push_back(&scene->mUnk98[no - 1]);
            for (int i = 1; i <= count; i++) {
                if (mUnk151C.full()) {
                    break;
                }
                if (i == fn_803CD958(&scene->mUnkA0[no - 1], i - 1)) {
                    mUnk151C.push_back(&scene->mUnk98[i - 1]);
                }
            }
            atn::static_vector<const GameScene::Unk98*, 32> neighbors;
            for (int i = 0; i < mUnk151C.size(); i++) {
                const GameScene::Unk98* from = mUnk151C[i];
                for (int j = 1; j < count; j++) {
                    if (neighbors.full()) {
                        break;
                    }
                    const GameScene::Unk98* point = &scene->mUnk98[j - 1];
                    int found = 0;
                    for (int k = 0; k < mUnk151C.size(); k++) {
                        if (mUnk151C[k] == point) {
                            found = 1;
                            break;
                        }
                    }
                    if (!found && j == fn_803CD958(&scene->mUnkA0[from->mUnk10 - 1], j - 1)) {
                        neighbors.push_back(point);
                    }
                }
            }
            for (int i = 0; i < neighbors.size(); i++) {
                if (mUnk151C.full()) {
                    break;
                }
                mUnk151C.push_back(neighbors[i]);
            }
        }
    }
    mUnk1454 = 0;
    mStatus.mUnk18 |= 0x1C0;
    mStatus.mUnk18 |= 0x1C010;
    mStatus.mUnk18 |= 0x2000000;
    mUnk14A8_04 = 0;
    vfunc61();
    StoreDamageSpheres();
    return true;
}

void Em314Ivy::fn_80310C64(const char* data, unsigned int size) {
    atn::Csv csv(data, size);
    do {
        const char* cell = csv.GetNextCell();
        if (strcmp(cell, "SkillId") == 0) {
            mSkillId = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "HideWaitFrame") == 0) {
            mHideWaitFrame = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "ReleaseWaitFrame") == 0) {
            mReleaseWaitFrame = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "HoldDamageInterval") == 0) {
            mHoldDamageInterval = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "ReleaseForce") == 0) {
            mReleaseForce = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "AppearDistance") == 0) {
            mAppearDistance = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "HideDistance") == 0) {
            mHideDistance = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "CatchDistance") == 0) {
            mCatchDistance = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "RandomPosition") == 0) {
            mRandomPosition = atoi(csv.GetNextCell()) == 1;
        } else if (strcmp(cell, "Strong") == 0) {
            mStrong = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "CatchNotifyFlag") == 0) {
            fn_805A4984(mCatchNotifyFlag, csv);
        }
    } while (csv.NextLine());
}

void Em314Ivy::LoopExecute() {
    fn_80312EF8();
    vfunc63();
    fn_8014C540();
    if ((mFlags & 1) != 1 && !mUnk12A4_02) {
        fn_80145334();
    }
    UpdateColliCapsule("reference");
}

void Em314Ivy::Draw() {
    fn_80149A30();
    if (mDebugDisp) {
        for (int i = 0; i < mUnk151C.size(); i++) {
            const GameScene::Unk98* point = mUnk151C[i];
            fn_80062C8C(atn::DrawHelper::instance_, 16, point->mPosition.x, point->mPosition.y, point->mPosition.z, 0.0f,
                        point->mUnk14, 5.0f, i == 0 ? 0xFFFFAA00 : 0xFFFFFF00);
        }
    }
}

bool Em314Ivy::vfunc65(AttackInfo& info) {
    if (mActionMode == 7 || mActionMode == 8 || mActionMode == 10) {
        return false;
    }
    if ((info.mSkill->mUnkAC & 4) != 4 && info.mUnk44 == 1) {
        return false;
    }
    info.mUnk10 *= 0.0f;
    return true;
}

void Em314Ivy::DamagedSub(AttackInfo& info) {
    if (mStrong == 0 || (mUnk14E4 != 0 && mUnk14E4->mType != 0) || info.mUnk64.mUnk1C_80 ||
        (mStatus.mUnk0C & 0x20) == 0x20) {
        if (mActionMode == 11 || mActionMode == 13) {
            mUnk15A4 = 1;
        } else {
            SetActionMode(GetReleaseMode());
            mUnk15A4 = 1;
        }
    }
    if ((mStatus.mUnk0C & 0x20) == 0x20) {
        fn_8012D8B8(&mStatus);
        mUnk54C |= 0x2000;
    }
}

void Em314Ivy::vfunc61() {
    SetControlMode(2);
    SetActionMode(10);
}

void Em314Ivy::SetActionMode(int mode) {
    mActionState = 0;
    mActionTimer = 0;
    mUnk14C4 = 0;
    mUnk14C8 = 0;
    mUnk14CC_80 = 0;
    mUnk14CC_40 = 0;
    mUnk14CC_20 = 0;
    mUnk14CC_10 = 0;
    mUnk14CC_08 = 1;
    mUnk14D0 = 0;
    mActionMode = mode;
    switch (mode) {
    case 6:
        mUnk14CC_40 = 1;
        break;
    case 7:
        fn_8016E4C4(1);
        mColliCapsule.SetFlags(1);
        PlayModelEfp();
        fn_805A4F20(45, 1.0f, 1.0f, 0, 1);
        mUnk14CC_40 = 0;
        break;
    case 8:
        ClearConditionEffect();
        fn_805A4F20(45, -1.0f, 0.0f, 0, 0);
        mModel.SetMotionFrame(0, mModel.GetMotionEndFrame(0));
        if (mUnk14E4 != 0) {
            if (mUnk14E4->IsUnkD()) {
                fn_8015AC48(mUnk14E4, -1);
                mUnk14E4 = 0;
            } else {
                fn_803132D0();
            }
        }
        if (!vfunc60() && IsUnkJ()) {
            mAIData.mUnkC0 = 0;
        }
        StoreDamageSpheres();
        mUnk15A4 = 0;
        mUnk14CC_40 = 0;
        break;
    case 9:
        mUnk14CC_40 = 1;
        mModel.SetMotion(0, mUnk484[0], 0.0f, 1, 0, 0.1f, 1);
        mModel.SetMotionFrame(0, mModel.GetMotionEndFrame(0) * (rand() % 1001 / 1000.0f));
        fn_80097E80(&mModel, 1);
        break;
    case 10: {
        fn_80178A6C();
        if (mUnk151C.size() != 0 && mRandomPosition) {
            const GameScene* scene = GameTask::instance_ != 0 ? GameTask::instance_->mUnk10D8 : 0;
            if (scene != 0) {
                mPosition = scene->fn_803C11A4(mUnk151C[rand() % mUnk151C.size()]->mUnk10);
            }
        }
        mUnk14CC_40 = 1;
        break;
    }
    case 11:
        fn_805A4F20(319, 1.0f, 0.0f, 0, 1);
        mUnk14CC_40 = 0;
        break;
    case 12:
        fn_805A4F20(320, 1.0f, 0.0f, 1, 1);
        if (mUnk14E4 != 0) {
            mUnk14E4->mModel.SetMotion(0, 472, 0.0f, 1, 0, 0.1f, 1);
            chr::ControlCaught* control = static_cast<chr::ControlCaught*>(mUnk14E4->mControl.get());
            if (control != 0 && (mStrong == 0 || mUnk14E4->mType != 0)) {
                control->mUnk18 = true;
                control->mUnk19 = mRandomPosition == 1;
            }
        }
        mUnk14CC_40 = 0;
        break;
    case 13:
        fn_805A4F20(321, 1.0f, 0.0f, 0, 1);
        mUnk14CC_40 = 0;
        break;
    }
}

void Em314Ivy::vfunc63() {
    mActionTimer++;
    if (GameTask::instance_ != 0 && !GameTask::instance_->fn_80375184() && (mActionMode == 8 || mActionMode == 10) &&
        (mUnk137C & 0x400) == 0x400) {
        mUnk15A8 = 1;
    }
    if ((mUnk1374 & 2) == 2 && !IsUnkJ()) {
        mUnk54C |= 0x2000;
        if (mActionMode == 11 || mActionMode == 13) {
            mUnk15A4 = 1;
        } else {
            SetActionMode(GetReleaseMode());
            mUnk15A4 = 1;
        }
    }
    switch (mActionMode) {
    case 6:
        vfunc64();
        break;
    case 7:
        if (mUnk14CC_80) {
            SetActionMode(9);
            RestoreDamageSpheres();
        }
        vfunc64();
        break;
    case 8:
        if (mUnk14CC_80) {
            SetActionMode(10);
            mUnk150C = mHideWaitFrame;
        }
        vfunc64();
        break;
    case 9:
        if (mUnk14CC_80) {
            SetActionMode(mUnk14C4);
        }
        vfunc64();
        break;
    case 10:
        if (mUnk14CC_80) {
            SetActionMode(7);
            mUnk150C = 0;
        }
        vfunc64();
        break;
    case 11:
        if (mUnk14CC_80) {
            SetActionMode(mUnk14C4);
            if (mUnk14C4 == 9) {
                mUnk150C = 0;
            }
        }
        vfunc64();
        break;
    case 12:
        if (mUnk14CC_80) {
            SetActionMode(mUnk14C4);
            mUnk15A4 = 0;
        }
        vfunc64();
        break;
    case 13:
        if (mUnk14CC_80) {
            if (mStrong == 0) {
                SetActionMode(9);
                mUnk150C = mReleaseWaitFrame;
            } else {
                fn_8012DD70(&mStatus);
                SetActionMode(8);
            }
        }
        vfunc64();
        break;
    case 2:
        fn_805A40BC();
        break;
    default:
        SetActionMode(6);
        break;
    }
}

void Em314Ivy::vfunc64() {
    float distance = 0.0f;
    float speed = 1.0f;
    atn::Vector3 rotation = mRotation;
    float motionSpeed = fn_8012DB04(&mStatus) > 0.5f ? fn_8012DB04(&mStatus) : 0.5f;
    int enable = 0;
    if (mCtrlMode == 2) {
        switch (mActionMode) {
        case 7:
            mModel.SetMotionSpeed(0, motionSpeed);
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                mUnk14CC_80 = 1;
            }
            break;
        case 8:
            mModel.SetMotionSpeed(0, -motionSpeed);
            if (mModel.GetMotionFrame(0) <= 0.0f) {
                mUnk14CC_80 = 1;
            }
            break;
        case 9:
            mModel.SetMotionSpeed(0, motionSpeed);
            if (!vfunc60() || mUnk15A4 || mUnk14E0 > mHideDistance * mHideDistance) {
                mUnk14CC_80 = 1;
                mUnk14C4 = 8;
            } else if (mActionTimer > mUnk150C && mUnk14E0 < mCatchDistance * mCatchDistance) {
                mUnk14CC_80 = 1;
                mUnk14C4 = 11;
                mUnk150C = 0;
            }
            break;
        case 10:
            fn_8016E4C4(0);
            mColliCapsule.ClearFlags(1);
            if (mUnk12A5_04) {
                StopModelEfp(1);
            }
            if (vfunc60() && mActionTimer > mUnk150C && mUnk14E0 < mAppearDistance * mAppearDistance) {
                mUnk14CC_80 = 1;
                mUnk150C = 0;
            }
            if (mAIData.mUnkC0 && IsUnkJ() && mUnk15A8 && GameTask::instance_ != 0 &&
                GameTask::instance_->fn_80375184()) {
                mUnk54C &= ~0x2000;
                mUnk15A4 = 0;
                mUnk15A8 = 0;
            }
            return;
        case 11: {
            mModel.SetMotionSpeed(0, motionSpeed);
            if (mStrong && mUnk14E4 != 0 && mUnk14E4->mType == 0 && GameTask::instance_ != 0) {
                GameTask::instance_->mUnk55B8 = 2;
            }
            float frame = mModel.GetMotionFrame(0);
            if (mUnk14E4 == 0 && 22.0f <= frame && frame <= 30.0f) {
                if (mAIData.mTarget != 0) {
                    mUnk14E0 = (mAIData.mTarget->mPosition - mPosition).GetSquareLength();
                }
                if (mUnk14E0 < mCatchDistance * mCatchDistance) {
                    fn_8031319C(mAIData.mTarget);
                }
            }
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                mUnk14CC_80 = 1;
                if (mUnk14E4 != 0) {
                    mUnk14C4 = 12;
                } else {
                    mUnk14C4 = 9;
                }
            }
            if (mUnk14E4 == 0 && mAIData.mTarget != 0) {
                atn::Vector3 direction = mAIData.mTarget->mPosition - mPosition;
                if (!((float)__fabs(direction.GetSquareLength()) < FLT_EPSILON)) {
                    PSVECNormalize((const Vec*)&direction, (Vec*)&direction);
                }
                rotation = GetRotation(direction);
            } else {
                rotation = mUnk14D4;
            }
            break;
        }
        case 12: {
            mModel.SetMotionSpeed(0, motionSpeed);
            if (mStrong && mUnk14E4 != 0 && mUnk14E4->mType == 0 && GameTask::instance_ != 0) {
                GameTask::instance_->mUnk55B8 = 2;
            }
            if (mActionTimer > (int)(mHoldDamageInterval / fn_8012DB04(&mStatus))) {
                mActionTimer = 0;
                BattleTask* battle = BattleTask::instance_;
                if (battle != 0 && mSkillId > 0) {
                    fn_800FD658(battle, 0, mUnk14E4, db::GetSkill(mSkillId), battle->GetHitId(), 0, 30);
                    if (mUnk14E4 != 0 && GameVoice::instance_ != 0 && rand() % 2 == 0) {
                        GameVoice::instance_->fn_803EA77C(mUnk14E4, 42, 0, 1.0f, 10.0f);
                    }
                    if (mUnk14E4 != 0 && mUnk14E4->mType == 0 && mStrong && Inventory::instance_ != 0) {
                        fn_8044D6AC(Inventory::instance_, 10);
                        fn_80107168(BattleTask::GetInstance(), 9005, 0, 0, 0, fn_801781B0(mUnk14E4), lbl_807C7030,
                                    atn::Color(1.0f, 1.0f, 1.0f, 1.0f), 1.0f);
                        fn_801092C8(BattleTask::instance_, 4, 0, 10, 0);
                    }
                }
            }
            int rest = 9999;
            if (mUnk14E4 != 0) {
                chr::ControlCaught* control = static_cast<chr::ControlCaught*>(mUnk14E4->mControl.get());
                if (control != 0) {
                    rest = control->mUnk0C;
                }
            }
            if (mUnk14E4 == 0 || !mUnk14E4->IsUnkD() || mUnk14E4->IsUnkJ() ||
                mUnk14E4->mCtrlMode != 6 || mUnk14E4->mUnk560 != 0x11 || !vfunc60() || mUnk15A4 || rest <= 0) {
                mUnk14CC_80 = 1;
                mUnk14C4 = GetReleaseMode();
            }
            rotation = mUnk14D4;
            break;
        }
        case 13:
            mModel.SetMotionSpeed(0, motionSpeed);
            if (mUnk14E4 != 0 && mModel.GetMotionFrame(0) >= 23.0f) {
                fn_803132D0();
            }
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                mUnk14CC_80 = 1;
            }
            rotation = mUnk14D4;
            break;
        }
    } else {
        fn_805A4258();
        return;
    }
    if (enable && mUnkFC0 != 0) {
        fn_80140588(this, rotation, distance, mMoveSpeed * speed);
    } else {
        fn_8013CB68(distance, rotation, mMoveSpeed * speed, 0);
    }
    if (GameTask::instance_ != 0 && GameTask::instance_->mUnk54E4 == 8 && mUnk14E4 != 0) {
        if (mUnk14E4->mUnkF1C == mUnk14E8) {
            mUnk14E4->mUnkF1C = 0;
        }
        mUnk14E4 = 0;
        if (mActionMode == 11 && mModel.GetMotionFrame(0) <= 30.0f) {
            mModel.SetMotionFrame(0, 31.0f);
        }
    }
}

void Em314Ivy::fn_80312EF8() {
    if (mActionMode != 9 && mActionMode != 10) {
        return;
    }
    mAIData.mTarget = 0;
    mUnk14E0 = 1e16f;
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        if (!player->IsUnkD() || player->IsUnkJ()) {
            continue;
        }
        if (player->mCtrlMode == 6) {
            switch (player->mUnk560) {
            case 0x11:
            case 0x12:
            case 0x13:
            case 0x30:
            case 0x32:
            case 0x57:
            case 0x58:
            case 0x59:
            case 0x6A:
            case 0x6E:
            case 0x74:
            case 0x75:
            case 0x76:
                continue;
            }
        }
        float distance = (player->mPosition - mPosition).GetSquareLength();
        if (distance < mUnk14E0) {
            mAIData.mTarget = player;
            mUnk14E0 = distance;
        }
        if (player->mUnk12A9_01) {
            mAIData.mTarget = player;
            mUnk14E0 = distance;
            break;
        }
    }
}

bool Em314Ivy::vfunc60() {
    return mAIData.mUnkC0 != 0 && IsUnkD() && !IsUnkJ();
}

void Em314Ivy::fn_8031319C(CharaTask* chara) {
    mUnk14E4 = chara;
    if (mUnk14E4 == 0) {
        return;
    }
    mUnk14E8 = mModel.GetNodeMatrix("catch_point");
    if (mUnk14E8 != 0) {
        fn_801595BC(mUnk14E4, mUnk14E8, 25, 472, -1);
        chr::ControlCaught* control = static_cast<chr::ControlCaught*>(mUnk14E4->mControl.get());
        if (control != 0) {
            control->mUnk18 = false;
            control->mUnk19 = false;
            if (mStrong) {
                control->mUnk1A = false;
            }
        }
    }
    if (GameTask::instance_ != 0 && mUnk14E4->mType != 2) {
        fn_805A4A20(mCatchNotifyFlag, mUnk14E4->mType == 0 ? -1 : mUnk14E4->mUnk58);
    }
    fn_80310314(0, mUnk14E4->mPosition);
    if (GameVoice::instance_ != 0) {
        GameVoice::instance_->fn_803EA77C(mUnk14E4, 42, 0, 1.0f, 10.0f);
    }
}

void Em314Ivy::fn_803132D0() {
    if (mUnk14E4 == 0) {
        return;
    }
    if (mUnk14E4->mType == 0 && mStrong && BattleTask::instance_ != 0 && Inventory::instance_ != 0) {
        int amount = Inventory::instance_->mUnk6000 / 3;
        fn_8044D6AC(Inventory::instance_, amount);
        for (int i = 0; i < 5; i++) {
            fn_80107168(BattleTask::GetInstance(), 9005, 0, 0, 0, fn_801781B0(mUnk14E4), lbl_807C7030,
                        atn::Color(1.0f, 1.0f, 1.0f, 1.0f), 1.0f);
        }
        fn_801092C8(BattleTask::instance_, 4, 0, amount, 0);
    }
    atn::Vector3 force = fn_8014052C();
    force *= mReleaseForce;
    force.y += 0.25f * mReleaseForce;
    int motionNo = -1;
    if (mUnk14E4->mModel.GetMotion(58)) {
        motionNo = 58;
    }
    mUnk14E4->fn_8015E7A0(force, motionNo, 0);
    mUnk14E4->mUnkF1C = 0;
    mUnk14E4 = 0;
}

void Em314Ivy::SetMindows(atn::MindowsFolder* folder) {
    char name[0x100];
    sprintf(name, "Em314 Ivy[%d]\0", mUnk58);
    if (mMindowsFolder == 0 && folder != 0 && atn::Mindows::instance_ != 0) {
        mMindowsFolder = folder->AddFolder(name);
        folder = mMindowsFolder;
    } else {
        folder = 0;
    }
    fn_805A5224(folder);
    folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
}
