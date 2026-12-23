#include "Em305VampireMp.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "Event/CommonData.h"
#include "GameTask.h"
#include "GameUI.h"
#include "GimmickCommon.h"
#include "MP/Manager2.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/Material.h"
#include "atn/MatrixUtil.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
Event::String fn_8006AFF8(const Event::String& a, const Event::String& b);           // operator+
int fn_800CB58C(const atn::SoundHandle* sound);                                      // is the sound playing
void fn_800CB6E4(atn::SoundHandle* sound, const atn::Vector3& position);             // moves the sound
atn::Vector3 fn_801781B0(const CharaTask* chara);                                    // middle of the collision capsule
void fn_803E6850(GameUI* ui, const CharaTask* chara, int count, int max, int a);     // adds a counter to the screen
void fn_804DA490(MP::Manager2* manager, int no);                                     // plays a track of the music
void fn_804DA4A4(MP::Manager2* manager, int a);
}

static inline GXColor ToGXColor(const atn::Color& color) {
    GXColor result;
    result.r = 255.0f * color.r;
    result.g = 255.0f * color.g;
    result.b = 255.0f * color.b;
    result.a = 255.0f * color.a;
    return result;
}

// Rotation around x and y that points along a direction.
static inline atn::Vector3 GetRotation(const atn::Vector3& direction) {
    atn::Vector3 rotation(direction);
    atn::DirectionToRotation(rotation);
    return rotation;
}

Em305VampireMp::Em305VampireMp(atn::Task* parent, const gs::NpcSetPoint* point)
    : Em305Vampire(parent, point), mUnk162C(0) {
    mUnk12A5_40 = 1;
    mUnk12A5_20 = 1;
    mStatus.mUnkE8.mUnk9C |= 0x10;
    mDoorRoutes.clear();
    mWeakenRoute.clear();
    Event::String path("database/chara/special/");
    Event::String name("db_em305_00_00.csv");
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
    mUnk14D4.VFunc01(fileName.c_str());
    mUnk1564.LoadRequest("/effect/ef_uc031.efp");
    mUnk1570.LoadRequest("/effect/ef_uc007.efp");
    mUnk157C.LoadRequest("/effect/ef_sk021a.efp");
    mUnk1588.LoadRequest("/effect/ef_sk025.efp");
}

Em305VampireMp::~Em305VampireMp() {}

