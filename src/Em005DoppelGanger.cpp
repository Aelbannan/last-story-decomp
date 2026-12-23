#include "Em005DoppelGanger.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "Config.h"
#include "CopyRobotTask.h"
#include "EnemyManager.h"
#include "GameTask.h"
#include "GimmickCommon.h"
#include "PlayerManager.h"
#include "SkillEffectManager.h"
#include "Event/CommonData.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "chr/ControlAttack.h"
#include "db/CharaParam.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
Event::String fn_8006AFF8(const Event::String& a, const Event::String& b);  // operator+
int fn_8004D388(atn::ColliList* list, atn::ColliEntry* result, const atn::Vector3* start, const atn::Vector3* move,
                float radius, unsigned int mask, const atn::ColliBase* ignore, int flag);
const atn::EfpFile* fn_800EFC64(int id);
int fn_80108378(BattleTask::HateStruct* hate, const CharaTask* chara);
void fn_80126214(CharaPointMove* pointMove);
void fn_8012B3E8(CharaStatus* status);
void fn_8012B988(CharaStatus* status);
void fn_80155A88(CharaTask* chara, const atn::Vector3* position, int a);
void fn_801561E4(CharaTask* chara, const db::Skill* skill);
void fn_80158EF0(CharaTask* chara, int time);
void fn_8015DEC0(CharaTask* chara, const atn::Vector3* direction);
void fn_801644D4(CharaTask* chara, atn::Vector3 position, CharaTask* target);
void fn_801656A4(CharaTask* chara, int time);
void fn_80179AD0(CharaTask* chara, unsigned int attribute, int a);
void fn_805991E4(SkillEffect* effect);
bool fn_8059A268(const SkillEffect* effect);
void fn_8059C8EC(SkillEffectManager* manager, CharaTask* chara);
void fn_8059C990(SkillEffectManager* manager, CharaTask* chara);
}

// The mirror of the room: its normal, its center and its left end. The names are descriptive.
static const atn::Vector3 lbl_807C8300(0.0f, 0.0f, 1.0f);
static const atn::Vector3 lbl_807C830C(0.0f, 0.0f, 26.81f);
static const atn::Vector3 lbl_807C8318(-130.0f, 0.0f, 26.81f);

static int lbl_8087F3D8;  // set once per frame after the search for a copied magic area, cleared by Draw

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

// Position on the other side of the mirror.
static inline float GetMirrorZ(float z) {
    return 2.0f * lbl_807C830C.z - z;
}

// Area of a skill of this type that belongs to the character. The name is descriptive.
static inline SkillEffect* FindEffect(const CharaTask* owner, int type) {
    SkillEffect* result = 0;
    for (int i = 0; i < 32; i++) {
        SkillEffect* effect = SkillEffectManager::instance_->GetEffect(i);
        if (effect->IsActive() && effect->mOwner == owner && effect->mSkill != 0 && effect->mSkill->mType == type) {
            result = effect;
            break;
        }
    }
    return result;
}

// Tests the damage actions that the copy cannot interrupt. The name is descriptive.
static inline bool IsInDamageAction(const CharaTask* chara) {
    switch (chara->mUnk560) {
    case 4:
    case 0x1D:
    case 2:
    case 0x14:
    case 0x16:
        return true;
    }
    return false;
}

namespace {

// Calls the other enemies into the magic area of its owner.
class ControlCall : public chr::ControlBase {
public:
    ControlCall(CharaTask* owner) : chr::ControlBase(owner) {
        owner->mUnk560 = 0x25;
        atn::Model& model = mOwner->mModel;
        model.mUnk34C = 1;
        model.mMotionSets[0].mUnk20 = 1.0f;
        model.SetMotion(0, 321, 0.0f, 0, 0, 0.1f, 1);
        model.SetMotionSpeed(0, 1.0f);
    }
    virtual int VFunc01();
};

}  // namespace

inline void Em005DoppelGanger::ResetAction(int action) {
    mUnk14B4 = 0;
    mUnk14B8 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mActionMode = action;
}

inline void Em005DoppelGanger::ChangeAction(int action) {
    ResetAction(action);
    SetControlMode(3);
}

inline void Em005DoppelGanger::StartMotion(int motionNo, int a, float speed) {
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, speed);
    mModel.SetMotion(0, motionNo, 0.0f, 0, a, 0.1f, 1);
}

