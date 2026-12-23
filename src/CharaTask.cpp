#include "CharaTask.h"

#include "AIManager.h"
#include "Arms.h"
#include "BattleCharaTask.h"
#include "BattleTask.h"
#include "ChaseManager.h"
#include "Config.h"
#include "GameScene.h"
#include "EnemyManager.h"
#include "EnemyTask.h"
#include "EnemyQuarkStand.h"
#include "EquipItemData.h"
#include "GameEventScript.h"
#include "GameTask.h"
#include "GameUI.h"
#include "GimmickManager.h"
#include "MP/Manager2.h"
#include "MapTask.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "Random.h"
#include "SetConfig.h"
#include "SkillEffectManager.h"
#include "TacView.h"
#include "atn/ColliUtil.h"
#include "atn/EffectManager.h"
#include "atn/ErrorMessage.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"
#include "atn/SE.h"
#include "chr/ControlAppear.h"
#include "chr/ControlAttack.h"
#include "chr/ControlAttractHateCharge.h"
#include "chr/ControlBase.h"
#include "chr/ControlCannon.h"
#include "chr/ControlCaught.h"
#include "chr/ControlCdn.h"
#include "chr/ControlCharge.h"
#include "chr/ControlChase.h"
#include "chr/ControlCliffhang.h"
#include "chr/ControlDamage.h"
#include "chr/ControlDetect.h"
#include "chr/ControlDive.h"
#include "chr/ControlDrag.h"
#include "chr/ControlDropDown.h"
#include "chr/ControlGmk.h"
#include "chr/ControlGrapple.h"
#include "chr/ControlInteraction.h"
#include "chr/ControlLadder.h"
#include "chr/ControlLookAround.h"
#include "chr/ControlMagic.h"
#include "chr/ControlMountle.h"
#include "chr/ControlOneMotion.h"
#include "chr/ControlPushed.h"
#include "chr/ControlRide.h"
#include "chr/ControlShoot.h"
#include "chr/ControlSitting.h"
#include "chr/ControlStagger.h"
#include "chr/ControlStickByQuark.h"
#include "chr/ControlTurnQuadruped.h"
#include "chr/ControlUseSkill.h"
#include "chr/ControlWall.h"
#include "db/CharaParam.h"
#include "db/Skill.h"
#include "gmk/Cannonball.h"
#include "gmk/Ocean.h"
#include "gmk/WaitObject.h"

#include <algorithm>
#include <float.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

// One piece of equipment with its model, sizeof 0x43C (0x80150100). Its real name is not known.
struct CharaTask::Unk680 {
    void fn_80563A64(atn::SimpleVector<int>& models, atn::SimpleVector<int>& textures) const;  // 0x80563A64

    int mKind;                   // +0x000, index in CharaTask::mUnk680
    int mNumber;                 // +0x004, EquipParam::mNumber, or -1
    unsigned char mUnk008[0x1C];  // +0x008, unknown
    atn::Model mModel;           // +0x024
    unsigned char mUnk3F4[0x48];  // +0x3F4, unknown
};

extern "C" {
int fn_80208748(const char* name);                                 // kind of an id name
void fn_8056639C(CharaTask::Unk680* a, int b);
}

static const char* const sSoundNames[] = {
    "SE_BTCOM_027", "SE_BTCOM_029", "SE_BTCOM_028", "SE_BTCOM_012", "SE_BTCOM_008",
    "SE_BTCOM_015", "SE_MB004_002", "SE_BTCOM_095", "SE_UI001_111", "SE_UI001_112",
};

// Does the player steer this partner with the AI commands? Inlined in 0x8015F568 and 0x80160170, name unknown.
static inline bool IsUnkM(const CharaTask* chara) { return chara->GetType() == 3 && Config::instance_->GetUnk098(); }
static inline bool IsUnkN(const CharaTask* chara) { return IsUnkM(chara) && GameTask::GetInstance() != 0; }
static inline bool IsUnkO(const CharaTask* chara) {
    return IsUnkN(chara) && GameTask::instance_->fn_803761BC();
}

static inline bool HasSword(const CharaTask* chara) { return chara->mUnk648 != 0 && chara->mUnk648->mCategory == 0; }
static inline bool IsSwordType(const CharaTask* chara) {
    return chara->mParam->mUnk11C == 0 || chara->mParam->mUnk11C == 1;
}
static inline bool IsPlayerType(int type) { return 0 <= type && type < 7; }
static inline bool IsMode0Or1() {
    return lbl_8087F610 != 0 && (lbl_8087F610->mMode540 == 0 || lbl_8087F610->mMode540 == 1);
}

// 0xAARRGGBB, the reverse of atn::Color::ToArgb.
static inline atn::Color ToColor(unsigned int argb) {
    return atn::Color((argb >> 16 & 0xFF) * (1.0f / 255.0f), (argb >> 8 & 0xFF) * (1.0f / 255.0f),
                      (argb & 0xFF) * (1.0f / 255.0f), (argb >> 24) * (1.0f / 255.0f));
}

static inline const atn::Matrix3x4* GetNodeMatrix(const atn::ModelBase& model, int nodeNo) {
    return nodeNo < 0 ? 0 : &model.mUnk008.mNodeMtx[nodeNo];
}

// Leaves the zero vector alone.
static inline void SafeNormalize(atn::Vector3& v) {
    if (!(atn::fn_80011220(v.GetSquareLength()) < FLT_EPSILON)) {
        v.fn_800F7FF0();
    }
}

static const int sAiParamIds[] = {9101, 9101, 9101, 9101, 9101, 9101, -1};  // 0x807374B8, by fn_8015487C

// 0x80135384
static bool CompareSurroundChara(const CharaTask::SurroundChara& a, const CharaTask::SurroundChara& b) {
    return a.mUnk00 < b.mUnk00;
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
    atn::Motion* motion = mModel.GetMotion(motionNo);
    return motion != 0 ? fn_802096A8(motion->mHandle.GetName()) : 0;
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
        mUnk648->fn_80044E0C(1);
    }
    if (mUnk64C != 0) {
        mUnk64C->fn_80044E0C(1);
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
    return mUnk648 != 0 && mUnk648->mCategory == 0;
}

// 0x8014FCE8
bool CharaTask::fn_8014FCE8() const {
    return mUnk648 != 0 && mUnk648->mCategory == 1;
}

// 0x8014FD0C
bool CharaTask::fn_8014FD0C() const {
    return mUnk648 != 0 && mUnk648->mCategory == 2;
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
        fn_8016DA4C();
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

// 0x8015802C
void CharaTask::fn_8015802C(const db::Skill* skill, CharaTask* target) {
    mUnk59D = 0;
    mUnk59C = 0;
    mUnk59F = 0;
    if (skill != 0) {
        SetSkill(skill);
    } else {
        SetSkill(db::GetSkill(200));
    }
    if (mUnk648 != 0) {
        mUnk648->VFunc04(lbl_807C7030, lbl_807C7030, 0, 200);
    }
    target->fn_80161570(70, 0, 0, -1.0f, -1.0f);
    target->fn_8015495C(0, 1, 1, 1);
    target->mActionMode = 0;
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlSwapAttack(this, target));
}

// 0x801588A0
void CharaTask::fn_801588A0(const db::Skill* skill, const atn::Vector3& position) {
    if (skill != 0) {
        SetSkill(skill);
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlHighJumpAttack(this, position, 0, 100.0f));
    }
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
int CharaTask::IsAttackingFrame() const {
    if (mControl) {
        return mControl->VFunc08();
    }
    return 0;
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

// Inlined in 0x801591E8, 0x80172EFC and 0x8017380C, descriptive name.
static void StartWallUp(CharaTask* chara, const atn::Vector3& position, const atn::Vector3& direction) {
    chara->mUnk13AC = 0;
    chara->SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlWallUp(chara, position, direction));
}

// 0x801591E8
void CharaTask::fn_801591E8(const atn::Vector3& direction) {
    atn::ColliEntry entry;
    atn::Vector3 start(mPosition.x, mPosition.y + 18.0f, mPosition.z);
    atn::Vector3 end = start + direction * mUnk620 * 2.0f;
    if (atn::ColliList::GetInstance()->fn_8004ED34(&entry, start, end, 0x80000020, 0, 0)) {
        StartWallUp(this, entry.mUnk04, -entry.mUnk28);
    }
}

// 0x801595BC
void CharaTask::fn_801595BC(const atn::Matrix3x4* node, int a, int motionNo, int b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCaught(this, node, a, motionNo, b));
}

// 0x801598B4
void CharaTask::fn_801598B4(CharaTask* chaser, int a, int b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlChaseCaught(this, chaser, a, b));
}

// 0x80159BA4
void CharaTask::fn_80159BA4(CharaTask* a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlChaseCatch(this, a));
}

// 0x80159E9C
void CharaTask::fn_80159E9C() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlChaseAssist(this));
}

// 0x8015A184
void CharaTask::fn_8015A184() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlChaseFollow(this));
}

// 0x8015A46C
void CharaTask::fn_8015A46C(const atn::Vector3& direction) {
    fn_8015495C(0, 1, 1, 1);
    SetControlMode(mPrevCtrlMode);
    mUnkF1C = 0;
    if (mType == 0 && IsUnkI()) {
        SetDead();
    }
    fn_8015E7A0(direction, -1, 0);
}

// 0x8015AC48
void CharaTask::fn_8015AC48(int motionNo) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlRelease(this, motionNo));
}

// 0x8015AF40
void CharaTask::fn_8015AF40(const atn::Matrix3x4* node) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlMatHold(this, node));
}

// 0x8015B238
void CharaTask::fn_8015B238() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlMatHoldRelease(this));
}

// 0x8015B520
void CharaTask::fn_8015B520() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlMatHoldDamage(this));
}

// 0x8015B808
void CharaTask::fn_8015B808(const atn::Vector3& target, int a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlThrown(this, target, a));
}

// 0x8015BAF0
void CharaTask::fn_8015BAF0(const atn::Matrix3x4* a, int b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlThrownAway(this, a, b));
}

// 0x8015BDD8
void CharaTask::fn_8015BDD8(const atn::Matrix3x4* node, const atn::Vector3& a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlThrownAvoid(this, node, a));
}

// 0x8015C0C0
void CharaTask::fn_8015C0C0(CharaTask* enemy, int a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlThreadCatch(this, enemy, a));
}

// 0x8015C3A8
void CharaTask::fn_8015C3A8(CharaTask* enemy) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlThreadDead(this, enemy));
}

// 0x8015C6A0
void CharaTask::fn_8015C6A0() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlThreadRelease(this));
}

// 0x8015C988
void CharaTask::fn_8015C988(CharaTask* enemy, const db::Skill* skill) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlAbsorbedHP(this, enemy, skill));
}

// 0x8015CC70
void CharaTask::fn_8015CC70(const atn::Vector3 a, const atn::Vector3 b, const atn::Vector3 c) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCliffhangZanGurg(this, a, b, c));
}

// 0x8015CF98
void CharaTask::fn_8015CF98(const atn::Vector3 a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlEndCliffhangZanGurg(this, a));
}

// 0x8015D2A0
void CharaTask::fn_8015D2A0(const atn::Vector3 a, const atn::Vector3 b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlStickZanGurgStand(this, a, b));
}

// 0x8015D5B0
void CharaTask::fn_8015D5B0(const atn::Vector3 a, const atn::Vector3 b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlStickZanGurgCliff(this, a, b));
}

// 0x8015D8C0
void CharaTask::fn_8015D8C0(const atn::Vector3& direction, CharaTask* attacker, float b) {
    if (mCharaId != 700023) {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlGuard(this, direction, attacker, b));
    }
}

// 0x8015DBC8
void CharaTask::StartGuarded(int a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlGuarded(this, a));
}

// 0x8015DEC0
void CharaTask::fn_8015DEC0(const atn::Vector3& direction) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlGuardCounter(this, direction));
}

// 0x8015E1B8
void CharaTask::fn_8015E1B8(const atn::Vector3& direction) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlAvoid(this, direction));
}

// 0x8015E4B0
void CharaTask::fn_8015E4B0(const atn::Vector3& a, int b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlDamage(this, a, b));
    mSkill = 0;
}

