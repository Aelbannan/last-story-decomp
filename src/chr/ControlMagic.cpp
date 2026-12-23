#include "chr/ControlMagic.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <boost/bind.hpp>

#include "AIManager.h"
#include "BattleTask.h"
#include "CharaTask.h"
#include "Config.h"
#include "EnemyManager.h"
#include "GameTask.h"
#include "GameUI.h"
#include "GameVoice.h"
#include "MP/Manager2.h"
#include "PlayerManager.h"
#include "Random.h"
#include "TacView.h"
#include "atn/ColliBase.h"
#include "atn/Crc.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderConfig.h"
#include "atn/SE.h"
#include "atn/static_vector.h"
#include "db/CharaParam.h"
#include "db/Skill.h"
#include "db/VoiceTable.h"

class TacView;

// Options of a hit, sizeof 0x18. The type name is in LastWorld_tools.rso, the members are unknown.
struct SkillOption {
    SkillOption() : mUnk00(1), mUnk04(1.0f), mUnk08(1.0f), mUnk0C(0), mUnk10(1.0f), mUnk14(0) {}

    int mUnk00;    // +0x00
    float mUnk04;  // +0x04
    float mUnk08;  // +0x08
    int mUnk0C;    // +0x0C
    float mUnk10;  // +0x10
    int mUnk14;    // +0x14
};

extern const SkillOption lbl_807C6B90;
extern TacView* lbl_8087F9F8;

// Functions that are not decompiled yet, called through their current symbols.
extern "C" {
void fn_80018608(AIManager* manager, CharaTask* chara, const db::Skill* skill);             // 0x80018608
void fn_8003EA3C(DamageResult* result, const db::Skill* skill, CharaTask* attacker, CharaTask* target,
                 unsigned int flags, const SkillOption* option, const atn::Vector3* position,
                 const atn::Vector3* rotation);  // 0x8003EA3C
void fn_8003F030(DamageResult* result, const db::Skill* skill, CharaTask* attacker, const atn::Vector3& position,
                 const atn::Vector3& rotation, int a);  // 0x8003F030
void fn_800FB4B0(BattleTask* task, CharaTask* attacker, const db::Skill* skill, int hitId,
                 const atn::Vector3& position, int a, int b, int c, int d);           // 0x800FB4B0
float fn_8010CB2C(BattleTask* task, const CharaTask* chara, float a);                 // 0x8010CB2C
int fn_801240B4(ConfigKeyInput* input, int button);                                   // 0x801240B4
void fn_803E2110(GameUI* ui, int a, CharaTask* chara);                                // 0x803E2110
}