inline void Em005DoppelGanger::ChangeState(int state) {
    mUnk14BC = state;
    int visible = 1;
    if (state == 2) {
        visible = 0;
    }
    fn_8016E4C4(visible);
}

inline void Em005DoppelGanger::ControlMove() {
    atn::Vector3 rotation = mRotation;
    float speed = 0.0f;
    if (mCtrlMode == 7) {
        fn_80126214(&mPointMove);
        atn::Vector3 move = mPointMove.mUnk58;
        speed = move.fn_8000D3A4();
        if (speed > 0.0001f) {
            rotation = GetRotation(move.GetNormalize());
        }
    } else if (mCtrlMode == 6) {
        fn_8013A258();
        return;
    }
    fn_8013CB68(speed, rotation, mMoveSpeed, 1);
}

Em005DoppelGanger::Em005DoppelGanger(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mUnk14B0(0), mUnk14B4(0), mUnk14B8(0), mUnk14BC(0), mUnk14C0(240),
      mUnk14C4(0), mUnk14F8(0), mUnk14FC(0), mUnk1500(0), mUnk1504(0), mUnk1510(0), mUnk1514(0), mUnk1518(0),
      mUnk151C(1), mUnk1520(0), mUnk1524(4), mUnk1528(0), mUnk152C(0), mUnk1540(0), mUnk1544(0), mUnk1548(0),
      mUnk154C(0), mUnk1554(0) {
    mUnk12A5_40 = 1;
    mUnk12AA_80 = 1;
    Event::String path("database/chara/special/");
    Event::String name("db_em005_00_00.csv");
    atn::Csv csv(point->mUserData, strlen(point->mUserData));
    do {
        const char* cell = csv.GetNextCell();
        if (cell == 0 || strcmp(cell, "") == 0) {
            break;
        }
        if (strncmp(cell, "db_name=", 8) == 0) {
            name = cell + 8;
        }
    } while (csv.NextLine());
    Event::String fileName(fn_8006AFF8(path, name));
    mUnk1508.VFunc01(fileName.c_str());
    mUnk14E0.LoadRequest("/effect/ef_bs024a.efp");
    mUnk14C8.LoadRequest("/effect/ef_cm007.efp");
    mUnk14EC.LoadRequest("/effect/ef_bs038a.efp");
    mUnk14D4.LoadRequest("/effect/ef_cm007.efp");
}

Em005DoppelGanger::~Em005DoppelGanger() {
    if (atn::EffectManager::instance_ != 0) {
        atn::EffectManager::instance_->ClearUnkEC(8);
    }
}

bool Em005DoppelGanger::Query() {
    if (!fn_8013655C() && (mUnk1438 == 0 || mUnk1438->IsQueriedTask()) && !mUnk1508.IsLoading() &&
        !mUnk14C8.IsLoading() && !mUnk14E0.IsLoading() && !mUnk14EC.IsLoading() && !mUnk14D4.IsLoading()) {
        mStatus.mUnk18 |= 0x40;
        mStatus.mUnk18 |= 0x80;
        mStatus.mUnk18 |= 0x100;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0x1;
        mStatus.mUnk18 |= 0x10;
        mStatus.mUnk18 |= 0x4000;
        mUnkC10 |= 2;
        const GameScene* scene = GameTask::instance_->GetScene();
        if (mUnk1508.GetBuffer() != 0 && scene != 0) {
            unsigned int size = mUnk1508.GetSize();
            atn::Csv csv((const char*)mUnk1508.GetBuffer(), size);
            do {
                const char* cell = csv.GetNextCell();
                if (strcmp(cell, "JumpPoint") == 0) {
                    const GameScene::Point* point = scene->FindPoint(atn::atoi(csv.GetNextCell()));
                    if (point != 0) {
                        mUnk1528 = point;
                    }
                } else if (strcmp(cell, "WarpPoint") == 0) {
                    const GameScene::Point* point = scene->FindPoint(atn::atoi(csv.GetNextCell()));
                    if (point != 0) {
                        mUnk152C = point;
                    }
                } else if (strcmp(cell, "SrcCopyCharaId") == 0) {
                    mUnk1500 = ::atoi(csv.GetNextCell());
                    if (mUnk1500 < 0) {
                        mUnk1504 = PlayerManager::instance_->GetHead();
                    } else {
                        mUnk1504 = PlayerManager::instance_->FindByField58(mUnk1500);
                    }
                } else if (strcmp(cell, "DstCopyRobotId") == 0) {
                    mUnk14F8 = ::atoi(csv.GetNextCell());
                    mUnk14FC = static_cast<CopyRobotTask*>(EnemyManager::instance_->FindByField58(mUnk14F8));
                }
            } while (csv.NextLine());
        }
        mUnk14FC->mUnk14B4 = mUnk1504;
        if (mUnk1438 != 0) {
            mUnk1438->SetTaskPause(0);
            mUnk1438->FreezeTask();
        }
        switch (db::GetPlayerTypeFromCharaId(mUnk1504->mCharaId)) {
        case 1:
            mParam = db::GetCharaParam("ch2017_51");
            break;
        case 2:
            mParam = db::GetCharaParam("ch2017_52");
            break;
        case 3:
            mParam = db::GetCharaParam("ch2017_53");
            break;
        case 4:
            mParam = db::GetCharaParam("ch2017_54");
            break;
        case 5:
            mParam = db::GetCharaParam("ch2017_55");
            break;
        case 6:
            mParam = db::GetCharaParam("ch2017_56");
            break;
        }
        fn_8012B3E8(&mStatus);
        fn_8012B988(&mStatus);
        for (int i = 0; i < 4; i++) {
            mStatus.mUnk2CC[i] = mParam->mUnkE8[i];
        }
        fn_8016E4C4(0);
        return true;
    }
    return false;
}

void Em005DoppelGanger::LoopExecute() {
    if (mUnk151C != 0) {
        mUnk151C = 0;
        GameTask::instance_->SetGlobalFlag(217, 3, 0);
        switch (db::GetPlayerTypeFromCharaId(mUnk1504->mCharaId)) {
        case 0:
        case 2:
        case 3:
            fn_80154654(mUnkC50, 9101);
            mUnk1524 = 4;
            break;
        case 1:
        case 5:
            fn_80154654(mUnkC50, 9104);
            mUnk1524 = 2;
            break;
        case 4:
        case 6:
            fn_80154654(mUnkC50, 9103);
            mUnk1524 = 3;
            break;
        }
    }
    if (GameTask::instance_->GetLocalFlag(201) == 1) {
        if (mUnk1528 != 0) {
            mPosition = mUnk1528->mPosition;
            mUnk1504->mPosition = mUnk1528->mPosition;
        }
        ChangeState(1);
        ResetAction(0);
        fn_801644D4(this, mPosition, mUnk1504);
        mUnk1504->fn_80161570(473, 0, 0, -1.0f, -1.0f);
    }
    int wasInArea = mUnk154C;
    mUnk1548 = 0;
    mUnk154C = 0;
    if (mUnk1540 > 0) {
        mUnk1540--;
        if (mUnk14FC != 0) {
            if ((mUnk14FC->mPosition - mUnk1530).fn_8000D3A4() < mUnk153C) {
                mUnk1544++;
                if (mStatus.GetHPRate() > 0.5f) {
                    mStatus.mHP -= 0.02f * mStatus.mUnkE8.mUnk84 / 30.0f;
                }
                if (mUnk154C == 0 && mUnk14FC != 0) {
                    mUnk154C = 1;
                }
                mUnk1548 = 1;
            } else {
                mUnk1544 = 0;
                mUnk1548 = 0;
            }
            mUnk1544 = mUnk1544 < 0 ? 0 : mUnk1544;
        }
        if (mUnk1540 == 0) {
            mUnk1544 = 0;
            atn::EffectManager::instance_->GroupClear(&mUnk1530, 0, 1);
        }
    }
    if (mUnk154C != 0 && wasInArea == 0) {
        fn_8059C8EC(SkillEffectManager::instance_, mUnk14FC);
        atn::EffectManager::instance_->GroupSetFlag(mUnk14FC, 11, 0x10);
        atn::EffectManager::instance_->GroupSetFlag(mUnk14FC, 11, 8);
    } else if (mUnk154C == 0 && wasInArea != 0) {
        fn_8059C990(SkillEffectManager::instance_, mUnk14FC);
    }
    if (mUnk14BC == 0) {
        GameTask::instance_->SetGlobalFlag(905, 1, 0);
        if (mUnk14FC != 0) {
            fn_80179AD0(mUnk14FC, 0x20, 1);
            fn_80179AD0(mUnk14FC, 0x10, 1);
            fn_80179AD0(mUnk14FC, 4, 1);
            mUnk14FC->StopModelEfp(0);
            mUnk14FC->mUnk14B8 = this;
            if (mActionMode == 9 || mActionMode == 10 || mActionMode == 11 || mActionMode == 5 || mActionMode == 6 ||
                mActionMode == 1) {
                mUnk14FC->fn_801CCD00(1);
            } else {
                mUnk14FC->fn_801CCD00(0);
            }
        }
        for (int i = 0; i < 32; i++) {
            SkillEffect* effect = SkillEffectManager::instance_->GetEffect(i);
            if (!effect->IsActive() || (effect->mOwner != 0 && effect->mOwner->mType == 2)) {
                continue;
            }
            if (effect->mSkill == 0 || effect->mSkill->mType != 4) {
                continue;
            }
            if (effect->mPosition.z > lbl_807C830C.z) {
                const atn::EfpFile* efp = fn_800EFC64(effect->mSkill->mUnkB0);
                if (efp != 0) {
                    atn::EffectManager::instance_->GroupClear(&mUnk1530, 0, 1);
                    mUnk1540 = 180;
                    mUnk153C = 0.8f * effect->GetRadius();
                    mUnk1530 = effect->mPosition;
                    mUnk1530.z = GetMirrorZ(mUnk1530.z);
                    if (mUnk1530.z + mUnk153C > lbl_807C830C.z) {
                        mUnk1530.z = lbl_807C830C.z - mUnk153C;
                    }
                    if (mUnk14FC != 0 && (mUnk1530 - mUnk14FC->mPosition).fn_8000D3A4() <= mUnk153C) {
                        if (lbl_807C8318.x > mPosition.x) {
                            mUnk1530.x += mUnk153C;
                        } else {
                            mUnk1530.x -= mUnk153C;
                        }
                    }
                    fn_80232B7C((const atn::Task*)&mUnk1530, 0);
                    atn::EffectManager::instance_->PlayEfp(*efp, mUnk1530, lbl_807C7030, mUnk153C / 15.0f);
                    atn::EffectManager::instance_->GroupSetFlag(&mUnk1530, 0, 0x10);
                    atn::EffectManager::instance_->GroupSetFlag(&mUnk1530, 0, 8);
                    if (GameTask::instance_->GetLocalFlag(230) == 0) {
                        GameTask::instance_->SetLocalFlag(230, 1);
                    }
                }
            }
            fn_805991E4(effect);
        }
    } else if (mUnk14BC == 1) {
        atn::EffectManager::instance_->GroupClear(&mUnk1530, 0, 0);
        GameTask::instance_->SetGlobalFlag(905, 0, 0);
        mUnk1540 = 0;
        if (mUnk14FC != 0 && mUnk14FC->IsVisible()) {
            mUnk14FC->fn_8016E4C4(0);
        }
        if (mCtrlMode != 6 || (mUnk560 != 0x7C && mUnk560 != 0x7E && mUnk560 != 0x7B)) {
            atn::EffectManager::instance_->PlayEfp(mUnk14C8, &mModel, 1.0f);
            atn::SE::Play("SE_EM005_010_1", mPosition, 1.0f, 0, -1);
            if (mUnk152C != 0) {
                mPosition = mUnk152C->mPosition;
            }
            ChangeState(2);
        }
    } else if (mUnk14BC == 2) {
        GameTask::instance_->SetGlobalFlag(906, 1, 0);
        if (mUnk14FC != 0) {
            if (mUnk1520 < mUnk1524) {
                if (!mUnk14FC->IsVisible()) {
                    mUnk14FC->fn_8016E4C4(1);
                }
                if (IsVisible()) {
                    fn_8016E4C4(0);
                }
            } else {
                if (mUnk14FC->IsVisible()) {
                    mUnk14FC->fn_8016E4C4(0);
                }
                if (!IsVisible()) {
                    fn_8016E4C4(1);
                }
            }
            mUnk14FC->mUnk14B8 = this;
            mUnk14FC->fn_801CCD00(2);
            fn_80179AD0(mUnk14FC, 0x20, 0);
            fn_80179AD0(mUnk14FC, 0x10, 0);
            fn_80179AD0(mUnk14FC, 4, 0);
            CharaStatus& status = PlayerManager::instance_->GetHead()->mStatus;
            if ((status.mUnk0C & 2) != 2) {
                status.fn_80133130(0x200000, 999999999, 1);
            }
        }
        if (mNextAction.mUnk00 != 0 && --mNextAction.mUnk04 < 0) {
            if (mCtrlMode == 2) {
                switch (mNextAction.mUnk00) {
                case 13:
                    SetProgramControl(new (MEMORY_TAG_3, "", "", 0) ControlCall(this));
                    mNextAction.mUnk00 = 0;
                    break;
                case 1:
                    fn_80155A88(this, &mNextAction.mUnk0C, 0);
                    mNextAction.mUnk00 = 2;
                    mNextAction.mUnk08 = 60;
                    break;
                case 2:
                    fn_80161570(320, 0, 0, -1.0f, -1.0f);
                    mNextAction.mUnk00 = 0;
                    break;
                case 14:
                    ChangeAction(8);
                    StartMotion(490, 1, 1.0f);
                    if (mUnk14FC != 0) {
                        fn_80232B7C(0, 0);
                        atn::EffectManager::instance_->PlayEfp(mUnk14EC, &mUnk14FC->mModel, 1.0f);
                    }
                    mNextAction.mUnk00 = 0;
                    break;
                }
            } else if (--mNextAction.mUnk08 < 0) {
                mNextAction.mUnk00 = 0;
            }
        }
    } else if (mUnk14BC == 3) {
        if (mUnk14FC != 0) {
            if (mUnk14FC->IsVisible()) {
                mUnk14FC->fn_8016E4C4(0);
            }
            mUnk14FC->fn_801CCD00(3);
        }
    }

    mUnk14B8++;
    if (mAIData.mUnkC0 == 0) {
        SetControlMode(3);
    } else if (mUnk14BC == 2 || mUnk14BC == 3) {
        if (mActionMode == 8) {
            fn_80253C9C();
        } else {
            if (mCtrlMode == 3) {
                fn_8015495C(0, 1, 1, 1);
                fn_8016EB48(0, 0, 0);
            }
            if ((mStatus.mUnk0C & 0x20) == 0x20 && mActionMode != 2) {
                SetDead();
            }
            fn_800E9ED8();
        }
    } else {
        if (mCtrlMode == 2) {
            SetControlMode(3);
        }
        switch (mActionMode) {
        case 5:
            if (mModel.mMotionSets[0].mMotionNo == 325) {
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    fn_80158EF0(this, Config::instance_->mUnk080);
                }
            } else {
                ControlMove();
                if (mCtrlMode == 6 && mUnk560 == 0xC) {
                    if (static_cast<chr::ControlAttackSetup*>(mControl.get())->IsEnd()) {
                        ResetAction(1);
                        fn_801561E4(this, db::GetSkill(200));
                    }
                } else {
                    ChangeAction(0);
                }
            }
            break;
        case 1:
            fn_80253884();
            break;
        case 6:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                ChangeAction(0);
            }
            break;
        case 9:
            if (mAIData.mTarget != 0) {
                mRotation = GetRotation(mAIData.mTarget->mPosition - mPosition);
            }
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                ChangeAction(0);
            } else if ((float)__fabs(mModel.GetMotionFrame(0) - 58.0f) < FLT_EPSILON) {
                const db::Skill* skill = db::GetSkill(1750);
                atn::Vector3 position = mPosition;
                if (mUnk14FC != 0) {
                    position = mUnk14FC->mModel.GetNodeMatrix("rightwepoint")->GetTranslation();
                    position.z = GetMirrorZ(position.z);
                }
                atn::Vector3 direction(0.0f, 0.0f, 1.0f);
                RotateY(direction, mRotation.y);
                BattleTask::instance_->Throw(this, skill, position, direction, 0, 0, 0, 0.0f, 1.0f);
            }
            break;
        case 10:
            fn_802531F4();
            if (mCtrlMode != 6) {
                ChangeAction(0);
            }
            break;
        case 11:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                ChangeAction(0);
            }
            break;
        default:
            if (mCtrlMode == 3) {
                fn_80252E6C();
            }
            if (mActionMode == 0) {
                fn_802531F4();
            }
            break;
        }
    }
    fn_8014C540();
    fn_80145334();
    if ((mUnk14BC == 2 || mUnk14BC == 3) && mUnk14FC != 0) {
        mColliCapsule.Set(mUnk14FC->mColliCapsule.GetStart(), mUnk14FC->mColliCapsule.GetEnd(),
                          mUnk14FC->mColliCapsule.GetRadius());
    }

    BattleTask::HateStruct* hate = BattleTask::instance_->GetHateStruct(this);
    if (hate != 0) {
        for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
            int index = fn_80108378(hate, player);
            if (index >= 0) {
                if (mUnk14BC == 0) {
                    hate->mUnk128[index] = player == mUnk1504 ? 1.0f : 0.0f;
                } else {
                    hate->mUnk128[index] = 1.0f;
                }
            }
        }
    }

    if (lbl_8087F3D8 == 0) {
        if (GameTask::instance_->GetLocalFlag(234) == 0) {
            for (unsigned int i = 0; i < 32; i++) {
                SkillEffect* effect = SkillEffectManager::instance_->GetEffect(i);
                if (effect != 0 && effect->IsActive() && fn_8059A268(effect)) {
                    GameTask::instance_->SetLocalFlag(234, 1);
                    break;
                }
            }
        }
        lbl_8087F3D8 = 1;
    }
    if (mUnk14BC != 0 && (mStatus.mUnk0C & 4) == 4 && GameTask::instance_->GetLocalFlag(235) == 0) {
        GameTask::instance_->SetLocalFlag(235, 1);
    }
}

