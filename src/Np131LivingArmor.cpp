#include "Np131LivingArmor.h"

#include <math.h>
#include <stdlib.h>

#include "BattleTask.h"
#include "Config.h"
#include "GameTask.h"
#include "GameUI.h"
#include "GimmickCommon.h"
#include "GimmickManager.h"
#include "PlayerManager.h"
#include "atn/DrawHelper.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/Pad.h"
#include "atn/RenderManager.h"
#include "atn/SE.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"
#include "std/vector.h"

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
void fn_80063484(atn::DrawHelper* helper, int divisions, unsigned int color, float x, float y, float z, float rotation,
                 float a, float radius, float angle);  // draws a fan
void fn_8016AB0C(CharaTask* chara, GimmickCommon* gimmick, CharaTask* target);
void fn_8023A184(atn::EffectManager* manager, const atn::EffFile* eff, int group, const atn::Color* color);
void fn_803E2A30(GameUI* ui, int type, int count, atn::Vector3 position, int a, int b);  // draws a countdown
void fn_803E3384(GameUI* ui);  // takes over the button help and clears it
}

// Set by the first armor of a frame that looked for the gimmick near the player.
static int sGimmickChecked;

// Color of the effect at the beginning and at the end of the countdown.
static float sStartBrightness = 0.8f;
static float sEndBrightness = 1.0f;
static float sStartAlpha = 0.5f;
static float sEndAlpha = 1.0f;

// One of the usable gimmicks at random.
static inline GimmickCommon* ChooseGimmick() {
    std::vector<GimmickCommon*> gimmicks;
    for (GimmickCommon* gimmick = GimmickManager::instance_->GetHead(); gimmick != 0; gimmick = gimmick->mNext) {
        if (gimmick->mId == 5009 && gimmick->mState == 2) {
            gimmicks.push_back(gimmick);
        }
    }
    return gimmicks.size() == 0 ? 0 : gimmicks[rand() % gimmicks.size()];
}

Np131LivingArmor::Np131LivingArmor(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId),
      mUnk14B0(0),
      mUnk14B4(0),
      mUnk14E0(0),
      mUnk14E4(0),
      mUnk14E8(0),
      mUnk14F8(0),
      mUnk14FC(0) {
    mUnk54C |= 0x2000000;
    mUnk14B8.LoadRequest("ef_uc069.eff");
    mUnk14C4.LoadRequest("gm005_009a_01.eff");
    mUnk14D0.LoadRequest("ef_uc068.efp");
    mUnk12AA_20 = 1;
}

Np131LivingArmor::~Np131LivingArmor() {}

bool Np131LivingArmor::Query() {
    if (mUnk14B8.IsLoading() || mUnk14C4.IsLoading() || mUnk14D0.IsLoading()) {
        return false;
    }
    if (BattleCharaTask::Query()) {
        mStatus.mUnk18 |= 0x180;
        mStatus.mUnk18 |= 0x10041;
        mUnk14EC = 0.8f * mStatus.mUnkE8.mUnk84;
        return true;
    }
    return false;
}

inline void Np131LivingArmor::PlayStartEffect() {
    atn::Color color(0.8f, 0.8f, 0.8f, 0.5f);
    fn_80232B7C(&mUnk14B8, 0);
    atn::EffectManager::instance_->PlayEx(&mUnk14B8, -1, 5, &mModel.mUnk008, 0, 0, 1.0f, &color, 0, -1, 1);
}