namespace chr {

static const char* const CHANT_SE_NAME = "SE_BTCOM_031";

static inline bool IsSkillUnkAC_40000(const db::Skill* skill) {
    return (skill->mUnkAC & 0x40000) == 0x40000;
}

// Color of the magic of a player character.
static inline atn::Color GetMagicColor(const CharaTask* chara) {
    atn::Color color(1.0f, 1.0f, 1.0f, 1.0f);
    switch (db::GetPlayerTypeFromCharaId(chara->mCharaId)) {
        case 9:
        case 10:
        case 1:
            color.Set(1.0f, 0.9f, 0.5f, 1.0f);
            break;
        case 4:
            color.Set(1.0f, 0.5f, 0.1f, 1.0f);
            break;
        case 6:
            color.Set(0.7f, 0.8f, 1.0f, 1.0f);
            break;
        case 5:
            color.Set(0.7f, 1.0f, 0.7f, 1.0f);
            break;
    }
    return color;
}

ControlChant::ControlChant(CharaTask* owner, CharaTask* target, const atn::Vector3& position, float range, int time)
    : ControlMoveCursor(owner),
      mUnk2C(0.0f),
      mUnk40(1.0f),
      mUnk44(false),
      mUnk45(false),
      mUnk46(false),
      mUnk47(false),
      mUnk48(1.0f) {
    mUnk24 = true;
    mOwner->SetUnk560(0x1D);
    atn::Model& model = mOwner->mModel;
    if (mOwner->GetUnk12A7_40() != 0) {
        mOwner->fn_80155DAC(0);
    }
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x66, 0.0f, 1, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    mUnk3C = mOwner->mSkill;
    if (BattleTask::instance_ != 0) {
        atn::Color color(GetMagicColor(mOwner));
        BattleTask::instance_->fn_80105AB0(mOwner, &model, color);
    }
    mUnk30 = atn::SE::Play(CHANT_SE_NAME, mOwner->GetPosition(), 1.0f, 0, -1);
    mUnk08 = position;
    mUnk28 = range;
    mUnk14 = mOwner->GetPosition();
    mUnk34 = target;
    mUnk38 = time;
    atn::ColliEntry entry;
    atn::Vector3 start(mOwner->GetPosition());
    atn::Vector3 end(mOwner->GetPosition());
    start.y += 5.0f;
    end.y -= 60.0f;
    if (fn_801404F8()->fn_8004ED34(&entry, start, end, 0x80000000, 0, 0) != 0) {
        mUnk14 = entry.mUnk04;
    }
    fn_803E2110(GameUI::instance_, 0, mOwner);
    if (GameVoice::instance_ != 0 && mOwner->mType == 3 && (time > 90 || IsSkillUnkAC_40000(mUnk3C))) {
        GameVoice::instance_->fn_803EA77C(owner, 0x15, 0, 1.0f, 10.0f);
    }
}

ControlChant::~ControlChant() { mUnk30.Stop(5, 0); }

int ControlChant::VFunc01() {
    CharaTask* owner = mOwner;
    int result = 0;
    atn::Model& model = owner->mModel;
    const db::Skill* skill;
    float rate = fn_8010CB2C(BattleTask::instance_, owner, mUnk40);
    if (lbl_8087F9F8 != 0 && lbl_8087F9F8->fn_805ADCC4(mOwner, mOwner->mSkill, 0) != 0) {
        if (!IsSkillUnkAC_40000(mOwner->mSkill)) {
            mUnk2C = MAX(mUnk38 - 90.0f, mUnk2C);
        }
        lbl_8087F9F8->fn_805ADD84(mOwner, mOwner->mSkill);
    }
    if (mOwner->mType == 0) {
        rate *= 2.0f;
        const db::Skill* baseSkill = mUnk3C;
        int isCancel = 0;
        if (baseSkill->mUnkC8 > 0) {
            baseSkill = db::GetSkill(baseSkill->mUnkC8);
        }
        const db::Skill* fullSkill = mUnk3C;
        mOwner->SetSkill(mUnk2C >= mUnk38 ? fullSkill : baseSkill);
        if (lbl_8087F610 != 0) {
            mUnk48 = mUnk2C >= mUnk38 ? 1.0f : 9.0f * (mUnk2C / mUnk38);
        }
        skill = mOwner->mSkill;
        if (skill != 0) {
            mUnk28 = skill->mUnk58;
            if (skill->mUnk02 == 4) {
                mUnk34 = mOwner;
                mUnk08 = mOwner->GetPosition() + mOwner->fn_8014052C() * 0.1f;
            } else {
                mUnk34 = 0;
            }
        } else {
            mUnk28 = 1.0f;
            mUnk34 = 0;
        }
        if (fn_801240B4(&Config::instance_->GetUnk48C(), 5) != 0) {
            float speed = mOwner->mModel.mUnk350;
            mUnk2C += rate * atn::RenderConfig::instance_->mFrameStep * speed;
            fn_801C3458(0, baseSkill->mUnk58, 1000.0f, 2.0f * (float)M_PI);
            if (mUnk34 != 0) {
                mUnk08 = mUnk34->GetPosition();
            }
            if (skill->mUnk02 == 3 || skill->mUnk02 == 4) {
                mUnk08 = mUnk14 + mOwner->fn_8014052C() * 0.1f;
            }
        } else if (mUnk2C >= mUnk38 || (skill != 0 && mUnk2C >= skill->mUnkC0)) {
            mUnk44 = true;
            result = 1;
            if (skill != 0 && fullSkill == skill && skill->mId >= 6042 && skill->mId <= 6046) {
                mUnk47 = true;
            }
        } else {
            isCancel = 1;
        }
        if (isCancel) {
            mOwner->SetSkill(0);
            mOwner->fn_8016DA4C();
            result = 1;
        }
    } else {
        skill = mOwner->mSkill;
        mUnk28 = skill != 0 ? skill->mUnk58 : 1.0f;
        if (!mUnk47) {
            if (mUnk34 == 0 || !mUnk34->IsUnkD()) {
                mUnk08 = mOwner->mAIData.fn_8011BF3C(2);
            } else {
                mUnk08 = mUnk34->GetPosition();
            }
        }
        if (mUnk2C >= mUnk38) {
            mUnk45 = true;
        }
        if (skill != 0 && mOwner->mAIData.mUnkD0 == 0 && mOwner->mAIData.mTarget == 0) {
            mUnk45 = false;
            result = 1;
        }
        if (mUnk45) {
            int isClear = 1;
            if (mOwner->mAIData.mUnkD0 == 0 && mOwner->mAIData.mTarget != 0) {
                CharaTask* target = mOwner->mAIData.mTarget;
                if (target->mCtrlMode == 6 && target->mUnk560 == 0x1D) {
                    mUnk08.y += 5.0f;
                }
                if (skill == 0 || skill->mUnk02 != 8) {
                    atn::Vector3 start(mOwner->GetPosition());
                    start.y += 20.0f;
                    atn::Vector3 end(mUnk08);
                    atn::Vector3 direction(end - start);
                    float length = direction.fn_8000D3A4();
                    direction.fn_800F7FF0();
                    unsigned int mask = 0x80000002;
                    float range = skill != 0 ? skill->mUnk58 : 1.0f;
                    end -= direction * range * 0.8f;
                    if (length > range && fn_801404F8()->fn_8004ECC0(0, start, end, 0x80000002, 0, 0) != 0) {
                        atn::Vector3 side(direction.fn_8013C394(atn::Vector3(0.0f, 1.0f, 0.0f)));
                        end = mUnk08 - side * range * 0.8f;
                        direction = end - start;
                        direction.fn_800F7FF0();
                        end -= direction;
                        if (fn_801404F8()->fn_8004ECC0(0, start, end, mask, 0, 0) != 0) {
                            end = mUnk08 + side * range * 0.8f;
                            direction = end - start;
                            direction.fn_800F7FF0();
                            end -= direction;
                            if (fn_801404F8()->fn_8004ECC0(0, start, end, mask, 0, 0) != 0) {
                                isClear = 0;
                            } else {
                                mUnk08 = end + direction;
                            }
                        } else {
                            mUnk08 = end + direction;
                        }
                    }
                }
            }
            if (isClear || mUnk2C >= mUnk38 + 60) {
                if (mUnk34 == 0 && mOwner->mAIData.mUnkD0 == 0 && mOwner->mAIData.mTarget != 0) {
                    mUnk34 = mOwner->mAIData.mTarget;
                }
                mUnk44 = true;
                result = 1;
            }
        }
        mUnk2C += rate * atn::RenderConfig::instance_->mFrameStep;
    }
    atn::Vector3 way(mUnk08 - mOwner->GetPosition());
    if (atn::fn_80011220(way.GetSquareLength()) < FLT_EPSILON) {
        CharaTask* target = mOwner->mAIData.mTarget;
        if (target != 0) {
            way = target->GetPosition() - mOwner->GetPosition();
        }
    }
    if (mOwner->mType != 0 && !(atn::fn_80011220(way.GetSquareLength()) < FLT_EPSILON)) {
        way.fn_800F7FF0();
        atn::Vector3 rotation(mOwner->GetDirection());
        rotation.y = atn::fn_80011034(way).y;
        mOwner->SetRotation(rotation);
    }
    float height = 12.0f;
    if (skill != 0 && (skill->mUnkAC & 0x20) != 0) {
        height *= 1.5f;
    }
    if (Config::instance_->mUnk040 != 0 && mOwner->mPosition.y - mUnk14.y < height && fn_801C3D1C()) {
        atn::Vector3 position(mOwner->GetPosition());
        position.y += 0.08f * rate;
        mOwner->SetPosition(position);
    }
    if (!mUnk46 && mUnk2C >= mUnk38 - 90) {
        mUnk46 = true;
        atn::Color color(GetMagicColor(mOwner));
        if (mOwner->mType == 0) {
            color.a = 0.3f;
        }
        BattleTask::instance_->fn_80105B4C(mOwner, &model, color);
    }
    if (mOwner->mType == 3 && skill != 0 && mUnk34 != 0 && !mUnk34->IsUnkD() && mOwner->mAIData.mTarget != 0 &&
        mOwner->fn_8016F3D0(mUnk34, 1) == 0) {
        mUnk34 = mOwner->mAIData.mTarget;
    }
    mOwner->mUnkF6C = mUnk08;
    mOwner->mUnkF78 = mUnk28;
    mOwner->mUnkF7C = mUnk34;
    mOwner->mUnkFB8 = mUnk2C;
    mOwner->mUnk12AA_01 = mUnk45;
    if ((mOwner->mStatus.mUnk0C & 4) == 4) {
        mUnk44 = false;
        result = 1;
    }
    if (result != 0 && mUnk44 && IsSkillUnkAC_40000(mOwner->mSkill) &&
        !GameTask::instance_->fn_8036DAA8(mOwner)) {
        result = 0;
    }
    return result;
}

boost::function<void()> ControlChant::VFunc02() const {
    if (mUnk44) {
        return boost::bind(&CharaTask::fn_801603CC, mOwner, mUnk47, mUnk48);
    }
    return boost::bind(&CharaTask::SetProgramControl, mOwner,
                       new (MEMORY_TAG_1, "", "", 0) ControlMagicEnd(mOwner));
}

ControlMagic::ControlMagic(CharaTask* owner, CharaTask* target, const atn::Vector3& position, int a, float b)
    : ControlBase(owner), mUnk18(0.0f), mUnk1C(false), mUnk1D(false), mUnk1E(a), mUnk1F(false), mUnk20(b) {
    mOwner->SetUnk560(0x1E);
    const db::Skill* skill = mOwner->mSkill;
    atn::Model& model = mOwner->mModel;
    mUnk14 = target;
    if (target != 0 && !target->IsUnkD()) {
        CharaTask* aiTarget = mOwner->mAIData.mTarget;
        if (aiTarget != 0 && skill != 0 && (skill->mId == 6042 || skill->mId == 6044)) {
            mUnk14 = aiTarget;
        }
    }
    if (mUnk14 == 0) {
        mUnk14 = mOwner;
    }
    mUnk08 = position;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    if (skill != 0) {
        if (IsSkillUnkAC_40000(skill)) {
            switch (db::GetPlayerTypeFromCharaId(mOwner->mCharaId)) {
                case 4:
                case 6:
                    model.SetMotion(0, 0x17A, 0.0f, 0, 0, 0.1f, 1);
                    model.SetMotionSpeed(0, 1.2f);
                    BattleTask::instance_->fn_80105B3C(mOwner);
                    mUnk1F = true;
                    if (skill->mUnkB0 != 0) {
                        BattleTask::instance_->fn_801070C8(skill->mUnkB0, 0, 0, &mOwner->mModel, lbl_807C7030,
                                                           lbl_807C7030, 1.0f, atn::Color(1.0f, 1.0f, 1.0f, 1.0f));
                    }
                    break;
                case 1:
                case 5:
                case 9:
                case 10:
                    model.SetMotion(0, 0x17B, 0.0f, 0, 0, 0.1f, 1);
                    if (BattleTask::instance_ != 0) {
                        BattleTask::instance_->fn_80105B3C(mOwner);
                    }
                    mUnk1F = true;
                    if (skill->mUnkB0 != 0) {
                        BattleTask::instance_->fn_801070C8(skill->mUnkB0, 0, 0, &mOwner->mModel, lbl_807C7030,
                                                           lbl_807C7030, 1.0f, atn::Color(1.0f, 1.0f, 1.0f, 1.0f));
                    }
                    break;
                default:
                    model.SetMotion(0, 0x6B, 0.0f, 0, 0, 0.1f, 1);
                    break;
            }
        } else if ((skill->mUnkAC & 0x20) == 0x20) {
            model.SetMotion(0, 0x6B, 0.0f, 0, 0, 0.1f, 1);
        } else if (skill->mUnkC0 <= 0) {
            model.SetMotion(0, 0x6A, 0.0f, 0, 0, 0.1f, 1);
        } else {
            model.SetMotion(0, 0x67, 0.0f, 0, 0, 0.1f, 1);
        }
    } else {
        model.SetMotion(0, 0x67, 0.0f, 0, 0, 0.1f, 1);
    }
    model.SetMotionSpeed(0, 1.0f);
    if ((mOwner->mType == 0 || mOwner->mType == 3) && !mUnk1F) {
        model.SetMotionFrame(0, Config::instance_->mPlayer.mMagicCutFrame);
    }
    fn_803E2110(GameUI::instance_, 2, mOwner);
    if (mUnk1F) {
        int voice = 0x24;
        if (skill != 0 && (skill->mId == 6042 || skill->mId == 1730)) {
            voice = 0x25;
        }
        if (mOwner->mUnk7C != 0 && mOwner->mUnk7C->fn_8021FD7C(voice) != 0) {
            char name[256];
            sprintf(name, "%s", mOwner->mUnk7C->fn_8021FD7C(voice));
            name[strlen(name) - 1] = 0;
            atn::SE::Play(name, 1.0f, 0, -1);
        }
        if (GameVoice::instance_ != 0) {
            GameVoice::instance_->fn_803EA77C(mOwner, voice, 0, 1.0f, 10.0f);
        }
    } else if (GameVoice::instance_ != 0) {
        GameVoice::instance_->fn_803EA77C(mOwner, 0x19, 0, 1.0f, 10.0f);
    }
}

// Frame of the motion at which the magic starts.
static inline float GetMagicHitFrame(const CharaTask* owner) {
    switch (owner->mModel.GetMotionNo(0)) {
        case 0x6B:
            return 62.0f;
        case 0x6A:
            return 24.0f;
        case 0x67:
            return 30.0f;
        case 0x17A:
            return 75.0f;
        case 0x17B:
            return 63.0f;
    }
    return 0.0f;
}

int ControlMagic::VFunc01() {
    atn::Model& model = mOwner->mModel;
    const db::Skill* skill = mOwner->mSkill;
    int result = 0;
    int isHit = 0;
    if (!mUnk1D) {
        if (model.GetMotionFrame(0) >= GetMagicHitFrame(mOwner)) {
            isHit = 1;
        }
    } else {
        float step = atn::RenderConfig::instance_->mFrameStep;
        mUnk18 += step;
    }
    int isHoming = 0;
    if (Config::instance_->mPlayer.mFlickMagic != 0 && !mUnk1D && skill->mUnk02 == 2 && mUnk14 != 0 &&
        mUnk14 != mOwner && mUnk14->IsUnkD()) {
        atn::Vector3 position(mUnk14->GetTargetPosition(2));
        mUnk08 = position;
        atn::Vector3 way(position.x - mOwner->mPosition.x, 0.0f, position.z - mOwner->mPosition.z);
        if (way.GetSquareLength() > 0.00001f) {
            atn::DirectionToRotation(way);
            mOwner->SetRotation(way);
        }
        if (mOwner->mType == 2 || mUnk14->mUnk12AA_08) {
            isHoming = 1;
        }
    }
    if (isHit) {
        mOwner->fn_8016DA4C();
        mUnk1D = true;
        if (skill->mId == 1730) {
            if (GameTask::instance_->GetGlobalFlag(909) > 0) {
                GameTask::instance_->SetGlobalFlag(910, 1, 0);
                mOwner->mStatus.mUnk228 = 0.0f;
            }
            if (lbl_8087EE68 != 0 && lbl_8087EE68->fn_800185B4(mOwner, skill) != 0) {
                fn_80018608(lbl_8087EE68, mOwner, skill);
            }
            return 1;
        }
        atn::Vector3 start(mOwner->GetPosition());
        start.y += 20.0f;
        atn::Vector3 direction(mUnk08 - start);
        float length = direction.fn_8000D3A4();
        direction.fn_800F7FF0();
        if (skill->mUnk02 == 2 || skill->mUnk02 == 1 || skill->mUnk02 == 6 || skill->mUnk02 == 9) {
            switch (skill->mId) {
                case 6042: {
                    atn::Vector3 position(mUnk1E ? mUnk08 : mUnk14->GetPosition());
                    BattleTask* task = BattleTask::instance_;
                    task->Explode(mOwner, skill, task->GetHitId(), position, lbl_807C7030, 0.0f, 0, 30, -1, -1, 1.0f);
                    break;
                }
                case 6043:
                case 6044:
                case 6045:
                case 6046: {
                    atn::Vector3 positions[4];
                    atn::Vector3 flat(direction.x, 0.0f, direction.z);
                    if (!(atn::fn_80011220(flat.GetSquareLength()) < FLT_EPSILON)) {
                        flat.fn_800F7FF0();
                    }
                    float angle = atn::NormalizeAngle((float)M_PI + atn::fn_80011034(flat).y);
                    if (mUnk1E) {
                        positions[3] = mUnk08;
                        atn::Matrix3x4 matrix0(atn::RotMatrixY(angle + atn::math::DegreeToRadian(150.0f) -
                                                                atn::math::DegreeToRadian(80.0f) * RANDOM_RATE()));
                        positions[0] = positions[3] - flat * 30.0f +
                                       matrix0 * atn::Vector3(0.0f, 0.0f, 10.0f * RANDOM_RATE() + 20.0f);
                        atn::Matrix3x4 matrix1(atn::RotMatrixY(angle + atn::math::DegreeToRadian(40.0f) -
                                                                atn::math::DegreeToRadian(80.0f) * RANDOM_RATE()));
                        positions[1] = positions[3] - flat * 30.0f +
                                       matrix1 * atn::Vector3(0.0f, 0.0f, 10.0f * RANDOM_RATE() + 20.0f);
                        atn::Matrix3x4 matrix2(atn::RotMatrixY(angle - atn::math::DegreeToRadian(70.0f) -
                                                                atn::math::DegreeToRadian(80.0f) * RANDOM_RATE()));
                        positions[2] = positions[3] - flat * 30.0f +
                                       matrix2 * atn::Vector3(0.0f, 0.0f, 10.0f * RANDOM_RATE() + 20.0f);
                    } else {
                        mUnk14->GetMeteorShootPositions(positions, direction);
                    }
                    for (int i = 0; i < 4; i++) {
                        atn::Vector3 way(positions[i] - start);
                        float distance = way.fn_8000D3A4();
                        if (distance > 0.0f) {
                            way.fn_800F7FF0();
                        }
                        unsigned int flags = 0x2002;
                        if (i < 3) {
                            flags |= 0x1000;
                        }
                        BattleTask::instance_->Throw(mOwner, skill, start, way, 0, flags, i * 15, distance, 1.0f);
                    }
                    break;
                }
                default:
                    if (isHoming) {
                        HomingParam homing;
                        homing.mTarget = mUnk14;
                        homing.mUnk10 = 0.04f * (float)M_PI;
                        homing.mUnk18 = 0.0f;
                        homing.mUnk14 = length / skill->mUnk4C;
                        BattleTask::instance_->Throw(mOwner, skill, start, direction, &homing, 0x100, 0, 0.0f, 1.0f);
                    } else {
                        BattleTask::instance_->Throw(mOwner, skill, start, direction, 0, 0, 0, 0.0f, mUnk20);
                    }
                    break;
            }
        } else if (skill->mUnk02 == 8) {
            if (skill->mId >= 6042 && skill->mId <= 6046) {
                atn::static_vector<CharaTask*, 16> targets;
                for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
                    if (enemy->IsUnkD() && !enemy->IsUnkJ()) {
                        targets.push_back(enemy);
                        if (targets.size() >= 16) {
                            break;
                        }
                    }
                }
                atn::Vector3 front(mOwner->fn_8014052C());
                front.y += 3.0f;
                front.fn_800F7FF0();
                int num = skill->mId == 6042 ? 6 : 4;
                const char* nodes[] = {"neck", "leftarm", "rightarm", "hips", "leftleg", "rightleg"};
                for (int i = 0; i < num; i++) {
                    HomingParam homing;
                    homing.mTarget = targets.size() == 0 ? static_cast<CharaTask*>(PlayerManager::instance_->GetHead())
                                                         : targets[rand() % targets.size()];
                    homing.mUnk10 = 0.1f * (float)M_PI;
                    atn::Vector3 way;
                    way = front;
                    float rate = (i - 0.5f * (num - 1)) / (0.5f * (num - 1));
                    way.fn_80011410(atn::RotMatrix(mOwner->fn_8014052C(), (float)M_PI / 4.0f * rate));
                    homing.mUnk18 = rand() % 5 + 15;
                    homing.mUnk1C = atn::crc32(nodes[i]);
                    BattleTask::instance_->Throw(mOwner, skill, start, way, &homing, 2, 0, 0.0f, 1.0f);
                }
                if (skill->mId == 6042) {
                    atn::Vector3 position(mUnk1E ? mUnk08 : mUnk14->GetPosition());
                    BattleTask* task = BattleTask::instance_;
                    task->Explode(mOwner, db::GetSkill(6049), task->GetHitId(), position, lbl_807C7030, 0.0f, 0, 30,
                                  -1, -1, 1.0f);
                    model.SetMotionSpeed(0, 0.5f);
                }
            } else {
                HomingParam homing;
                homing.mTarget = mUnk14;
                BattleTask::instance_->Throw(mOwner, skill, start, direction, &homing, 0, 0, 0.0f, 1.0f);
            }
        } else {
            if (skill->mId == 6015) {
                BattleTask* task = BattleTask::instance_;
                fn_800FB4B0(task, mOwner, skill, task->GetHitId(), mOwner->GetPosition(), 0, 30, -1, 1);
            } else if (skill->mId == 6047) {
                PlayerTask* player = PlayerManager::instance_->GetHead();
                DamageResult result;
                fn_8003EA3C(&result, skill, player, player, 0, &lbl_807C6B90, 0, 0);
                if (skill->mUnkB0 != 0) {
                    BattleTask::instance_->fn_80107168(skill->mUnkB0, 0, 0, &player->mModel, lbl_807C7030,
                                                       lbl_807C7030, 1.0f, atn::Color(1.0f, 1.0f, 1.0f, 1.0f));
                    BattleTask::instance_->fn_80107208(skill->mUnkB0, mOwner->GetPosition(), 1.0f);
                }
                player->mStatus.mUnk08 = player->mStatus.mUnkE8.mUnk88;
            } else {
                DamageResult result;
                if (!mUnk1E) {
                    SkillOption option;
                    atn::Vector3 position;
                    atn::Vector3 rotation;
                    if (mOwner->GetMagicApplyPosRot(position, rotation)) {
                        fn_8003EA3C(&result, skill, mOwner, mUnk14, 0, &option, &position, &rotation);
                    } else {
                        fn_8003EA3C(&result, skill, mOwner, mUnk14, 0, &lbl_807C6B90, 0, 0);
                    }
                    BattleTask::instance_->fn_80108C10(result, mUnk14->GetPosition() + atn::Vector3(0.0f, 15.0f, 0.0f),
                                                       mOwner, mUnk14, 0, 1);
                } else {
                    fn_8003F030(&result, skill, mOwner, atn::Vector3(mUnk08), mOwner->GetDirection(), 0);
                }
                if (skill->mUnkB0 != 0) {
                    BattleTask::instance_->fn_801070C8(skill->mUnkB0, 0, 0, 0, mOwner->GetPosition(),
                                                       mOwner->GetDirection(), 1.0f,
                                                       atn::Color(1.0f, 1.0f, 1.0f, 1.0f));
                    BattleTask::instance_->fn_80107208(skill->mUnkB0, mOwner->GetPosition(), 1.0f);
                }
            }
            if ((mOwner->mType == 0 || mOwner->mType == 3) && fn_8021A984(skill) &&
                GameTask::instance_->GetGlobalFlag(1090) >= 7) {
                GameTask::instance_->fn_803750E4(156);
            }
        }
        if (GameTask::instance_ != 0 && GameTask::instance_->fn_803761AC() &&
            fn_80219344(PlayerManager::instance_->fn_8054A340(0), 1) != 0 && mOwner != 0 &&
            (mOwner->mType == 0 || mOwner->mType == 3)) {
            switch (db::GetPlayerTypeFromCharaId(mOwner->mCharaId)) {
                case 1:
                case 9:
                case 10:
                    if (fn_8021A888(skill)) {
                        GameTask::instance_->fn_803750E4(224);
                    }
                    break;
                case 6:
                    if (fn_8021A888(skill)) {
                        GameTask::instance_->fn_803750E4(245);
                    }
                    break;
                case 4:
                    if (fn_8021A888(skill) && GameTask::instance_ != 0 && GameTask::instance_->mSceneNo >= 204000) {
                        GameTask::instance_->fn_803750E4(450);
                    }
                    break;
            }
        }
        if (GameTask::instance_ != 0 && GameTask::instance_->fn_80375184()) {
            if (mOwner->mType == 2) {
                BattleTask::instance_->fn_801092C8(12, mOwner, skill->mId, 0);
            } else {
                BattleTask::instance_->fn_801092C8(13, mOwner, skill->mId, 0);
            }
        }
        if (GameVoice::instance_ != 0 && (fn_8021A8D0(skill) || fn_8021A918(skill)) && mOwner->mType == 2) {
            GameVoice::instance_->fn_803EA77C(0, 0x1E, 0x1E, 1.0f, 10.0f);
        }
        if ((fn_8021A8D0(skill) || fn_8021A918(skill)) && BattleTask::instance_ != 0) {
            CharaTask* owner = mOwner;
            owner->mStatus.AddTension(BattleTask::instance_->fn_8010CCD8(owner));
        }
        if (IsSkillUnkAC_40000(skill)) {
            mOwner->mStatus.mUnk228 = 0.0f;
            if (lbl_8087EE68 != 0 && lbl_8087EE68->fn_800185B4(mOwner, skill) != 0) {
                fn_80018608(lbl_8087EE68, mOwner, skill);
            }
        }
        mOwner->mUnk12AA_04 = 0;
    } else if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        if (skill->mUnkC0 <= 0) {
            if (mOwner->mType == 2 || mOwner->mType == 3) {
                mOwner->SetSkill(0);
                mOwner->fn_8016DA4C();
                mOwner->fn_8015495C(0, 1, 1, 1);
            }
            result = 1;
        } else {
            mUnk1C = true;
            result = 1;
            if (mOwner->mSkill != 0 && mOwner->mSkill->mId == 6042) {
                mOwner->mStatus.mUnk228 = 0.0f;
            }
        }
    }
    return result;
}