bool Em305VampireMp::Query() {
    if (!mUnk1564.IsLoading() && (mUnk1438 == 0 || mUnk1438->IsQueriedTask()) && !mUnk1570.IsLoading() &&
        !mUnk157C.IsLoading() && !mUnk1588.IsLoading() && !mUnk14D4.IsLoading() && !fn_8013655C()) {
        fn_802EC38C();
        if (mUnk14D4.GetBuffer() != 0 && GameTask::instance_ != 0 && GameTask::instance_->mUnk10D8 != 0) {
            atn::Csv csv((const char*)mUnk14D4.GetBuffer(), mUnk14D4.GetSize());
            do {
                const char* cell = csv.GetNextCell();
                if (strcmp(cell, "weaken_route") == 0) {
                    int id;
                    do {
                        id = atn::atoi(csv.GetNextCell());
                        const GameScene::Point* point = GameTask::instance_->mUnk10D8->FindPoint(id);
                        if (point != 0) {
                            mWeakenRoute.push_back(point);
                        }
                    } while (id != 0);
                } else if (strcmp(cell, "door_route") == 0) {
                    DoorRoute route;
                    route.mPointA = atn::atoi(csv.GetNextCell());
                    route.mPointB = atn::atoi(csv.GetNextCell());
                    route.mGimmickId = atn::atoi(csv.GetNextCell());
                    route.mGimmickNo = atn::atoi(csv.GetNextCell());
                    mDoorRoutes.push_back(route);
                }
                if (strcmp(cell, "weaken_time") == 0) {
                    mTime1st = atoi(csv.GetNextCell());
                    mTime2nd = atoi(csv.GetNextCell());
                    mTime3rd = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "weaken_speed") == 0) {
                    mSpeed1st = atof(csv.GetNextCell());
                    mSpeed2nd = atof(csv.GetNextCell());
                    mSpeed3rd = atof(csv.GetNextCell());
                } else if (strcmp(cell, "speed_up_value") == 0) {
                    mSpdUpRate = atof(csv.GetNextCell());
                } else if (strcmp(cell, "speed_up_time") == 0) {
                    mSpdUpTime = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "speed_up_wait") == 0) {
                    mSpdUpWait = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "weaken_1to2") == 0) {
                    mUnk15F0 = atof(csv.GetNextCell());
                } else if (strcmp(cell, "weaken_2to3") == 0) {
                    mUnk15F4 = atof(csv.GetNextCell());
                } else if (strcmp(cell, "normal_wait_time") == 0) {
                    mUnk15A8 = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "through_wait_time") == 0) {
                    mUnk15AC = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "silver_arrow_count") == 0) {
                    mUnk1604 = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "stun_time") == 0) {
                    mUnk15B8 = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "tackle_skill") == 0) {
                    for (int i = 0; i < 3; i++) {
                        mTackleSkills[i] = db::GetSkill(atoi(csv.GetNextCell()));
                    }
                } else if (strcmp(cell, "rolling_skill") == 0) {
                    for (int i = 0; i < 3; i++) {
                        mRollingSkills[i] = db::GetSkill(atoi(csv.GetNextCell()));
                    }
                } else if (strcmp(cell, "shine_skill") == 0) {
                    for (int i = 0; i < 3; i++) {
                        mShineSkills[i] = db::GetSkill(atoi(csv.GetNextCell()));
                    }
                }
            } while (csv.NextLine());
        }
        mStatus.mUnk18 |= 0x1C0;
        mStatus.mUnk18 |= 0x1C011;
        mStatus.mUnk18 |= 0x3000000;
        if (mUnk1438 != 0) {
            mUnk1438->SetTaskPause(0);
            mUnk1438->FreezeTask();
        }
        mUnk15D4 = 2.0f;
        return true;
    }
    return false;
}

void Em305VampireMp::LoopExecute() {
    mUnk14F4 = mAIData.mTarget;
    if (!mUnk12A7_04 || !IsUnkD()) {
        if (IsUnkD() && mActionMode != 0 && !vfunc60()) {
            SetActionMode(0);
        }
        if (mUnk162C > 0) {
            mUnk162C--;
        }
        float hpRate = mStatus.mHP / mStatus.mUnkE8.mUnk84;
        if (hpRate < 0.5f) {
            mUnk150C = mTackleSkills[2];
            mUnk1514 = mRollingSkills[2];
            mUnk1510 = mShineSkills[2];
            mUnk1538 = 0.7f;
        } else if (hpRate < 0.8f) {
            mUnk150C = mTackleSkills[1];
            mUnk1514 = mRollingSkills[1];
            mUnk1510 = mShineSkills[1];
            mUnk1538 = 0.8f;
        } else {
            mUnk150C = mTackleSkills[0];
            mUnk1514 = mRollingSkills[0];
            mUnk1510 = mShineSkills[0];
            mUnk1538 = 1.0f;
        }
        if (mUnk162C > 0) {
            mUnk1538 *= 0.3f;
        }
        vfunc63();
    }
    if (mWeakenType == 0) {
        fn_803E6850(GameUI::instance_, this, mUnk1604 - mUnk1540, mUnk1604, 0);
    }
    if (!IsUnkD()) {
        mUnk15A0.Stop(5, 0);
        mUnk15A4.Stop(5, 0);
    } else {
        if (mActionMode == 7 && mUnk14F8 == 1) {
            mUnk15A0.Stop(5, 0);
            if (!fn_800CB58C(&mUnk15A4)) {
                mUnk15A4 = atn::SE::Play("SE_EM305_002", mPosition, 1.0f, 0, -1);
            }
        } else {
            mUnk15A4.Stop(5, 0);
            if (!fn_800CB58C(&mUnk15A0)) {
                mUnk15A0 = atn::SE::Play("SE_EM305_001", mPosition, 1.0f, 0, -1);
            }
        }
        fn_800CB6E4(&mUnk15A0, mPosition);
        fn_800CB6E4(&mUnk15A4, mPosition);
    }
    fn_8014C540();
    fn_80145334();
}

