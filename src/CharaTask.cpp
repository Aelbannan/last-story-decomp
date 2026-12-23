#include "CharaTask.h"

#include "Arms.h"
#include "BattleTask.h"
#include "Config.h"
#include "GameScene.h"
#include "GameTask.h"
#include "MP/Manager2.h"
#include "MemoryTag.h"
#include "SetConfig.h"
#include "SkillEffectManager.h"
#include "atn/EffectManager.h"
#include "atn/RenderConfig.h"
#include "chr/ControlAppear.h"
#include "chr/ControlAttack.h"
#include "chr/ControlBase.h"
#include "chr/ControlCannon.h"
#include "chr/ControlCaught.h"
#include "chr/ControlCdn.h"
#include "chr/ControlCharge.h"
#include "chr/ControlChase.h"
#include "chr/ControlDamage.h"
#include "chr/ControlDive.h"
#include "chr/ControlDropDown.h"
#include "chr/ControlGmk.h"
#include "chr/ControlLadder.h"
#include "chr/ControlLookAround.h"
#include "chr/ControlMountle.h"
#include "chr/ControlOneMotion.h"
#include "chr/ControlPushed.h"
#include "chr/ControlStickByQuark.h"
#include "chr/ControlTurnQuadruped.h"
#include "db/CharaParam.h"
#include "db/Skill.h"

#include <float.h>
#include <stdio.h>
#include <stdlib.h>

extern "C" {
float fn_801248DC(ConfigKeyInput* input, atn::Vector3* rotation);  // how far the stick is moved
int fn_80208748(const char* name);                                 // kind of an id name
void fn_80044CCC(Arms* arms);  // 0x80044CCC, in Arms.cpp
void fn_8056639C(CharaTask::Unk680* a, int b);
}

// 0x801446F0
void CharaTask::fn_801446F0() {
    mUnk574.x = 0.0f;
    mUnk574.y = 0.0f;
    mUnk574.z = 0.0f;
    mUnk570 = 0.0f;
    mUnk580 = 0.0f;
    mUnk584 = 0.0f;
}

// Record for the speed of a motion of the model, 0 without one.
const db::MotionSpeed* CharaTask::GetMotionSpeed(int motionNo) const {
    atn::LoadHandle* motion = mModel.GetMotion(motionNo);
    return motion != 0 ? fn_802096A8(motion->GetName()) : 0;
}

// 0x8014C0B4
void CharaTask::fn_8014C0B4(int index, int motionNo) {
    mUnk484[index] = motionNo;
    switch (index) {
        case 1: {
            const db::MotionSpeed* record = GetMotionSpeed(motionNo);
            float speed = record != 0 ? record->mSpeed : 0.2f;
            mUnk500.x = speed * mUnk514;
            break;
        }
        case 2: {
            const db::MotionSpeed* record = GetMotionSpeed(motionNo);
            float speed = record != 0 ? record->mSpeed : 0.8f;
            mUnk500.y = speed * mUnk514;
            break;
        }
        case 3: {
            const db::MotionSpeed* record = GetMotionSpeed(motionNo);
            float speed = record != 0 ? record->mSpeed : 1.0f;
            mUnk500.z = speed * mUnk514;
            break;
        }
        case 27: {
            const db::MotionSpeed* record = GetMotionSpeed(motionNo);
            float speed = record != 0 ? record->mSpeed : 0.25f;
            mUnk50C = speed * mUnk514;
            break;
        }
    }
}

// 0x8014C228
void CharaTask::fn_8014C228() {
    fn_8014C0B4(0, mUnk510);
    fn_8014C0B4(1, 20);
    fn_8014C0B4(2, 26);
    if (db::GetPlayerTypeFromCharaId(mCharaId) == 0) {
        fn_8014C0B4(3, 35);
    } else {
        fn_8014C0B4(3, 32);
    }
    fn_8014C0B4(4, 40);
    fn_8014C0B4(5, 405);
    fn_8014C0B4(6, 406);
    fn_8014C0B4(7, 433);
    fn_8014C0B4(8, 434);
    fn_8014C0B4(9, 407);
    fn_8014C0B4(10, 408);
    fn_8014C0B4(11, 435);
    fn_8014C0B4(12, 436);
    fn_8014C0B4(13, 409);
    fn_8014C0B4(14, 410);
    fn_8014C0B4(15, 437);
    fn_8014C0B4(16, 438);
    fn_8014C0B4(17, 411);
    fn_8014C0B4(18, 412);
    fn_8014C0B4(19, 342);
    fn_8014C0B4(20, 342);
    fn_8014C0B4(22, 348);
    fn_8014C0B4(21, 349);
    fn_8014C0B4(23, 350);
    fn_8014C0B4(24, 351);
    fn_8014C0B4(25, 448);
    fn_8014C0B4(26, 449);
    fn_8014C0B4(27, 454);
    fn_8014C0B4(28, 455);
    fn_8014C0B4(29, 456);
    fn_8014C0B4(30, 457);
    fn_8014FD30();
}

// 0x8014EEC4
void CharaTask::fn_8014EEC4(int a) {
    if (mUnk648 != 0) {
        fn_80044E0C(mUnk648, 1);
    }
    if (mUnk64C != 0) {
        fn_80044E0C(mUnk64C, 1);
    }
    mUnk674 = -1;
    mUnk648 = 0;
    mUnk64C = 0;
    if (a == 0) {
        fn_8014C228();
    }
}