boost::function<void()> ControlMagic::VFunc02() const {
    if (mUnk1C) {
        return boost::bind(&CharaTask::SetProgramControl, mOwner,
                           new (MEMORY_TAG_1, "", "", 0) ControlMagicEnd(mOwner));
    }
    return ControlBase::VFunc02();
}

int ControlMagic::VFunc08() {
    int result = 0;
    if (mOwner->mSkill != 0) {
        float hitFrame = GetMagicHitFrame(mOwner);
        float frame = mOwner->mModel.GetMotionFrame(0);
        if (hitFrame - 10.0f <= frame && frame <= hitFrame) {
            result = 1;
        }
    }
    return result;
}

bool ControlMagic::VFunc18() {
    bool result = false;
    if (mOwner->mSkill != 0 && GetMagicHitFrame(mOwner) - 20.0f <= mOwner->mModel.GetMotionFrame(0) && !mUnk1D) {
        result = true;
    }
    return result;
}

atn::Vector3 ControlMagic::VFunc04() const {
    atn::Vector3 start(mOwner->GetPosition());
    start.y += 20.0f;
    atn::Vector3 direction(mUnk08 - start);
    direction.fn_800F7FF0();
    return direction;
}

ControlMagicEnd::ControlMagicEnd(CharaTask* owner) : ControlDropDown(owner, lbl_807C7030) {
    mOwner->SetUnk560(0x1F);
}

}  // namespace chr