void Em305VampireMp::vfunc61() {
    fn_802EBABC();
}

void Em305VampireMp::vfunc63() {
    if (mUnk1524 > 0 && mActionMode != 15) {
        mUnk1524--;
    }
    if (mWeakenType != 0) {
        if (mXxxState == 1) {
            mXxxSpeed = 0.0f;
            mXxxTime++;
            if (mXxxTime >= mSpdUpWait * 30) {
                mXxxState = 2;
                mXxxTime = 0;
            }
        } else if (mXxxState == 2) {
            mXxxSpeed = mSpdUpRate;
            mXxxTime++;
            if (mXxxTime >= mSpdUpTime * 30) {
                mXxxState = 0;
                mXxxTime = 0;
            }
        } else {
            mXxxSpeed = 0.0f;
        }
    }
    if (!mAIData.HasTarget()) {
        SetControlMode(3);
    } else if (mUnk14F4 != 0) {
        switch (mActionMode) {
            case 6:
                fn_802EAC70();
                break;
            case 7:
                fn_802EAF68();
                break;
            case 8:
                fn_802EB1F4();
                break;
            case 13:
                fn_802EB61C();
                break;
            case 14:
                fn_802EB814();
                break;
            case 15:
                fn_802EB97C();
                break;
            case 2:
                vfunc57();
                break;
            default:
                fn_802EABE4();
                vfunc69();
                break;
        }
    }
    mUnk14FC++;
}

void Em305VampireMp::SetActionMode(int mode) {
    if (mAIData.mTarget != 0) {
        atn::Vector3 target = mAIData.mTarget->mPosition;
        atn::Vector3 direction = target - mPosition;
        PSVECNormalize((const Vec*)&direction, (Vec*)&direction);
        switch (mActionMode) {
            case 6:
                fn_802EBB14();
                break;
            case 7:
                fn_802EBBA8();
                break;
            case 8:
                break;
            case 13:
                fn_802EBF40();
                break;
            case 14:
                fn_802EC098();
                break;
            case 2:
                fn_802EC280();
                break;
            default:
                fn_802EBABC();
                if (mCtrlMode != 6) {
                    vfunc69();
                }
                break;
        }
    }
}

void Em305VampireMp::Draw() {
    if (mWeakenType != 0) {
        mModel.mUnk040 = mWeakenColor;
        mModel.fn_8009373C("op_02_cloud", 0);
    } else {
        mModel.mUnk040 = atn::Color(1.0f, 1.0f, 1.0f, 1.0f);
        mModel.fn_8009373C("op_02_cloud", 1);
        if (mStatus.mHP / mStatus.mUnkE8.mUnk84 < 0.5f) {
            atn::Color color(1.0f, 0.1f, 0.1f, 1.0f);
            if (mModel.fn_80092954("em305_body") != 0) {
                mModel.fn_80092954("em305_body")->SetUnk18(ToGXColor(color));
            }
            if (mModel.fn_80092954("em305_option") != 0) {
                mModel.fn_80092954("em305_option")->SetUnk18(ToGXColor(color));
            }
        }
    }
    fn_80149A30();
}

void Em305VampireMp::Damaged(AttackInfo& info, int a) {
    if (mUnk1524 <= 0 && info.mSkill->mId != 308) {
        info.mUnk64.mUnk04 = 0;
        info.mUnk88 = info.mSkill->mUnkC4;
        info.mUnk84 = 1;
        info.mUnk90 = 1;
        if (!mUnk12A7_04) {
            DamagedSub(info);
        } else {
            vfunc68(info);
        }
    } else {
        info.mUnk10 *= 0.0f;
        if (info.mSkill->mId == 308) {
            info.mUnk0C |= 0x800;
        }
        fn_80151448(info);
        if (!mUnk12A7_04) {
            DamagedSub(info);
        } else {
            vfunc68(info);
        }
    }
}