// 0x8015E7A0
void CharaTask::fn_8015E7A0(const atn::Vector3& a, int b, int c) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlKnockdown(this, a, b, c));
    mSkill = 0;
    if (mUnk12A4_10 && GameTask::instance_ != 0) {
        GameTask::instance_->fn_803750E4(0xB5);
    }
    fn_80164DCC(1);
    if (mUnk1208 != 0) {
        fn_801750FC();
    }
}

// 0x8015EB2C
int CharaTask::fn_8015EB2C() {
    if (mCtrlMode != 6) {
        return 1;
    }
    if (mUnk12A7_04) {
        if (mUnk12A4_02) {
            return 1;
        }
        return mModel.IsMotionEnd(0);
    }
    chr::ControlBase* control = mControl.get();
    if (control != 0) {
        if (mUnk560 == 0x43) {
            return static_cast<chr::ControlStickSwordSp*>(control)->fn_80196C68();
        }
        if (mUnk560 == 0x17) {
            return static_cast<chr::ControlKnockdown*>(control)->fn_801AE41C();
        }
        if (mUnk560 == 0x3B) {
            return static_cast<chr::ControlFallDead*>(control)->fn_801AF81C();
        }
        if (mUnk560 == 0x8E) {
            return static_cast<chr::ControlDamageLastOne*>(control)->fn_801B0260();
        }
    }
    if (mUnk574.y > -0.01f) {
        return mModel.IsMotionEnd(0);
    }
    return 0;
}

// 0x8015ECC4
void CharaTask::fn_8015ECC4() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlGetUp(this));
}

// 0x8015EFAC
void CharaTask::fn_8015EFAC(int a) {
    if (mUnk60->mUnk24 == 2 || mUnk60->mUnk24 == 3) {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlRevivalSkelton(this, 60));
    } else {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlRevival(this, a));
    }
}

// 0x8015F568
void CharaTask::fn_8015F568(const atn::Vector3& position, CharaTask* target, const db::Skill* skill) {
    if (mUnk648 == 0) {
        return;
    }
    if (mUnk12A4_80) {
        int side = fn_80153B44();
        atn::Vector3 newPosition = mPosition;
        if (side == 1) {
            newPosition.x += -5.0f * cosf(mRotation.y);
            newPosition.z += 5.0f * sinf(mRotation.y);
        } else if (side == 2) {
            newPosition.x += 5.0f * cosf(mRotation.y);
            newPosition.z += -5.0f * sinf(mRotation.y);
        } else {
            newPosition += fn_8014052C() * -1.5f;
        }
        newPosition += atn::Vector3(0.0f, 1.0f, 0.0f).fn_8013C394(mUnkC14) * 2.0f;
        atn::Vector3 start = mPosition;
        atn::Vector3 end = newPosition;
        start.y += 5.0f;
        end.y += 5.0f;
        if (!atn::ColliList::GetInstance()->fn_8004ED34(0, start, end, fn_80179D44() | 0x80000000, 0, 0)) {
            mPosition = newPosition;
        }
        fn_801539E0();
    }
    if (skill == 0) {
        return;
    }
    AiTarget* aiTarget = lbl_8087EE68 != 0 ? lbl_8087EE68->fn_800185B4(this, skill) : 0;
    if (aiTarget != 0 && aiTarget->mType == 0 && aiTarget->mChara != 0) {
        CharaTask* chara = aiTarget->mChara;
        if (!chara->IsUnkJ() && chara->IsUnkD() && !mStatus.fn_8013A16C(0x100) && !mStatus.fn_8013A16C(0x10000)) {
            target = chara;
        } else if (chara == this) {
            target = chara;
        } else if (mAIData.mTarget != 0) {
            target = mAIData.mTarget;
        }
    }
    if (IsUnkO(this)) {
        // Only the test is left in the game.
    }
    mUnkFB8 = 0.0f;
    SetSkill(skill);
    mUnkFBC = skill->mUnkC0;
    if (mType == 2 && mUnk12A5_40 != 1 && mUnk12AA_04 && skill != 0 && (fn_8021A8D0(skill) || fn_8021A918(skill))) {
        mUnkFBC = 30.0f;
    }
    if (lbl_8087F9F8 != 0 && lbl_8087F9F8->fn_805ADCC4(this, mSkill, 0)) {
        if ((mSkill->mUnkAC & 0x40000) != 0x40000) {
            mUnkFBC = 90.0f;
        }
        lbl_8087F9F8->fn_805ADD84(this, mSkill);
    }
    mUnkF60 = mPosition;
    mUnkF7C = target;
    mUnkF6C = position;
    mUnkF78 = mSkill->mUnk58;
    if (mSkill->mUnk02 == 4) {
        mUnkF7C = this;
        mUnkF6C = mPosition;
    }
    if (mUnkFBC <= 0.0f) {
        mPrevSkill = mSkill;
        fn_801603CC(0, 1.0f);
    } else {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0)
                              chr::ControlChant(this, mUnkF7C, mUnkF6C, mUnkF78, (int)mUnkFBC));
    }
}

// 0x80160170
void CharaTask::fn_80160170(const db::Skill* skill, CharaTask* target) {
    if (!IsUnkE()) {
        return;
    }
    if (IsUnkO(this)) {
        AiTarget* aiTarget = lbl_8087EE68 != 0 ? lbl_8087EE68->fn_800185B4(this, skill) : 0;
        if (db::GetPlayerTypeFromCharaId(mCharaId) == 4 && aiTarget != 0) {
            // Only the test is left in the game.
        }
    }
    SetSkill(skill);
    mUnkFBC = skill->mUnkC0;
    mUnkF78 = skill->mUnk58;
    if (fn_8021A888(skill)) {
        mUnkF7C = 0;
    } else {
        mUnkF7C = target;
    }
    if (mSkill->mUnk02 == 4) {
        mUnkF7C = this;
        mUnkF6C = mPosition;
    }
    chr::ControlChant* control = static_cast<chr::ControlChant*>(mControl.get());
    control->SetTime((int)mUnkFBC);
    control->SetTarget(mUnkF7C);
}

// 0x8016034C
void CharaTask::fn_8016034C() {
    fn_8016DA4C();
    StartDropDown(lbl_807C7030);
}

// 0x801603CC
void CharaTask::fn_801603CC(int a, float b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlMagic(this, mUnkF7C, mUnkF6C, a, b));
}

// 0x801606DC
void CharaTask::StartAppear(const atn::Vector3& a, const atn::Vector3& b) {
    if (mUnk60->mUnk24 == 2 || mUnk60->mUnk24 == 3) {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlAppearSkelton(this, a));
    } else if (mUnk60->mUnk24 == 44) {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlAppearCoffin(this, a));
    } else if (mModel.GetMotion(43) != 0) {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlAppear(this, a, b));
    }
}

// 0x80160F54
void CharaTask::StartAppearEnd(int a, float b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlAppearEnd(this, a, b));
}

// 0x8016125C
void CharaTask::fn_8016125C(const SkillPack* pack, CharaTask* target, int motionNo, const char* node, float frame) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlUseSkill(this, db::GetSkill(pack->mUnk00), target,
        motionNo, node, frame));
}

// 0x80161570
void CharaTask::fn_80161570(int motion, int a, int b, float c, float d) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlOneMotion(this, motion, a, b, c, d));
}

// 0x80161880
void CharaTask::fn_80161880(int motionNo, const atn::Matrix3x4* target, int a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlOneMotionTarget(this, motionNo, target, a));
}

// 0x80161B70
void CharaTask::fn_80161B70(int motion, const atn::Vector3& a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlOneMotionTransition(this, motion, a));
}

// 0x80161E58
void CharaTask::fn_80161E58() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlDuckUnderA(this));
}

// 0x80162140
void CharaTask::fn_80162140(const atn::Vector3& a, const atn::Vector3& b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlDuckUnderB(this, a, b));
}

// 0x80162428
void CharaTask::fn_80162428(const atn::Vector3& a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlDuckJoist(this, a));
}

// 0x80162720
void CharaTask::fn_80162720(const atn::Vector3& a, const atn::Vector3& b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlAlleyWay(this, a, b));
}

// 0x80162A08
void CharaTask::fn_80162A08(const atn::Vector3& a, const atn::Vector3& b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlLadder(this, a, b));
}

// 0x80162CF0
void CharaTask::fn_80162CF0(const atn::Vector3& a, const atn::Vector3& b, float c) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlConstrict(this, a, b, c));
}

// 0x80162FE8
void CharaTask::fn_80162FE8(const atn::Vector3& a, const atn::Vector3& b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlBumpHead(this, a, b));
}

// 0x801632D0
void CharaTask::fn_801632D0(const atn::Vector3& a, const atn::Vector3& b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlStepOn(this, a, b));
}

// 0x801635B8
void CharaTask::fn_801635B8(const atn::Vector3& a, const atn::Vector3& b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlThroughRope(this, a, b));
}

// 0x801638A0
void CharaTask::fn_801638A0(const atn::Vector3& a, const atn::Vector3& b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCrawling(this, a, b));
}

// 0x80163B88
void CharaTask::fn_80163B88(const atn::Vector3& a, const atn::Vector3& b) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlDiveIntoWater(this, a, b));
}

// 0x80163E70
void CharaTask::fn_80163E70(CharaTask* beast) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlRideBeast(this, beast));
}

// 0x80164168
void CharaTask::fn_80164168(int time, int skillId) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlBoundShade(this, time, skillId, 15));
}

// 0x80164454
void CharaTask::fn_80164454(int skillId, CharaTask* attacker, CharaTask* target) {
    BattleTask* battle = BattleTask::GetInstance();
    if (battle != 0) {
        const db::Skill* skill = skillId > 0 ? db::GetSkill(skillId) : 0;
        BattleTask::GetInstance()->fn_800FD658(attacker, target, skill, battle->GetHitId(), 0, 30);
    }
}

// 0x801644D4
void CharaTask::fn_801644D4(const atn::Vector3 position, CharaTask* target) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlJumpAt(this, position, target));
}

// 0x801647BC
void CharaTask::fn_801647BC() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlAttractHateCharge(this));
    if (GameTask::instance_ != 0) {
        if (!GameTask::instance_->GetGlobalFlag(0x135)) {
            GameTask::instance_->SetGlobalFlag(0x135, 1, 0);
        } else if (!GameTask::instance_->GetGlobalFlag(0x136)) {
            GameTask::instance_->SetGlobalFlag(0x136, 1, 0);
        }
    }
}

// 0x80164B00
void CharaTask::fn_80164B00(const AttractHateParam& param) {
    mAttractHateParam = param;
    mAttractHateParam.mUnk10 = GameTask::instance_ != 0 ? GameTask::instance_->mUnk5744 : 0;
    mUnk12A4_10 = 1;
    mUnk12A4_08 = 0;
    BattleTask::instance_->fn_80105F4C(this, &mModel);
    mStatus.mUnk20 = mAttractHateParam.mUnk00;
    mStatus.mUnk24 = mAttractHateParam.mUnk00;
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_8010337C(0, this);
    }
    if (GameTask::instance_ != 0 && !GameTask::instance_->fn_80375184() &&
        GameTask::instance_->GetGlobalFlag(0xD6) == 1) {
        PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
        for (; player != 0; player = player->GetNext()) {
            if (player->IsUnkD() && !player->IsUnkJ()) {
                int type = db::GetPlayerTypeFromCharaId(player->mCharaId);
                if (type == 11 || type == 14) {
                    BattleCharaTask::NextActionCommand command(9);
                    command.mUnk08 = 90;
                    player->mNextAction = command;
                }
            }
        }
    }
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

// 0x80164DCC
void CharaTask::fn_80164DCC(int a) {
    if (!mUnk12A4_10 && !(mCtrlMode == 6 && mUnk560 == 0x2E)) {
        return;
    }
    if (mCtrlMode == 6 && mUnk560 == 0x2E) {
        fn_8016EB48(0, 0, 0);
    }
    mUnk12A4_10 = 0;
    mUnk12A4_08 = 0;
    mStatus.mUnk20 = 0.0f;
    mStatus.mUnk24 = 0.0f;
    mStatus.mUnk42C = 0.0f;
    mAttractHateParam.mUnk00 = 0.0f;
    mAttractHateParam.mUnk04 = 0.0f;
    mAttractHateParam.mUnk08 = 0.0f;
    mAttractHateParam.mUnk0C = 0.0f;
    mAttackedMax = 1;
    BattleTask::instance_->fn_8010607C(this);
    BattleTask::instance_->fn_80105F3C(this);
    if (a) {
        BattleTask::instance_->fn_8010608C(this, &mModel);
        atn::SE::Play(sSoundNames[2], mPosition, 1.0f, 0, -1);
    }
    BattleTask::instance_->fn_8010652C(this);
}

