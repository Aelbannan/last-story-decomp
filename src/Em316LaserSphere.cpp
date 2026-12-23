#include "Em316LaserSphere.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "AttackInfo.h"
#include "BattleTask.h"
#include "Config.h"
#include "EnemyManager.h"
#include "Event/CommonData.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "Random.h"
#include "atn/ColliBase.h"
#include "atn/ColliUtil.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/Material.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/RenderConfig.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include <boost/tokenizer.hpp>
#include "chr/ControlMagic.h"
#include "chr/ControlStickByQuark.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"
#include "std/vector.h"

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
void fn_80094D88(atn::ModelBase* model, int a, int b, int c, int d, int e);
// The insert of std::vector for pointers, which std/vector.h does not have. It is weak and first used in this file.
Em316LaserSphere** fn_8031ACC0(std::vector<Em316LaserSphere*>* vector, Em316LaserSphere** position,
                               Em316LaserSphere* const& value, std::__vec_bool<true>);
}

float Em316LaserSphere::mTurnAngle = atn::math::DegreeToRadian(70.0f);
int Em316LaserSphere::mIsCountUpdated;

static const char* const sSoundName[4] = {
    "SE_EM601_006",
    "SE_EM601_002",
    "SE_EM601_006",
    "SE_EM601_004",
};

Em316LaserSphere::Em316LaserSphere(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mUnk14B8(0), mUnk14BC(0), mUnk14C0(0), mUnk14C4(0), mUnk14C8(0), mUnk14CC(1),
      mUnk14D0(-1), mUnk14D4(0), mUnk14D8(0.0f, 0.0f, 0.0f), mUnk14E4(0.0f, 0.0f, 0.0f), mAppearMoveRate(0.25f),
      mUnk14F4(0.0f, 0.0f, 0.0f), mUnk1500(25.0f), mUnk1520(0), mUnk1524(0), mUnk153C(0), mUnk1540(0.0f, 0.0f, 0.0f),
      mUnk155C(0.0f, 0.0f, 0.0f), mUnk1568(0.0f, 0.0f, 0.0f), mUnk1574(60), mUnk1578(0), mUnk15B4(0), mLaserWait(60),
      mMoveWait(15), mDebugDisp(0), mDebugLog(0), mUnk1C98(4), mUnk1C9C(8) {
    Event::String path("database/chara/special/");
    Event::String name("db_em601_00_00.csv");
    typedef boost::tokenizer<boost::char_separator<char> > Tokenizer;
    Event::String userData(point->mUserData);
    Tokenizer tokens(userData, boost::char_separator<char>(";"));
    for (Tokenizer::iterator it = tokens.begin(); it != tokens.end(); ++it) {
        if (strncmp(it->c_str(), "db_name=", 8) == 0) {
            name = it->c_str() + 8;
        } else if (strncmp(it->c_str(), "target=", 7) == 0) {
            mUnk14D0 = atn::atoi(it->c_str() + 7);
        }
    }
    Event::String fileName(path + name);
    mUnk14B0.VFunc01(fileName.c_str());
    mUnk1550.LoadRequest("ef_uc066.efp");
    mUnk1584.LoadRequest("ef_sk043c_01.eff");
    mUnk1590.LoadRequest("ef_sk043a.efp");
    mUnk159C.LoadRequest("ef_sk043g_01.eff");
    mUnk15A8.LoadRequest("ef_sk043g_02.eff");
    for (int i = 0; i < 3; i++) {
        mUnk1648[i].LoadRequest("em316_00_bs00.model", 0);
    }
    mUnk12A5_20 = 1;
}

Em316LaserSphere::~Em316LaserSphere() {}

bool Em316LaserSphere::Query() {
    for (int i = 0; i < 3; i++) {
        if (mUnk1648[i].IsLoading()) {
            return false;
        }
    }
    if (!IsLoading() && !mUnk14B0.IsLoading() && !mUnk1550.IsLoading() && !mUnk1584.IsLoading() &&
        !mUnk1590.IsLoading() && !mUnk159C.IsLoading() && !mUnk15A8.IsLoading()) {
        atn::MindowsFolder* folder = mUnk1C8C.CreateFolder("Bit");
        folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
        folder->AddInt("LaserWait", &mLaserWait, 1, 10000, 1, 0, 0);
        folder->AddInt("MoveWait", &mMoveWait, 1, 10000, 1, 0, 0);
        folder->AddBool("DebugLog", &mDebugLog, 0, 0);
        folder->AddFloat("AppearMoveRate", &mAppearMoveRate, 0.01f, 0.99f, 0.1f, 0, 0);
        folder->AddInt("ActionMode", &mActionMode, 1, 100, 1, 0, 0);
        folder->AddVector3("Pos", &mPosition, 1.0f, 100.0f, 1.0f, 0, 0);
        if (mUnk14B0.GetBuffer() != 0) {
            atn::Csv csv(mUnk14B0.GetBuffer(), mUnk14B0.GetSize());
            do {
                const char* cell = csv.GetNextCell();
                if (strcmp(cell, "LaserID") == 0) {
                    mUnk157C = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "TackleID") == 0) {
                    mUnk1580 = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "MoveWait") == 0) {
                    mMoveWait = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "LaserWait") == 0) {
                    mLaserWait = atoi(csv.GetNextCell());
                }
            } while (csv.NextLine());
        }
        mStatus.mUnk18 |= 0x1C0;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0xC21D;
        mStatus.mUnk18 |= 0x2880000;
        if (mUnk14D0 <= 0) {
            mUnk14D4 = PlayerManager::instance_->GetHead();
        } else {
            mUnk14D4 = PlayerManager::instance_->FindByField58(mUnk14D0);
        }
        mUnk54C |= 0x200;
        for (int i = 0; i < 3; i++) {
            fn_80094D88(&mUnk1648[i], 3, 0, 0, 0, 0);
            atn::ModelBase& model = mUnk1648[i];
            model.mUnk040 = atn::Color(1.0f, 1.0f, 1.0f, atn::Lerp(1.0f, 0.0f, (i + 1) / 4.0f));
            mUnk1648[i].mAttributes |= 0x10;
        }
        return true;
    }
    return false;
}