// 0x8014FCC4
bool CharaTask::fn_8014FCC4() const {
    return mUnk648 != 0 && mUnk648->mField04 == 0;
}

// 0x8014FCE8
bool CharaTask::fn_8014FCE8() const {
    return mUnk648 != 0 && mUnk648->mField04 == 1;
}

// 0x8014FD0C
bool CharaTask::fn_8014FD0C() const {
    return mUnk648 != 0 && mUnk648->mField04 == 2;
}

// 0x801513D0
void CharaTask::Damaged(AttackInfo& info, int a) {
    if ((mFlags & 1) != 1 || fn_8021AA48(info.mSkill)) {
        fn_80151448(info);
        DamagedSub(info);
    }
}

bool CharaTask::IsUnkK() const {
    if (mType == 0 && Config::instance_->mPlayer.mUnk34 != 0 && mParam->mUnk11C == 1) {
        return true;
    }
    if (mType == 0 && mUnk12A9_02) {
        return true;
    }
    return false;
}

// 0x801533C8
bool CharaTask::fn_801533C8(int id, const db::Skill* skill) const {
    for (const DamageInfo* info = mDamageInfos.begin(); info != mDamageInfos.end(); info++) {
        if (info->mUnk00 == id) {
            return true;
        }
    }
    if (GameTask::instance_->mUnk54E4 == 9) {
        return true;
    }
    if (!IsUnkD()) {
        return true;
    }
    if (mUnk12AA_02) {
        return true;
    }
    if (IsUnkF() && (skill == 0 || (skill->mUnkAC & 0x20000) != 0x20000)) {
        return true;
    }
    if ((mUnk54C & 4) == 4) {
        return true;
    }
    if (mDamageInfos.full()) {
        return true;
    }
    if (skill != 0 && (skill->mUnkAC & 0x4000) == 0x4000) {
        return false;
    }
    if (mCtrlMode == 6) {
        switch (mUnk560) {
            case 27:
            case 141:
                if (mType != 2) {
                    return true;
                }
                break;
            case 28:
            case 59:
            case 64:
            case 75:
            case 76:
            case 77:
            case 81:
            case 95:
            case 100:
            case 101:
            case 102:
            case 103:
            case 105:
            case 110:
            case 111:
            case 113:
            case 116:
            case 117:
            case 118:
            case 119:
            case 123:
            case 126:
            case 127:
            case 133:
            case 134:
            case 135:
            case 136:
            case 139:
            case 140:
            case 142:
                return true;
            case 10:
            case 128:
                if (mType == 0) {
                    return true;
                }
                break;
            case 132:
                if (skill == 0 || (!fn_8021A8D0(skill) && !fn_8021A918(skill))) {
                    return true;
                }
                break;
            case 30:
                if (skill == 0 || (!fn_8021A8D0(skill) && !fn_8021A918(skill) && !fn_8021A888(skill))) {
                    if (!mStatus.mUnkE8.fn_801404E0(0x100)) {
                        return true;
                    }
                }
                break;
            case 5:
                if (SetConfig::instance_->mUnk28 == 0) {
                    return mModel.GetMotionFrame(0) < 8.0f;
                }
                break;
        }
    } else if (mCtrlMode == 5) {
        return true;
    }
    return false;
}

// 0x801539E0
void CharaTask::fn_801539E0() {
    mUnk12A4_80 = 0;
    mUnk12A4_40 = 0;
    GameScene* scene = GameTask::instance_->GetScene();
    if (scene != 0 && mUnkC38 > 0 && mUnkC3C > 0) {
        scene->mUnkAC[mUnkC38 - 1].mUnk3C = 0;
        scene->mUnkAC[mUnkC3C - 1].mUnk3C = 0;
    }
    if (IsUnkK()) {
        if (GameTask::instance_->GetGlobalFlag(0x25) >= 1) {
            fn_8014EEC4(0);
        } else if (mUnk674 >= 0) {
            ChangeArms(0, 0, 0);
        }
    }
}

// 0x80154654
void CharaTask::fn_80154654(int a, int b) {
    static const int sNumbers[7] = {9101, 9101, 9101, 9101, 9101, 9101, -1};
    mUnkC50 = a;
    mUnkC54 = b;
    mUnk68[0] = fn_80204E04(a, b);
    int number = sNumbers[fn_8015487C()];
    if (number > 0) {
        mUnk68[2] = fn_80204E04(a, number);
    }
    mUnk68[3] = fn_80204E04(a, 9501);
    mUnk68[4] = fn_80204E04(a, 9601);
    fn_80154C08();
}

// 0x8015487C
int CharaTask::fn_8015487C() const {
    int kind = 0;
    switch (mParam->mUnk122) {
        case 4:
            if (mCharaId != 101101) {
                kind = 1;
            }
            break;
        case 2:
            kind = 2;
            if (mStatus.mUnk2CC.size() != 0) {
                if (mStatus.mUnk2CC[0].mUnk00 > 0 && fn_8021A8D0(db::GetSkill(mStatus.mUnk2CC[0].mUnk00))) {
                    kind = 5;
                } else if (mStatus.mUnk2CC.size() >= 2 && mStatus.mUnk2CC[1].mUnk00 > 0 &&
                           fn_8021A8D0(db::GetSkill(mStatus.mUnk2CC[1].mUnk00))) {
                    kind = 5;
                }
            }
            break;
        case 3:
            kind = 3;
            break;
    }
    return kind;
}