// 0x80164EF4
int CharaTask::fn_80164EF4() const {
    if (mUnk12A4_10) {
        return (int)mAttractHateParam.mUnk08 - fn_80210220(Config::instance_->mAttractHate.mParamIndex)->mUnk4C;
    }
    return 0;
}

// 0x80164F54
void CharaTask::fn_80164F54(int time) {
    if (!mUnk12AB_10 && ((mCtrlMode == 6 && mUnk560 == 0x2F) || mCtrlMode == 2) && mModel.GetMotionNo(0) != 0x1ED) {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlDetect(this, time));
    }
}

// 0x80165284
void CharaTask::fn_80165284(CharaTask* chara) {
    bool a = false;
    bool b = false;
    if (mCtrlMode == 2) {
        a = true;
    } else if (mCtrlMode == 6) {
        switch (mUnk560) {
            case 0x15:
                break;
            case 0x02:
            case 0x04:
            case 0x0C:
            case 0x14:
            case 0x16:
            case 0x1F:
            case 0x2F:
            case 0x61:
            case 0x62:
            case 0x63:
                a = true;
                break;
        }
    }
    if (mUnk12A5_40 == 1 || (mUnk54C & 0x2000000) == 0x2000000 || mUnk12A7_08) {
        a = false;
    }
    if (mUnk138A > 0) {
        a = false;
    }
    if (a && chara != 0) {
        b = chara->mUnk12A4_10;
        if (mModel.GetMotion(0x1ED) == 0) {
            b = false;
        }
        if (mAIData.mUnkB4 > 0 && chara->mAIData.mUnkB4 > 0 && mAIData.mUnkB4 != chara->mAIData.mUnkB4) {
            b = false;
        }
    }
    if (a && b) {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlDetectHateAtt(this));
    }
}

// 0x801656A4
void CharaTask::fn_801656A4(int time) {
    if (mUnk60->mUnk24 == 24) {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlLookAroundEgg(this, 90));
    } else {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlLookAround(this, time));
    }
}

// 0x80165C5C
void CharaTask::fn_80165C5C(int skillId, const atn::Vector3& a, const atn::Vector3& b) {
    if (skillId >= 0) {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlShoot(this, skillId, a, b));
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

// 0x80166544
void CharaTask::fn_80166544() {
    if (mActionMode == 3) {
        mActionMode = 0;
        SetControlMode(mPrevCtrlMode);
    }
    mStatus.ClearCondition(0x40);
    mUnkF94 = -1;
}

// 0x80166760
void CharaTask::fn_80166760() {
    mUnkF94 = mUnkF98;
}

// 0x8016676C
void CharaTask::fn_8016676C() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCdnParalyzed(this));
}

// 0x80166A54
void CharaTask::fn_80166A54() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCdnRestoreParalyzed(this));
}

// 0x80166D3C
void CharaTask::fn_80166D3C(int a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCdnBetray(this, a, 0));
}

// 0x80167038
void CharaTask::fn_80167038() {
    mStatus.ClearCondition(0x100);
    BattleTask::instance_->fn_80107850(&mModel);
    if (mType != 2) {
        mUnkF18 = mUnkF14;
        mUnkF14 = 0;
    } else {
        mUnkF18 = mUnkF14;
        mUnkF14 = 1;
    }
    fn_8015495C(0, 1, 1, 1);
    mAIData.mTarget = 0;
    if (mType == 0) {
        mCtrlMode = 1;
        mPrevCtrlMode = 1;
    }
    atn::SE::Play("SE_BTCOM_076", mPosition, 1.0f, 0, -1);
}

// 0x80167344
void CharaTask::fn_80167344(int a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCdnBetray(this, a, 1));
}

// 0x80167640
void CharaTask::fn_80167640() {
    mStatus.ClearCondition(0x10000);
    BattleTask::instance_->fn_80107B20(&mModel);
    if (mType != 2) {
        mUnkF18 = mUnkF14;
        mUnkF14 = 0;
    } else {
        mUnkF18 = mUnkF14;
        mUnkF14 = 1;
    }
    fn_8015495C(0, 1, 1, 1);
    mAIData.mTarget = 0;
    if (mType == 0) {
        mCtrlMode = 1;
        mPrevCtrlMode = 1;
    }
    atn::SE::Play("SE_BTCOM_076", mPosition, 1.0f, 0, -1);
}

// 0x8016794C
void CharaTask::fn_8016794C() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCdnSleep(this));
}

// 0x80167C34
void CharaTask::fn_80167C34() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCdnRestoreSleep(this));
}

// 0x80167F1C
void CharaTask::fn_80167F1C() {
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_80107908(&mModel, &mModel);
    }
    if (mType == 0) {
        mUnk12A5_10 = 1;
        atn::RenderConfig::ColorMatrix param = atn::RenderConfig::instance_->mColorMatrix;
        mUnk12A5_08 = param.mEnabled;
        param.mEnabled = 1;
        param.mUnk48 = 1;
        param.mUnk4C = 0.0f;
        atn::RenderConfig::instance_->mColorMatrix = param;
    }
}

// 0x80168048
void CharaTask::fn_80168048() {
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_801079B0(&mModel);
    }
    if (mUnk12A5_10 && mType == 0) {
        mUnk12A5_10 = 0;
        atn::RenderConfig::ColorMatrix param = atn::RenderConfig::instance_->mColorMatrix;
        param.mEnabled = mUnk12A5_08;
        param.mUnk48 = 0;
        param.mUnk4C = 0.0f;
        atn::RenderConfig::instance_->mColorMatrix = param;
    }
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

// 0x80168FCC
void CharaTask::StartBombDead() {
    atn::Vector3 direction(0.0f, 0.0f, -0.001f);
    direction.fn_80011410(atn::RotMatrixY(mRotation.y));
    SetDead();
    fn_8015E7A0(direction, -1, 0);
}

// 0x8016939C
void CharaTask::fn_8016939C(int a, int flags, float b) {
    fn_8016DA4C();
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCliffhang(this, a, flags, b));
}

// 0x801696E0
void CharaTask::fn_801696E0() {
    if (mCtrlMode == 6 && mUnk560 == 0x3A) {
        SetControlMode(mPrevCtrlMode);
    }
}

// 0x801698E4
void CharaTask::fn_801698E4(const atn::Vector3& a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlFallDead(this, a));
    mUnk12A5_01 = 0;
    if (mType == 2 && !fn_8013C404(0x400)) {
        static_cast<BattleCharaTask*>(this)->fn_800EE360();
    }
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

// 0x8016A504
void CharaTask::fn_8016A504(const atn::Vector3& position, const atn::Vector3& rotation) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlGmkCoffinGetUp(this, position, rotation));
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

// 0x8016AB0C
void CharaTask::fn_8016AB0C(GimmickCommon* gimmick, Np131LivingArmor* armor) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlGmkBreakArmor(this, gimmick, armor));
}

// 0x8016ADF4
bool CharaTask::fn_8016ADF4(const CharaTask* other) const {
    if (IsUnkF() || fn_8016F368(other->mType)) {
        return false;
    }
    if (lbl_8087F610 != 0) {
        return false;
    }
    if (mModel.GetMotion(70) == 0) {
        return false;
    }
    if (mUnk12A4_80) {
        return false;
    }
    if (IsUnkI()) {
        return false;
    }
    if (mStatus.mUnkE8.fn_801404E0(0x80)) {
        return false;
    }
    if (mUnk12A5_40 == 1) {
        return false;
    }
    if (mCtrlMode == 6 && mUnk560 != 0x14 && mUnk560 != 0x15 && mUnk560 != 0x16 && mUnk560 != 4) {
        return false;
    }
    atn::Vector3 direction = other->mPosition - mPosition;
    if (fabsf(direction.y) > 3.0f) {
        return false;
    }
    return !(direction.fn_801A03E8(fn_8014052C()) < 0.5f);
}

// The character in front of owner that can change places with it. Inlined in 0x8016AFE8, the name is descriptive.
static CharaTask* FindSwapTarget(const CharaTask* owner, const atn::Vector3& direction) {
    atn::ColliEntry entry;
    atn::Vector3 start = owner->mPosition;
    start.y += 5.0f;
    atn::Vector3 end = start + direction * 20.0f;
    if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x20, &owner->mColliCapsule, 0) && entry.mOwner != 0 &&
        (entry.mOwner->GetFlags() & 2) == 2) {
        CharaTask* chara = static_cast<CharaTask*>(entry.mOwner->GetOwner());
        if (chara->fn_8016ADF4(owner)) {
            return chara;
        }
    }
    return 0;
}

// 0x8016AFE8
bool CharaTask::fn_8016AFE8(const atn::Vector3& direction) {
    CharaTask* chara = FindSwapTarget(this, direction);
    if (chara == 0) {
        return false;
    }
    chara->fn_80161570(70, 0, 0, -1.0f, -1.0f);
    chara->fn_8015495C(0, 1, 1, 1);
    chara->mActionMode = 0;
    mUnkFC0 = chara;
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlSwapPos(this, direction));
    return true;
}

// 0x8016B8D4
void CharaTask::fn_8016B8D4(const atn::Vector3& direction, int a, int b, int c) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlPushedDown(this, direction, a, b, c));
}

// 0x8016BBCC
void CharaTask::fn_8016BBCC(const atn::Vector3& direction, int time, int motionNo) {
    if (mModel.GetMotion(0x52) != 0 && mUnk139C == 0) {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlOttotto(this, direction, time, motionNo));
    }
}

// 0x8016BEDC
void CharaTask::fn_8016BEDC(CharaTask* enemy, atn::Vector3 offset) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlThrust(this, enemy, offset, 1));
}

// 0x8016C1E0
void CharaTask::fn_8016C1E0(CharaTask* enemy) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlThrustForCrab(this, enemy));
}

// 0x8016C4D8
void CharaTask::fn_8016C4D8(Em302Kraken* kraken, const atn::Vector3 position) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlThrustForKraken(this, kraken, position));
}

// 0x8016C7D8
void CharaTask::fn_8016C7D8(CharaTask* enemy) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlStickByQuark(this, static_cast<EnemyQuarkStand*>(enemy)));
}

// 0x8016CAD0
void CharaTask::fn_8016CAD0() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlAbsorbed(this));
}

// 0x8016CDB8
void CharaTask::fn_8016CDB8(int time, int a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlStagger(this, time, a));
}

// 0x8016D0A0
void CharaTask::fn_8016D0A0(int a) {
    fn_801750FC();
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlSlip(this, a));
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

// 0x8016DAB0
int CharaTask::fn_8016DAB0() const {
    int time = 0;
    if (IsUnkE() && mSkill != 0) {
        time = (int)(mUnkFBC - mUnkFB8) > 0 ? (int)(mUnkFBC - mUnkFB8) : 0;
        if (lbl_8087F9F8 != 0 && lbl_8087F9F8->mUnkA70 != 0) {
            if (lbl_8087F9F8->fn_805ADCC4(this, mSkill, 1) && (mSkill->mUnkAC & 0x40000) != 0x40000) {
                time = time > 89 ? 89 : time;
            }
            time = time / 30 * 30 + 15;
        }
    } else if (lbl_8087F9F8 != 0 && lbl_8087F9F8->mUnkA70 != 0) {
        const db::Skill* skill = lbl_8087F9F8->fn_805ADD40(this);
        if (skill != 0) {
            time = 75;
            if ((skill->mUnkAC & 0x40000) == 0x40000) {
                time = skill->mUnkC0 - 15;
            }
        }
    }
    return time;
}