void Em316LaserSphere::LoopExecute() {
    for (int i = 2; i >= 0; i--) {
        mUnk1648[i].fn_80316E38(i == 0 ? mModel.fn_80266154() : mUnk1648[i - 1].fn_80266154());
        mUnk1648[i].fn_800902C0((atn::MotionBuffer*)0, boost::function<void(atn::MotionBuffer*, int)>());
    }
    fn_80317EA0();
    mUnk14C0++;
    mUnk1574--;
    mUnk1520++;
    if (mAIData.mUnkC0 == 0 || mUnk14B8 == 0) {
        SetControlMode(3);
    } else {
        if (mUnk14B8 != 0) {
            switch (mActionMode) {
                case 7:
                case 12:
                    fn_80319384();
                    break;
                case 2:
                    vfunc57();
                    break;
                case 6:
                    fn_803191FC();
                    break;
                case 10:
                    fn_803199A4();
                    break;
                case 8:
                    fn_80319578();
                    break;
                case 9:
                    fn_8031958C();
                    break;
                case 11:
                    fn_80318F9C();
                    break;
                default:
                    fn_80318F98();
                    fn_80317EF8();
                    break;
            }
        }
        if (mActionMode != 2 && mActionMode != 11 && mActionMode != 12) {
            fn_80318A30();
        }
        if (!mIsCountUpdated) {
            fn_803176D0();
            mIsCountUpdated = 1;
        }
        if (mStatus.fn_80316F74() || (mStatus.mUnk0C & 0x800000) == 0x800000 ||
            (mStatus.mUnk0C & 0x1000000) == 0x1000000) {
            atn::Material* material = mModel.fn_80092954("em316_light");
            atn::Color color = atn::fn_8000DD14(material->GetUnk18());
            color.r = MAX(0.2f, color.r - 0.1f);
            color.g = MAX(0.2f, color.g - 0.1f);
            color.b = MAX(0.2f, color.b - 0.1f);
            material->SetUnk18(atn::fn_80316FC0(color));
        } else {
            atn::Material* material = mModel.fn_80092954("em316_light");
            atn::Color color = atn::fn_8000DD14(material->GetUnk18());
            color.r = MIN(0.6f, color.r + 0.1f);
            color.g = MIN(0.6f, color.g + 0.1f);
            color.b = MIN(0.6f, color.b + 0.1f);
            material->SetUnk18(atn::fn_80316FC0(color));
        }
        for (int i = 2; i >= 0; i--) {
            atn::Material* material = mUnk1648[i].fn_80092954("em316_light");
            material->SetUnk18(mModel.fn_80092954("em316_light")->GetUnk18());
        }
    }
    fn_80318720();
    fn_8014C540();
    Update();
    fn_80318594();
}