void Np131LivingArmor::LoopExecute() {
    mUnk14A8_04 = 1;
    mUnk12A4_04 = 1;
    switch (mActionMode) {
    case 6:
        fn_80546B88();
        mUnk14A8_04 = 0;
        mUnk12A4_04 = 0;
        mUnk54C |= 0x2000;
        break;
    case 7:
        ControlAction();
        if (mCtrlMode != 6) {
            mActionMode = 0;
            if (mPosition.y > 90.0f) {
                mUnk6B8 = fn_8014052C() * 3.0f;
            }
            fn_8016EB48(0, 0, 0);
            fn_8015495C(0, 1, 1, 1);
        }
        Update();
        fn_8014C540();
        mUnk14A8_04 = 0;
        mUnk12A4_04 = 0;
        mUnk54C &= ~0x2000;
        break;
    case 2:
        if (mUnk14E0 == 1) {
            mUnk14E8++;
            mPosition.y += 0.2f;
            mRotation.y += (float)M_PI / 10.0f;
            mScale *= 0.99f;
            float brightness = sStartBrightness + mUnk14E8 / 60.0f * (sEndBrightness - sStartBrightness);
            float alpha = sStartAlpha + mUnk14E8 / 60.0f * (sEndAlpha - sStartAlpha);
            atn::Color color(brightness, brightness, brightness, alpha);
            fn_8023A184(atn::EffectManager::instance_, &mUnk14B8, 0, &color);
            Update();
            fn_8014C540();
            if (mUnk14E8 > 60) {
                atn::Vector3 position = mPosition;
                position.y += 8.0f;
                atn::EffectManager::instance_->GroupClear(&mUnk14B8, 0, 1);
                BattleTask* battle = BattleTask::instance_;
                battle->Explode(this, db::GetSkill(0x7F1), battle->GetHitId(), mPosition, mRotation, 0.0f, 0, 30, -1, -1,
                                1.0f);
                SetDead();
                mUnk14E0 = 2;
            }
        } else if (mUnk14E0 == 2) {
            vfunc58();
            Update();
            fn_8014C540();
        } else if (!fn_8015EB2C()) {
            vfunc58();
            Update();
            fn_8014C540();
        } else {
            BattleTask::instance_->fn_80105BD8(&mModel);
            GimmickCommon* gimmick = ChooseGimmick();
            fn_8016E4C4(0);
            mUnk14DC = gimmick;
            mActionMode = 6;
            PlayStartEffect();
            mPosition.y += 4.0f;
            fn_80144710();
            mStatus.ResetHpMp();
            mStatus.mHP = mUnk14EC;
            mAIData.mUnkC0 = 1;
            mUnk14B4 = 0;
            mUnk14F0 = 0;
            if (GameTask::instance_->GetLocalFlag(250) == 0) {
                GameTask::instance_->SetLocalFlag(250, mUnk58);
            }
        }
        mUnk54C &= ~0x2000;
        break;
    default:
        fn_800E2FE0();
        mUnk54C &= ~0x2000;
        break;
    }
    if (sGimmickChecked == 0) {
        fn_8054746C();
        sGimmickChecked = 1;
    }
}

void Np131LivingArmor::Draw() {
    sGimmickChecked = 0;
    DrawRegister();
    if (Config::instance_->mDrawCharaColli != 0) {
        fn_80063484(atn::DrawHelper::instance_, 20, 0xFFFF0000, mPosition.x, 3.0f + mPosition.y, mPosition.z,
                    mRotation.y, 0.0f, 12.0f, (float)M_PI / 2.0f);
    }
}

void Np131LivingArmor::DrawCountDownUI(GameUI* ui) {
    if (mActionMode == 2 && mUnk14E0 == 1) {
        float rest = 1.0f - mUnk14E8 / 60.0f;
        rest *= 90.0f;
        atn::Vector3 position = mPosition + atn::Vector3(0.0f, 10.0f, 0.0f);
        atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(position);
        if (0.0f < screen.z && screen.z < 1.0f) {
            int count = 0.999f + rest;
            if (count < 0) {
                count = 0;
            }
            fn_803E2A30(ui, 2, count, screen, 1, 0);
        }
    }
}