// 0x8016DC14
void CharaTask::fn_8016DC14(CharaTask* chara, int silent) {
    if (mUnkFC4 != chara) {
        mUnkFC4 = chara;
        if (GameUI::instance_ != 0) {
            GameUI::instance_->fn_803E6BB4(chara);
            if (!silent) {
                if (chara != 0) {
                    atn::SE::Play(sSoundNames[8], 1.0f, 0, -1);
                } else {
                    atn::SE::Play(sSoundNames[9], 1.0f, 0, -1);
                }
            }
        }
    }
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

// 0x8016DF3C
void CharaTask::fn_8016DF3C(int type) {
    if (mType != type) {
        if (mType == 0) {
            if (mCtrlMode == 1) {
                mCtrlMode = 2;
            }
            if (mPrevCtrlMode == 1) {
                mPrevCtrlMode = 2;
            }
            fn_8015495C(0, 1, 1, 1);
        } else if (type == 0) {
            if (mCtrlMode == 2) {
                mCtrlMode = 1;
            }
            if (mPrevCtrlMode == 2) {
                mPrevCtrlMode = 1;
            }
            fn_8015495C(0, 1, 1, 1);
        }
        mUnk4C = mType;
        mType = type;
    }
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
        if (mUnk648 != 0 && mUnk648->fn_80044C50(this)) {
            mUnk648->fn_80044CCC();
        }
    } else {
        if (mUnk648 != 0) {
            mUnk648->fn_80044E0C(1);
        }
        if (mUnk64C != 0) {
            mUnk64C->fn_80044E0C(1);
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

// 0x8016E5F0
void CharaTask::fn_8016E5F0(int visible) {
    if (visible) {
        mUnk54C &= ~8;
        PlayModelEfp();
    } else {
        mUnk54C |= 8;
        StopModelEfp(0);
        fn_8016E71C(visible, 1);
    }
}

// 0x8016E71C
void CharaTask::fn_8016E71C(int visible, int a) {
    if (visible) {
        if (mUnk648 != 0 && mUnk648->fn_80044C50(this)) {
            mUnk648->fn_80044CCC();
        }
    } else {
        if (mUnk648 != 0) {
            mUnk648->fn_80044E0C(a);
        }
        if (mUnk64C != 0) {
            mUnk64C->fn_80044E0C(a);
        }
        fn_8016E800(0);
        if (mUnk12A9_04) {
            mUnk12A9_04 = 0;
            BattleTask::instance_->fn_80107CA8(this, 0);
        }
    }
}

// 0x8016E800
void CharaTask::fn_8016E800(int a) {
    Unk680** p = mUnk680;
    for (unsigned int i = 0; i < 8; i++, p++) {
        if (*p != 0) {
            fn_8056639C(*p, a);
        }
    }
}

// 0x8016E864
float CharaTask::fn_8016E864() const {
    float speed = 1.0f;
    if (mStatus.fn_8013A16C(0x40)) {
        speed *= 0.3f > 1.0f - (1.0f - (float)mUnkF94 / mUnkF98) ? 0.3f : 1.0f - (1.0f - (float)mUnkF94 / mUnkF98);
    }
    if (mStatus.fn_8013A16C(0x8000)) {
        speed *= 0.5f;
    }
    speed *= mStatus.fn_8012DB04();
    if ((mStatus.mUnk14 & 0x2000) == 0x2000) {
        speed *= BattleTask::instance_->fn_8010CA34();
    }
    return speed;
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

// 0x8016EB48
void CharaTask::fn_8016EB48(int a, int b, int c) {
    SetProgramControl(0);
    if (mType == 0 && !mStatus.fn_8013A16C(0x100) && !mStatus.fn_8013A16C(0x10000)) {
        SetControlMode(1);
    } else {
        SetControlMode(2);
    }
    if (!a && GetUnk12A4_80()) {
        fn_801539E0();
    }
    if (!b && GetUnk12A7_20()) {
        SetUnk12A7_20(0);
    }
    if (!c) {
        fn_8016DA4C();
    }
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

// 0x8016F67C
bool CharaTask::fn_8016F67C() {
    atn::Vector3 hit;
    atn::Vector3 direction = fn_8014052C();
    direction *= 2.0f + mUnk620;
    atn::Vector3 start = mPosition;
    atn::Vector3 end = mPosition + direction;
    start.y += 3.0f;
    end.y += 3.0f;
    if (lbl_8087EE98->fn_8004ECC0(&hit, start, end, 0x80000000, 0, 0)) {
        start = mPosition;
        end = mPosition + direction;
        start.y += 10.0f;
        end.y += 10.0f;
        if (!lbl_8087EE98->fn_8004ECC0(&hit, start, end, 0x80000000, 0, 0)) {
            return true;
        }
    }
    return false;
}

// 0x8016F824
void CharaTask::fn_8016F824(int id, int flags) {
    GameScene* scene = GameTask::instance_ != 0 ? GameTask::instance_->GetScene() : 0;
    if (scene != 0) {
        if (id > 0) {
            mPointMove.fn_80128508(scene->fn_803C17FC(id), mPosition, flags);
            if (mPointMove.fn_801255C8()) {
                fn_801718F8();
                return;
            }
        }
        if (atn::ErrorMessage::instance_ != 0) {
            char text[256];
            sprintf(text, "error: invalid pointmove chara[%d:%s] -> movepoint[%d]\n", mUnk58, GetCharaIdName(), id);
            atn::ErrorMessage::instance_->AddError(text);
        }
    }
}

// 0x8016FDCC
void CharaTask::fn_8016FDCC(int id, int flags) {
    GameScene* scene = GameTask::instance_ != 0 ? GameTask::instance_->GetScene() : 0;
    if (scene != 0) {
        if (id > 0) {
            int no = scene->fn_803C1840(id);
            if (mUnk12A4_80 && (mUnkC38 == no || mUnkC3C == no)) {
                return;
            }
            mPointMove.fn_801286F0(no, mPosition, flags);
            if (mPointMove.fn_801255C8()) {
                fn_801718F8();
                return;
            }
        }
        if (atn::ErrorMessage::instance_ != 0) {
            char text[256];
            sprintf(text, "error: invalid pointmove chara[%d:%s] -> hidepoint[%d]\n", mUnk58, GetCharaIdName(), id);
            atn::ErrorMessage::instance_->AddError(text);
        }
    }
}

// 0x8017039C
void CharaTask::fn_8017039C(int id, int flags) {
    if (mUnk13FC != 0) {
        mUnk13FC->fn_8017039C(id, flags);
        return;
    }
    GameScene* scene = GameTask::instance_ != 0 ? GameTask::instance_->GetScene() : 0;
    if (scene != 0) {
        if (id > 0) {
            mPointMove.fn_80128818(id, mPosition, flags);
            if (mPointMove.fn_801255C8()) {
                fn_801718F8();
                return;
            }
        }
        if (atn::ErrorMessage::instance_ != 0) {
            char text[256];
            sprintf(text, "error: invalid pointmove chara[%d:%s] -> warppoint[%d]\n", mUnk58, GetCharaIdName(), id);
            atn::ErrorMessage::instance_->AddError(text);
        }
    }
}

// 0x80170A20
void CharaTask::fn_80170A20(CharaTask* target, float distance, int flags) {
    mPointMove.fn_80128930(target, mPosition, flags);
    if (distance >= 1.0f) {
        mPointMove.mUnk28 = distance;
    }
    if (mPointMove.fn_801255C8()) {
        fn_801718F8();
    }
}

// 0x80170F20
void CharaTask::fn_80170F20(const atn::Vector3& target, int flags, float a, float distance) {
    mPointMove.fn_80128A30(target, mPosition, flags, a);
    if (distance >= 1.0f) {
        mPointMove.mUnk28 = distance;
    }
    if (mPointMove.fn_801255C8()) {
        fn_801718F8();
    }
}

// 0x80171420
void CharaTask::fn_80171420(CharaTask* target, int flags, float distance) {
    mPointMove.fn_80128B20(target, mPosition, flags, distance);
    if (mPointMove.fn_801255C8()) {
        fn_801718F8();
    }
}

// 0x801718F8
void CharaTask::fn_801718F8() {
    fn_8015495C(0, 1, 1, 1);
    mAIData.fn_8011C044(0);
    lbl_8087EE68->fn_80017064(this);
    SetControlMode(7);
    if (mUnk1208 != 0) {
        fn_801750FC();
    }
}

// 0x80171DB0
void CharaTask::fn_80171DB0() {
    if (mPointMove.mUnk2C == 0 && mPointMove.fn_80127EF4()) {
        fn_8015495C(0, 0, 1, 1);
        mAIData.fn_8011C044(0);
        lbl_8087EE68->fn_80017064(this);
        GameScene* scene = GameTask::instance_ != 0 ? GameTask::instance_->GetScene() : 0;
        if (scene != 0) {
            scene->mEventScript->fn_803AB37C(this);
        }
    }
}

// 0x80171F3C
int CharaTask::fn_80171F3C(const atn::Vector3& position, const atn::Vector3& direction) {
    if (GameTask::instance_ == 0) {
        return 0;
    }
    if (IsUnkI()) {
        return 0;
    }
    if (IsUnkF()) {
        if (mUnkC54 == 0) {
            return 0;
        }
        if ((mColliCapsule.GetFlags() & 1) != 1) {
            return 0;
        }
        if (!mAIData.mUnkE0_8000 && mUnk80 % 4 == lbl_8087EE68->GetUnk90()) {
            return 0;
        }
    }
    if (IsPlayer()) {
        if (direction.GetSquareLength() < 0.002f) {
            return 0;
        }
    } else if (IsUnkG()) {
        if (direction.GetSquareLength() < 0.02f) {
            return 0;
        }
    } else {
        if (direction.GetSquareLength() < 0.1f) {
            return 0;
        }
    }
    return GameTask::instance_->fn_8036DBC0(position, direction, this);
}

// 0x801720AC
bool CharaTask::fn_801720AC(const atn::Vector3& position, const atn::Vector3& direction) {
    if (mType != 0) {
        return false;
    }
    if (mCtrlMode == 6 || mCtrlMode == 8) {
        return false;
    }
    if (!(mUnk12A7_20 || mUnk12A7_10)) {
        return false;
    }
    if (mUnk1208 != 0 || mUnk139C != 0) {
        return false;
    }
    atn::Vector3 forward(direction.x, 0.0f, direction.z);
    if (forward.GetSquareLength() < 0.1f) {
        return false;
    }
    forward.fn_800F7FF0();
    atn::Vector3 start = position;
    atn::Vector3 end = position;
    start.y += 10.0f;
    end.y += 10.0f;
    end += forward * (3.0f + mUnk620);
    atn::ColliEntry entry;
    if (!lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000000, 0, 0)) {
        start = position;
        end = position;
        start.y += 5.0f;
        end.y += 5.0f;
        end += forward * (3.0f + mUnk620);
        if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000000, 0, 0) &&
            GameTask::instance_->GetScene()->fn_803CC198(position, forward, this)) {
            SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlGuardMountle(this, forward));
            return true;
        }
    }
    return fn_801725EC(position, direction, 0);
}

// 0x801725EC
bool CharaTask::fn_801725EC(const atn::Vector3& position, const atn::Vector3& direction, CharaTask** result) {
    atn::Vector3 forward(direction.x, 0.0f, direction.z);
    float length = forward.fn_8000D3A4();
    if (length < 0.1f) {
        return false;
    }
    forward.fn_800F7FF0();
    if (mType != 0 && forward.fn_801A03E8(fn_8014052C()) < 0.2f) {
        return false;
    }
    if (mModel.GetMotion(65) == 0) {
        return false;
    }
    if (mUnk12A7_08) {
        return false;
    }
    if (lbl_8087F610 != 0) {
        return false;
    }
    atn::Vector3 start = position;
    atn::Vector3 end = position;
    start.y += 5.0f;
    end.y += 5.0f;
    end += forward * (3.0f + mUnk620);
    atn::ColliEntry entry;
    if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0, &mColliCapsule, 0) && entry.mOwner != 0 &&
        (entry.mOwner->GetFlags() & 2) == 2) {
        CharaTask* chara = static_cast<CharaTask*>(entry.mOwner->GetOwner());
        if (!chara->fn_8016F368(mType)) {
            return false;
        }
        if (chara->mCtrlMode == 1) {
            if (!chara->mUnk12A7_40) {
                return false;
            }
        } else if (chara->mCtrlMode == 7) {
            if (chara->GetType() == 0) {
                return false;
            }
        } else if (chara->mCtrlMode != 2) {
            return false;
        }
        if (chara->mUnk12A4_80 || chara->GetUnk12A7_08()) {
            return false;
        }
        if (chara->mModel.GetMotion(mUnk484[4]) == 0) {
            return false;
        }
        atn::Vector3 move(chara->mUnk574.x, 0.0f, chara->mUnk574.y);
        if (move.fn_8000D3A4() > 0.5f * length && forward.fn_801A03E8(move.GetNormalize()) > 0.7f) {
            return false;
        }
        if (fabsf(chara->mPosition.y - mPosition.y) > 6.0f) {
            return false;
        }
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlGuardMountle(this, forward));
        chara->SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlStool(chara));
        if (result != 0) {
            *result = chara;
        }
        return true;
    }
    return false;
}