void Em005DoppelGanger::UpdateDamageSphere() {
    CharaTask::UpdateDamageSphere();
    if (mDamageSpheres.size() != 0) {
        if (mUnk14BC == 0) {
            mDamageSpheres[0].mRadius = 5.0f;
            mDamageSpheres[0].mPosition += lbl_807C8300 * -3.0f;
        } else {
            mDamageSpheres[0].mRadius = 5.0f;
        }
    }
}

void Em005DoppelGanger::Draw() {
    lbl_8087F3D8 = 0;
    fn_80149A30();
}

void Em005DoppelGanger::Damaged(AttackInfo& info, int a) {
    if (mUnk14BC == 0) {
        if (info.mAttacker != mUnk1504) {
            return;
        }
        if (mActionMode == 11 || mActionMode == 10 || mActionMode == 6) {
            if (info.mUnk10.GetSquareLength() > 0.0001f) {
                info.mUnk10.fn_800F7FF0();
            }
            info.mUnk10 *= 8.0f;
            if (GameTask::instance_->GetLocalFlag(233) == 0) {
                GameTask::instance_->SetLocalFlag(233, 1);
            }
        } else if (info.mSkill != 0) {
            if (info.mSkill->mId == 200) {
                ResetAction(1);
                fn_8015DEC0(this, &info.mUnk10);
                static_cast<chr::ControlGuardCounter*>(mControl.get())->SetUnk1C(1);
                info.mAttacker->StartGuarded(1);
                info.mUnk90 = 0;
                info.mUnk84 = 2;
                return;
            }
            if (info.mSkill->mId != 208 && info.mSkill->mId != 10000) {
                return;
            }
        }
    } else if (mUnk14BC == 2 && mActionMode == 8) {
        return;
    }
    fn_80151448(info);
    DamagedSub(info);
}

