#include "Em305Vampire.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "Event/CommonData.h"
#include "GameTask.h"
#include "GimmickCommon.h"
#include "GimmickManager.h"
#include "MP/Manager2.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "db/Skill.h"
#include "gmk/ScriptParam.h"
#include "gs/NpcSetPoint.h"

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
Event::String fn_8006AFF8(const Event::String& a, const Event::String& b);  // operator+
int fn_800CB58C(const atn::SoundHandle* sound);                             // is the sound playing
void fn_800CB6E4(atn::SoundHandle* sound, const atn::Vector3& position);    // moves the sound
void fn_80126214(CharaPointMove* pointMove);                                // finds the next direction
float fn_8012DB04(const CharaStatus* status);                               // factor of the speed
atn::Vector3 fn_801781B0(const CharaTask* chara);                           // middle of the collision capsule
void fn_804DA490(MP::Manager2* manager, int no);                            // plays a track of the music
void fn_804DA4A4(MP::Manager2* manager, int a);
// Finds what a sphere that moves from position by velocity hits first.
int fn_8004D388(atn::ColliList* list, atn::ColliEntry* result, const atn::Vector3* position, const atn::Vector3* velocity,
                unsigned int mask, const atn::ColliBase* ignore, int flag, float radius);
}

static inline bool IsZero(const atn::Vector3& v) {
    return v.x == 0.0f && v.y == 0.0f && v.z == 0.0f;
}

static inline void Transform(const atn::Matrix3x4& matrix, atn::Vector3& v) {
    PSMTXMultVec(matrix.m, (const Vec*)&v, (Vec*)&v);
}

// Rotation around x and y that points along a direction.
static inline atn::Vector3 GetRotation(const atn::Vector3& direction) {
    atn::Vector3 rotation(direction);
    atn::DirectionToRotation(rotation);
    return rotation;
}

static inline atn::Vector3 Rotate(const atn::Matrix3x4& matrix, const atn::Vector3& v) {
    atn::Vector3 result(v);
    PSMTXMultVec(matrix.m, (const Vec*)&result, (Vec*)&result);
    return result;
}

static inline void ChangeMusic(int no, int a) {
    if (lbl_8087F610 != 0) {
        fn_804DA490(lbl_8087F610, no);
        fn_804DA4A4(lbl_8087F610, a);
    }
}

inline const Em305Vampire::DoorRoute* Em305Vampire::FindDoorRoute(int pointA, int pointB) const {
    for (unsigned int i = 0; i < mDoorRoutes.size(); i++) {
        const DoorRoute& route = mDoorRoutes[i];
        if (pointA == route.mPointA && pointB == route.mPointB) {
            return &mDoorRoutes[i];
        }
        if (pointA == route.mPointB && pointB == route.mPointA) {
            return &mDoorRoutes[i];
        }
    }
    return 0;
}

inline void Em305Vampire::StartDoor(const atn::Vector3& position, const DoorRoute* route) {
    mUnk14F8 = 0;
    mUnk14FC = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mActionMode = 8;
    SetControlMode(6);
    mUnk560 = 4;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 2, 0.0f, 1, 0, 0.1f, 1);
    mUnk1544 = mPosition;
    mUnk1550 = position;
    mUnk155C = route;
}