// 0x80172EFC
bool CharaTask::fn_80172EFC(const atn::Vector3& position, const atn::Vector3& direction) {
    if (fn_8017380C(position, direction)) {
        mUnk13AC = 0;
        return true;
    }
    bool enable = true;
    if (mType != 0) {
        enable = false;
    }
    if (enable && (mCtrlMode == 6 || mCtrlMode == 8)) {
        enable = false;
    }
    if (enable && !mStatus.fn_801346C8(16, 0) && !(lbl_8087F610 != 0 && mStatus.fn_80134208())) {
        enable = false;
    }
    if (enable && (!fn_8016DCD4() || mUnk1208 != 0 || mUnk139C != 0)) {
        enable = false;
    }
    if (enable && (GameTask::instance_ == 0 || !GameTask::instance_->fn_80375184())) {
        enable = false;
    }
    atn::Vector3 forward(direction.x, 0.0f, direction.z);
    if (enable) {
        if (mUnk570 < 1.2f * atn::RenderConfig::instance_->GetFrameStep()) {
            enable = false;
        } else {
            forward.fn_800F7FF0();
            if (forward.fn_801A03E8(fn_8014052C()) < 0.8660254f) {
                enable = false;
            }
        }
    }
    int limit = 12;
    if (GameTask::instance_ != 0) {
        int flag = GameTask::instance_->GetGlobalFlag(0x120);
        if (flag == 1) {
            limit = 4;
        } else if (flag == 2) {
            limit = 24;
        }
    }
    if (!enable) {
        mUnk13AC = 0;
        return false;
    }
    atn::Vector3 start = position;
    atn::Vector3 end = position;
    start.y += 10.0f;
    end.y += 10.0f;
    end += forward * (5.0f + (3.0f + mUnk620));
    atn::ColliEntry entry;
    unsigned int mask = 0x80000020;
    if (lbl_8087EE98->fn_8004ED34(&entry, start, end, mask, 0, 0)) {
        mUnk13AC++;
        if (mUnk13AC > limit && GameTask::instance_->GetScene()->fn_803CC3BC(position, forward, this) &&
            entry.mUnk28.fn_801A03E8(-forward) > 0.8660254f) {
            atn::Vector3 wallPosition = entry.mUnk04;
            atn::Vector3 normal = entry.mUnk28;
            bool corner = false;
            for (int i = 0; i < 2; i++) {
                atn::Vector3 side = forward.fn_8013C394(atn::Vector3(0.0f, 1.0f, 0.0f));
                side.fn_80011410(atn::RotMatrix(forward, (float)M_PI * i));
                side *= 3.0f;
                start = position;
                end = position;
                start.y += 10.0f;
                end.y += 10.0f;
                end += forward * (3.0f + mUnk620);
                if (lbl_8087EE98->fn_8004ED34(&entry, start, end, mask, 0, 0) &&
                    entry.mUnk28.fn_801A03E8(normal) < 0.25881904f) {
                    corner = true;
                    break;
                }
            }
            if (!corner) {
                wallPosition.y += 8.0f;
                StartWallUp(this, wallPosition, forward);
            }
        }
        return true;
    }
    mUnk13AC = 0;
    return false;
}

// 0x8017380C
bool CharaTask::fn_8017380C(const atn::Vector3& position, const atn::Vector3& direction) {
    if (mType != 0) {
        return false;
    }
    if (mCtrlMode == 6 || mCtrlMode == 8) {
        return false;
    }
    if (mUnk1208 != 0 || mUnk139C != 0) {
        return false;
    }
    atn::Vector3 forward(direction.x, 0.0f, direction.z);
    float frameStep = atn::RenderConfig::instance_->mFrameStep;
    if (forward.GetSquareLength() < 0.9f * frameStep) {
        return false;
    }
    forward.fn_800F7FF0();
    float limit = cos(M_PI / 6.0);
    if (forward.fn_801A03E8(fn_8014052C()) < limit) {
        return false;
    }
    atn::Vector3 start = position;
    atn::Vector3 end = position;
    start.y += 5.0f;
    end.y += 5.0f;
    end += forward * (3.0f + mUnk620);
    atn::ColliEntry entry;
    if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000020, 0, 0) &&
        ((entry.mUnk3C & 0x400) == 0x400 || Config::instance_->mPlayer.mWallMountleTest != 0)) {
        if (entry.mUnk28.fn_801A03E8(-forward) > limit) {
            if (GetPosition().y >= 90.0f) {
                fn_801591E8(forward);
            } else {
                SetProgramControl(new (MEMORY_TAG_1, "", "", 0)
                                      chr::ControlWallMountle(this, -entry.mUnk28, entry.mUnk04, 0));
            }
        }
        return true;
    }
    return false;
}

// 0x80174104
bool CharaTask::fn_80174104(const atn::Vector3& position, const atn::Vector3& direction) {
    if (mType != 0) {
        return false;
    }
    if (ChaseManager::sInstance != 0 && ChaseManager::sInstance->GetState() != 0) {
        return false;
    }
    if (mCtrlMode == 6 || mCtrlMode == 8) {
        return false;
    }
    if (GameTask::instance_ != 0 &&
        (GameTask::instance_->GetGlobalFlag(0x1F) > 0 || GameTask::instance_->GetGlobalFlag(0xD2) > 0)) {
        return false;
    }
    atn::Vector3 forward(direction.x, 0.0f, direction.z);
    if (forward.GetSquareLength() < 0.01f) {
        forward = fn_8014052C();
        return false;
    }
    forward.fn_800F7FF0();
    atn::Vector3 start = position;
    atn::Vector3 end = position;
    start.y += 5.0f;
    end.y += 5.0f;
    end += forward * (1.154f * mUnk620);
    atn::ColliEntry entry;
    if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000000, 0, 0) && (entry.mUnk3C & 4) != 4) {
        if ((entry.mUnk3C & 0x10) == 0x10) {
            return false;
        }
        if (entry.mUnk28.fn_801A03E8(-forward) > (float)cos(M_PI / 9.0) && (entry.mUnk3C & 0x800) == 0x800) {
            atn::ColliEntry sideEntry;
            atn::Vector3 side = forward.fn_8013C394(atn::Vector3(0.0f, 1.0f, 0.0f)) * 3.0f;
            entry.mUnk3C = 0;
            if (lbl_8087EE98->fn_8004ED34(&sideEntry, start + side, end + side, 0x80000000, 0, 0) &&
                (sideEntry.mUnk3C & 0x800) == 0x800) {
                entry.mUnk3C = 0;
                if (lbl_8087EE98->fn_8004ED34(&sideEntry, start - side, end - side, 0x80000000, 0, 0) &&
                    (sideEntry.mUnk3C & 0x800) == 0x800) {
                    atn::Vector3 seat = entry.mUnk04 + entry.mUnk28 * 3.0f;
                    atn::Vector3 rotation = atn::fn_80011034(entry.mUnk28);
                    SetProgramControl(new (MEMORY_TAG_1, "", "", 0)
                                          chr::ControlSitting(this, position, seat, rotation));
                    return true;
                }
            }
        }
    }
    return false;
}

// 0x801749EC
bool CharaTask::fn_801749EC(const atn::Vector3& position, const atn::Vector3& direction) {
    if (mType != 0) {
        return false;
    }
    if (mCtrlMode == 6 || mCtrlMode == 8) {
        return false;
    }
    if (mUnk1208 != 0 || mUnk139C != 0) {
        return false;
    }
    if (direction.fn_8000D3A4() < 0.1f) {
        return false;
    }
    atn::Vector3 start = position;
    start += direction;
    start.y += 3.0f;
    atn::Vector3 end = start;
    end.y -= 5.0f;
    if (!lbl_8087EE98->fn_8004ED34(0, start, end, 0x80000000, 0, 0)) {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlJump(this, position, direction.GetNormalize()));
        return true;
    }
    return false;
}

// 0x80174E04
void CharaTask::fn_80174E04(gmk::Cannonball* ball) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCannonLift(this, ball));
}

// 0x801750FC
void CharaTask::fn_801750FC() {
    if (mUnk1208 != 0) {
        gmk::ScriptParam param;
        param.mState = 3;
        param.mUnk10 = this;
        mUnk1208->ScriptTrigger(&param);
        mUnk1208->SetUnk520(0xFF);
        mUnk1208 = 0;
    }
}

// 0x8017518C
void CharaTask::fn_8017518C() {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlCannonThrow(this, mUnkF6C, mUnkF78));
}

// 0x8017547C
void CharaTask::fn_8017547C(CharaTask* chara) {
    if (chara != 0 && chara->IsUnkI()) {
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlDraggingStart(this, chara));
        chara->SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlDraggedStart(chara, this));
    }
}

// 0x80175A38
void CharaTask::fn_80175A38() {
    CharaTask* chara = mUnkF54;
    chara->mModel.mUnk34C = 1;
    chara->mModel.mMotionSets[0].mUnk20 = 1.0f;
    chara->mModel.SetMotion(0, 0x2E, 0.0f, 0, 0, 0.1f, 1);
    chara->mModel.SetMotionSpeed(0, 1.0f);
    chara->mModel.SetMotionFrame(0, chara->mModel.GetMotionEndFrame(0));
    chara->mControl.reset();
    chara->mUnkF50 = 0;
    mUnkF54 = 0;
}

// 0x80175AEC
bool CharaTask::fn_80175AEC() const {
    if (mCtrlMode == 6 && mUnk560 >= 0x74 && mUnk560 <= 0x77) {
        return true;
    }
    return false;
}

