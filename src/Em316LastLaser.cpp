#include "Em316LastLaser.h"

#include <float.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "Config.h"
#include "Event/CommonData.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderConfig.h"
#include "atn/SE.h"
#include <boost/tokenizer.hpp>
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
void fn_800CB6E4(atn::SoundHandle* handle, const atn::Vector3* position);  // moves the sound
// Hits one character at a position.
int fn_800FDB20(BattleTask* battleTask, CharaTask* attacker, CharaTask* target, int a, const db::Skill* skill, int hitId,
                const atn::Vector3* position, const atn::Vector3* direction, float b, int c);
}

Em316LastLaser::Em316LastLaser(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mUnk14B8(0), mUnk14BC(0), mUnk14C0(0), mUnk14C4(0),
      mUnk14D4(0.0f, 0.0f, 0.0f), mUnk14E0(0.0f, 0.0f, 0.0f), mAppearMoveRate(0.25f), mUnk1500(0.0f, 0.0f, 0.0f),
      mUnk150C(0.0f, 0.0f, 0.0f), mUnk1518(0.0f, 0.0f, 0.0f), mUnk1530(90), mDebugDisp(1), mDebugLog(0), mUnk15C8(4),
      mUnk15CC(8) {
    GetStatus()->mUnkE8.fn_802660FC(0x10);
    Event::String path("database/chara/special/");
    Event::String name("db_em601_00_00.csv");
    typedef boost::tokenizer<boost::char_separator<char> > Tokenizer;
    Event::String userData(point->mUserData);
    Tokenizer tokens(userData, boost::char_separator<char>(";"));
    for (Tokenizer::iterator it = tokens.begin(); it != tokens.end(); ++it) {
        if (strncmp(it->c_str(), "db_name=", 8) == 0) {
            name = it->c_str() + 8;
        }
    }
    Event::String fileName(path + name);
    mUnk14B0.VFunc01(fileName.c_str());
    mUnk1574.LoadRequest("ef_sk043f_01.eff");
    mUnk1580.LoadRequest("ef_sk043c_01.eff");
    mUnk158C.LoadRequest("ef_sk043a.efp");
    mUnk1598.LoadRequest("ef_sk043d.efp");
    mUnk15A4.LoadRequest("ef_sk043e.efp");
    mUnk15B0.LoadRequest("ef_uc066.efp");
    mUnk14C8 = lbl_807C7030;
}

Em316LastLaser::~Em316LastLaser() {
    mLaserTrace.Clear();
}

bool Em316LastLaser::Query() {
    if (!IsLoading() && !mUnk14B0.IsLoading() && !mUnk1574.IsLoading() && !mUnk1580.IsLoading() &&
        !mUnk158C.IsLoading() && !mUnk1598.IsLoading() && !mUnk15A4.IsLoading() && !mUnk15B0.IsLoading()) {
        atn::MindowsFolder* folder = mUnk15BC.CreateFolder("Bit");
        folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
        folder->AddBool("DebugLog", &mDebugLog, 0, 0);
        folder->AddFloat("AppearMoveRate", &mAppearMoveRate, 0.01f, 0.99f, 0.1f, 0, 0);
        folder->AddInt("ActionMode", &mActionMode, 1, 100, 1, 0, 0);
        folder->AddVector3("Pos", &mPosition, 1.0f, 100.0f, 1.0f, 0, 0);
        if (mUnk14B0.GetBuffer() != 0) {
            atn::Csv csv(mUnk14B0.GetBuffer(), mUnk14B0.GetSize());
            do {
                if (strcmp(csv.GetNextCell(), "LaserID") == 0) {
                    mUnk1534 = db::GetSkill(atoi(csv.GetNextCell()));
                }
            } while (csv.NextLine());
        }
        mUnk54C |= 0x200;
        mStatus.mUnkE8.mUnk9C |= 0x2A;
        mStatus.mUnk18 |= 0x1C0;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0xC21D;
        mStatus.mUnk18 |= 0x3880000;
        mLaserTrace.mLineEffect = &mUnk1574;
        mLaserTrace.mEndEffect = &mUnk1580;
        mUnk14C8 = mPosition;
        return true;
    }
    return false;
}

inline atn::Vector3 Em316LastLaser::GetTargetPosition() const {
    return mUnk14B8->mPosition;
}

inline atn::Vector3 Em316LastLaser::GetNodePosition(CharaTask* chara, const char* nodeName) {
    const atn::Matrix3x4* node = chara->GetModel()->GetNodeMatrix(nodeName);
    atn::Vector3 position(0.0f, 0.0f, 0.0f);
    if (node != 0) {
        position = node->GetTranslation();
    } else {
        position = chara->mPosition;
        position.y += 10.0f;
    }
    return position;
}

inline float Em316LastLaser::GetDistance(CharaTask* chara, const char* nodeName) {
    atn::Vector3 position = GetNodePosition(chara, nodeName);
    return (mPosition - position).fn_8000D3A4();
}

inline void Em316LastLaser::UpdateColliCapsule() {
    mUnk620 = mUnk5B0;
    mUnk614 = mPosition + mUnk5A4;
    mUnk614.y += mUnk620;
    atn::Vector3 end(mPosition);
    end.y += 0.1f;
    mColliCapsule.Set(atn::Vector3(mPosition), end, mUnk5B0);
}

void Em316LastLaser::LoopExecute() {
    mAIData.mPrevTarget = mAIData.mTarget;
    if (mActionMode < 7 || mActionMode > 9) {
        CharaTask* nearest = 0;
        float nearestLength = 1.0e16f;
        for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
            if (player->IsUnkD()) {
                float length = (player->mPosition - mPosition).GetSquareLength();
                if (length < nearestLength) {
                    nearest = player;
                    nearestLength = length;
                }
            }
        }
        mUnk14B8 = nearest;
        mUnk14A8_04 = 1;
    } else {
        mUnk14A8_04 = 0;
    }
    mUnk1454 = 0;
    mAIData.mTarget = mUnk14B8;
    mUnk14C0++;
    if (mAIData.mUnkC0 == 0 || mUnk14B8 == 0) {
        SetControlMode(3);
        if (mLaserTrace.mActive) {
            mLaserTrace.Clear();
        }
        atn::EffectManager::instance_->GroupClear(this, 1000, 0);
        atn::EffectManager::instance_->GroupClear(this, 101, 0);
        atn::EffectManager::instance_->GroupClear(this, 102, 0);
    } else if (mUnk14B8 != 0) {
        mUnk1530--;
        switch (mActionMode) {
            case 2:
                vfunc57();
                break;
            case 6:
                if (mUnk14C0 >= 60) {
                    fn_8031D2BC();
                    mUnk1530 = rand() % 90 + 15;
                }
                break;
            case 7:
                if (mUnk14C0 >= 60) {
                    atn::EffectManager::instance_->GroupClear(this, 101, 0);
                    fn_8031D350();
                }
                break;
            case 8:
                fn_8031CA30();
                break;
            case 9:
                if (mUnk14C0 > 50) {
                    fn_8031D2BC();
                    atn::EffectManager::instance_->GroupClear(this, 102, 0);
                }
                break;
            default:
                if (mUnk14B8 != 0) {
                    mRotation = atn::fn_80011034((GetTargetPosition() - mPosition).GetNormalize());
                }
                if (mUnk14B8 != 0) {
                    float distance = GetDistance(mUnk14B8, "spine1");
                    if (mUnk1530 < 0) {
                        fn_8031D350();
                    }
                }
                break;
        }
    }
    fn_8014C540();
    Update();
    UpdateColliCapsule();
    if (mLaserTrace.mActive) {
        atn::Vector3 direction(0.0f, 0.0f, 10000.0f);
        direction.fn_80011410(atn::EulerMatrix(mRotation));
        atn::Vector3 end = mPosition + direction;
        atn::ColliEntry entry;
        if (lbl_8087EE98->fn_8004ED34(&entry, mPosition, end, 0x80000004, &mColliCapsule, 0)) {
            end = entry.mPosition;
            mLaserTrace.fn_8031E8BC(entry.mPosition, entry.mUnk28);
        }
    }
    mLaserTrace.Update();
}