Em305Vampire::Em305Vampire(atn::Task* parent, const gs::NpcSetPoint* point)
    : SpecialEnemyBase(parent, point),
      mUnk14F8(0),
      mUnk14FC(0),
      mUnk1500(0),
      mUnk1504(0),
      mUnk1508(0),
      mUnk150C(0),
      mUnk1510(0),
      mUnk1514(0),
      mUnk1524(0),
      mWeakenType(0),
      mXxxSpeed(0.0f),
      mXxxState(0),
      mXxxTime(0),
      mUnk1538(1.0f),
      mUnk153C(0),
      mUnk1540(0),
      mUnk1544(0.0f, 0.0f, 0.0f),
      mUnk1550(0.0f, 0.0f, 0.0f),
      mUnk155C(0),
      mUnk1560(0),
      mUnk15B8(450),
      mDebugDisp(0),
      mWeakenColor(0.1f, 0.1f, 0.1f, 1.0f),
      mUnk15D4(1.0f),
      mSpeed1st(0.0f),
      mSpeed2nd(0.0f),
      mSpeed3rd(0.0f),
      mTime1st(0),
      mTime2nd(0),
      mTime3rd(0),
      mUnk15F0(0.0f),
      mUnk15F4(0.0f),
      mSpdUpRate(0.0f),
      mSpdUpTime(0),
      mSpdUpWait(0),
      mUnk1604(1) {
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
    mUnk1594.LoadRequest("/effect/ef_sc003_01c.efp");
    mUnk14CC_40 = 1;
}

Em305Vampire::~Em305Vampire() {
    mUnk15A0.Stop(5, 0);
    mUnk15A4.Stop(5, 0);
}

bool Em305Vampire::Query() {
    if (!mUnk1564.IsLoading() && (mUnk1438 == 0 || mUnk1438->IsQueriedTask()) && !mUnk1570.IsLoading() &&
        !mUnk157C.IsLoading() && !mUnk1588.IsLoading() && !mUnk1594.IsLoading() &&
        !mUnk14D4.IsLoading() && !fn_8013655C()) {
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
                    mUnk150C = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "rolling_skill") == 0) {
                    mUnk1514 = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "shine_skill") == 0) {
                    mUnk1510 = db::GetSkill(atoi(csv.GetNextCell()));
                }
            } while (csv.NextLine());
        }
        mStatus.mUnk18 |= 0x1C0;
        mStatus.mUnk18 |= 0x1C015;
        mStatus.mUnk18 |= 0x3000000;
        if (mUnk1438 != 0) {
            mUnk1438->SetTaskPause(0);
            mUnk1438->FreezeTask();
        }
        return true;
    }
    return false;
}