// 0x80175B18
void CharaTask::fn_80175B18(float distance) {
    if (!mUnk12A4_01) {
        return;
    }
    if (mCtrlMode == 8) {
        return;
    }
    if (mCtrlMode == 6) {
        if (mUnk560 != 0x2F) {
            mSightControl.fn_80129A48(0.3f);
        }
        return;
    }
    if (mUnk12BC >= 0) {
        mUnk580 *= 0.5f;
        mUnk584 *= 0.5f;
        mSightControl.fn_80129A48(0.3f);
        return;
    }
    if (IsUnkF() && mUnkC54 == 0 && (mUnk137C & 4) != 4) {
        return;
    }
    CharaTask* target = mUnkFC4 != 0 ? mUnkFC4 : mUnkFC0;
    if (GetType() == 0 && target != 0 && target->GetModel()->GetNodeMatrix("neck") != 0) {
        mSightControl.fn_80129978(&target->mModel, "neck", lbl_807C7030, 0.3f);
        return;
    }
    if (mUnk139C != 0) {
        if (mUnk12A4_80) {
            float angle = (float)M_PI * (mUnk12A4_20 ? -0.1f : 0.1f);
            if (mUnk12A4_40) {
                mSightControl.fn_80129954(atn::Vector3(0.0f, 2.0f * angle, 0.0f), 0.3f);
            } else {
                mSightControl.fn_80129954(atn::Vector3((float)M_PI * 0.07f, 3.0f * angle, 0.0f), 0.3f);
            }
        } else {
            mSightControl.fn_80129A48(0.3f);
        }
        return;
    }
    if (mUnk12A7_40) {
        mSightControl.fn_80129A48(0.3f);
        return;
    }
    if (GameTask::instance_ == 0 || GameTask::instance_->GetScene() == 0) {
        return;
    }
    if (GetType() == 0 && GameTask::instance_->GetCamera().mMode == 9) {
        mUnk580 = (float)M_PI / 3.0f;
        mUnk584 = 0.0f;
        mSightControl.fn_80129A48(1.0f);
        return;
    }
    if (distance > atn::RenderConfig::instance_->mUnk21C * atn::RenderConfig::instance_->mUnk21C) {
        mSightControl.fn_80129A48(0.3f);
        return;
    }
    if (ChaseManager::sInstance != 0 && ChaseManager::sInstance->GetState() != 0 && IsUnkF()) {
        CharaTask* nearest = PlayerManager::instance_->GetHead();
        float nearestDistance = (nearest->mPosition - mPosition).GetSquareLength();
        for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
            float enemyDistance = (enemy->mPosition - mPosition).GetSquareLength();
            if (nearestDistance > enemyDistance) {
                nearestDistance = enemyDistance;
                nearest = enemy;
            }
        }
        if (nearestDistance < 900.0f) {
            mSightControl.fn_80129978(&nearest->mModel, "neck", lbl_807C7030, 0.3f);
            return;
        }
    }
    GameScene* scene = GameTask::instance_->GetScene();
    int priority = 0;
    for (unsigned int i = 0; i < scene->mUnkFC.size(); i++) {
        const gs::AttentionPoint& point = scene->mUnkFC[i];
        int enable = point.mEnable;
        int pointPriority = point.mPriority;
        atn::Vector3 position = point.mPosition;
        if (point.mLinkId > 0) {
            const gs::AttentionPoint* link = scene->FindUnkFC(point.mLinkId);
            if (link != 0) {
                enable = enable && link->mEnable;
                pointPriority = link->mPriority;
                position = link->mPosition;
            }
        }
        if (enable && pointPriority > priority) {
            atn::Vector3 direction = point.mPosition - mPosition;
            if (direction.fn_8000D3A4() - point.mRadius < 10.0f) {
                mSightControl.fn_80129930(position, 0.3f);
                priority = pointPriority;
            }
        }
    }
    if (GetType() == 0) {
        GimmickCommon* gimmick = GimmickManager::instance_ != 0 ? GimmickManager::instance_->GetHead() : 0;
        float nearestDistance = 10000.0f;
        for (; gimmick != 0; gimmick = gimmick->mNext) {
            if (!gimmick->IsFreezeTask() && gimmick->mVisible && gimmick->mId == 34100 &&
                static_cast<gmk::WaitObject*>(gimmick)->fn_80176070() &&
                !((mPosition - gimmick->mPosition).GetSquareLength() > nearestDistance)) {
                mSightControl.fn_80129930(gimmick->mPosition, 0.3f);
                priority = 999999;
            }
        }
    }
    if (priority == 0 && IsUnkF()) {
        CharaTask* player = PlayerManager::instance_->GetHead();
        atn::Vector3 direction = player->mPosition - mPosition;
        float playerDistance = direction.GetSquareLength();
        if (playerDistance < 4900.0f && playerDistance > 0.1f) {
            direction.fn_800F7FF0();
            if (direction.fn_801A03E8(fn_8014052C()) > -0.5f) {
                int kind = GameTask::instance_->fn_803761DC();
                if (IsPlayerType(db::GetPlayerTypeFromCharaId(mCharaId))) {
                    kind = 2;
                }
                if (kind != 1) {
                    if (kind >= 2) {
                        mSightControl.fn_80129978(&player->mModel, "neck", lbl_807C7030, 0.3f);
                        priority = 1;
                    } else {
                        atn::Vector3 head = GetNodeMatrix(mModel, mUnk520)->GetTranslation();
                        atn::Vector3 playerHead = GetNodeMatrix(player->mModel, player->mUnk520)->GetTranslation();
                        atn::Vector3 side = head - playerHead;
                        side.y = 0.0f;
                        side.fn_800F7FF0();
                        atn::Vector3 position = head + side * 2.0f;
                        position.y -= 1.0f;
                        mSightControl.fn_80129930(position, 0.3f);
                        priority = 1;
                    }
                }
            }
        }
    }
    if (priority == 0) {
        mSightControl.fn_80129A48(0.3f);
    }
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