void Em316LaserSphere::Draw() {
    mIsCountUpdated = 0;
    DrawRegister();
    for (int i = 0; i < 3; i++) {
        if ((mModel.fn_80266154().GetTranslation() - mUnk1648[i].fn_80266154().GetTranslation()).GetSquareLength() >
            25.0f) {
            mUnk1648[i].DrawRegister();
        }
    }
}

void Em316LaserSphere::Damaged(AttackInfo& info, int a) {
    info.mUnk10 *= 0.0f;
    fn_80151448(info);
    DamagedSub(info);
}

inline void Em316LaserSphere::StartStagger() {
    ClearCounter();
    mActionMode = 12;
    SetControlMode(3);
    atn::Vector3 position = fn_80318648(mUnk14B8);
    mUnk1504 = mPosition;
    mUnk1510 = mPosition;
    if (mUnk1510.y > position.y) {
        mUnk1510.y = position.y;
    }
    mUnk151C = 0.0f;
}

void Em316LaserSphere::DamagedSub(AttackInfo& info) {
    if (IsUnkI()) {
        fn_8031A484();
    } else if (info.mSkill != 0 && (info.mSkill->mUnk90 & 0x800000) == 0x800000) {
        StartStagger();
    } else {
        fn_80319C10();
    }
}

inline void Em316LaserSphere::Appear(const atn::Vector3& a, const atn::Vector3& b) {
    ClearCounter();
    mActionMode = 6;
    SetControlMode(3);
    mUnk14D8 = a + b;
    mPosition = mUnk14E4 = a + b;
    if (!b.IsZero()) {
        mRotation = atn::fn_80011034(b);
    }
    atn::EffectManager::instance_->PlayEfp(mUnk1550, &mModel, 1.0f);
    atn::SE::Play(sSoundName[0], 1.0f, 0, -1);
}

void Em316LaserSphere::StartAppear(const atn::Vector3& a, const atn::Vector3& b) {
    Appear(a, b);
}

void Em316LaserSphere::fn_803176D0() {
    std::vector<Em316LaserSphere*> spheres;
    for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
        if (enemy->IsUnkD() && (enemy->GetUnk146C() == 45 || enemy->GetUnk146C() == 49)) {
            Em316LaserSphere* sphere = (Em316LaserSphere*)enemy;
            bool isInserted = false;
            for (std::vector<Em316LaserSphere*>::iterator it = spheres.begin(); it != spheres.end(); ++it) {
                if ((*it)->GetOwnerPlayer()->GetCharaId() >= sphere->GetOwnerPlayer()->GetCharaId()) {
                    fn_8031ACC0(&spheres, &*it, sphere, std::__vec_bool<true>());
                    isInserted = true;
                    break;
                }
            }
            if (!isInserted) {
                spheres.push_back(sphere);
            }
        }
    }
    int count = 0;
    int charaId = -1;
    std::vector<int> counts;
    for (unsigned int i = 0; i < spheres.size(); i++) {
        Em316LaserSphere* sphere = spheres[i];
        if (charaId != sphere->GetOwnerPlayer()->mCharaId) {
            sphere->mUnk14C4 = 0;
            count = 0;
            sphere->mUnk14C8 = 0;
            counts.push_back(1);
        } else {
            count++;
            counts[counts.size() - 1]++;
            sphere->mUnk14C4 = 1;
            sphere->mUnk14C8 = count;
        }
        charaId = sphere->GetOwnerPlayer()->mCharaId;
    }
    charaId = -1;
    int index = -1;
    for (unsigned int i = 0; i < spheres.size(); i++) {
        Em316LaserSphere* sphere = spheres[i];
        if (charaId != sphere->GetOwnerPlayer()->mCharaId) {
            index++;
            sphere->mUnk14CC = counts[index];
        } else {
            sphere->mUnk14CC = counts[index];
        }
        charaId = sphere->GetOwnerPlayer()->mCharaId;
    }
}