void Em316LastLaser::Draw() {
    DrawRegister();
}

void Em316LastLaser::Damaged(AttackInfo& info, int a) {
    fn_80151448(info);
    DamagedSub(info);
}

inline void Em316LastLaser::StartFall() {
    fn_8031D27C();
    mActionMode = 2;
    SetControlMode(3);
    atn::EffectManager::instance_->GroupClear(this, 1000, 0);
    mUnk14F0 = mUnk6B8.GetNormalize() * 2.0f;
    mUnk14F0.y *= 0.5f;
    if (mUnk14F0.y > 0.0f) {
        mUnk14F0.y = 0.0f;
    }
    mUnk14FC = Config::instance_->GetGravity() * atn::RenderConfig::instance_->GetFrameStep() * 1.5f;
    fn_800EB7A0();
    atn::EffectManager::instance_->GroupClear(this, 101, 0);
    fn_80232B7C(this, 102);
    atn::EffectManager::instance_->PlayEfp(mUnk15A4, &mModel, 1.0f);
    mLaserTrace.mActive = 0;
}

void Em316LastLaser::DamagedSub(AttackInfo& info) {
    if (IsUnkI()) {
        StartFall();
    }
}

inline void Em316LastLaser::Appear(const atn::Vector3& a, const atn::Vector3& b) {
    fn_8031D27C();
    mActionMode = 6;
    SetControlMode(3);
    mUnk14D4 = a;
    mUnk14E0 = a + b;
    mPosition = a;
    atn::EffectManager::instance_->PlayEfp(mUnk15B0, &mModel, 1.0f);
}