void Em305Vampire::LoopExecute() {
    mUnk14F4 = mAIData.mTarget;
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
        mUnk15A0.Stop(5, 0);
        mUnk15A4.Stop(5, 0);
    } else {
        if ((mStatus.mUnk0C & 0x20) != 0x20) {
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
        if (mUnk14F4 != 0) {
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
    }
    mUnk14FC++;
    fn_8014C540();
    fn_80145334();
}

void Em305Vampire::Draw() {
    if (mWeakenType != 0) {
        mModel.mUnk040 = mWeakenColor;
        mModel.fn_8009373C("op_02_cloud", 0);
    } else {
        mModel.mUnk040 = atn::Color(1.0f, 1.0f, 1.0f, 1.0f);
        mModel.fn_8009373C("op_02_cloud", 1);
    }
    fn_80149A30();
}

void Em305Vampire::Damaged(AttackInfo& info, int a) {
    if (info.mSkill->mId == 10000) {
        fn_80151448(info);
        DamagedSub(info);
    } else if (mUnk1524 <= 0 && info.mSkill->mId != 308) {
        info.mUnk64.mUnk04 = 0;
        info.mUnk88 = info.mSkill->mUnkC4;
        info.mUnk84 = 1;
        info.mUnk90 = 1;
        mUnk1504++;
        if (mUnk1504 == 3) {
            GameTask::instance_->SetLocalFlag(4, 1);
        }
        if (mWeakenType == 0 && mActionMode == 0) {
            fn_802EBBA8();
        }
    } else {
        if ((mActionMode >= 6 && mActionMode <= 8) || (mActionMode >= 14 && mActionMode <= 15)) {
            info.mUnk10 *= 0.0f;
        } else {
            info.mUnk10 *= 0.1f;
        }
        if (mActionMode == 15) {
            info.mUnk0C |= 0x80;
        }
        if (info.mSkill->mId == 308) {
            if (mUnk153C == 0) {
                GameTask::instance_->SetLocalFlag(4, 2);
                mUnk153C = 1;
            } else {
                GameTask::instance_->SetLocalFlag(4, 4);
            }
            info.mUnk0C |= 0x800;
        }
        fn_80151448(info);
        DamagedSub(info);
    }
}

void Em305Vampire::DamagedSub(AttackInfo& info) {
    if (info.mSkill->mId == 308) {
        mUnk1540++;
        if (mUnk1540 >= mUnk1604) {
            fn_802EBF40();
        }
    } else if (info.mSkill->mId == 6033) {
        fn_802EC160();
    } else if (mXxxState == 0) {
        mXxxState = 1;
        mXxxTime = 0;
    }
    if ((mStatus.mUnk0C & 0x20) == 0x20) {
        fn_802EC280();
    }
}

void Em305Vampire::UpdateCollision() {
    mUnk5A4.y = 3.0f;
    mUnk5B0 = 10.0f;
    mUnk620 = mUnk5B0 * 0.5f;
    mUnk614 = mPosition + mUnk5A4;
    mUnk614.y += mUnk620;
    atn::Matrix3x4 center(*mModel.GetNodeMatrix("center_chara"));
    atn::Matrix3x4* matrix = &center;
    if (matrix != 0) {
        mUnk5B0 = 10.0f;
        atn::Vector3 startOffset(0.0f, -5.0f, 0.0f);
        atn::Vector3 start(matrix->GetTranslation());
        atn::Vector3 endOffset(0.0f, 5.0f, 0.0f);
        atn::Vector3 end(matrix->GetTranslation());
        matrix->m[0][3] = 0.0f;
        matrix->m[1][3] = 0.0f;
        matrix->m[2][3] = 0.0f;
        Transform(*matrix, startOffset);
        Transform(*matrix, endOffset);
        start += startOffset;
        end += endOffset;
        mColliCapsule.Set(start, end, mUnk5B0);
    }
    mColliCapsule.SetAttribute(0x80);
}

void Em305Vampire::fn_802EA490() {
    float distance = 0.0f;
    float speed = 1.0f;
    atn::Vector3 rotation(mRotation);
    if (mCtrlMode == 7) {
        fn_80126214(&mPointMove);
        atn::Vector3 direction(mPointMove.mUnk58);
        if (GameTask::instance_ != 0 && GameTask::instance_->mUnk10D8 != 0 && mPointMove.mUnk00 > 0 &&
            mPointMove.mUnk04 > 0) {
            const GameScene::Unk98& from = GameTask::instance_->mUnk10D8->mUnk98[mPointMove.mUnk00 - 1];
            const GameScene::Unk98& to = GameTask::instance_->mUnk10D8->mUnk98[mPointMove.mUnk04 - 1];
            const DoorRoute* route = FindDoorRoute(from.mUnk00, to.mUnk00);
            if (route != 0) {
                atn::Vector3 position(to.mPosition);
                StartDoor(position, route);
                return;
            }
        }
        distance = direction.fn_8000D3A4();
        if (distance < 0.0001f) {
            rotation = mRotation;
        } else {
            rotation = GetRotation(direction.GetNormalize());
        }
        if (mWeakenType == 1) {
            speed *= mUnk1538 * (mSpeed1st + mXxxSpeed);
        } else if (mWeakenType == 2) {
            speed *= mUnk1538 * (mSpeed2nd + mXxxSpeed);
        } else if (mWeakenType == 3) {
            speed *= mUnk1538 * (mSpeed3rd + mXxxSpeed);
        } else {
            speed *= mUnk15D4;
        }
        if (mWeakenType != 0) {
            speed *= fn_8012DB04(&mStatus);
        }
    } else if (mCtrlMode == 6) {
        fn_8013A258();
        return;
    }
    fn_8013CB68(distance, rotation, speed * mMoveSpeed, 1);
}

void Em305Vampire::vfunc69() {
    if (mUnk1500 == 0 && mUnk14F4 != 0) {
        if (mUnk14FC < mUnk15A8) {
            return;
        }
        atn::Vector3 target = mUnk14F4->mPosition;
        atn::Vector3 distance = target - mPosition;
        distance.y = 0.0f;
        if (distance.fn_8000D3A4() < 40.0f) {
            fn_802EBB14();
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

void Em305Vampire::fn_802EABE4() {
    if (mCtrlMode < 6 || mCtrlMode > 7) {
        SetControlMode(3);
        if (mUnk1500 == 1) {
            fn_8017039C(mWeakenRoute[mUnk1560]->mId, 0);
        } else {
            fn_80170A20(mUnk14F4, -1.0f, 0);
        }
    }
    fn_802EA490();
}

void Em305Vampire::fn_802EAC70() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_802EBABC();
        return;
    }
    float frame = mModel.GetMotionFrame(0);
    if (31.0f <= frame && frame <= 33.0f) {
        BattleTask::instance_->Attack(0, 0, this, mUnk1510, mUnk590, 0.0f, 60, 5);
    }
    if (mUnk14F4 != 0) {
        atn::Vector3 direction = mUnk14F4->mPosition - mPosition;
        mRotation.y = GetRotation(direction.GetNormalize()).y;
    }
}

void Em305Vampire::fn_802EAF68() {
    if (mUnk14F8 == 0) {
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 0x140, 0.0f, 1, 0, 0.1f, 1);
            mUnk14F8 = 1;
            mUnk14FC = 0;
            fn_80232B7C(this, 101);
            atn::EffectManager::instance_->PlayEfp(mUnk157C, &mModel, 1.0f);
        }
    } else if (mUnk14F8 == 1) {
        bool isHit = false;
        atn::ColliEntry entry;
        if (fn_8004D388(lbl_8087EE98, &entry, &mUnk614, &mUnk1518, 0x80000000, &mColliCapsule, 0, mUnk620)) {
            isHit = true;
        }
        fn_80144710();
        if (BattleTask::instance_->Attack(0, 0, this, mUnk150C, mUnk590, 0.0f, 10, 5)) {
            isHit = true;
        }
        if (isHit) {
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 0x141, 0.0f, 0, 0, 0.1f, 1);
            mUnk14F8 = 2;
            mUnk14FC = 0;
            atn::EffectManager::instance_->GroupClear(this, 101, 1);
        } else {
            mPosition += mUnk1518;
        }
    } else if (mUnk14F8 == 2) {
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            fn_802EBABC();
        }
    }
}