void Em316LaserSphere::fn_80317EA0() {
    PlayerTask* player = PlayerManager::instance_->GetHead();
    if (player->mUnk12A4_10) {
        mAIData.mPrevTarget = mAIData.mTarget;
        mUnk1454 = 0;
        mUnk14B8 = player;
        mAIData.mTarget = mUnk14B8;
    } else {
        mUnk1454 = 1;
        mUnk14B8 = mAIData.mTarget;
    }
    if (mUnk14B8 == 0) {
        mUnk14B8 = mUnk14D4;
    }
}

inline void Em316LaserSphere::StartCharge() {
    ClearCounter();
    mActionMode = 8;
    SetControlMode(3);
    atn::eff::nbEffGroup(this, 1000);
    atn::EffectManager::instance_->PlayEfp(mUnk1590, &mModel, 1.0f);
}

inline void Em316LaserSphere::StartMove() {
    ClearCounter();
    mActionMode = 7;
    SetControlMode(3);
    atn::Vector3 position = fn_80318648(mUnk14B8);
    mUnk1504 = mPosition;
    mUnk1510 = GetMovePosition(mUnk14B8);
    mUnk151C = 0.0f;
    atn::SE::Play(sSoundName[2], mPosition, 1.0f, 0, -1);
}

void Em316LaserSphere::fn_80317EF8() {
    if (mUnk14B8 == 0) {
        return;
    }
    atn::Vector3 position = fn_80318648(mUnk14B8);
    float distance = (mPosition - position).fn_8000D3A4();
    if (mUnk1574 < 0) {
        StartCharge();
    } else {
        int wait = mMoveWait;
        wait += rand() % mMoveWait;
        if (mStatus.fn_80316F74() || (mStatus.mUnk0C & 0x800000) == 0x800000) {
            wait *= 3;
        }
        if (mUnk1520 > wait) {
            StartMove();
        }
    }
}

void Em316LaserSphere::fn_80318594() {
    mUnk620 = mUnk5B0;
    mUnk614 = mPosition + mUnk5A4;
    mUnk614.y += mUnk620;
    atn::Vector3 start;
    atn::Vector3 end;
    start = end = mPosition;
    end.y += 0.1f;
    mColliCapsule.Set(start, end, mUnk5B0);
}

atn::Vector3 Em316LaserSphere::fn_80318648(CharaTask* chara) {
    const atn::Matrix3x4* node = chara->GetModel()->GetNodeMatrix("spine1");
    atn::Vector3 position(0.0f, 0.0f, 0.0f);
    if (node != 0) {
        position = node->GetTranslation();
    } else {
        position = chara->mPosition;
        position.y += 10.0f;
    }
    return position;
}

inline atn::Vector3 Em316LaserSphere::GetMovePosition(CharaTask* chara) {
    if (chara == 0) {
        return lbl_807C7030;
    }
    atn::Vector3 position = fn_80318648(chara);
    atn::Vector3 offset(0.0f, 0.0f, mUnk1500 * GetRandomFloat(1.0f, 1.2f));
    offset.fn_80011410(atn::EulerMatrixYXZ(GetRandomFloat(0.0f, -(float)M_PI / 4.0f), GetRandomFloat(0.0f, 2.0f * (float)M_PI), 0.0f));
    return position + offset;
}

void Em316LaserSphere::fn_80318720() {
    if (mUnk14B8 != 0) {
        atn::Vector3 position = fn_80318648(mUnk14B8);
        atn::Vector3 direction = position - mPosition;
        direction.fn_800F7FF0();
        mRotation = atn::fn_80011034(direction);
    }
}

PlayerTask* Em316LaserSphere::fn_80318A30() {
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        if (fn_80318AA4(player)) {
            fn_8031A670(player);
            return player;
        }
    }
    return 0;
}