void Em316LastLaser::StartAppear(const atn::Vector3& a, const atn::Vector3& b) {
    Appear(a, b);
}

void Em316LastLaser::vfunc57() {
    if (mUnk14C0 >= 120) {
        mStatus.ResetHpMp();
        Appear(mUnk14C8, lbl_807C7030);
    } else {
        mUnk14F0.y += mUnk14FC;
    }
    mPosition += mUnk14F0;
}

inline void Em316LastLaser::EndLaser() {
    atn::EffectManager::instance_->GroupClear(this, 101, 0);
    fn_8031D27C();
    mActionMode = 9;
    SetControlMode(3);
    fn_80232B7C(this, 102);
    atn::EffectManager::instance_->PlayEfp(mUnk15A4, &mModel, 1.0f);
    mLaserTrace.mActive = 0;
    mUnk1530 = rand() % 90 + 15;
}

void Em316LastLaser::fn_8031CA30() {
    if (mUnk14C0 > 90) {
        EndLaser();
    } else {
        mUnk150C += mUnk1524 * 1.0f;
        mUnk1500 = mUnk150C - mPosition;
        mUnk1500.fn_800F7FF0();
        mRotation = atn::fn_80011034(mUnk1500);
        atn::Vector3 direction(0.0f, 0.0f, 10000.0f);
        direction.fn_80011410(atn::EulerMatrix(mRotation));
        atn::Vector3 end = mPosition + direction;
        atn::ColliEntry entry;
        if (lbl_8087EE98->fn_8004ED34(&entry, mPosition, end, 0x40000000, &mColliCapsule, 0)) {
            if (entry.mOwner != 0 && (entry.mOwner->GetFlags() & 2) == 2) {
                const db::Skill* skill = db::GetSkill(1902);
                CharaTask* chara = (CharaTask*)entry.mOwner->GetOwner();
                if (!chara->fn_801533C8(mUnk590, skill)) {
                    atn::Vector3 rotation = atn::fn_80011034(-direction);
                    fn_800FDB20(BattleTask::instance_, this, chara, 0, skill, mUnk590, &entry.mPosition, &mUnk1500, 0.1f,
                                15);
                    BattleTask::instance_->fn_80101434(entry.mPosition, rotation, skill->mUnkC4, 0);
                    atn::SE::Play("SE_BTCOM_006", entry.mPosition, 1.0f, 0, -1);
                }
            }
        }
    }
}

void Em316LastLaser::fn_8031D27C() {
    mUnk14BC = 0;
    mUnk14C0 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
}

void Em316LastLaser::fn_8031D2BC() {
    fn_8031D27C();
    mActionMode = 0;
    SetControlMode(3);
    atn::EffectManager::instance_->GroupClear(this, 1000, 0);
    atn::EffectManager::instance_->GroupClear(this, 101, 0);
    atn::EffectManager::instance_->GroupClear(this, 102, 0);
}

void Em316LastLaser::fn_8031D350() {
    fn_8031D27C();
    fn_802657FC(8);
    SetControlMode(3);
    atn::EffectManager::GetInstance()->fn_800F7FA8(this, 101);
    atn::EffectManager::GetInstance()->PlayEfp(mUnk1598, &mModel, 1);
    atn::Vector3 direction = mUnk14B8->GetPosition() - mPosition;
    direction.fn_800F7FF0();
    mUnk1524 = direction;
    mUnk1524.y = 0.0f;
    mUnk1524.fn_800F7FF0();
    mUnk150C = mUnk14B8->GetPosition() - mUnk1524 * 40.0f;
    direction = (mUnk150C - mPosition).GetNormalize();
    atn::Vector3 end = mPosition + direction * 1000.0f;
    atn::ColliEntry entry;
    if (fn_801404F8()->fn_8004ED34(&entry, mPosition, end, 0x80000004, &mColliCapsule, 0)) {
        mLaserTrace.fn_8031D6DC(entry.mPosition, entry.mUnk28);
        mRotation = atn::fn_80011034((entry.mPosition - mPosition).GetNormalize());
    } else {
        fn_8031D2BC();
    }
}