void Np131LivingArmor::fn_80546B88() {
    if (mUnk14DC != 0 && mUnk14DC->mState != 2) {
        mUnk14DC = ChooseGimmick();
    }
    if (mUnk14DC == 0) {
        mUnk14E0 = 1;
        mUnk14E8 = 0;
        SetDead();
        return;
    }
    mUnk14F0++;
    atn::Vector3 target = mUnk14DC->mPosition;
    target.y += 10.0f;
    atn::Vector3 direction = target - mPosition;
    float squareLength = direction.x * direction.x + direction.z * direction.z;
    if (squareLength > 625.0f) {
        direction.y = 0.0f;
    }
    if (direction.fn_8000D3A4() < 4.0f) {
        atn::EffectManager::instance_->GroupClear(&mUnk14B8, 0, 1);
        mUnk14DC->Slot26(1);
        mPosition = mUnk14DC->mPosition;
        mRotation = mUnk14DC->mRotation;
        mActionMode = 7;
        mStatus.ResetHpMp();
        mStatus.mUnk224 = 0;
        mColliCapsule.SetFlags(1);
        fn_8015495C(0, 1, 1, 1);
        mAIData.mUnkC0 = 1;
        fn_80161570(2, 0, 0, -1.0f, -1.0f);
        mModel.mMotionSets[0].mBlend = 1.0f;
        fn_8016E4C4(1);
        mUnk12A4_02 = 0;
        Update();
        fn_80232B7C(0, 0);
        atn::EffectManager::instance_->PlayEx(&mUnk14C4, &mPosition, &mRotation, 1.0f);
        mUnk14E4++;
        Update();
    } else {
        direction.fn_800F7FF0();
        float speed = mUnk14F0 > 30 ? 1.2f : 0.8f;
        mPosition += direction * (speed * mStatus.fn_8012DB04());
        mRotation = atn::fn_80011034(direction);
        fn_80144710();
        Update();
        atn::ColliCapsuleShape shape;
        shape.mStart = mPosition;
        shape.mEnd = mPosition;
        shape.mEnd.y += 0.1f;
        shape.mRadius = 3.0f;
        mColliCapsule.mShape = shape;
        mDamageSpheres[0].mPosition = mPosition;
        mDamageSpheres[0].mRadius = 3.0f;
    }
}

void Np131LivingArmor::Damaged(AttackInfo& info, int a) {
    if (mActionMode == 6) {
        info.mUnk64.mKind = 3;
        info.mUnk90 = 0;
        info.mUnk84 = 2;
        info.mUnk88 = info.mSkill->mUnkC4;
        info.mUnk64.mAmount = 0;
        return;
    }
    fn_80151448(info);
    DamagedSub(info);
}

void Np131LivingArmor::DamagedSub(AttackInfo& info) {
    BattleCharaTask::DamagedSub(info);
}

void Np131LivingArmor::fn_8054746C() {
    PlayerTask* player = PlayerManager::instance_->GetHead();
    GimmickCommon* nearest = 0;
    float nearestDistance = 1e16f;
    for (GimmickCommon* gimmick = GimmickManager::instance_->GetHead(); gimmick != 0; gimmick = gimmick->mNext) {
        if (gimmick->mId == 5009 && gimmick->mState == 2) {
            atn::Vector3 difference = player->mPosition - gimmick->mPosition;
            if (difference.fn_8000D3A4() < nearestDistance) {
                nearestDistance = difference.fn_8000D3A4();
                nearest = gimmick;
            }
        }
    }
    if (nearest == 0) {
        return;
    }
    int usable = 0;
    atn::Vector3 direction = nearest->mPosition - player->mPosition;
    direction.y = 0.0f;
    if (nearestDistance < 30.0f && direction.fn_801A03E8(player->fn_8014052C()) > cosf((float)M_PI / 4.0f)) {
        if (player->mCtrlMode == 6) {
            if (player->mUnk560 == 4) {
                usable = 1;
            }
        } else if (player->fn_8016DDB0(0) && mUnk14F8 == 0 && !player->mUnk12A7_40 && !player->mUnk12A4_80) {
            usable = 1;
        }
    }
    if (mUnk14FC != 0) {
        if (GameUI::instance_ != 0) {
            GameUI::Unk764& help = GameUI::instance_->mUnk764;
            help.mUnk00 = 6;
            help.mUnk04 = 16;
            help.mUnk08 = -1;
            help.mUnk0C = 0;
            help.mUnk10 = 0;
            help.mUnk14 = 0;
            help.mUnk18 = 0;
        }
        if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
            fn_8016AB0C(player, nearest, this);
            nearest->Slot26(3);
            atn::SE::Play("SE_UICOM_011", 1.0f, 0, -1);
            if (GameUI::instance_ != 0) {
                fn_803E3384(GameUI::instance_);
            }
        }
    }
    mUnk14F8 = player->mUnk12A4_80;
    mUnk14FC = usable;
}

void Np131LivingArmor::fn_8054770C(const GimmickCommon* gimmick) {
    if (gimmick != 0) {
        atn::Color color(1.0f, 1.0f, 1.0f, 1.0f);
        fn_80232B7C(0, 0);
        atn::EffectManager::instance_->PlayEfp(mUnk14D0, gimmick->mPosition, gimmick->mRotation, 1.0f, color);
        atn::SE::Play("SE_NP132_002", 1.0f, 0, -1);
    }
}