void Em005DoppelGanger::DamagedSub(AttackInfo& info) {
    if (mUnk14BC == 0 && mCtrlMode == 6 && mUnk560 >= 0x14 && mUnk560 <= 0x17) {
        mActionMode = 10;
        mUnk14B4 = 0;
        mUnk14B8 = 0;
        mUnk590 = BattleTask::instance_->GetHitId();
    }
    if ((mStatus.mUnk0C & 0x20) == 0x20) {
        if (mUnk14BC == 0) {
            mStatus.mHP = 1.0f;
            mStatus.ClearCondition(0x20);
        } else {
            SetDead();
            mActionMode = 2;
            StartMotion(330, 0, 1.0f);
            fn_800EB7A0();
        }
    } else if (mUnk14BC == 2 && mUnk560 >= 0x14 && mUnk560 <= 0x17) {
        mUnk1520++;
        if (mUnk1520 >= mUnk1524 && mNextAction.mUnk00 != 14) {
            NextActionCommand command(14);
            SetNextAction(command);
            if (mUnk560 != 0x17 && mUnk6B8.fn_8000D3A4() > 0.01f) {
                mUnk6B8.fn_800F7FF0();
                mUnk6B8 *= 5.0f;
                mUnk12A7_20 = 0;
                fn_8015E4B0(mUnk6B8, -1);
            }
        }
    }
}