bool Em316LaserSphere::fn_80318AA4(PlayerTask* player) {
    if (player->IsUnkA()) {
        if (player->mCtrlMode == 6 && player->mUnk560 == 0x1E) {
            chr::ControlMagic* control = (chr::ControlMagic*)player->mControl.get();
            if (player->mAIData.mTarget == this && control->IsUnk1D()) {
                atn::ColliSegment segment;
                segment.mStart = player->mPosition;
                segment.mStart.y += 20.0f;
                segment.mEnd = segment.mStart + control->VFunc04() * 200.0f;
                if (atn::fn_80051BC4(segment, mColliCapsule.mShape)) {
                    return true;
                }
            }
        } else if (player->IsAttackingFrame() || player->fn_80158CA4()) {
            if (player->mCtrlMode == 6 && player->mUnk560 == 0x1E) {
                if (player->mAIData.mTarget == this) {
                    return true;
                }
            } else {
                if (BattleTask::instance_->fn_800FBA9C(player, this, player->GetSkill(), -1, 0.0f) >= 0) {
                    return true;
                }
                float angle = atn::NormalizeAngle(atn::fn_80011034(player->fn_80158E1C()).y - player->mRotation.y);
                if (BattleTask::instance_->fn_800FBA9C(player, this, player->mSkill, -1, angle) >= 0) {
                    return true;
                }
            }
        } else if (player->GetUnk12A7_40() || (player->GetUnk12A4_80() && player->GetUnkC48() != 0)) {
            atn::Vector3 position;
            atn::Vector3 direction;
            player->fn_800E932C(position, direction, 1);
            atn::ColliSegment segment;
            segment.mStart = position;
            segment.mEnd = position + direction * 200.0f;
            if (atn::fn_80051BC4(segment, mColliCapsule.mShape)) {
                return true;
            }
        }
    }
    return false;
}

void Em316LaserSphere::fn_80318F98() {}

inline void Em316LaserSphere::SetLaserWait() {
    int wait = mLaserWait;
    mUnk1574 = wait + rand() % wait;
    if (mStatus.fn_80316F74() || (mStatus.mUnk0C & 0x800000) == 0x800000) {
        mUnk1574 *= 2;
    }
}

void Em316LaserSphere::fn_80318F9C() {
    if (mUnk14C0 > 90) {
        fn_80319C10();
        SetLaserWait();
    }
}

void Em316LaserSphere::vfunc57() {
    if (mUnk14C0 >= 30) {
        atn::EffectManager::instance_->GroupClear(this, 1001, 0);
        mUnk12A4_02 = 1;
        mColliCapsule.ClearFlags(1);
        mUnk12A6_80 = 1;
        fn_801765D8();
    } else {
        atn::ColliEntry entry;
        atn::Sphere sphere = fn_80176548(mPosition);
        unsigned int mask = 0x80000000;
        mask |= 0x80;
        int isHit = lbl_8087EE98->fn_8004D388(&entry, sphere.mCenter, mUnk1540, sphere.mRadius, mask,
                                              &mColliCapsule, 0);
        mUnk1540.y += mUnk154C;
        if (isHit) {
            mUnk1540 *= -0.3f;
            if (mPosition.y < entry.mPosition.y) {
                mPosition.y = entry.mPosition.y;
                if (atn::fn_80011220(mUnk1540.y) < 0.5f) {
                    mUnk1540 = lbl_807C7030;
                }
            }
        }
    }
    mPosition += mUnk1540;
}

void Em316LaserSphere::fn_803191FC() {
    if (mUnk14C0 >= 20) {
        mPosition = mUnk14E4;
        mUnk1578 = 0;
        SetLaserWait();
        fn_80319C10();
    } else {
        mPosition = atn::Lerp(mPosition, mUnk14E4, mAppearMoveRate);
    }
}

// Moves from mUnk1504 to mUnk1510. Returns true at the end.
inline bool Em316LaserSphere::Move(float speed) {
    if (mStatus.fn_80316F74() || (mStatus.mUnk0C & 0x800000) == 0x800000) {
        speed *= 0.1f;
    }
    if ((mStatus.mUnk0C & 0x1000000) == 0x1000000) {
        speed *= 0.01f;
    }
    mUnk151C += speed * atn::RenderConfig::instance_->GetFrameStep();
    float rate = MIN(mUnk151C, 1.0f);
    mPosition = atn::Lerp(mUnk1504, mUnk1510, rate);
    return mUnk151C >= 1.0f;
}

void Em316LaserSphere::fn_80319384() {
    if (Move(0.34f)) {
        if (mActionMode == 12) {
            ClearCounter();
            mActionMode = 11;
            SetControlMode(3);
            atn::EffectManager::instance_->GroupClear(this, 1000, 1);
        } else {
            fn_80319C10();
        }
        mUnk1520 = 0;
    }
}

void Em316LaserSphere::fn_80319578() {
    if (mUnk14C0 > 5) {
        fn_80319C90();
    }
}