// 0x8015495C
void CharaTask::fn_8015495C(int a, int b, int c, int d) {
    mAIData.fn_8011BEB8(a);
    if (b && GetUnk12A4_80()) {
        fn_801539E0();
    }
    if (c && GetUnk12A7_20()) {
        SetUnk12A7_20(0);
    }
    if (mAIData.mTarget != 0 && mAIData.mTarget->fn_8016F4D8(this)) {
        mAIData.mTarget->fn_8016F5EC(this);
    }
    if (d) {
        if (BattleTask::instance_ != 0) {
            BattleTask::instance_->fn_801059F8(this);
            BattleTask::instance_->fn_80105B3C(this);
        }
        mUnk12AA_01 = 0;
        mUnkFB8 = 0.0f;
        mUnkFBC = 0.0f;
    }
}

// 0x80154E38
bool CharaTask::fn_80154E38(const CharaTask* other) const {
    if (other != 0 && this == other) {
        return false;
    }
    return Config::instance_->mUnk0CC != 0 || mStatus.fn_80134134(6) != 0 || mStatus.fn_8013A16C(0x200000);
}

// 0x80154EC4
void CharaTask::fn_80154EC4(const atn::Vector3& a, int b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlSwatTurn(this, a, b));
}

// 0x801551AC
void CharaTask::fn_801551AC() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCoverSlip(this));
}

// 0x80155494
void CharaTask::StartMountle(const atn::Vector3& a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlMountle(this, a, 1.0f));
}

// 0x80155790
void CharaTask::fn_80155790(const atn::Vector3& direction) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlDive(this, direction));
}

// 0x80155A88
void CharaTask::fn_80155A88(const atn::Vector3& a, int b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlBackStep(this, a, b));
}

// 0x80155D70
bool CharaTask::fn_80155D70() const {
    if (mCtrlMode == 6 && mUnk560 == 2 && mModel.GetMotionFrame(0) <= 30.0f) {
        return true;
    }
    return false;
}

// 0x80156120
bool CharaTask::fn_80156120(const CharaTask* other) const {
    bool result = false;
    if (other != 0) {
        atn::Vector3 direction(other->mPosition.x - mPosition.x, 0.0f, other->mPosition.z - mPosition.z);
        direction.fn_800F7FF0();
        if (direction.fn_801A03E8(fn_8014052C()) > 0.707107f) {
            result = true;
        }
    }
    return result;
}

// 0x80158BB4
bool CharaTask::fn_80158BB4() {
    if (mCtrlMode == 6) {
        switch (mUnk560) {
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 0x8D:
                if (mModel.GetMotionNo(0) == 0x162) {
                    return mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0) - 3.0f;
                }
                return mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0);
            case 11:
                return mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0) - 6.0f;
        }
    }
    return true;
}

// 0x80158CA4
int CharaTask::fn_80158CA4() {
    if (mControl) {
        return mControl->VFunc07();
    }
    return 0;
}

// 0x80158D60
bool CharaTask::IsAttackingFrame() const {
    if (mControl) {
        return mControl->VFunc08();
    }
    return false;
}

// 0x80158E1C
atn::Vector3 CharaTask::fn_80158E1C() {
    if (mControl) {
        return mControl->VFunc04();
    }
    return atn::Vector3(0.0f, 0.0f, 1.0f);
}

// 0x80158EF0
void CharaTask::fn_80158EF0(int time) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlAttackSetup(this, time));
}

// 0x80159E9C
void CharaTask::fn_80159E9C() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlChaseAssist(this));
}

// 0x8015A184
void CharaTask::fn_8015A184() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlChaseFollow(this));
}

// 0x8015AC48
void CharaTask::fn_8015AC48(int motionNo) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlRelease(this, motionNo));
}

// 0x8015BAF0
void CharaTask::fn_8015BAF0(const atn::Matrix3x4* a, int b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlThrownAway(this, a, b));
}

// 0x8015C6A0
void CharaTask::fn_8015C6A0() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlThreadRelease(this));
}

// 0x8015D5B0
void CharaTask::fn_8015D5B0(const atn::Vector3& a, const atn::Vector3& b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlStickZanGurgCliff(this, a, b));
}

// 0x8015E4B0
void CharaTask::fn_8015E4B0(const atn::Vector3& a, int b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlDamage(this, a, b));
    mSkill = 0;
}

// 0x8016034C
void CharaTask::fn_8016034C() {
    fn_8016DA4C();
    StartDropDown(lbl_807C7030);
}

// 0x80160F54
void CharaTask::StartAppearEnd(int a, float b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlAppearEnd(this, a, b));
}

// 0x80161570
void CharaTask::fn_80161570(int motion, int a, int b, float c, float d) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlOneMotion(this, motion, a, b, c, d));
}

// 0x80161B70
void CharaTask::fn_80161B70(int motion, const atn::Vector3& a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlOneMotionTransition(this, motion, a));
}