void Em005DoppelGanger::SetDead() {
    if (mUnk14BC == 0) {
        mStatus.mHP = 1.0f;
        mStatus.ClearCondition(0x20);
    } else {
        BattleCharaTask::SetDead();
    }
}

void Em005DoppelGanger::fn_80252E6C() {
    if (mUnk14C4 == 0) {
        mUnk14C0--;
        if (mUnk1548 == 0 && mUnk14C0 < 0) {
            mUnk14C0 = 240;
            mUnk14C4 = 1;
            if (mUnk1518 != 0) {
                mUnk1514 = 0;
                mUnk1518 = 0;
                ChangeAction(6);
                mModel.mUnk34C = 1;
                mModel.mMotionSets[0].mUnk20 = 1.0f;
                mModel.SetMotion(0, 320, 0.0f, 0, 1, 0.1f, 1);
                mModel.SetMotionSpeed(0, 1.3f);
            } else {
                float distance = 1e16f;
                if (mAIData.mTarget != 0) {
                    atn::Vector3 direction = mAIData.mTarget->mPosition - mPosition;
                    direction.y = 0.0f;
                    distance = direction.fn_8000D3A4();
                }
                if (distance < 40.0f) {
                    ResetAction(5);
                    StartMotion(325, 0, 1.0f);
                } else {
                    ChangeAction(9);
                    StartMotion(322, 1, 1.0f);
                    if (mUnk14FC != 0) {
                        fn_80232B7C(this, 100);
                        atn::EffectManager::instance_->PlayEfp(mUnk14E0, &mUnk14FC->mModel, 1.0f);
                        atn::EffectManager::instance_->GroupSetFlag(this, 100, 0x10);
                        atn::EffectManager::instance_->GroupSetFlag(this, 100, 8);
                    }
                }
            }
        } else if (mUnk1540 > 0 && mUnk1544 > 30) {
            ChangeAction(11);
            StartMotion(331, 1, 1.0f);
            mUnk1544 = 0;
            mUnk1540 = mUnk1540 < 60 ? mUnk1540 : 60;
            if (GameTask::instance_->GetLocalFlag(231) == 0) {
                GameTask::instance_->SetLocalFlag(231, 1);
            }
        }
    } else {
        mUnk14C4 = 0;
        ChangeAction(0);
    }
}