// 0x80176428
bool CharaTask::fn_80176428(int index) const {
    if (!(0 <= index && index < 4)) {
        int count = 0;
        for (int i = 0; i < 4; i++) {
            if (mUnk120C[i] != 0) {
                count++;
            }
        }
        return count > 0;
    }
    const db::Skill* skill = db::GetSkill(mStatus.mUnk2CC[index].mUnk00);
    for (int i = 0; i < 4; i++) {
        if (mUnk120C[i] != 0 && mUnk120C[i]->mSkill == skill) {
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

// 0x801765D8
void CharaTask::fn_801765D8() {
    FreezeTask();
    mColliCapsule.ClearFlags(1);
    SetEnableExtraColli(0);
    StopModelEfp(0);
    if (mUnk648 != 0) {
        mUnk648->fn_80044E0C(0);
    }
    if (mUnk64C != 0) {
        mUnk64C->fn_80044E0C(0);
    }
    if (mControl && mCtrlMode == 6 && mUnk560 == 0x1D) {
        SetProgramControl(0);
    }
    fn_8016DA4C();
    atn::EffectManager::instance_->GroupClear(&mUnkF20, 0, 0);
    mUnk12A8_10 = 0;
    ClearConditionEffect();
    fn_80178A6C();
    if (mAIData.mTarget != 0 && mAIData.mTarget->fn_8016F4D8(this)) {
        mAIData.mTarget->fn_8016F5EC(this);
    }
    mMotionCommand.fn_80121E14(0);
    if (GameTask::instance_ != 0) {
        GameScene* scene = GameTask::instance_->GetScene();
        if (scene != 0 && scene->IsQueriedTask()) {
            scene->fn_803CC718(this, 0);
        }
    }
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

// 0x80176B68
void CharaTask::PlayModelEfp() {
    bool play = mUnk121C && !mUnk12A5_04;
    if (mType == 0 && GameTask::instance_ != 0 && db::GetPlayerTypeFromCharaId(mCharaId) == 0) {
        play = play && GameTask::instance_->fn_80376150();
    }
    if (mCharaId == 700023) {
        play = play && mUnk12A7_20;
    }
    if (play) {
        fn_80232B7C(mUnk121C.get(), 0);
        atn::EffectManager::instance_->mUnkB8 = 2;
        atn::EffectManager::instance_->PlayEfp(*mUnk121C, &mModel, 1.0f);
        atn::EffectManager::instance_->mUnkB8 = 0;
        mUnk12A5_04 = 1;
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

// 0x80176E30
void CharaTask::fn_80176E30() {
    if (mUnk12A0 > 0) {
        mUnk12A0--;
        return;
    }
    BattleTask::HateStruct* hate = BattleTask::instance_ != 0 ? BattleTask::instance_->mHate : 0;
    if (hate == 0) {
        return;
    }
    mSurroundCharas.clear();
    for (int i = 0; i < BattleTask::CHARA_MAX; i++) {
        if (mSurroundCharas.full()) {
            break;
        }
        CharaTask* chara = hate[i].mChara;
        if (chara == 0 || !chara->IsUnkD() || chara == this) {
            continue;
        }
        bool attack = false;
        if (chara->mType == 0) {
            if (chara->mUnkFC0 == this) {
                attack = true;
            } else {
                atn::Vector3 direction = mPosition - chara->mPosition;
                SafeNormalize(direction);
                if (direction.fn_801A03E8(chara->fn_8014052C()) < -0.5f) {
                    attack = true;
                }
            }
        } else {
            if (chara->mAIData.mUnkE2 != 4 && chara->mAIData.mUnkE2 != 5) {
                continue;
            }
            if (chara->mAIData.mTarget == this) {
                attack = true;
            }
        }
        if (attack) {
            atn::Vector3 direction = chara->mPosition - mPosition;
            SafeNormalize(direction);
            float angle = atn::NormalizeAngle(atn::fn_80011034(direction).y - mRotation.y);
            mSurroundCharas.push_back(SurroundChara(angle, chara));
        }
    }
    std::sort(mSurroundCharas.begin(), mSurroundCharas.end(), CompareSurroundChara);
    if (mSurroundCharas.size() <= 1) {
        mUnk12A6_04 = 0;
        return;
    }
    float rangeScale = 1.0f;
    float angleScale = 1.0f;
    if (mUnk12A6_04) {
        rangeScale = 1.75f;
        angleScale = 1.75f;
    }
    if (mCharaId == 100801 && GameTask::instance_ != 0 && GameTask::instance_->GetCurrentMap() != 0 &&
        GameTask::instance_->GetCurrentMap()->mType == 2 && GameTask::instance_->GetCurrentMap()->mId == 13) {
        rangeScale *= 2.0f;
        angleScale *= 1.5f;
    }
    SurroundChara* it = mSurroundCharas.begin();
    bool last = false;
    unsigned int count = 0;
    while (!last) {
        float angle = it->mUnk00;
        CharaTask* chara = it->mChara;
        it++;
        if (it == mSurroundCharas.end()) {
            it = mSurroundCharas.begin();
            angle -= 2.0f * (float)M_PI;
            last = true;
        }
        float nextAngle = it->mUnk00;
        CharaTask* next = it->mChara;
        atn::Vector3 direction = chara->mPosition - mPosition;
        atn::Vector3 nextDirection = next->mPosition - mPosition;
        float distance = direction.GetSquareLength();
        float nextDistance = nextDirection.GetSquareLength();
        float range = rangeScale * (1.2f * chara->mUnk64->mUnk30);
        float width = angleScale * chara->vfunc38();
        if (chara->mType != 2) {
            range *= 1.75f;
            width *= 1.2f;
        }
        float nextRange = rangeScale * (1.2f * next->mUnk64->mUnk30);
        float nextWidth = angleScale * next->vfunc38();
        if (chara->mType != 2) {
            nextRange *= 1.75f;
            nextWidth *= 1.2f;
        }
        if (distance > range * range || nextDistance > nextRange * nextRange) {
            continue;
        }
        if (distance > 0.0f) {
            direction.fn_800F7FF0();
        }
        if (nextDistance > 0.0f) {
            nextDirection.fn_800F7FF0();
        }
        if (nextAngle - angle <= 0.5f * (width + nextWidth)) {
            count++;
        }
    }
    if (count >= mSurroundCharas.size()) {
        if (!mUnk12A6_04) {
            mUnk12A6_04 = 1;
            if (mType == 0 && GameTask::instance_ != 0 && GameTask::instance_->fn_80375184()) {
                BattleTask::instance_->fn_801092C8(5, this, 0, 0);
            }
            mUnk12A0 = mType == 2 ? 60 : 30;
        }
    } else {
        mUnk12A6_04 = 0;
    }
}

// 0x80178018
atn::Vector3 CharaTask::fn_80178018() {
    atn::Vector3 rotation;
    if (Config::instance_->mUnk48C.fn_801248DC(&rotation) < 0.4f) {
        rotation = mRotation;
    }
    return rotation;
}

// 0x80178078
float CharaTask::fn_80178078() {
    return Config::instance_->mUnk48C.fn_801248DC(0);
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

// 0x801784BC
int CharaTask::fn_801784BC(const SkillEffect* effect, int a) {
    int result = 0;
    const db::SkillBase* skill = effect->GetSkill();
    const db::Skill* next = skill->mUnk6C > 0 ? db::GetSkill(skill->mUnk6C) : 0;
    if (skill != 0) {
        int time = next != 0 ? 2 : skill->mUnk5C;
        unsigned int flags = fn_80179730(static_cast<const db::Skill*>(skill), a);
        if ((flags & 2) == 2 || (flags & 8) == 8 || (flags & 0x100) == 0x100) {
            time = 2;
        }
        if ((flags & 0x20) == 0x20 || (flags & 0x40) == 0x40 || (flags & 0x200) == 0x200 || (flags & 0x400) == 0x400) {
            time = 60;
        }
        result = fn_80178668(static_cast<const db::Skill*>(skill), 0, time, effect->mOwner, a);
    }
    if (next != 0) {
        int time = next->mUnk5C;
        unsigned int flags = fn_80179730(next, a);
        if ((flags & 2) == 2 || (flags & 8) == 8 || (flags & 0x100) == 0x100) {
            time = 2;
        }
        if ((flags & 0x20) == 0x20 || (flags & 0x40) == 0x40 || (flags & 0x200) == 0x200 || (flags & 0x400) == 0x400) {
            time = 60;
        }
        result |= fn_80178668(next, skill, time, effect->mOwner, a);
    }
    return result;
}

// 0x80178668
bool CharaTask::fn_80178668(const db::Skill* skill, const db::SkillBase* a, int b, const CharaTask* chara, int c) {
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

// 0x80178BFC
void CharaTask::fn_80178BFC() {
    if (!mStatus.fn_8013A16C(0x20) && !IsUnkJ() && SkillEffectManager::instance_ != 0) {
        SkillEffectManager::instance_->fn_8059C088(this);
    }
    int keep = 0;
    if (mUnk674 != 0 || mUnk1208 != 0) {
        for (BufferedSkill* skill = mBufferedSkills.begin(); skill != mBufferedSkills.end();) {
            if ((skill->mUnk0C & 0x20) == 0x20 || (skill->mUnk0C & 0x40) == 0x40 || (skill->mUnk0C & 0x200) == 0x200 ||
                (skill->mUnk0C & 0x400) == 0x400) {
                mBufferedSkills.erase(skill);
                keep = 1;
            } else {
                skill++;
            }
        }
    }
    int elements = 0;
    unsigned int groups = 0;
    bool a = false;
    bool b = false;
    for (BufferedSkill* skill = mBufferedSkills.begin(); skill != mBufferedSkills.end(); skill++) {
        groups |= skill->mUnk0C;
        if (skill->mSkill->mUnk6C == 2 || skill->mSkill->mUnk6C == 5) {
            b = true;
        }
        if ((skill->mSkill->mUnkAC & 0x2000) == 0x2000) {
            a = true;
        }
    }
    if (SkillEffectManager::instance_ != 0 && !SkillEffectManager::instance_->IsDeletedTask() &&
        !SkillEffectManager::instance_->IsFreezeTask() && !a) {
        mStatus.mUnk2F4 = 0.0f;
    }
    if ((mStatus.mUnkE8.mUnk9C & 0x800) == 0x800) {
        b = true;
    }
    for (BufferedSkill* skill = mBufferedSkills.begin(); skill != mBufferedSkills.end(); skill++) {
        if (!skill->mUnk0E && skill->mUnk04 == 0 && !((b || mCtrlMode == 5) && (skill->mUnk0C & 2) == 2) &&
            !((skill->mUnk0C & 0x100) == 0x100 && (skill->mChara == 0 || skill->mChara == this))) {
            mStatus.fn_8012E244(skill->mSkill);
            if (skill->mSkill->mType != 1 && skill->mSkill->mType != 4) {
                elements |= skill->mSkill->mUnk90;
            }
        }
        if ((skill->mUnk0C & 0x100) == 0x100 && skill->mChara == this) {
            groups |= 0x80;
            groups &= ~0x100;
        }
    }
    if (IsVisible() && !mUnk12AB_02) {
        if ((mUnk1374 & 1) != 1 && (groups & 1) == 1) {
            SkillEffectManager::instance_->fn_8059C804(this);
        }
        if ((mUnk1374 & 4) != 4 && (groups & 4) == 4) {
            SkillEffectManager::instance_->fn_8059C9A0(this);
        }
        if ((mUnk1374 & 2) != 2 && (groups & 2) == 2) {
            SkillEffectManager::instance_->fn_8059C8EC(this);
        }
        if ((mUnk1374 & 8) != 8 && (groups & 8) == 8 && (mType != 2 || IsMode0Or1())) {
            SkillEffectManager::instance_->fn_8059CA88(this);
        }
        if ((mUnk1374 & 0x100) != 0x100 && (groups & 0x100) == 0x100) {
            SkillEffectManager::instance_->fn_8059CBF8(this);
        }
        if ((mUnk1374 & 0x10) != 0x10 && (groups & 0x10) == 0x10) {
            SkillEffectManager::instance_->fn_8059CB40(this);
        }
        if ((mUnk1374 & 0x20) != 0x20 && (groups & 0x20) == 0x20) {
            SkillEffectManager::instance_->fn_8059CF74(this);
        }
        if ((mUnk1374 & 0x40) != 0x40 && (groups & 0x40) == 0x40) {
            SkillEffectManager::instance_->fn_8059CFC8(this);
        }
        if ((mUnk1374 & 0x200) != 0x200 && (groups & 0x200) == 0x200) {
            SkillEffectManager::instance_->fn_8059D01C(this);
        }
        if ((mUnk1374 & 0x400) != 0x400 && (groups & 0x400) == 0x400) {
            SkillEffectManager::instance_->fn_8059D070(this);
        }
        if ((mUnk1374 & 0x800) != 0x800 && (groups & 0x800) == 0x800) {
            SkillEffectManager::instance_->fn_8059D0C4(this);
        }
    }
    if ((mUnk1374 & 1) == 1 && (groups & 1) != 1) {
        SkillEffectManager::instance_->fn_8059C8DC(this);
    }
    if ((mUnk1374 & 4) == 4 && (groups & 4) != 4) {
        SkillEffectManager::instance_->fn_8059CA78(this);
    }
    if ((mUnk1374 & 2) == 2 && (groups & 2) != 2) {
        SkillEffectManager::instance_->fn_8059C990(this);
    }
    if ((mUnk1374 & 8) == 8 && (groups & 8) != 8) {
        SkillEffectManager::instance_->fn_8059CB30(this);
    }
    if ((mUnk1374 & 0x100) == 0x100 && (groups & 0x100) != 0x100) {
        SkillEffectManager::instance_->fn_8059CCA0(this);
    }
    if ((mUnk1374 & 0x10) == 0x10 && (groups & 0x10) != 0x10) {
        SkillEffectManager::instance_->fn_8059CBE8(this);
    }
    if ((mUnk1374 & 0x20) == 0x20 && (groups & 0x20) != 0x20) {
        SkillEffectManager::instance_->fn_8059CFB4(this, keep);
    }
    if ((mUnk1374 & 0x40) == 0x40 && (groups & 0x40) != 0x40) {
        SkillEffectManager::instance_->fn_8059D008(this, keep);
    }
    if ((mUnk1374 & 0x200) == 0x200 && (groups & 0x200) != 0x200) {
        SkillEffectManager::instance_->fn_8059D05C(this, keep);
    }
    if ((mUnk1374 & 0x400) == 0x400 && (groups & 0x400) != 0x400) {
        SkillEffectManager::instance_->fn_8059D0B0(this, keep);
    }
    if ((mUnk1374 & 0x800) == 0x800 && (groups & 0x800) != 0x800) {
        SkillEffectManager::instance_->fn_8059D16C(this);
    }
    mUnk1374 = groups;
    mStatus.mUnk240 = elements;
    for (BufferedSkill* skill = mBufferedSkills.begin(); skill != mBufferedSkills.end();) {
        if (--skill->mUnk08 <= 0) {
            for (BufferedSkill* other = mBufferedSkills.begin(); other != mBufferedSkills.end(); other++) {
                if (other->mUnk04 == skill->mSkill) {
                    other->mUnk04 = 0;
                }
            }
            mBufferedSkills.erase(skill);
        } else {
            skill++;
        }
    }
    if (mType == 0) {
        bool enemySkill = false;
        bool friendSkill = false;
        for (BufferedSkill* skill = mBufferedSkills.begin(); skill != mBufferedSkills.end(); skill++) {
            if (fn_8021A960(skill->mSkill) && skill->mSkill->mUnk98[2] < 0 && skill->mChara != 0 &&
                !skill->mChara->fn_8016F3D0(this, 1)) {
                enemySkill = true;
            }
            if (fn_8021A984(skill->mSkill) && skill->mChara != 0 && skill->mChara->fn_8016F3D0(this, 1)) {
                friendSkill = true;
            }
        }
        if (enemySkill && !friendSkill) {
            mUnk1410 = 1.0f;
            if (mUnk1414.GetCore() == 0) {
                mUnk1414 = atn::SE::Play(sSoundNames[6], 1.0f, 0, -1);
            } else {
                mUnk1414.SetVolume(1.0f, 10);
            }
        } else {
            mUnk1410 = MIN(MAX(mUnk1410 - 1.0f / 30.0f, 0.0f), 1.0f);
            if (mUnk1410 > 0.0f) {
                mUnk1414.SetVolume(mUnk1410, 10);
            } else if (mUnk1414.GetCore() != 0) {
                mUnk1414.Stop(0, 0);
            }
        }
    }
}

// 0x80179730
int CharaTask::fn_80179730(const db::Skill* skill, int a) {
    unsigned int result = 0;
    if (fn_8021A8D0(skill)) {
        for (int i = 0; i < 4; i++) {
            if (skill->mUnk98[i] != 0) {
                result |= 1;
                break;
            }
        }
    }
    if (fn_8021A918(skill)) {
        if ((skill->mUnkAC & 0x2000) == 0x2000) {
            result |= 0x10;
        } else if (fn_8021A9A8(skill)) {
            for (int i = 0; i < 4; i++) {
                if (skill->mUnk98[i] != 0) {
                    result |= 4;
                    break;
                }
            }
        }
    }
    if (a != 0) {
        if (skill->mUnk74[0] > 0.0f) {
            result |= 0x20;
        }
        if (skill->mUnk74[1] > 0.0f) {
            result |= 0x40;
        }
        if (skill->mUnk74[4] > 0.0f) {
            result |= 0x200;
        }
        if (skill->mUnk74[3] > 0.0f) {
            result |= 0x400;
        }
        if ((skill->mUnkAC & 0x40000000) == 0x40000000) {
            result |= 0x1000;
        }
    } else if (fn_8021A960(skill)) {
        result |= 2;
    }
    if (skill->mUnk98[0] != 0) {
        if ((float)skill->mUnk98[0] > 0.0f) {
            result |= 8;
        }
        result &= ~0x14;
    }
    if ((skill->mUnkAC & 0x100000) == 0x100000) {
        result |= 0x100;
        result &= ~0x1C;
        GameTask::instance_->fn_803750E4(233);
    }
    if ((skill->mUnkAC & 0x400000) == 0x400000 && skill->mUnk98[0] == 0) {
        result |= 0x800;
        result &= ~0x1D;
    }
    if ((result & 0x10) == 0x10 && (mType == 2 || mStatus.HasUnk2F4())) {
        result &= ~0x10;
    }
    return result;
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

// 0x80179AD0
void CharaTask::fn_80179AD0(unsigned int attributes, int visible) {
    if (visible) {
        mModel.mAttributes &= ~attributes;
        if (mUnk648 != 0) {
            mUnk648->mModel.mAttributes &= ~attributes;
            if (mUnk64C != 0) {
                mUnk64C->mModel.mAttributes &= ~attributes;
            }
        }
        Unk680** equipment = mUnk680;
        for (int i = 0; i < 8; i++, equipment++) {
            if (*equipment != 0) {
                (*equipment)->mModel.mAttributes &= ~attributes;
            }
        }
        for (unsigned int i = 0; i < mProtectors.size(); i++) {
            mProtectors[i]->mModel.mAttributes &= ~attributes;
        }
    } else {
        mModel.mAttributes |= attributes;
        if (mUnk648 != 0) {
            mUnk648->mModel.mAttributes |= attributes;
            if (mUnk64C != 0) {
                mUnk64C->mModel.mAttributes |= attributes;
            }
        }
        Unk680** equipment = mUnk680;
        for (int i = 0; i < 8; i++, equipment++) {
            if (*equipment != 0) {
                (*equipment)->mModel.mAttributes |= attributes;
            }
        }
        for (unsigned int i = 0; i < mProtectors.size(); i++) {
            mProtectors[i]->mModel.mAttributes |= attributes;
        }
    }
}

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

// 0x80179FA8
bool CharaTask::fn_80179FA8() const {
    if (GameTask::instance_ == 0 || !GameTask::instance_->fn_803761A4()) {
        return false;
    }
    if (!fn_8016DCD4()) {
        return false;
    }
    if (lbl_8087F610 == 0 && !mStatus.fn_801346C8(14, 0)) {
        return false;
    }
    return HasSword(this) && IsSwordType(this);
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

// 0x8017A33C
void CharaTask::fn_8017A33C(CharaTask* chara, int a) {
    if (chara != 0) {
        mModel.SetMotion(3, 0x1F3, 1.0f, 1, 0, 0.1f, 1);
        chara->mUnkF1C = mModel.GetNodeMatrix("spine");
        chara->mColliCapsule.ClearFlags(1);
        chara->mUnk12A6_08 = 1;
    } else if (mUnk139C != 0) {
        mModel.ClearMotion(3, 0.0f);
        if (a) {
            mUnk139C->mUnkF1C = 0;
            mUnk139C->mColliCapsule.SetFlags(1);
            mUnk139C->mUnk12A6_08 = 0;
        }
    }
    mUnk139C = chara;
}

// 0x8017A450
int CharaTask::fn_8017A450() {
    if (mControl) {
        return mControl->VFunc10();
    }
    return 0;
}

// 0x8017A504
void CharaTask::fn_8017A504() {
    mUnk54C |= 0x200000;
    if (gmk::Ocean::GetInstance() != 0) {
        const atn::Matrix3x4* matrix = GetNodeMatrix(mModel, mUnk520);
        gmk::Ocean* ocean = gmk::Ocean::GetInstance();
        float height = matrix->GetTranslation().y - mPosition.y;
        atn::Vector3 position = ocean->fn_804188A0(mPosition);
        position.y -= height;
        mUnk13B8[0].y = position.y;
        mUnk13B8[1].y = position.y;
    }
}

// 0x8017A5D8
void CharaTask::fn_8017A5D8(int enable) {
    if (mType != 2 || (mUnk54C & 4) == 4) {
        return;
    }
    if (enable && !mStatus.fn_8013A16C(0x800)) {
        mStatus.SetCondition(0x800, 0);
        if (mStatus.mUnk430 <= 0) {
            mStatus.fn_80134724(1);
        }
        if (fn_8017A9A8() && fn_8015487C() == 1) {
            ChangeArms(1, 0, 0);
        }
        if (BattleTask::instance_ != 0) {
            atn::Color color;
            if (mStatus.fn_80134270()) {
                color = ToColor(Config::instance_->mHate.mLineColorMagic);
            } else if (mStatus.fn_80134250()) {
                color = ToColor(Config::instance_->mHate.mLineColorArcher);
            } else {
                color = ToColor(Config::instance_->mHate.mLineColorSword);
            }
            BattleTask::instance_->fn_801065F4(this, &mModel, color);
        }
        if (mUnk1388 <= 0 && mUnk12A5_40 != 1) {
            mUnk1388 = 450;
            if (IsUnkE()) {
                fn_8016DA4C();
                StartDropDown(lbl_807C7030);
            }
        }
        if (mUnk138A <= 0 && mUnk12A5_40 != 1) {
            mUnk138A = 240;
        }
    } else if (!enable && mStatus.fn_8013A16C(0x800)) {
        mStatus.ClearCondition(0x800);
        mStatus.mUnk430 = 0;
        mStatus.mUnk434 = 0.0f;
        mStatus.mUnk438 = 0.0f;
        if (fn_8017A9A8() && fn_8015487C() == 1) {
            ChangeArms(0, 0, 0);
        }
    }
}

// 0x8017A9A8
bool CharaTask::fn_8017A9A8() const {
    const Config* config = Config::instance_;
    int kind = fn_8015487C();
    if (mUnk68[2] != 0 && sAiParamIds[kind] > 0) {
        bool change = false;
        switch (kind) {
            case 0:
                if ((mUnk137C & 0x200) != 0x200) {
                    change = true;
                }
                break;
            case 1:
                if (config->mAttractHate.mEnemyAIChange >= 1 && (mUnk137C & 0x200) != 0x200) {
                    change = true;
                }
                break;
            case 2:
            case 5:
                if (config->mAttractHate.mEnemyAIChange >= 2) {
                    if ((mUnk137C & 0x200) != 0x200) {
                        if (!(0 < mUnk1388 && mUnk1388 <= 300)) {
                            change = true;
                        }
                    } else if (mUnk1388 >= 445) {
                        change = true;
                    }
                    const db::Skill* skill =
                        mStatus.mUnk2CC[0].mUnk00 > 0 ? db::GetSkill(mStatus.mUnk2CC[0].mUnk00) : 0;
                    if (skill != 0 && fn_8021A960(skill) && (skill->mUnkAC & 0x20) == 0x20) {
                        change = false;
                    }
                }
                break;
            case 3:
            case 4:
                if (config->mAttractHate.mEnemyAIChange >= 3 && !(0 < mUnk1388 && mUnk1388 <= 300)) {
                    change = true;
                }
                break;
        }
        PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
        if (change && player != 0) {
            bool same = mAIData.mUnkB4 == player->mAIData.mUnkB4;
            if (kind == 1) {
                bool gun = mArms.size() > 1 && mArms[1]->mParam->mCategory == 0;
                if (same && gun) {
                    return true;
                }
                return false;
            }
            return same;
        }
    }
    return false;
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

// 0x8017AD44
void CharaTask::fn_8017AD44(atn::SimpleVector<int>& models, atn::SimpleVector<int>& motions) {
    mModel.fn_80096218(models, motions);
    for (unsigned int i = 0; i < mArms.size(); i++) {
        mArms[i]->mModel.fn_80096218(models, motions);
    }
    for (unsigned int i = 0; i < 8; i++) {
        if (mUnk680[i] != 0) {
            mUnk680[i]->fn_80563A64(models, motions);
        }
    }
    for (unsigned int i = 0; i < mProtectors.size(); i++) {
        mProtectors[i]->mModel.fn_80096218(models, motions);
    }
    models.push_back(mUnk98.fn_80473F34());
}

// 0x8017B0F8
bool CharaTask::HasWeakPoint(wchar_t* name) const {
    if (mParam != 0 && mParam->mUnkC4 > 0 && GameTask::instance_ != 0) {
        const GameMessage* message = GameTask::instance_->mUnk54F4.Find(mParam->mUnkC4);
        if (message != 0) {
            wcscpy(name, message->mText);
            return true;
        }
    }
    return false;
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

// 0x8017B1C4
void CharaTask::fn_8017B1C4(const atn::SimpleVector<int>& points) {
    mUnk140C = -1;
    mUnk1400 = points;
}

// 0x8017B3C0
bool CharaTask::fn_8017B3C0() const {
    return (mAIData.mUnkC0 == 0 || (mAIData.mPick.fn_8011D1FC() && !mAIData.mPick.fn_8011D21C())) && mUnk12AA_40;
}

// 0x8017B434
void CharaTask::fn_8017B434() {
    if (mUnk1400.size() < 2) {
        return;
    }
    GameScene* scene = GameTask::instance_ != 0 ? GameTask::instance_->GetScene() : 0;
    if (scene == 0) {
        return;
    }
    const gs::WarpPoint* nearest = 0;
    float nearestDistance = 1.0e16f;
    for (unsigned int i = 0; i < mUnk1400.size(); i++) {
        const gs::WarpPoint* point = scene->FindPoint(mUnk1400[i]);
        if (point != 0) {
            float distance = (point->mPosition - mPosition).GetSquareLength();
            if (distance < nearestDistance) {
                nearestDistance = distance;
                mUnk140C = i;
                nearest = point;
            }
        }
    }
    if (mUnk140C < 0) {
        return;
    }
    float distance = (nearest->mPosition - mPosition).GetSquareLength();
    float range = GetUnk5B0() * 1.2f;
    if (distance < range * range) {
        mUnk140C = (mUnk140C + 1) % mUnk1400.size();
    }
    fn_8017039C(mUnk1400[mUnk140C], 8);
}

// 0x8017BC4C
void CharaTask::fn_8017BC4C() {
    mUnk140C = -1;
}

// 0x8017BC58
bool CharaTask::IsEnableKyoro() const {
    if (!IsUnkD()) {
        return false;
    }
    if ((mStatus.mUnkE8.mUnk9C & 2) == 2) {
        return false;
    }
    if (mCtrlMode == 6) {
        switch (mUnk560) {
            case 0x17:
            case 0x1B:
            case 0x1C:
            case 0x1F:
            case 0x23:
            case 0x24:
            case 0x30:
            case 0x31:
            case 0x32:
            case 0x33:
            case 0x36:
            case 0x37:
            case 0x3B:
            case 0x3F:
            case 0x5A:
            case 0x6A:
            case 0x71:
            case 0x7B:
            case 0x7C:
            case 0x7D:
            case 0x7E:
            case 0x7F:
            case 0x8E:
                return false;
        }
    }
    return true;
}

// 0x8017BDDC
void CharaTask::GetMeteorShootPositions(atn::Vector3* positions, const atn::Vector3& a) const {
    atn::Vector3 direction(a.x, 0.0f, a.z);
    SafeNormalize(direction);
    float angle = atn::NormalizeAngle((float)M_PI + atn::fn_80011034(direction).y);
    positions[3] = mPosition - direction;
    atn::Matrix3x4 matrix0 = atn::RotMatrixY(angle + atn::math::DegreeToRadian(150.0f) -
                                              atn::math::DegreeToRadian(80.0f) * RANDOM_RATE());
    positions[0] = positions[3] - direction * 30.0f +
                   matrix0 * atn::Vector3(0.0f, 0.0f, 10.0f * RANDOM_RATE() + 20.0f);
    atn::Matrix3x4 matrix1 = atn::RotMatrixY(angle + atn::math::DegreeToRadian(40.0f) -
                                              atn::math::DegreeToRadian(80.0f) * RANDOM_RATE());
    positions[1] = positions[3] - direction * 30.0f +
                   matrix1 * atn::Vector3(0.0f, 0.0f, 10.0f * RANDOM_RATE() + 20.0f);
    atn::Matrix3x4 matrix2 = atn::RotMatrixY(angle - atn::math::DegreeToRadian(70.0f) -
                                              atn::math::DegreeToRadian(80.0f) * RANDOM_RATE());
    positions[2] = positions[3] - direction * 30.0f +
                   matrix2 * atn::Vector3(0.0f, 0.0f, 10.0f * RANDOM_RATE() + 20.0f);
}

// 0x8017C4C4
atn::Vector3 CharaTask::GetMeteorCameraTargetOffset(float a) const {
    atn::Vector3 target = mPosition + atn::Vector3(0.0f, 0.6f * mUnk5B4, 0.0f);
    atn::Matrix3x4 matrix;
    PSMTXRotRad(matrix.m, 'y', a);
    return target;
}

// 0x8017C52C
atn::Vector3 CharaTask::GetKagenuiTargetPosition(const CharaTask* a) const {
    atn::Vector3 target = GetTargetPosition(1);
    atn::Vector3 direction = mPosition - a->mPosition;
    if (direction.GetSquareLength() > 0.001f) {
        direction.fn_800F7FF0();
    } else {
        direction.Set(0.0f, 0.0f, 1.0f);
    }
    atn::Vector3 result = target - direction * 15.0f;
    atn::ColliEntry entry;
    for (unsigned int i = 0; i < 8; i++) {
        atn::Matrix3x4 matrix = atn::RotMatrixY((float)M_PI * i / 4.0f);
        atn::Vector3 side = direction;
        side.fn_80011410(matrix);
        atn::Vector3 start = target;
        start.y += 5.0f;
        atn::Vector3 end = start - side * 20.0f;
        if (!lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000000, 0, 0)) {
            result = target - side * 15.0f;
            break;
        }
    }
    return result;
}

// 0x8017C7F8
void CharaTask::fn_8017C7F8(int a) {
    if (mUnk12AB_02 == a) {
        return;
    }
    mUnk12AB_02 = a;
    int kind = mUnk12AB_02 ? 4 : 1;
    mModel.fn_80094BD8(kind);
    for (unsigned int i = 0; i < mArms.size(); i++) {
        if (mArms[i] != 0) {
            mArms[i]->mModel.fn_80094BD8(kind);
        }
    }
    for (unsigned int i = 0; i < 8; i++) {
        if (mUnk680[i] != 0) {
            mUnk680[i]->mModel.fn_80094BD8(kind);
        }
    }
    for (unsigned int i = 0; i < mProtectors.size(); i++) {
        mProtectors[i]->mModel.fn_80094BD8(kind);
    }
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

// 0x8017C9AC
atn::Vector3 CharaTask::fn_8017C9AC() const {
    const atn::Camera& camera = GameTask::instance_ != 0 ? GameTask::instance_->GetCamera().mUnk1F4
                                                         : atn::RenderManager::instance_->mCamera;
    atn::Vector3 direction = (camera.mTarget - camera.mPosition).GetNormalize();
    atn::Vector3 start = camera.mPosition;
    atn::Vector3 end = start + direction * 800.0f;
    atn::ColliSegment segment;
    segment.mStart = start;
    segment.mEnd = end;
    atn::Vector3 result;
    atn::fn_80050A1C(mPosition, segment, &result);
    result += direction * 5.0f;
    return result;
}

// 0x8017CB2C
bool CharaTask::fn_8017CB2C() const {
    return (mUnk137C & 0x400) == 0x400 || mCharaId == 201612 || mCharaId == 203932 || mCharaId == 203900;
}