void Em305Vampire::fn_802EB1F4() {
    atn::Vector3 distance = mUnk1550 - mUnk1544;
    if (mUnk14F8 == 0) {
        if (mUnk14FC > mUnk15AC) {
            mUnk14FC = 0;
            mUnk14F8 = 1;
            for (GimmickCommon* gimmick = GimmickManager::instance_->GetHead(); gimmick != 0;
                 gimmick = gimmick->mNext) {
                if (mUnk155C->mGimmickId == gimmick->mId && mUnk155C->mGimmickNo == gimmick->mNo) {
                    gmk::ScriptParam param(4);
                    gimmick->ScriptTrigger(&param);
                    break;
                }
            }
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 0x142, 0.0f, 0, 0, 0.1f, 1);
        } else {
            mRotation.y += (GetRotation(distance.GetNormalize()).y - mRotation.y) * 0.2f;
        }
    } else if (mUnk14F8 == 1) {
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            fn_802EBABC();
        }
        float speed = distance.fn_8000D3A4() / mModel.GetMotionEndFrame(0);
        mPosition += distance.GetNormalize() * speed;
    }
}

void Em305Vampire::fn_802EB61C() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_802EBABC();
        return;
    }
    float frame = mModel.GetMotionFrame(0);
    if (2.0f <= frame && frame <= 2.5f) {
        float hpRate = mStatus.mHP / mStatus.mUnkE8.mUnk84;
        if (hpRate < mUnk15F4) {
            mWeakenType = 3;
        } else if (hpRate < mUnk15F0) {
            mWeakenType = 2;
        } else {
            mWeakenType = 1;
        }
        if (mWeakenType == 1) {
            mUnk1524 = mTime1st * 30;
        } else if (mWeakenType == 2) {
            mUnk1524 = mTime2nd * 30;
        } else if (mWeakenType == 3) {
            mUnk1524 = mTime3rd * 30;
        }
        unsigned int nearest = 0;
        float minDistance = 1e16f;
        for (unsigned int i = 0; i < mWeakenRoute.size(); i++) {
            atn::Vector3 distance;
            distance = mPosition - mWeakenRoute[i]->mPosition;
            if (distance.GetSquareLength() < minDistance) {
                minDistance = distance.GetSquareLength();
                nearest = i;
            }
        }
        mUnk1560 = nearest;
        mUnk1500 = 1;
    }
}