// 0x80162720
void CharaTask::fn_80162720(const atn::Vector3& a, const atn::Vector3& b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlAlleyWay(this, a, b));
}

// 0x80162A08
void CharaTask::fn_80162A08(const atn::Vector3& a, const atn::Vector3& b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlLadder(this, a, b));
}

// 0x801638A0
void CharaTask::fn_801638A0(const atn::Vector3& a, const atn::Vector3& b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCrawling(this, a, b));
}

// 0x80164D24
void CharaTask::fn_80164D24() {
    if (!mUnk12A4_10) {
        return;
    }
    float step = atn::RenderConfig::instance_->mFrameStep;
    if (mAttractHateParam.mUnk0C > 0.0f) {
        mAttractHateParam.mUnk0C -= step;
        if (mAttractHateParam.mUnk0C <= 0.0f) {
            mAttackedMax = Config::instance_->mPlayer.mHateAttackedNum;
        }
    }
    if (mAttractHateParam.mUnk04 > 0.0f) {
        mAttractHateParam.mUnk04 -= step;
        return;
    }
    if (mAttractHateParam.mUnk08 > 0.0f) {
        mAttractHateParam.mUnk08 -= step;
    }
    if (mAttractHateParam.mUnk08 <= 0.0f && Config::instance_->mAttractHate.mTimeReset != 0) {
        mStatus.mUnk20 = 0.0f;
        fn_80164DCC(1);
    }
}

// 0x80164EF4
int CharaTask::fn_80164EF4() const {
    if (mUnk12A4_10) {
        return (int)mAttractHateParam.mUnk08 - fn_80210220(Config::instance_->mAttractHate.mParamIndex)->mUnk4C;
    }
    return 0;
}

// 0x801656A4
void CharaTask::fn_801656A4(int time) {
    if (mUnk60->mUnk24 == 24) {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlLookAroundEgg(this, 90));
    } else {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlLookAround(this, time));
    }
}

// 0x80165F54
void CharaTask::fn_80165F54(const atn::Vector3& a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlClimbDeck(this, a));
}

// 0x8016624C
void CharaTask::fn_8016624C(int a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCdnStone(this, a));
}

// 0x80166760
void CharaTask::fn_80166760() {
    mUnkF94 = mUnkF98;
}

// 0x80166A54
void CharaTask::fn_80166A54() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCdnRestoreParalyzed(this));
}

// 0x8016794C
void CharaTask::fn_8016794C() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCdnSleep(this));
}

// 0x80167C34
void CharaTask::fn_80167C34() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCdnRestoreSleep(this));
}

// 0x80168170
void CharaTask::fn_80168170() {
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_80107E68(&mModel, &mModel);
    }
}

// 0x80168190
void CharaTask::fn_80168190() {
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_80107F10(&mModel);
    }
}

// 0x801681B0
void CharaTask::fn_801681B0(const atn::Vector3& direction, int a, int b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCdnPiyo(this, direction, a, b));
}

// 0x801684A0
void CharaTask::fn_801684A0() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCdnRestorePiyo(this));
}

// 0x80168788
void CharaTask::fn_80168788() {
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_80107B30(&mModel, &mModel);
        BattleTask::instance_->fn_80107274(this);
    }
}

// 0x801687D8
void CharaTask::fn_801687D8() {
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_80107BD8(&mModel);
        BattleTask::instance_->fn_80107380(this);
    }
}

// 0x80168824
void CharaTask::fn_80168824(int a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCdnPsycho(this, a));
}

// 0x80168B1C
void CharaTask::fn_80168B1C() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCdnRestorePsycho(this));
}

// 0x80168E04
void CharaTask::fn_80168E04() {
    BattleTask* battle = BattleTask::instance_;
    if (battle != 0) {
        battle->fn_80107CEC(&mModel, &mModel, GetConditionEffScale());
    }
}

// 0x80168E60
void CharaTask::fn_80168E60() {
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_80107D94(&mModel);
    }
}

// 0x80168E80
void CharaTask::fn_80168E80() {
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_801079C0(&mModel, &mModel);
    }
}

// 0x80168EA0
void CharaTask::fn_80168EA0() {
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_80107A68(&mModel);
    }
}

// 0x80168EC0
void CharaTask::fn_80168EC0() {
    BattleTask* battle = BattleTask::instance_;
    if (battle != 0) {
        atn::Vector3 offset = GetConditionEffOffset();
        battle->fn_80107DA4(&mModel, &mModel, offset, GetConditionEffScale());
    }
}

// 0x80168F3C
void CharaTask::fn_80168F3C() {
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_80107E58(&mModel);
    }
}

// 0x80168F5C
void CharaTask::fn_80168F5C() {
    mStatus.CalcNakedParam();
    mStatus.CalcBaseParam();
}

// 0x80168F94
void CharaTask::fn_80168F94() {
    mStatus.CalcNakedParam();
    mStatus.CalcBaseParam();
}

// 0x80169C0C
void CharaTask::StartDropDown(const atn::Vector3& a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlDropDown(this, a));
}

// 0x80169F04
void CharaTask::fn_80169F04(const atn::Vector3& position, float angle) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlGmkCoffinOpening(this, position, angle));
}

// 0x8016A20C
void CharaTask::fn_8016A20C(const atn::Vector3& position, float angle, int a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlGmkCoffinOpen(this, position, angle, a));
}