void Em316LaserSphere::fn_8031958C() {
    if (mUnk14C0 > 90) {
        fn_80319C10();
        if (mUnk15B4->GetCtrlMode() == 6 && mUnk15B4->GetUnk560() == 0x8C) {
            ((chr::ControlReflectLaser*)mUnk15B4->fn_80318F90())->fn_80319998();
            mUnk15B4 = 0;
        }
        atn::EffectManager::GetInstance()->GroupClear(this, 1000, 1);
        atn::EffectManager::GetInstance()->GroupClear(this, 1001, 1);
        return;
    }
    atn::Vector3 end;
    if (mUnk15B4->GetCtrlMode() == 6 && mUnk15B4->GetUnk560() == 0x8C) {
        end = mUnk15B4->GetPosition();
        end.y += 13.0f;
        end += mUnk15B4->fn_8014052C() * 4.0f;
        mUnk155C = end - (mPosition + mUnk155C * mUnk5B0);
        float length = mUnk155C.fn_8000D3A4() / 50.0f;
        mUnk155C.fn_800F7FF0();
        atn::Vector3 rotation = atn::fn_80011034(mUnk155C);
        mUnk15B8 = atn::TransMatrix(mPosition + mUnk155C * mUnk5B0);
        mUnk15B8.Rotate(rotation);
        mUnk15E8 = mUnk15B8;
        mUnk15B8.Scale(1.0f, 1.0f, length);
    } else {
        mUnk14C0 = mUnk14C0 < 60 ? 60 : mUnk14C0;
        if (mUnk14C0 % 10 == 0) {
            BattleTask::GetInstance()->Throw(this, mUnk157C, mPosition, mUnk155C, 0, 0, 0, 0.0f, 1.0f);
        }
        atn::ColliEntry entry;
        atn::Vector3 start(mPosition);
        atn::Vector3 target = start + mUnk155C * 1000.0f;
        if (fn_801404F8()->fn_8004ED34(&entry, start, target, 0x80000004, 0, 0)) {
            end = entry.mUnk04;
        } else {
            end = target;
        }
    }
    mUnk155C = end - (mPosition + mUnk155C * mUnk5B0);
    float length = mUnk155C.fn_8000D3A4() / 50.0f;
    mUnk155C.fn_800F7FF0();
    atn::Vector3 rotation = atn::fn_80011034(mUnk155C);
    mUnk15B8 = atn::TransMatrix(mPosition + mUnk155C * mUnk5B0);
    mUnk15B8.Rotate(rotation);
    mUnk15E8 = mUnk15B8;
    mUnk15B8.Scale(1.0f, 1.0f, length);
    mUnk1618 = atn::TransMatrix(end);
    if (!atn::EffectManager::GetInstance()->GroupCheck(this, 1001)) {
        atn::EffectManager::GetInstance()->fn_800F7FA8(this, 1001);
        atn::EffectManager::GetInstance()->PlayEx(&mUnk1584, -1, 5, &mUnk1618, 0, 0, 1.0f, 0, 0, -1, 1);
    }
}

void Em316LaserSphere::fn_803199A4() {
    if (atn::fn_80011220(mUnk1534 - mUnk1538) <= 0.01f) {
        fn_80319C10();
    } else {
        float rate = 0.35f;
        if (mStatus.fn_80316F74() || (mStatus.mUnk0C & 0x800000) == 0x800000) {
            rate *= 0.1f;
        }
        if ((mStatus.mUnk0C & 0x1000000) == 0x1000000) {
            rate *= 0.01f;
        }
        mUnk1534 = atn::Lerp(mUnk1534, mUnk1538, rate);
        atn::Vector3 direction = mUnk1528;
        direction.fn_80011410(atn::RotMatrixY(mUnk1534));
        mPosition = fn_80318648(mUnk14B8) + direction * 25.0f;
    }
}

inline void Em316LaserSphere::ClearCounter() {
    mUnk14BC = 0;
    mUnk14C0 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
}

void Em316LaserSphere::fn_80319C10() {
    ClearCounter();
    mActionMode = 0;
    SetControlMode(3);
    atn::EffectManager::instance_->GroupClear(this, 1000, 1);
    atn::EffectManager::instance_->GroupClear(this, 1001, 1);
}