void Em305Vampire::fn_802EB814() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk1500 = 0;
        fn_802EBABC();
    } else if (45.0f <= mModel.GetMotionFrame(0)) {
        BattleTask::instance_->Explode(this, mUnk1514, mUnk590, mPosition, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
    }
    if (mWeakenType != 0) {
        float frame = mModel.GetMotionFrame(0);
        if (80.0f <= frame && frame <= 83.0f) {
            BattleTask::GetInstance()->Explode(this, mUnk1514, BattleTask::GetInstance()->GetHitId(), mPosition, mRotation,
                                               0.0f, 0, 30, -1, -1, 1.0f);
            GameTask::instance_->SetLocalFlag(5, 1);
            mWeakenType = 0;
            mUnk1540 = 0;
        }
    }
}

void Em305Vampire::fn_802EB97C() {
    if (mUnk14FC >= mUnk15B8) {
        atn::EffectManager::instance_->GroupClear(this, 100, 0);
        fn_802EBABC();
    }
}

void Em305Vampire::vfunc57() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk12A4_02 = 1;
        mColliCapsule.ClearFlags(1);
        StopModelEfp(1);
        if (mUnk1434 > 0) {
            mUnk1434--;
        } else {
            mUnk12A6_80 = 1;
            fn_801765D8();
            fn_800EE360();
        }
    } else {
        mUnk1434 = 0;
    }
}

void Em305Vampire::fn_802EBABC() {
    mUnk14F8 = 0;
    mUnk14FC = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mActionMode = 0;
    SetControlMode(3);
}

void Em305Vampire::fn_802EBB14() {
    mUnk14F8 = 0;
    mUnk14FC = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mActionMode = 6;
    SetControlMode(6);
    mUnk560 = 4;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x145, 0.0f, 0, 1, 0.1f, 1);
}

void Em305Vampire::fn_802EBBA8() {
    if (mUnk14F4 != 0) {
        mUnk14F8 = 0;
        mUnk14FC = 0;
        mUnk590 = BattleTask::instance_->GetHitId();
        mActionMode = 7;
        SetControlMode(6);
        mUnk560 = 4;
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotion(0, 0x13F, 0.0f, 0, 0, 0.1f, 1);
        mUnk1518 = mUnk14F4->mPosition - mPosition;
        mUnk1518.y = 0.0f;
        if (IsZero(mUnk1518)) {
            atn::Matrix3x4 matrix(atn::RotMatrix('y', mRotation.y));
            mUnk1518 = Rotate(matrix, atn::Vector3(0.0f, 0.0f, 1.0f));
        }
        mUnk1518.fn_800F7FF0();
        mRotation = GetRotation(mUnk1518);
        mUnk1518 *= 5.0f;
    }
}