// 0x8016A7EC
bool CharaTask::fn_8016A7EC() const {
    if (mCtrlMode == 6 && mUnk560 == 0x5D) {
        return false;
    }
    return true;
}

// 0x8016A814
void CharaTask::fn_8016A814(float damage) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlGmkTrapBat(this, damage));
}

// 0x8016B8D4
void CharaTask::fn_8016B8D4(const atn::Vector3& direction, int a, int b, int c) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlPushedDown(this, direction, a, b, c));
}

// 0x8016CAD0
void CharaTask::fn_8016CAD0() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlAbsorbed(this));
}

// 0x8016D3F8
bool CharaTask::fn_8016D3F8() const {
    return mCtrlMode == 6 && (mUnk560 == 0x63 || (mUnk560 == 0x27 && mModel.GetMotionNo(0) == 0x8E));
}

// 0x8016D454
void CharaTask::fn_8016D454(float a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlTurnQuadruped(this, a));
}

// 0x8016D74C
void CharaTask::StartCharge(const db::Skill* skill, int a, const atn::Vector3* b) {
    if (skill != 0) {
        mPrevSkill = mSkill;
        mSkill = skill;
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCharge(this, a, b, 0));
    }
}

// 0x8016DA4C
void CharaTask::fn_8016DA4C() {
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_801059F8(this);
        BattleTask::instance_->fn_80105B3C(this);
    }
    mUnk12AA_01 = 0;
    mUnkFB8 = 0.0f;
    mUnkFBC = 0.0f;
}

// 0x8016DCD4
bool CharaTask::fn_8016DCD4() const {
    if (!IsUnkD()) {
        return false;
    }
    if (mStatus.fn_8013A16C(0x40) && mUnkF94 == 0) {
        return false;
    }
    if (mCtrlMode == 6 && mUnk560 >= 0x11 && mUnk560 <= 0x13) {
        return false;
    }
    return true;
}

// 0x8016DDB0
bool CharaTask::fn_8016DDB0(int a) const {
    if (!a && !fn_8016DCD4()) {
        return false;
    }
    if (mUnk12A7_40 || mUnk1208 != 0 || mUnk12A7_08 || mUnkF54 != 0 || mUnk139C != 0) {
        return false;
    }
    if (mType == 0) {
        if (mCtrlMode != 1) {
            return false;
        }
    } else if (mCtrlMode != 2 || mAIData.mUnk2B4 > 0) {
        return false;
    }
    if (mUnk12AA_02) {
        return false;
    }
    return true;
}

// 0x8016E484
bool CharaTask::fn_8016E484() const {
    int type = db::GetPlayerTypeFromCharaId(mCharaId);
    return 0 <= type && type < 7;
}

// 0x8016E4C4
void CharaTask::fn_8016E4C4(int visible) {
    if (visible) {
        mUnk54C &= ~8;
        PlayModelEfp();
    } else {
        mUnk54C |= 8;
        StopModelEfp(0);
    }
    if (visible) {
        if (mUnk648 != 0 && fn_80044C50(mUnk648, (ArmsContext*)this)) {
            fn_80044CCC(mUnk648);
        }
    } else {
        if (mUnk648 != 0) {
            fn_80044E0C(mUnk648, 1);
        }
        if (mUnk64C != 0) {
            fn_80044E0C(mUnk64C, 1);
        }
        Unk680** a = mUnk680;
        for (unsigned int i = 0; i < 8; i++, a++) {
            if (*a != 0) {
                fn_8056639C(*a, 0);
            }
        }
        if (mUnk12A9_04) {
            mUnk12A9_04 = 0;
            BattleTask::instance_->fn_80107CA8(this, 0);
        }
    }
}

// 0x8016E970
void CharaTask::SetControlMode(int mode) {
    if (mCtrlMode != mode) {
        if (mCtrlMode != 6 && mCtrlMode != 8) {
            mPrevCtrlMode = mCtrlMode;
        }
        if (mCtrlMode == 6) {
            SetProgramControl(0);
        }
    }
    mCtrlMode = mode;
}

// 0x8016F368
bool CharaTask::fn_8016F368(int type) const {
    return mType == type || (mType == 0 && type == 3) || (mType == 3 && type == 0);
}

// 0x8016F3D0
int CharaTask::fn_8016F3D0(const CharaTask* other, int a) const {
    if (a && this != other) {
        if (lbl_8087F610 != 0 && lbl_8087F610->mMode540 == 0) {
            return 0;
        }
        if (mStatus.fn_8013A16C(2) || other->mStatus.fn_8013A16C(2) || Config::instance_->mUnk0CC != 0) {
            return 0;
        }
    }
    if (a && mUnkF14 >= 0 && other->mUnkF14 >= 0) {
        return mUnkF14 == other->mUnkF14;
    }
    return fn_8016F368(other->mType);
}

// 0x8016F4D8
bool CharaTask::fn_8016F4D8(const CharaTask* chara) const {
    for (int i = 0; i < GetAttackedMax(); i++) {
        if (mUnkFE8[i] == chara) {
            return true;
        }
    }
    return false;
}