void Em316LaserSphere::fn_80319C90() {
    SetLaserWait();
    atn::EffectManager::instance_->GroupClear(this, 1000, 1);
    ClearCounter();
    mActionMode = 9;
    SetControlMode(3);
    mUnk1568 = mPosition;
    atn::Vector3 position = fn_80318648(mUnk14B8);
    mUnk155C = position - mPosition;
    mUnk155C.fn_800F7FF0();
    mUnk1578 = 0;
    mUnk15B4 = mUnk14B8;
    mUnk155C = position - (mPosition + mUnk155C * mUnk5B0);
    float length = mUnk155C.fn_8000D3A4() / 50.0f;
    mUnk155C.fn_800F7FF0();
    atn::Vector3 rotation = atn::fn_80011034(mUnk155C);
    mUnk15B8 = atn::TransMatrix(mPosition + mUnk155C * mUnk5B0);
    mUnk15B8.Rotate(rotation);
    mUnk15E8 = mUnk15B8;
    mUnk15B8.Scale(1.0f, 1.0f, length);
    atn::eff::nbEffGroup(this, 1000);
    atn::EffectManager::instance_->PlayEx(&mUnk159C, -1, 5, &mUnk15B8, 0, 0, 1.0f, 0, 0, -1, 1);
    atn::EffectManager::instance_->PlayEx(&mUnk15A8, -1, 5, &mUnk15E8, 0, 0, 1.0f, 0, 0, -1, 1);
}

void Em316LaserSphere::fn_8031A484() {
    ClearCounter();
    mActionMode = 2;
    SetControlMode(3);
    atn::EffectManager::instance_->GroupClear(this, 1000, 1);
    atn::EffectManager::instance_->GroupClear(this, 1001, 1);
    atn::SE::Play(sSoundName[3], mPosition, 1.0f, 0, -1);
    if (!mUnk6B8.IsZero()) {
        mUnk1540 = mUnk6B8.GetNormalize() * 2.0f;
        mUnk1540.y *= 0.5f;
        if (mUnk1540.y > 0.0f) {
            mUnk1540.y = 0.0f;
        }
    }
    mUnk154C = Config::instance_->GetGravity() * atn::RenderConfig::instance_->GetFrameStep() * 1.5f;
    if (mUnk15B4 != 0 && mUnk15B4->mCtrlMode == 6 && mUnk15B4->mUnk560 == 0x8C) {
        ((chr::ControlReflectLaser*)mUnk15B4->mControl.get())->fn_80319998();
        mUnk15B4 = 0;
    }
    fn_800EB7A0();
}

// On which side of the line from the target to the sphere is this character, -1 or 1.
inline int Em316LaserSphere::GetTurnSide(CharaTask* chara) {
    atn::Vector3 position = fn_80318648(mUnk14B8);
    atn::Vector3 direction = (mPosition - position).GetNormalize();
    if (chara == mUnk14B8) {
        atn::Vector3 look = chara->fn_80158E1C();
        float lookAngle = atn::NormalizeAngle(atn::fn_80011034(look).y);
        float angle = atn::NormalizeAngle(atn::fn_80011034(direction).y);
        return atn::NormalizeAngle(lookAngle - angle) > 0.0f ? -1 : 1;
    }
    atn::Vector3 toChara = (fn_80318648(mUnk1524) - mPosition).GetNormalize();
    float charaAngle = atn::NormalizeAngle(atn::fn_80011034(toChara).y);
    atn::Vector3 toTarget = (position - mPosition).GetNormalize();
    float targetAngle = atn::NormalizeAngle(atn::fn_80011034(toTarget).y);
    return atn::NormalizeAngle(charaAngle - targetAngle) > 0.0f ? 1 : -1;
}

void Em316LaserSphere::fn_8031A670(PlayerTask* player) {
    ClearCounter();
    mActionMode = 10;
    SetControlMode(3);
    atn::EffectManager::instance_->GroupClear(this, 1000, 1);
    atn::EffectManager::instance_->GroupClear(this, 1001, 1);
    mUnk1524 = player;
    mUnk1534 = 0.0f;
    mUnk1528 = (mPosition - fn_80318648(mUnk14B8)).GetNormalize();
    mUnk1538 = mTurnAngle * GetTurnSide(mUnk1524);
    atn::Vector3 direction = mUnk1528;
    direction.fn_80011410(atn::RotMatrixY(mUnk1538));
    mUnk1504 = mPosition;
    mUnk1510 = fn_80318648(mUnk14B8) + direction * 25.0f;
    mUnk151C = 0.0f;
    mActionMode = 7;
}

bool Em316LaserSphere::vfunc55() {
    return mActionMode == 8;
}