void Em305Vampire::fn_802EBF40() {
    mUnk14F8 = 0;
    mUnk14FC = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mActionMode = 13;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 0.2f);
    mModel.SetMotion(0, 0x14D, 0.0f, 0, 0, 0.1f, 1);
    atn::EffectManager::instance_->GroupClear(this, 100, 1);
    atn::EffectManager::instance_->GroupClear(this, 101, 1);
    StopModelEfp(0);
    fn_80232B7C(0, 0);
    atn::EffectManager::instance_->PlayEfp(mUnk1588, &mModel, 1.0f);
    ChangeMusic(4, 0);
}

void Em305Vampire::fn_802EC098() {
    mUnk14F8 = 0;
    mUnk14FC = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mActionMode = 14;
    mXxxSpeed = 0.0f;
    mXxxState = 0;
    mXxxTime = 0;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x66, 0.0f, 0, 0, 0.1f, 1);
    PlayModelEfp();
    ChangeMusic(5, 1);
}

void Em305Vampire::fn_802EC160() {
    mUnk14F8 = 0;
    mUnk14FC = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mActionMode = 15;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 0.0f);
    mModel.SetMotion(0, 2, 0.0f, 1, 1, 0.1f, 1);
    fn_80232B7C(this, 100);
    atn::EffectManager::instance_->PlayEfp(mUnk1594, &mModel, 1.0f);
    BattleTask::GetInstance()->fn_80108F38(fn_801781B0(this), 0x80);
}

void Em305Vampire::fn_802EC280() {
    mUnk14F8 = 0;
    mUnk14FC = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    ClearConditionEffect();
    fn_80178A6C();
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    mActionMode = 2;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x2E, 0.0f, 0, 0, 0.1f, 1);
    atn::EffectManager::instance_->GroupClear(this, 100, 1);
    atn::EffectManager::instance_->GroupClear(this, 101, 1);
    mUnk15A0.Stop(5, 0);
    mUnk15A4.Stop(5, 0);
    fn_800EB7A0();
}

void Em305Vampire::fn_802EC38C() {
    atn::MindowsFolder* folder = mUnk15BC.CreateFolder("em305");
    folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
    folder->AddColorRGB("WeakenColor", &mWeakenColor, 0.0f, 1.0f, 0.1f, 0, 0);
    folder->AddFloat("Speed1st", &mSpeed1st, 0.1f, 10.0f, 0.1f, 0, 0);
    folder->AddInt("Time1st", &mTime1st, 0, 100, 1, 0, 0);
    folder->AddFloat("Speed2nd", &mSpeed2nd, 0.1f, 10.0f, 0.1f, 0, 0);
    folder->AddInt("Time2nd", &mTime2nd, 0, 100, 1, 0, 0);
    folder->AddFloat("Speed3rd", &mSpeed3rd, 0.1f, 10.0f, 0.1f, 0, 0);
    folder->AddInt("Time3rd", &mTime3rd, 0, 100, 1, 0, 0);
    folder->AddFloat("1stTo2nd", &mUnk15F0, 0.0f, 1.0f, 0.01f, 0, 0);
    folder->AddFloat("2ndTo3rd", &mUnk15F4, 0.0f, 1.0f, 0.01f, 0, 0);
    folder->AddInt("WeakenType", &mWeakenType, 0, 10, 1, 0, 0);
    folder->AddFloat("SpdUpRate", &mSpdUpRate, 0.0f, 1.0f, 0.01f, 0, 0);
    folder->AddInt("SpdUpTime", &mSpdUpTime, 0, 100, 1, 0, 0);
    folder->AddInt("SpdUpWait", &mSpdUpWait, 0, 100, 1, 0, 0);
    folder->AddInt("xxxState", &mXxxState, 0, 100, 1, 0, 0);
    folder->AddInt("xxxTime", &mXxxTime, 0, 100, 1, 0, 0);
    folder->AddFloat("xxxSpeed", &mXxxSpeed, 0.0f, 100.0f, 1.0f, 0, 0);
}

void Em305Vampire::vfunc64() {}

void Em305Vampire::vfunc63() {}

void Em305Vampire::SetActionMode(int mode) {}

void Em305Vampire::vfunc61() {}