void Em305VampireMp::DamagedSub(AttackInfo& info) {
    if ((mStatus.mUnk0C & 0x20) == 0x20) {
        fn_802EC280();
    } else if (info.mSkill->mId == 308) {
        if (mUnk1524 > 0) {
            fn_802EC160();
        } else {
            mUnk1540++;
            if (mUnk1540 >= mUnk1604) {
                fn_802EBF40();
                mUnk1540 = 0;
            }
        }
    } else if (mStatus.mHP / mStatus.mUnkE8.mUnk84 < 0.85f && mXxxState == 0) {
        mXxxState = 1;
        mXxxTime = 0;
    }
}

void Em305VampireMp::GetSyncState(SyncState* state) {
    VampireSyncState* vampireState = static_cast<VampireSyncState*>(state);
    vampireState->mActionMode = mActionMode;
    vampireState->mActionState = mActionState;
    vampireState->mWeakenType = mWeakenType;
    vampireState->mUnk0C = mUnk1524;
    vampireState->mUnk0A = mUnk1540;
    vampireState->mUnk0B = mUnk14F8;
}

void Em305VampireMp::SetSyncState(const SyncState* state) {
    const VampireSyncState* vampireState = static_cast<const VampireSyncState*>(state);
    if (vampireState->mActionMode == 13 && mActionMode != 13) {
        fn_80232B7C(0, 0);
        atn::EffectManager::instance_->PlayEfp(mUnk1588, &mModel, 1.0f);
        if (lbl_8087F610 != 0) {
            fn_804DA490(lbl_8087F610, 4);
            fn_804DA4A4(lbl_8087F610, 0);
        }
    }
    if (vampireState->mActionMode == 14 && mActionMode != 14 && lbl_8087F610 != 0) {
        fn_804DA490(lbl_8087F610, 5);
        fn_804DA4A4(lbl_8087F610, 1);
    }
    if (vampireState->mActionMode == 15 && mActionMode != 15) {
        fn_80232B7C(this, 100);
        atn::EffectManager::instance_->PlayEfp(mUnk1594, &mModel, 1.0f);
        BattleTask::GetInstance()->fn_80108F38(fn_801781B0(this), 0x80);
    }
    if (vampireState->mActionMode != 15 && mActionMode == 15) {
        atn::EffectManager::instance_->GroupClear(this, 100, 0);
    }
    mActionMode = vampireState->mActionMode;
    mActionState = vampireState->mActionState;
    mWeakenType = vampireState->mWeakenType;
    mUnk1524 = vampireState->mUnk0C;
    mUnk1540 = vampireState->mUnk0A;
    mUnk14F8 = vampireState->mUnk0B;
}

void Em305VampireMp::vfunc69() {
    if (mUnk1500 == 0 && mUnk14F4 != 0) {
        if (mUnk14FC < mUnk15A8) {
            return;
        }
        atn::Vector3 target = mUnk14F4->mPosition;
        atn::Vector3 distance = target - mPosition;
        distance.y = 0.0f;
        if (distance.fn_8000D3A4() < 40.0f) {
            fn_802EBB14();
        } else {
            atn::Vector3 start = mPosition;
            atn::Vector3 end = mUnk14F4->mPosition;
            start.y += 3.0f;
            end.y += 3.0f;
            atn::ColliEntry entry;
            if (!fn_8004ED34(lbl_8087EE98, &entry, &start, &end, 0x80000000, &mColliCapsule, 0)) {
                atn::Vector3 direction = end - start;
                direction.fn_800F7FF0();
                mRotation.y = GetRotation(direction).y;
                fn_802EBBA8();
            }
        }
    }
    if (mUnk1500 == 1) {
        if (mUnk1524 <= 0) {
            fn_802EC098();
        } else {
            atn::Vector3 distance = mPosition - mWeakenRoute[mUnk1560]->mPosition;
            distance.y = 0.0f;
            if (distance.GetSquareLength() < 100.0f) {
                mUnk1560++;
                if (mUnk1560 >= (int)mWeakenRoute.size()) {
                    mUnk1560 = 0;
                }
                fn_8017039C(mWeakenRoute[mUnk1560]->mId, 0);
            }
        }
    }
}

void Em305VampireMp::vfunc64() {}