void Em005DoppelGanger::fn_802531F4() {
    if (mCtrlMode == 6) {
        ControlMove();
        if (mUnk560 == 0x7E) {
            if ((float)__fabs(mModel.GetMotionFrame(0) - 43.0f) < FLT_EPSILON) {
                atn::EffectManager::instance_->PlayEfp(mUnk14C8, &mModel, 1.0f);
                atn::SE::Play("SE_EM005_010_1", mPosition, 1.0f, 0, -1);
            }
            if ((float)__fabs(mModel.GetMotionFrame(0) - 55.0f) < FLT_EPSILON) {
                if (mUnk152C != 0) {
                    mPosition = mUnk152C->mPosition;
                }
                ChangeState(2);
            }
        }
    } else {
        SetControlMode(3);
        if (mUnk1504 != 0) {
            mPosition = mUnk1504->mPosition;
            mPosition.z = GetMirrorZ(mPosition.z);
            atn::Vector3 direction(0.0f, 0.0f, 1.0f);
            RotateY(direction, mUnk1504->mRotation.y);
            float angle = acos(-1.0f * direction.fn_801A03E8(lbl_807C8300));
            if (direction.x < 0.0f) {
                angle *= -1.0f;
            }
            mRotation.y = angle;
        }
    }
}

void Em005DoppelGanger::vfunc58() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk12A4_02 = 1;
        mColliCapsule.ClearFlags(1);
        if (mUnk1434 > 0) {
            mUnk1434--;
            if (mUnk1434 == 29) {
                fn_80232B7C(0, 0);
                atn::EffectManager::instance_->PlayEfp(mUnk14D4, &mModel, 1.0f);
            }
        } else {
            mUnk12A6_80 = 1;
            fn_801765D8();
        }
    } else {
        mUnk1434 = 30;
        if ((float)__fabs(mModel.GetMotionFrame(0) - 40.0f) < FLT_EPSILON) {
            atn::EffectManager::instance_->PlayEfp(mUnk14C8, &mModel, 1.0f);
            atn::SE::Play("SE_EM005_010_1", mPosition, 1.0f, 0, -1);
        }
        if ((float)__fabs(mModel.GetMotionFrame(0) - 50.0f) < FLT_EPSILON) {
            ChangeState(3);
        }
    }
}