LaserTrace::LaserTrace()
    : mActive(0), mLineEffect(0), mPosition(0.0f, 0.0f, 0.0f), mNormal(0.0f, 1.0f, 0.0f), mLastLine(0) {
    mLines.clear();
}

LaserTrace::~LaserTrace() {
    Clear();
}

inline void LaserTrace::Clear() {
    mActive = 0;
    mLastLine = 0;
    for (std::vector<Line*>::iterator it = mLines.begin(); it != mLines.end();) {
        atn::EffectManager::instance_->GroupClear(*it, 0, 0);
        delete *it;
        it = mLines.erase(it);
    }
    if (atn::EffectManager::instance_->GroupCheck(this, 0)) {
        atn::EffectManager::instance_->GroupClear(this, 0, 0);
    }
    mSound.Stop(0, 0);
}

void LaserTrace::fn_8031D6DC(const atn::Vector3& position, const atn::Vector3& normal) {
    Clear();
    mActive = 1;
    mPosition = position;
    mNormal = normal;
    fn_8031E078(position);
    mLastLine = mLines.back();
    mSound = atn::SE::Play("SE_DG040_009", position, 1.0f, 0, -1);
}

void LaserTrace::fn_8031E078(const atn::Vector3& position) {
    Line* line = new (MEMORY_TAG_1, "", "", 0) Line;
    line->mStart = mPosition;
    line->mDirection = position - mPosition;
    line->mLength = line->mDirection.fn_8000D3A4();
    if (!(atn::fn_80011220(line->mLength) < FLT_EPSILON)) {
        line->mDirection.fn_800F7FF0();
    }
    line->mLife = 30;
    line->mMatrix = atn::TransMatrix(position);
    line->mMatrix.Rotate(atn::fn_80011034(line->mDirection));
    line->mMatrix.Scale(1.0f, 1.0f, line->mLength / 10.0f);
    mLines.push_back(line);
    if (mLineEffect != 0) {
        fn_80232B7C(line, 0);
        atn::EffectManager::instance_->PlayEx(mLineEffect, -1, 5, &line->mMatrix, 0, 0, 1.0f, 0, 0, -1, 1);
    }
}

void LaserTrace::fn_8031E8BC(const atn::Vector3& position, const atn::Vector3& normal) {
    if (!mActive) {
        if (atn::EffectManager::GetInstance()->GroupCheck(this, 0)) {
            atn::EffectManager::GetInstance()->GroupClear(this, 0, 0);
        }
        return;
    }
    if (!atn::EffectManager::GetInstance()->GroupCheck(this, 0)) {
        atn::EffectManager::GetInstance()->fn_800F7FA8((const atn::Task*)this, 0);
        atn::EffectManager::GetInstance()->PlayEx(mEndEffect, -1, 6, &mPosition, 0, 0, 1.0f, 0, 0, -1, 1);
    }
    atn::Vector3 move = position - mLastLine->mStart;
    float length = move.fn_8000D3A4();
    if (length < 0.0001f) {
        return;
    }
    bool isNew = false;
    if (move.GetNormalize().fn_801A03E8(normal) > 0.0001f) {
        isNew = true;
    }
    if (mLastLine->mLength > 0.0f && move.GetNormalize().fn_801A03E8(mLastLine->mDirection) < 0.99f) {
        isNew = true;
    }
    if (mLastLine->mLength >= 12.0f) {
        isNew = true;
    }
    if (!isNew) {
        if (mLastLine->mLength <= 0.0f) {
            mLastLine->mDirection = move.GetNormalize();
        }
        mLastLine->mLength = length;
        mLastLine->mMatrix = atn::TransMatrix(mLastLine->mStart);
        mLastLine->mMatrix.Rotate(atn::fn_80011034(mLastLine->mDirection));
        mLastLine->mMatrix.Scale(1.0f, 1.0f, mLastLine->mLength / 10.0f);
        mLastLine->mLife = 30;
    } else {
        fn_8031E078(position);
        mLastLine = mLines.back();
    }
    fn_800CB6E4(&mSound, &position);
    mPosition = position;
    mNormal = normal;
}

inline void LaserTrace::Update() {
    if (!mActive) {
        if (atn::EffectManager::instance_->GroupCheck(this, 0)) {
            atn::EffectManager::instance_->GroupClear(this, 0, 0);
        }
        mSound.Stop(10, 0);
    }
    for (std::vector<Line*>::iterator it = mLines.begin(); it != mLines.end();) {
        (*it)->mLife--;
        if ((*it)->mLife <= 0) {
            atn::EffectManager::instance_->GroupClear(*it, 0, 0);
            delete *it;
            it = mLines.erase(it);
        } else {
            ++it;
        }
    }
}