// 0x8016F530
bool CharaTask::fn_8016F530(CharaTask* chara) {
    if (fn_8016F4D8(chara)) {
        return true;
    }
    for (int i = 0; i < GetAttackedMax(); i++) {
        if (mUnkFE8[i] == 0) {
            mUnkFE8[i] = chara;
            return true;
        }
    }
    return false;
}

// 0x8016F5EC
bool CharaTask::fn_8016F5EC(const CharaTask* chara) {
    for (int i = 0; i < 16; i++) {
        if (mUnkFE8[i] == chara) {
            mUnkFE8[i] = 0;
            return true;
        }
    }
    return false;
}

// 0x8016F634
void CharaTask::fn_8016F634() {
    for (int i = 0; i < 16; i++) {
        mUnkFE8[i] = 0;
    }
}

// 0x8017518C
void CharaTask::fn_8017518C() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCannonThrow(this, mUnkF6C, mUnkF78));
}

// 0x80175AEC
bool CharaTask::fn_80175AEC() const {
    if (mCtrlMode == 6 && mUnk560 >= 0x74 && mUnk560 <= 0x77) {
        return true;
    }
    return false;
}

// 0x8017639C
bool CharaTask::fn_8017639C(SkillEffect* effect) {
    for (int i = 0; i < 4; i++) {
        if (mUnk120C[i] == 0) {
            mUnk120C[i] = effect;
            return true;
        }
    }
    return false;
}

// 0x801763E0
bool CharaTask::fn_801763E0(const SkillEffect* effect) {
    for (int i = 0; i < 4; i++) {
        if (mUnk120C[i] == effect) {
            mUnk120C[i] = 0;
            return true;
        }
    }
    return false;
}

// 0x80176548
atn::Sphere CharaTask::fn_80176548(const atn::Vector3& position) const {
    atn::Sphere sphere;
    sphere.mCenter = mUnk614;
    sphere.mRadius = mUnk620;
    sphere.mCenter = position + mUnk5A4;
    if (mStatus.mUnkE8.fn_801404E0(0x40)) {
        sphere.mCenter.y -= sphere.mRadius;
    } else {
        sphere.mCenter.y += sphere.mRadius;
    }
    return sphere;
}

// 0x80176ACC
void CharaTask::fn_80176ACC() {
    MeltTask();
    mColliCapsule.SetFlags(1);
    SetEnableExtraColli(1);
    PlayModelEfp();
    if (GameTask::instance_ != 0) {
        GameScene* scene = GameTask::instance_->GetScene();
        if (scene != 0 && scene->IsQueriedTask()) {
            scene->fn_803CC718(this, 1);
        }
    }
}

// 0x80176D2C
void CharaTask::StopModelEfp(unsigned int a) {
    if (mUnk121C && mUnk12A5_04) {
        atn::EffectManager::instance_->GroupClear(mUnk121C.get(), 0, a);
        mUnk12A5_04 = 0;
    }
}

// 0x80176DFC
void CharaTask::fn_80176DFC(int a, int b, int c) {
    mUnk1254 = (b != 0 ? 2 : 0) | (a != 0 ? 1 : 0) | (c != 0 ? 4 : 0);
}

// 0x80178018
atn::Vector3 CharaTask::fn_80178018() {
    atn::Vector3 rotation;
    if (fn_801248DC(&Config::instance_->mUnk48C, &rotation) < 0.4f) {
        rotation = mRotation;
    }
    return rotation;
}

// 0x80178078
float CharaTask::fn_80178078() {
    return fn_801248DC(&Config::instance_->mUnk48C, 0);
}

// 0x80178088
atn::Vector3 CharaTask::fn_80178088() {
    if (mCtrlMode == 6 && mControl) {
        return mControl->VFunc03();
    }
    return mPosition;
}

// 0x80178164
atn::Vector3 CharaTask::fn_80178164() const {
    return mColliCapsule.GetEnd() + atn::Vector3(0.0f, 1.5f * mUnk5B0, 0.0f);
}

// 0x801781B0
atn::Vector3 CharaTask::fn_801781B0() const {
    return (mColliCapsule.GetStart() + mColliCapsule.GetEnd()) * 0.5f;
}

// 0x80178208
void CharaTask::SetProgramControl(chr::ControlBase* control) {
    if (mCtrlMode == 6 && mControl) {
        mControl->VFunc05();
    }
    SetControlMode(6);
    mControl.reset(control);
}

const db::Skill* CharaTask::FindBufferedSkill(int id, unsigned int a) const {
    const BufferedSkill* skill = mBufferedSkills.begin();
    for (unsigned int i = 0; i < mBufferedSkills.size(); i++, skill++) {
        if ((id <= 0 || skill->mSkill->mId == id) && (a == 0 || (a & skill->mSkill->mUnkAC) == a) &&
            skill->mSkill->mId > 0) {
            return db::GetSkill(skill->mSkill->mId);
        }
    }
    return 0;
}

// 0x801789D8
bool CharaTask::fn_801789D8(int id, unsigned int a) const { return FindBufferedSkill(id, a) != 0; }