void Em005DoppelGanger::fn_80253884() {
    atn::Vector3 rotation = mRotation;
    if (fn_80158BB4()) {
        if (mUnk560 == 10) {
            ChangeAction(6);
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotion(0, 320, 0.0f, 0, 1, 0.1f, 1);
            mModel.SetMotionSpeed(0, 1.3f);
        } else if (mUnk560 == 0x15 || mUnk560 == 0x16) {
            mActionMode = 10;
        } else {
            ChangeAction(0);
        }
    } else {
        ControlMove();
        if (BattleTask::instance_ != 0 && fn_80158CA4()) {
            fn_80144710();
            const db::Skill* skill;
            if (mUnk560 == 10) {
                skill = db::GetSkill(229);
            } else {
                skill = db::GetSkill(200);
            }
            BattleTask::instance_->Attack(0, 0, this, skill, mUnk590, 0.0f, 30, -1);
        }
    }
}

void Em005DoppelGanger::fn_80253C9C() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        atn::static_vector<CharaTask*, 8> targets;
        for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
            if (player->mType != 0 && player->IsUnkD()) {
                if (player->mCtrlMode == 6) {
                    if (IsInDamageAction(player)) {
                        continue;
                    }
                } else if (player->mCtrlMode != 2) {
                    continue;
                }
                    if (!targets.full()) {
                        targets.push_back(player);
                    }
            }
        }
        if (targets.size() != 0) {
            CharaTask* target = targets[rand() % targets.size()];
            atn::Vector3 position = target->mPosition;
            atn::Vector3 rotation = target->mRotation;
            target->mPosition = mPosition;
            target->mRotation = mRotation;
            fn_801656A4(target, 90);
            mPosition = position;
            mRotation = rotation;
        }
        mUnk1520 = 0;
        ChangeAction(0);
    }
}