// 0x80178668
bool CharaTask::fn_80178668(const db::Skill* skill, const db::Skill* a, int b, const CharaTask* chara, int c) {
    for (BufferedSkill* buffered = mBufferedSkills.begin(); buffered != mBufferedSkills.end(); buffered++) {
        if (buffered->mSkill == skill &&
            (buffered->mChara == 0 || chara == 0 || buffered->mChara->fn_8016F3D0(chara, 1))) {
            buffered->mUnk04 = a;
            buffered->mUnk08 = b;
            buffered->mChara = chara;
            return true;
        }
    }
    if (!mBufferedSkills.full()) {
        mBufferedSkills.push_back(BufferedSkill(skill, a, b, fn_80179730(skill, c), c, chara));
        return true;
    }
    return false;
}

// 0x80178864
bool CharaTask::fn_80178864(const db::Skill* skill, const CharaTask* chara) {
    bool removed = false;
    const db::Skill* base = skill->mUnk6C > 0 ? db::GetSkill(skill->mUnk6C) : 0;
    BufferedSkill* buffered = mBufferedSkills.begin();
    while (buffered != mBufferedSkills.end()) {
        if ((buffered->mSkill == skill || (base != 0 && buffered->mSkill == base)) && buffered->mChara == chara) {
            for (BufferedSkill* other = mBufferedSkills.begin(); other != mBufferedSkills.end(); other++) {
                if (other->mUnk04 == buffered->mSkill) {
                    other->mUnk04 = 0;
                }
            }
            mBufferedSkills.erase(buffered);
            removed = true;
        } else {
            buffered++;
        }
    }
    return removed;
}

// 0x80178A6C
void CharaTask::fn_80178A6C() {
    if ((mUnk1374 & 0x1) == 0x1) {
        SkillEffectManager::instance_->fn_8059C8DC(this);
    }
    if ((mUnk1374 & 0x4) == 0x4) {
        SkillEffectManager::instance_->fn_8059CA78(this);
    }
    if ((mUnk1374 & 0x2) == 0x2) {
        SkillEffectManager::instance_->fn_8059C990(this);
    }
    if ((mUnk1374 & 0x8) == 0x8) {
        SkillEffectManager::instance_->fn_8059CB30(this);
    }
    if ((mUnk1374 & 0x100) == 0x100) {
        SkillEffectManager::instance_->fn_8059CCA0(this);
    }
    if ((mUnk1374 & 0x10) == 0x10) {
        SkillEffectManager::instance_->fn_8059CBE8(this);
    }
    if ((mUnk1374 & 0x20) == 0x20) {
        SkillEffectManager::instance_->fn_8059CFB4(this, 0);
    }
    if ((mUnk1374 & 0x40) == 0x40) {
        SkillEffectManager::instance_->fn_8059D008(this, 0);
    }
    if ((mUnk1374 & 0x200) == 0x200) {
        SkillEffectManager::instance_->fn_8059D05C(this, 0);
    }
    if ((mUnk1374 & 0x400) == 0x400) {
        SkillEffectManager::instance_->fn_8059D0B0(this, 0);
    }
    if ((mUnk1374 & 0x800) == 0x800) {
        SkillEffectManager::instance_->fn_8059D16C(this);
    }
    mUnk1374 = 0;
    mBufferedSkills.clear();
    mUnk1410 = 0.0f;
    mUnk1414.Stop(0, 0);
}

// 0x801799BC
int CharaTask::fn_801799BC() {
    int result = 0;
    for (BufferedSkill* skill = mBufferedSkills.begin(); skill != mBufferedSkills.end(); skill++) {
        result |= fn_80179730(skill->mSkill, skill->mUnk0E);
    }
    return result;
}

// 0x80179A34
int CharaTask::fn_80179A34() const {
    if (mUnk60 != 0) {
        return atoi(mUnk60->mUnk10 + 2) * 10000 + atoi(mUnk60->mUnk10 + 8) * 100 + atoi(mUnk60->mUnk10 + 11);
    }
    return 0;
}

// 0x80179AB4
int CharaTask::fn_80179AB4() const {
    if (mUnk60 != 0) {
        return fn_80208748(mUnk60->mUnk10);
    }
    return 0;
}

// Is it the mode without rule items?
static inline bool IsMode2() { return lbl_8087F610 != 0 && lbl_8087F610->mMode540 == 2; }

// 0x80179D44
unsigned int CharaTask::fn_80179D44() const {
    unsigned int mask = 0;
    if (mType == 0) {
        mask |= 0x20;
    } else if (mType == 3) {
        mask |= 0x40;
    } else if (mType == 2) {
        if (GameTask::instance_ == 0 || GameTask::instance_->mOption.mMapType != 2 ||
            GameTask::instance_->mOption.mMapId != 25 || GameTask::instance_->mOption.mMapSubId != 2) {
            mask |= 0x80;
        }
    } else if (IsUnkF()) {
        mask |= 0x800;
    }
    if (mUnk12A7_08) {
        mask |= 0x10000;
    }
    if (mUnk60 != 0) {
        if (mUnk60->mUnk24 == 26 || mUnk60->mUnk24 == 59 || mUnk60->mUnk24 == 60 || mUnk60->mUnk24 == 25 ||
            (mUnk60->mUnk24 == 23 && (float)__fabs(mMoveSpeed) < FLT_EPSILON)) {
            mask |= 0x20000000;
        }
        if (mUnk60->mUnk24 == 35) {
            mask |= 0x80000000;
        }
        if (IsMode2() && mType == 2 &&
            GameTask::instance_->mOption.mMapId == 3 && GameTask::instance_->mOption.mMapSubId == 6) {
            mask |= 0x80000000;
        }
    }
    if (mUnk12A5_40 == 1) {
        mask |= 0x20000;
    }
    if (mUnk12AB_02) {
        mask |= 0x80000000;
    }
    return mask;
}

// 0x80179EBC
bool CharaTask::fn_80179EBC(int voice) const {
    const Config* config = Config::instance_;
    if ((mType == 0 && config->mPlayer.mPlayableVoice == 0) || (mFlags & 4) == 4 || fn_8013C404(0x2000) ||
        mUnkC54 == 0) {
        return false;
    }
    if (mUnk7C == 0) {
        return false;
    }
    if (voice != 10 && mStatus.fn_8013A16C(0x20)) {
        return false;
    }
    if (mUnk1380 > 0 && !(voice >= 0x24 && voice <= 0x27) && !(voice >= 10 && voice <= 11)) {
        if (voice == 2) {
            if (mUnk1384 != 0 && mUnk1384 != 1) {
                return false;
            }
        } else {
            return false;
        }
    }
    return true;
}

// 0x80179F98
void CharaTask::fn_80179F98(int a) {
    mUnk1384 = a;
    mUnk1380 = 90;
}

// 0x8017A160
int CharaTask::fn_8017A160() {
    if (mCtrlMode == 6 && mControl) {
        return mControl->VFunc11();
    }
    return 0;
}

// 0x8017A228
int CharaTask::fn_8017A228(int a) {
    if (mCtrlMode == 6 && mControl) {
        return mControl->VFunc12(a);
    }
    return -1;
}

// 0x8017A300
void CharaTask::fn_8017A300(const CharaParam* param) {
    mParam = param;
    mStatus.CalcNakedParam();
    mStatus.CalcBaseParam();
}

// 0x8017A450
int CharaTask::fn_8017A450() {
    if (mControl) {
        return mControl->VFunc10();
    }
    return 0;
}

// 0x8017ABD4
void CharaTask::fn_8017ABD4(int number) {
    mUnk68[1] = fn_80204E04(mType, number);
}

// 0x8017AC08
int CharaTask::fn_8017AC08() const {
    if (mUnk68[1] != 0) {
        return mUnk68[1]->mNumber;
    }
    return 0;
}

// 0x8017AC24
float CharaTask::fn_8017AC24() const {
    return 1.0f;
}

// 0x8017AC2C
void CharaTask::fn_8017AC2C() {
    BattleTask::instance_->fn_80106680(this, &mModel);
}

// 0x8017AC3C
void CharaTask::fn_8017AC3C(CharaTask* chara) {
    mUnk13FC = chara;
}

// 0x8017AC44
void CharaTask::fn_8017AC44(int clear) {
    if (mUnk13FC != 0) {
        mUnk574.Set(0.0f, 0.0f, 0.0f);
        mUnk570 = 0.0f;
        mUnk580 = 0.0f;
        mUnk584 = 0.0f;
        mUnkF1C = 0;
        atn::Vector3 direction = fn_8014052C();
        atn::Matrix3x4 matrix;
        PSMTXRotRad(matrix.m, 'y', -1.5707964f);
        PSMTXMultVec(matrix.m, (const Vec*)&direction, (Vec*)&direction);
        direction *= 5.0f;
        mUnk574 = direction;
        if (clear != 0) {
            mUnk13FC = 0;
        }
    }
}

// 0x8017B16C
bool CharaTask::fn_8017B16C() const {
    if (mType == 0 && Config::instance_->mPlayer.mUnk34 != 0 && mParam->mUnk11C == 1) {
        return true;
    }
    if (mType == 0 && mUnk12A9_02) {
        return true;
    }
    return false;
}

// 0x8017B3C0
bool CharaTask::fn_8017B3C0() const {
    return (mAIData.mUnkC0 == 0 || (mAIData.mPick.fn_8011D1FC() && !mAIData.mPick.fn_8011D21C())) && mUnk12AA_40;
}

// 0x8017BC4C
void CharaTask::fn_8017BC4C() {
    mUnk140C = -1;
}

// 0x8017C4C4
atn::Vector3 CharaTask::GetMeteorCameraTargetOffset(float a) const {
    atn::Vector3 target = mPosition + atn::Vector3(0.0f, 0.6f * mUnk5B4, 0.0f);
    atn::Matrix3x4 matrix;
    PSMTXRotRad(matrix.m, 'y', a);
    return target;
}

// 0x8017C904
const char* CharaTask::GetCharaIdName() const {
    static char sName[16];
    sprintf(sName, "ch%04d_%02d", mCharaId / 100, mCharaId % 100);
    return sName;
}

// 0x8017C974
bool CharaTask::fn_8017C974() const {
    if (GameTask::GetInstance() != 0 && GameTask::GetInstance()->mUnk5760 > 0) {
        return true;
    }
    return (mUnk54C >> 4) & 1;
}

// 0x8017C9A0
bool CharaTask::fn_8017C9A0() const {
    return (mUnk54C >> 4) & 1;
}

// 0x8017CB2C
bool CharaTask::fn_8017CB2C() const {
    return (mUnk137C & 0x400) == 0x400 || mCharaId == 201612 || mCharaId == 203932 || mCharaId == 203900;
}