int ControlCall::VFunc01() {
    int result = 0;
    SkillEffect* effect = FindEffect(mOwner, 5);
    if (effect == 0) {
        result = 1;
    }
    if (effect != 0 && mOwner->mModel.GetMotionFrame(0) >= 110.0f) {
        for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
            if (enemy != mOwner && enemy->IsUnkD() && (enemy->mUnk54C & 0x2000) != 0x2000) {
                atn::Vector3 direction = enemy->mPosition - effect->mPosition;
                direction.y = 0.0f;
                if (direction.fn_8000D3A4() > effect->GetRadius()) {
                    direction.fn_800F7FF0();
                    BattleCharaTask::NextActionCommand command(1);
                    command.mUnk04 = rand() % 10;
                    command.mUnk0C = effect->mPosition + direction * effect->GetRadius() * 0.7f;
                    atn::Vector3 start = effect->mPosition;
                    atn::Vector3 end = command.mUnk0C;
                    start.y += 10.0f;
                    end.y += 10.0f;
                    atn::ColliEntry entry;
                    atn::ColliList* list = lbl_8087EE98;
                    if (fn_8004ED34(list, &entry, &start, &end, enemy->fn_80179D44() | 0x80000000, 0, 0)) {
                        command.mUnk0C = entry.mUnk04;
                    }
                    start = command.mUnk0C;
                    end = command.mUnk0C;
                    start.y += 10.0f;
                    end.y -= 10.0f;
                    list = lbl_8087EE98;
                    if (fn_8004ED34(list, &entry, &start, &end, enemy->fn_80179D44() | 0x80000000, 0, 0)) {
                        command.mUnk0C = entry.mUnk04;
                    }
                    start = command.mUnk0C;
                    start.y += 5.0f;
                    list = lbl_8087EE98;
                    atn::Vector3 move(0.0f, 0.0f, 0.0f);
                    if (fn_8004D388(list, &entry, &start, &move, 5.0f, enemy->fn_80179D44() | 0x80000000, 0, 0)) {
                        command.mUnk0C = entry.mPosition;
                        command.mUnk0C.y -= 5.0f;
                    }
                    enemy->SetNextAction(command);
                } else {
                    BattleCharaTask::NextActionCommand command(1);
                    command.mUnk04 = rand() % 10;
                    command.mUnk0C = mOwner->mPosition;
                    enemy->SetNextAction(command);
                }
            }
        }
        result = 1;
    }
    mOwner->fn_8013CB68(0.0f, mOwner->mRotation, 1.0f, 0);
    return result;
}
