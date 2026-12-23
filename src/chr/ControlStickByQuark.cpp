#include "chr/ControlStickByQuark.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>

#include <boost/bind.hpp>

#include "Arms.h"
#include "Bullet.h"
#include "Em302Kraken.h"
#include "EnemyManager.h"
#include "EnemyQuarkStand.h"
#include "GameTask.h"
#include "GameUI.h"
#include "GameVoice.h"
#include "MemoryTag.h"
#include "atn/ColliBase.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/Pad.h"
#include "atn/RenderConfig.h"
#include "atn/SE.h"
#include "gmk/ScriptParam.h"
#include "gmk/Cannonball.h"
#include "chr/ControlDamage.h"
#include "chr/ControlDropDown.h"
#include "chr/ControlExtern.h"
#include "db/Database.h"

class PopupTask;
struct SkillOption;

extern "C" {
void fn_801426A4(CharaTask* chara, const atn::Vector3& rotation, float speed, float a);
int fn_8012476C(ConfigKeyInput* input, int action);
void fn_803E3384(GameUI* ui);
const atn::EfpFile* fn_800EFBC4(int id);
void fn_8003EA3C(DamageResult* result, const db::Skill* skill, CharaTask* attacker, CharaTask* target,
                 unsigned int flags, const SkillOption* option, int a, int b);
void fn_8054D798(PopupTask* task, int type, const wchar_t* text, const atn::Vector3& position, int a,
                 unsigned int flags, int c, bool d, const CharaTask* attacker, const CharaTask* target, int g, int h, int i);
}

int fn_801240B4(ConfigKeyInput* input, int action);

extern const SkillOption lbl_807C6B90;
extern PopupTask* lbl_8087F8A8;

namespace chr {

static const float PI = 3.1415927f;

// Point between a (rate 0) and b (rate 1). atn::Lerp in MatrixUtil.h takes the rate by value, which gives other
// registers in 0x801953B8 and 0x80196548.
static inline atn::Vector3 LerpVector(const atn::Vector3& a, const atn::Vector3& b, const float& rate) {
    return (b - a) * rate + a;
}

// Rotation around x and y that points along a direction.
static inline atn::Vector3 GetRotation(const atn::Vector3& direction) {
    atn::Vector3 rotation(direction);
    atn::DirectionToRotation(rotation);
    return rotation;
}

// Calls two functions, one after the other. The name is in the type information of the game.
class DoubleFunction {
public:
    DoubleFunction(boost::function<void()> first, boost::function<void()> second)
        : mFirst(first), mSecond(second) {}

    void operator()() {
        mFirst();
        mSecond();
    }

private:
    boost::function<void()> mFirst;   // +0x00
    boost::function<void()> mSecond;  // +0x14
};

// Switches the effect that uses +0x240 to +0x260 of atn::RenderConfig and keeps its other settings.
static inline void SetRenderEffect(GameTask::Unk56A8& param, int enable) {
    atn::RenderConfig* config = atn::RenderConfig::instance_;
    param.mUnk00 = config->mUnk240;
    param.mUnk04 = config->mUnk244;
    param.mUnk08 = config->mUnk248;
    param.mUnk0C = config->mUnk24C;
    param.mUnk10 = config->mUnk250;
    param.mUnk14 = config->mUnk254;
    param.mUnk18 = config->mUnk258;
    param.mUnk1C = config->mUnk25C;
    param.mUnk20 = config->mUnk260;
    param.mUnk00 = enable;
    config->mUnk240 = param.mUnk00;
    config->mUnk244 = param.mUnk04;
    config->mUnk248 = param.mUnk08;
    config->mUnk24C = param.mUnk0C;
    config->mUnk250 = param.mUnk10;
    config->mUnk254 = param.mUnk14;
    config->mUnk258 = param.mUnk18;
    config->mUnk25C = param.mUnk1C;
    config->mUnk260 = param.mUnk20;
}


ControlStickByQuark::ControlStickByQuark(CharaTask* owner, EnemyQuarkStand* quark)
    : ControlBase(owner), mUnk08(quark), mUnk0C(false), mUnk0D(false), mUnk0E(false), mUnk10(30) {
    mOwner->mActionMode = 0;
    mOwner->mUnk560 = 0x53;
}

int ControlStickByQuark::VFunc01() {
    int result = 0;
    EnemyQuarkStand* quark = mUnk08;
    atn::Model& model = mOwner->mModel;
    if (mUnk0D) {
        model.SetMotionSpeed(0, model.GetMotionFrame(0) < 60.0f ? 0.5f : 1.0f);
        if (mUnk0E) {
            if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
                result = 1;
            }
        } else {
            if (mOwner->mType == 0) {
                GameUI::instance_->mUnk728 = 1;
                if (fn_8012476C(&Config::instance_->mUnk48C, 0x22) != 0) {
                    mUnk10--;
                    if (mUnk10 <= 0) {
                        mUnk0C = true;
                    }
                }
            }
            if (mUnk0C && model.GetMotionFrame(0) >= 86.0f) {
                quark->mUnk17EC = true;
                result = 1;
            }
            if (!mUnk0C && model.GetMotionFrame(0) >= 88.0f) {
                mUnk0E = true;
                mOwner->SetPosition(mOwner->GetUnkF1C()->GetTranslation());
                mOwner->SetRotation(GetRotation(-mUnk08->fn_8014052C()));
                mOwner->mUnkF1C = 0;
            }
        }
    }
    switch (quark->mActionMode) {
        case 14:
        case 15:
        case 16:
            result = 1;
            break;
    }
    if (mOwner->mUnkF1C != 0) {
        mOwner->SetPosition(mOwner->GetUnkF1C()->GetTranslation());
    }
    if (result && mOwner->mUnkF1C != 0) {
        mOwner->SetPosition(mOwner->GetUnkF1C()->GetTranslation());
        mOwner->SetRotation(GetRotation(-mUnk08->fn_8014052C()));
        mOwner->mUnkF1C = 0;
    }
    return result;
}

void ControlStickByQuark::fn_80192FB4() {
    mUnk0D = true;
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x217, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    model.SetMotionFrame(0, 28.0f);
    mOwner->mUnkF1C = mUnk08->mModel.GetNodeMatrix("rightwepoint");
}

boost::function<void()> ControlStickByQuark::VFunc02() const {
    if (mUnk0C) {
        EnemyQuarkStand* quark = mUnk08;
        atn::Vector3 direction(quark->mPosition - mOwner->mPosition);
        direction.y = 0.0f;
        direction.fn_800F7FF0();
        if (quark->mUnk17F0 == 0) {
            direction = direction.fn_8013C394(atn::Vector3(0.0f, -1.0f, 0.0f));
        } else {
            direction = direction.fn_8013C394(atn::Vector3(0.0f, 1.0f, 0.0f));
        }
        return boost::bind(&CharaTask::fn_80155790, mOwner, direction);
    }
    return boost::bind(&CharaTask::fn_8015ECC4, mOwner);
}

void ControlStickByQuark::VFunc05() { mOwner->mUnkF1C = 0; }

ControlThrust::ControlThrust(CharaTask* owner, CharaTask* target, atn::Vector3 offset, int d)
    : ControlBase(owner), mUnk18(target), mUnk1C(d), mUnk20(0), mUnk24(0) {
    mOwner->mActionMode = 0;
    mOwner->mUnk560 = 0x4B;
    float angle = target->mRotation.y;
    atn::Vector3 position(offset);
    position.fn_80011410(atn::RotMatrixY(angle));
    position += target->mPosition;
    mUnk14 = (PI + angle - mOwner->mRotation.y) / 24.0f;
    GameCamera& camera = GameTask::instance_->mCamera;
    camera.mUnk960 = camera.mCamera.GetPosition() - camera.mCamera.GetTarget();
    atn::Vector3 move;
    move = position - mOwner->mPosition;
    mUnk08 = move / 24.0f;
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x20B, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->fn_803EA77C(mOwner, 0x20, 0, 1.0f, 10.0f);
    }
}

inline bool ControlThrust::CanRepeat() const { return mUnk1C != 0 && mUnk20 < 2 && mUnk18 != 0; }

inline void ControlThrust::Hit(const atn::Vector3& position, const atn::Vector3& rotation) {
    BattleTask* battle = BattleTask::instance_;
    battle->Explode(mOwner, db::GetSkill(0xCC), battle->GetHitId(), position, rotation, 0.0f, 0, 30, -1, -1, 1.0f);
}

int ControlThrust::VFunc01() {
    atn::Model& model = mOwner->mModel;
    atn::Vector3 position(mOwner->GetPosition());
    atn::Vector3 rotation(mOwner->GetDirection());
    if (mUnk24 != 0) {
        if (mUnk1C != 0 && mUnk20 < 2 && mUnk18 != 0 && mUnk18->IsUnkD() && GameUI::instance_ != 0) {
            GameUI::Unk764 help(6, 0x10);
            help.mUnk18 = 1;
            GameUI::instance_->mUnk764 = help;
        }
        if (model.GetMotionFrame(0) <= 42.0f) {
            model.SetMotionSpeed(0, 1.0f);
            mUnk24 = 0;
        }
    } else if (model.GetMotionFrame(0) >= 0.0f && model.GetMotionFrame(0) < 24.0f) {
        GameTask::instance_->mCamera.mUnk958 = model.GetMotionFrame(0) / 24.0f;
        position += mUnk08;
        rotation.y += mUnk14;
    } else if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0) - 24.0f &&
               model.GetMotionFrame(0) <= model.GetMotionEndFrame(0)) {
        GameTask::instance_->mCamera.mUnk958 = (model.GetMotionEndFrame(0) - model.GetMotionFrame(0)) / 24.0f;
        position.x -= 1.1f * mUnk08.x;
        position.y -= mUnk08.y;
        position.z -= 1.1f * mUnk08.z;
        rotation.y -= mUnk14;
    } else {
        GameTask::instance_->mCamera.mUnk958 = 1.0f;
        if (model.GetMotionFrame(0) > 54.0f && model.GetMotionFrame(0) <= 55.0f) {
            Hit(mOwner->GetPosition(), mOwner->GetDirection());
            GameTask::instance_->mCamera.SetShake(10, 0.3f, 0.3f);
            if (mUnk20 >= 1) {
                atn::SE::Play("SE_SP009_002", mOwner->GetPosition(), 1.5f, 0, -1);
            }
        }
        bool repeat = CanRepeat() && mUnk18->IsUnkD();
        if (repeat) {
            if (model.GetMotionFrame(0) > 42.0f && model.GetMotionFrame(0) <= 75.0f && repeat &&
                GameUI::instance_ != 0) {
                GameUI::Unk764 help(6, 0x10);
                help.mUnk18 = 1;
                GameUI::instance_->mUnk764 = help;
            }
            if (model.GetMotionFrame(0) > 55.0f && model.GetMotionFrame(0) <= 75.0f &&
                atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
                mUnk20++;
                mUnk24 = 1;
                model.SetMotionSpeed(0, -1.5f);
                atn::SE::Play("SE_UICOM_011", 1.0f, 0, -1);
                if (GameUI::instance_ != 0) {
                    fn_803E3384(GameUI::instance_);
                }
            }
        }
        if (mUnk18 != 0 && (mUnk18->mStatus.mUnk0C & 0x20) == 0x20) {
            GameTask* task = GameTask::instance_;
            if (model.GetMotionFrame(0) > 42.0f && model.GetMotionFrame(0) <= 75.0f) {
                GameTask::Unk56A8 param;
                SetRenderEffect(param, 1);
                atn::RenderConfig::instance_->mFrameStep = 0.4f;
                task->mCamera.SetTarget(mOwner);
                task->mCamera.mUnk95C = 0.3f * ((model.GetMotionFrame(0) - 42.0f) / 35.0f) + 1.0f;
            } else {
                GameTask::Unk56A8 param;
                SetRenderEffect(param, 0);
                atn::RenderConfig::instance_->mFrameStep = 1.0f;
                task->mCamera.SetTarget(0);
                task->mCamera.mUnk95C = 1.0f;
            }
        }
    }
    mOwner->SetPosition(position);
    mOwner->SetRotation(rotation);
    return model.GetMotionFrame(0) >= model.GetMotionEndFrame(0);
}

ControlThrustForCrab::ControlThrustForCrab(CharaTask* owner, CharaTask* target) : ControlBase(owner) {
    mOwner->mActionMode = 0;
    mOwner->mUnk560 = 0x4C;
    atn::Vector3 position(atn::Vector3(0.0f, -20.451f, 0.0f) + target->mPosition);
    atn::Vector3 move;
    move = position - mOwner->GetPosition();
    mUnk08 = move * 0.025f * 1.5f;
    move = mOwner->GetPosition() - position;
    mUnk14 = move * 0.04f;
    atn::Vector3 rotation(owner->mRotation);
    rotation = GetRotation(position - mOwner->GetPosition());
    mOwner->SetRotation(rotation);
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x20E, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.5f);
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->fn_803EA77C(mOwner, 0x20, 0, 1.0f, 10.0f);
    }
}

inline void ControlThrustForCrab::Hit(const atn::Vector3& position, const atn::Vector3& rotation) {
    BattleTask* battle = BattleTask::instance_;
    battle->Explode(mOwner, db::GetSkill(0xD1), 1000, position, rotation, 0.0f, 0, 30, -1, -1, 1.0f);
}

int ControlThrustForCrab::VFunc01() {
    atn::Model& model = mOwner->mModel;
    atn::Vector3 position(mOwner->GetPosition());
    if (model.GetMotionFrame(0) >= 0.0f && model.GetMotionFrame(0) < 40.0f) {
        model.SetMotionSpeed(0, 1.5f);
        position += mUnk08;
    } else if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0) - 25.0f &&
               model.GetMotionFrame(0) <= model.GetMotionEndFrame(0)) {
        model.SetMotionSpeed(0, 1.0f);
        position += mUnk14;
    } else {
        model.SetMotionSpeed(0, 1.0f);
    }
    mOwner->SetPosition(position);
    if (model.GetMotionFrame(0) >= 41.0f && model.GetMotionFrame(0) < 43.0f) {
        Hit(mOwner->GetPosition(), mOwner->mRotation);
        GameTask::instance_->mCamera.SetShake(10, 0.3f, 0.3f);
    }
    return model.GetMotionFrame(0) >= model.GetMotionEndFrame(0);
}

ControlThrustForKraken::ControlThrustForKraken(CharaTask* owner, Em302Kraken* target, const atn::Vector3 position)
    : ControlBase(owner) {
    mOwner->mActionMode = 0;
    mOwner->mUnk560 = 0x4D;
    if (target->mUnk60->mUnk24 == 30) {
        atn::EffectManager::instance_->PlayEfp(target->mUnk15F4, &mOwner->mUnk648->mModel, 1.0f);
    }
    mUnk08 = position;
    mUnk08.y = 70.0f + target->mPosition.y;
    mUnk14 = target->mPosition;
    mUnk14.y = 70.0f + target->mPosition.y;
    atn::Vector3 direction(mUnk08 - mUnk14);
    direction.y = 0.0f;
    direction.fn_800F7FF0();
    mUnk20 = mUnk14 + direction * 30.0f;
    mUnk2C = direction;
    mUnk38 = direction;
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x20D, 1.0f, 0, 1, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    model.SetMotionFrame(0, 23.0f);
    if (GameVoice::instance_ != 0) {
        GameVoice::instance_->fn_803EA77C(mOwner, 0x20, 0, 1.0f, 10.0f);
    }
}

inline void ControlThrustForKraken::Hit(const atn::Vector3& position, const atn::Vector3& rotation) {
    BattleTask* battle = BattleTask::instance_;
    battle->Explode(mOwner, db::GetSkill(0xD5), 1000, position, rotation, 0.0f, 0, 30, -1, -1, 1.0f);
}

int ControlThrustForKraken::VFunc01() {
    atn::Model& model = mOwner->mModel;
    float frame = model.GetMotionFrame(0);
    atn::Vector3 position(mOwner->mPosition);
    atn::Vector3 rotation(mOwner->mRotation);
    if (frame > 23.0f && frame <= 62.0f) {
        mOwner->mUnkF1C = 0;
        float rate = (model.GetMotionFrame(0) - 23.0f) / 39.0f;
        position = atn::Lerp(mUnk08 - mUnk38 * 45.0f, mUnk14, rate);
        rotation = atn::Lerp(mUnk2C, mUnk38, rate);
        atn::DirectionToRotation(rotation);
    } else if (model.GetMotionFrame(0) > 62.0f && model.GetMotionFrame(0) <= 112.0f) {
        position = mUnk14;
    } else if (model.GetMotionFrame(0) > 112.0f && model.GetMotionFrame(0) <= 153.0f) {
        position = atn::Lerp(mUnk14, mUnk20, (model.GetMotionFrame(0) - 112.0f) / 41.0f);
    }
    mOwner->SetPosition(position);
    mOwner->SetRotation(rotation);
    if (model.GetMotionFrame(0) >= 48.0f && model.GetMotionFrame(0) < 50.0f) {
        Hit(model.GetNodeMatrix("rightwepoint")->GetTranslation(), mOwner->mRotation);
    }
    return model.GetMotionFrame(0) >= model.GetMotionEndFrame(0);
}

atn::Vector3 ControlThrustForKraken::VFunc03() const {
    return mUnk14 + (mUnk14 - mUnk08).GetNormalize() * 30.0f;
}

ControlThrustForQuarkStand::ControlThrustForQuarkStand(CharaTask* owner, CharaTask* target, int kind)
    : ControlBase(owner), mUnk08(target), mUnk0C(kind), mUnk28(0) {
    mOwner->mUnk560 = 0x89;
    atn::Model& model = mOwner->mModel;
    int motion = 0x215;
    if (mUnk0C == 2) {
        motion = 0x216;
    }
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, motion, 1.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    mUnk1C = mOwner->mPosition;
    mUnk10 = target->mPosition;
    if (mUnk0C == 2) {
        atn::Vector3 direction(mUnk1C - mUnk10);
        direction.y = 0.0f;
        direction.fn_800F7FF0();
        mOwner->SetRotation(GetRotation(direction));
        mUnk10 += direction * 30.0f;
    } else {
        atn::Vector3 direction(mUnk1C - mUnk10);
        direction.y = 0.0f;
        direction.fn_800F7FF0();
        mOwner->SetRotation(GetRotation(direction));
    }
    mUnk2C = mOwner->fn_8014052C();
}

inline void ControlThrustForQuarkStand::Hit(const db::Skill* skill, const atn::Vector3& position,
                                            const atn::Vector3& rotation) {
    BattleTask* battle = BattleTask::instance_;
    battle->Explode(mOwner, skill, battle->GetHitId(), position, rotation, 0.0f, 0, 30, -1, -1, 1.0f);
}

int ControlThrustForQuarkStand::VFunc01() {
    atn::Model& model = mOwner->mModel;
    float frame = model.GetMotionFrame(0);
    if (frame <= 20.0001f) {
        if (mUnk0C != 2) {
            atn::Vector3 position(LerpVector(mUnk1C, mUnk10, frame / 20.0f));
            mOwner->SetPosition(position);
        } else {
            atn::Vector3 position(mUnk10);
            mOwner->SetPosition(position);
        }
        atn::RenderConfig::instance_->mUnk240 = 1;
    } else if (mUnk0C == 2) {
        atn::RenderConfig::instance_->mUnk240 = !(frame >= 180.0f);
        if (model.GetMotionFrame(0) >= 120.0f && model.GetMotionFrame(0) < 165.0f) {
            float speed = atn::RenderConfig::instance_->mFrameStep - 0.05f;
            atn::RenderConfig::instance_->mFrameStep = 0.3f > speed ? 0.3f : speed;
            if (mUnk28 == 0 && model.GetMotionFrame(0) >= 130.0f) {
                mUnk28 = 1;
            }
        } else {
            atn::RenderConfig::instance_->mFrameStep = 1.0f;
        }
    } else if (frame <= 26.0001f) {
    } else if (frame <= 60.0001f) {
        atn::RenderConfig::instance_->mUnk240 = 0;
        atn::RenderConfig::instance_->mFrameStep = 1.0f;
        if (mUnk28 == 0 && model.GetMotionFrame(0) > 55.0f) {
            mUnk28 = 1;
            mOwner->fn_8016DA4C();
            const db::Skill* skill = mOwner->GetSkill();
            atn::Vector3 position(model.GetNodeMatrix("rightwepoint")->GetTranslation());
            Hit(skill, position, mOwner->mRotation);
        }
    } else if (frame > 90.0001f) {
        atn::Vector3 position(mOwner->mPosition);
        position += mUnk2C * (55.0f / 30.0f);
        mOwner->SetPosition(position);
        atn::Vector3 rotation(mOwner->mRotation);
        rotation.y = atn::NormalizeAngle(rotation.y + PI / (model.GetMotionEndFrame(0) - 90.0f));
        mOwner->SetRotation(rotation);
    }
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        mOwner->mUnk570 = 0.0f;
        mOwner->mUnk574 = lbl_807C7030;
        return 1;
    }
    return 0;
}

void ControlThrustForQuarkStand::VFunc05() {
    atn::RenderConfig::instance_->mFrameStep = 1.0f;
    atn::RenderConfig::instance_->mUnk240 = 0;
}

ControlThrustForGhoul::ControlThrustForGhoul(CharaTask* owner, CharaTask* target, const char* node)
    : ControlBase(owner), mUnk08(target), mUnk34(15.0f), mUnk38(false), mUnk39(false) {
    mOwner->mUnk560 = 0x51;
    mUnk28 = mOwner->mPosition;
    mUnk1C = mUnk08->mPosition;
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x20A, 1.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    atn::Vector3 direction(mUnk1C - mUnk28);
    direction.y = 0.0f;
    mOwner->SetRotation(GetRotation(direction));
    mUnk10 = mUnk28;
}

int ControlThrustForGhoul::VFunc01() {
    atn::Model& model = mOwner->mModel;
    mUnk34 -= atn::RenderConfig::instance_->mFrameStep * model.GetMotionSpeed(0);
    float frame = model.GetMotionFrame(0);
    if (frame <= 15.0001f) {
        float speed = atn::RenderConfig::instance_->mFrameStep - 0.05f;
        atn::RenderConfig::instance_->mFrameStep = 0.5f > speed ? 0.5f : speed;
        atn::RenderConfig::instance_->mUnk240 = 1;
        float rate = model.GetMotionFrame(0) / 15.0f;
        atn::Vector3 target(mUnk08->GetPosition());
        atn::Vector3 position(atn::Lerp(mUnk28, target, rate));
        mOwner->SetPosition(position);
        mUnk10 = position;
        mUnk10.y += 20.0f * rate;
    } else if (frame <= 65.0001f) {
        atn::RenderConfig::instance_->mUnk240 = 0;
        atn::RenderConfig::instance_->mFrameStep = 1.0f;
        if (!mUnk38 && model.GetMotionFrame(0) > 30.0f) {
            mUnk38 = true;
            mOwner->fn_8016DA4C();
            const db::Skill* skill = mOwner->GetSkill();
            atn::Vector3 position(model.GetNodeMatrix("rightwepoint")->GetTranslation());
            BattleTask* battle = BattleTask::instance_;
            battle->Explode(mOwner, skill, battle->GetHitId(), position, mOwner->GetDirection(), 0.0f, 0, 30, -1, -1, 1.0f);
            GameTask::instance_->mCamera.SetShake(6, 0.0f, 2.0f);
        }
        mUnk10 = mOwner->GetPosition();
        mUnk10.y += 20.0f;
    } else if (frame <= 80.0001f) {
        if (!mUnk39) {
            atn::Vector3 move(mOwner->fn_8014052C() * -25.0f);
            mUnk1C = mOwner->GetPosition() + move;
            atn::Vector3 start(mOwner->GetPosition());
            start.y += 10.0f;
            atn::Vector3 end(start + move);
            atn::ColliEntry entry;
            if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000000, 0, 0)) {
                move = mOwner->fn_8014052C() * -25.0f;
                move.fn_80011410(atn::RotMatrixY(0.9424779f));
                mUnk1C = mOwner->GetPosition() + move;
                end = start + move;
                if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000000, 0, 0)) {
                    move = mOwner->fn_8014052C() * -25.0f;
                    move.fn_80011410(atn::RotMatrixY(-0.9424779f));
                    mUnk1C = mOwner->GetPosition() + move;
                    end = start + move;
                    if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000000, 0, 0)) {
                        move = mOwner->fn_8014052C() * -20.0f;
                        mUnk1C = mOwner->GetPosition() + move;
                    }
                }
            }
            start = mUnk1C;
            end = mUnk1C;
            start.y += 10.0f;
            end.y -= 10.0f;
            if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000000, 0, 0)) {
                mUnk1C = entry.mUnk04;
            }
            mUnk28 = mOwner->GetPosition();
            mUnk39 = true;
        }
        float rate = 1.0f - (model.GetMotionFrame(0) - 65.0f) / 15.0f;
        mOwner->SetPosition(atn::Lerp(mUnk1C, mUnk28, rate));
        mUnk10 = atn::Lerp(mOwner->GetPosition(), mUnk08->GetPosition(), rate);
        mUnk10.y += 20.0f * rate;
    } else {
        mUnk10 = mOwner->GetPosition();
    }
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        mOwner->mUnk570 = 0.0f;
        mOwner->mUnk574 = lbl_807C7030;
        return 1;
    }
    return 0;
}

atn::Vector3 ControlThrustForGhoul::VFunc03() const { return mUnk10; }

void ControlThrustForGhoul::VFunc14() {}

void ControlThrustForGhoul::VFunc05() {
    atn::RenderConfig::instance_->mFrameStep = 1.0f;
    atn::RenderConfig::instance_->mUnk240 = 0;
}

ControlThrustForCocoon::ControlThrustForCocoon(CharaTask* owner, CharaTask* target, int skillId)
    : ControlBase(owner), mUnk24(target), mUnk28(skillId), mUnk2C(false) {
    mOwner->mActionMode = 0;
    mOwner->mUnk560 = 0x4F;
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x212, 0.0f, 0, 1, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    mUnk20 = atn::NormalizeAngle(PI + target->mRotation.y);
    mUnk08 = target->mPosition;
    mUnk14 = mOwner->mPosition;
}

inline void ControlThrustForCocoon::Hit(const atn::Vector3& position, const atn::Vector3& rotation) {
    BattleTask* battle = BattleTask::instance_;
    battle->Explode(mOwner, db::GetSkill(mUnk28), battle->GetHitId(), position, rotation, 0.0f, 0, 30, -1, -1, 1.0f);
}

int ControlThrustForCocoon::VFunc01() {
    atn::Model& model = mOwner->mModel;
    float frame = model.GetMotionFrame(0);
    atn::Vector3 position(mOwner->mPosition);
    atn::Vector3 rotation(mOwner->mRotation);
    if (frame < 25.0f) {
        position = LerpVector(mUnk14, mUnk08, frame / 30.0f);
        rotation.y += 0.1f * atn::NormalizeAngle(mUnk20 - rotation.y);
    } else if (frame > 175.0f) {
        float rate = (frame - 175.0f) / 50.0f;
        rate = 1.0f < rate ? 1.0f : rate;
        position = LerpVector(mUnk08, mUnk14, rate);
    } else {
        position = mUnk08;
        rotation.y = mUnk20;
        GameTask::instance_->mCamera.mUnk958 = 1.0f;
        if (!mUnk2C && model.GetMotionFrame(0) > 140.0f) {
            mUnk2C = true;
            Hit(model.GetNodeMatrix("rightwepoint")->GetTranslation(), mOwner->mRotation);
        }
    }
    rotation.x = atn::NormalizeAngle(rotation.x);
    rotation.y = atn::NormalizeAngle(rotation.y);
    rotation.z = atn::NormalizeAngle(rotation.z);
    mOwner->SetPosition(position);
    mOwner->SetRotation(rotation);
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        return 1;
    }
    if ((mUnk24->mStatus.mUnk0C & 0x20) != 0x20 && model.GetMotionFrame(0) >= 240.0f) {
        return 1;
    }
    return 0;
}

ControlAbsorbed::ControlAbsorbed(CharaTask* owner) : ControlBase(owner) {
    mOwner->mActionMode = 0;
    mOwner->mUnk560 = 0x41;
    mOwner->fn_8016DA4C();
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x20C, 0.0f, 1, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

int ControlAbsorbed::VFunc01() { return 0; }

int ControlStickSword::VFunc01() {
    if (mUnk08->mModel.GetMotionFrame(0) >= mUnk08->mModel.GetMotionEndFrame(0)) {
        mUnk08->SetDead();
        return 1;
    }
    return 0;
}

int ControlStickSwordSp::VFunc01() {
    atn::Model& model = mOwner->mModel;
    switch (mUnk18) {
        case 0:
            if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
                model.mUnk34C = 1;
                model.mMotionSets[0].mUnk20 = 1.0f;
                model.SetMotion(0, 0x211, 0.0f, 0, 0, 0.1f, 1);
                model.SetMotionSpeed(0, 1.0f);
                BulletParam param(mUnk14->GetParam());
                const atn::EfpFile* efp = fn_800EFBC4(param.mSkill->mId);
                if (efp != 0) {
                    atn::EffectManager::instance_->PlayEfp(*efp, &model, 1.0f);
                }
                mUnk14->vfunc1(0, 1);
                mUnk18 = 1;
            }
            break;
        case 1:
            if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
                mOwner->SetDead();
                return 1;
            }
            break;
    }
    return 0;
}

int ControlStickSwordSp::fn_80196C68() {
    int result = 0;
    atn::Model& model = mOwner->mModel;
    if (mUnk18 == 1 && model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        result = 1;
    }
    return result;
}

int ControlMatHoldGuard::VFunc01() {
    if ((mOwner->mStatus.mUnk0C & 0x20) == 0x20) {
        mOwner->SetDead();
        return 1;
    }
    atn::Model& model = mOwner->mModel;
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        atn::RenderConfig::instance_->mFrameStep = 1.0f;
        return 1;
    }
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0) - 8.0f) {
        float speed = model.GetMotionSpeed(0) - 0.1f;
        model.SetMotionSpeed(0, 0.05f > speed ? 0.05f : speed);
    }
    if (mOwner->mType == 0) {
        GameUI::instance_->mUnk738 = 1;
        if (mUnk0C > 0 && fn_801231D0(&Config::instance_->mUnk48C, 0) != 0) {
            mUnk0C--;
        }
    }
    atn::Matrix3x4 matrix(*mUnk08);
    matrix = matrix * TransMatrix(atn::Vector3(-5.0f, 0.0f, -9.0f));
    atn::Vector3 target(atn::GetTranslation(matrix));
    atn::Vector3 direction;
    CharaTask* owner = mOwner;
    atn::Vector3 position(atn::Lerp(owner->mPosition, target, 0.2f));
    owner->SetPosition(position);
    matrix.m[0][3] = 0.0f;
    matrix.m[1][3] = 0.0f;
    matrix.m[2][3] = 0.0f;
    const atn::Vector3 forward(0.0f, 0.0f, 1.0f);
    direction = forward;
    PSMTXMultVec(matrix.m, (const Vec*)&direction, (Vec*)&direction);
    atn::Vector3 rotation(GetRotation(direction));
    mOwner->SetRotation(rotation);
    if (mUnk0C <= 0) {
        atn::RenderConfig::instance_->mFrameStep = 1.0f;
        return 1;
    }
    return 0;
}

boost::function<void()> ControlMatHoldGuard::VFunc02() const {
    if (mUnk0C <= 0) {
        return boost::bind(&CharaTask::fn_8015DEC0, mOwner, -mOwner->fn_8014052C());
    }
    return ControlBase::VFunc02();
}

void ControlMatHoldGuard::VFunc05() { atn::RenderConfig::instance_->mFrameStep = 1.0f; }

ControlMatHoldPre::ControlMatHoldPre(CharaTask* owner, CharaTask* holder) : ControlBase(owner), mUnk08(holder) {
    mOwner->mActionMode = 0;
    mOwner->mUnk560 = 0x6E;
    mOwner->fn_8016DA4C();
    if (mOwner->GetUnk12A7_40()) {
        mOwner->fn_80155DAC(0);
    }
    if (mOwner->GetUnk12A4_80()) {
        mOwner->fn_801539E0();
    }
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotionSpeed(0, mUnk08->mModel.GetMotionSpeed(0));
    model.SetMotion(0, 0x21C, 0.0f, 0, 0, 0.1f, 1);
}

int ControlMatHoldPre::VFunc01() {
    atn::Model& model = *mOwner->GetModel();
    model.SetMotionSpeed(0, mUnk08->mModel.GetMotionSpeed(0));
    if ((mOwner->mStatus.mUnk0C & 0x20) == 0x20) {
        mOwner->SetDead();
        return 1;
    }
    atn::Vector3 direction(mUnk08->mPosition - mOwner->mPosition);
    direction.y = 0.0f;
    atn::DirectionToRotation(direction);
    atn::Vector3 rotation;
    rotation = mOwner->mRotation;
    rotation.y += 0.3f * atn::NormalizeAngle(direction.y - rotation.y);
    mOwner->SetRotation(rotation);
    return 0;
}

ControlMatHold::ControlMatHold(CharaTask* owner, const atn::Matrix3x4* node)
    : ControlBase(owner), mUnk08(node), mUnk0C(20) {
    mOwner->mActionMode = 0;
    mOwner->mUnk560 = 0x6E;
    mOwner->fn_8016DA4C();
    if (mOwner->GetUnk12A7_40()) {
        mOwner->fn_80155DAC(0);
    }
    if (mOwner->GetUnk12A4_80()) {
        mOwner->fn_801539E0();
    }
    atn::Model& model = mOwner->mModel;
    mOwner->mUnkF1C = mUnk08;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotionSpeed(0, 1.0f);
    model.SetMotion(0, 0x21D, 0.0f, 1, 0, 0.1f, 1);
}

int ControlMatHold::VFunc01() {
    if ((mOwner->mStatus.mUnk0C & 0x20) == 0x20) {
        mOwner->mUnkF1C = 0;
        mOwner->SetDead();
        return 1;
    }
    if (mOwner->mType == 0) {
        GameUI::instance_->mUnk738 = 1;
        if (mUnk0C > 0 && fn_801231D0(&Config::instance_->mUnk48C, 0) != 0) {
            mUnk0C--;
        }
    }
    if (mUnk0C <= 0) {
        VFunc05();
        return 1;
    }
    return 0;
}

boost::function<void()> ControlMatHold::VFunc02() const {
    if (mUnk0C <= 0) {
        return boost::bind(&CharaTask::fn_8015DEC0, mOwner, -mOwner->fn_8014052C());
    }
    return ControlBase::VFunc02();
}

void ControlMatHold::VFunc05() {
    if (mOwner->mUnkF1C != 0) {
        atn::Vector3 direction(atn::GetRotationMatrix(*mOwner->mUnkF1C) * atn::Vector3(0.0f, 0.0f, 1.0f));
        mOwner->SetRotation(GetRotation(direction));
        mOwner->fn_80144710();
    }
    mOwner->mUnkF1C = 0;
}

ControlMatHoldRelease::ControlMatHoldRelease(CharaTask* owner) : ControlBase(owner) {
    mOwner->mUnk560 = 0x70;
    if (mOwner->mUnkF1C != 0) {
        atn::Vector3 direction(atn::GetRotationMatrix(*mOwner->mUnkF1C) * atn::Vector3(0.0f, 0.0f, 1.0f));
        mOwner->SetRotation(GetRotation(direction));
        mOwner->fn_80144710();
    }
    mOwner->mUnkF1C = 0;
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x1DE, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

int ControlMatHoldRelease::VFunc01() {
    atn::Model& model = mOwner->mModel;
    if (model.GetMotionFrame(0) < 25.0f) {
        atn::Vector3 direction(-mOwner->fn_8014052C());
        mOwner->fn_80198514(direction * 0.33f);
    }
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        return 1;
    }
    return 0;
}

ControlMatHoldDamage::ControlMatHoldDamage(CharaTask* owner) : ControlBase(owner) {
    mOwner->mUnk560 = 0x6F;
    if (mOwner->mUnkF1C != 0) {
        atn::Vector3 direction(atn::GetRotationMatrix(*mOwner->mUnkF1C) * atn::Vector3(0.0f, 0.0f, 1.0f));
        mOwner->SetRotation(GetRotation(direction));
        mOwner->fn_80144710();
    }
    mOwner->mUnkF1C = 0;
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x21E, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

int ControlMatHoldDamage::VFunc01() {
    CharaTask* owner = mOwner;
    atn::Model& model = owner->mModel;
    if (model.GetMotionFrame(0) < 64.0f) {
        atn::Vector3 move(0.0f, -98.1f / (float)(Config::instance_->mUnk030 * Config::instance_->mUnk030), -0.46875f);
        move.fn_80011410(atn::EulerMatrix(owner->mRotation));
        atn::ColliEntry entry;
        atn::Sphere sphere(mOwner->fn_80176548(mOwner->mPosition));
        lbl_8087EE98->fn_8004D388(&entry, sphere.mCenter, move, sphere.mRadius, 0x80000000, &mOwner->mColliCapsule, 0);
        atn::Vector3 position(entry.mPosition);
        position -= mOwner->mUnk5A4;
        position.y -= sphere.mRadius;
        mOwner->SetPosition(position);
    }
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        DamageResult result;
        result.mKind = 1;
        result.mAmount = 10000;
        atn::Vector3 position(mOwner->mPosition);
        position += atn::Vector3(0.0f, 15.0f, 0.0f);
        BattleTask::instance_->fn_80108C10(result, position, 0, mOwner, 0, 0);
        mOwner->SetDead();
        return 1;
    }
    return 0;
}

ControlThrown::ControlThrown(CharaTask* owner, const atn::Vector3& target, int time)
    : ControlBase(owner), mUnk08(target), mUnk20(time), mUnk28(15), mUnk2C(0) {
    mOwner->mUnk560 = 0x71;
    mOwner->fn_8016DA4C();
    if (mOwner->GetUnk12A7_40()) {
        mOwner->fn_80155DAC(0);
    }
    if (mOwner->GetUnk12A4_80()) {
        mOwner->fn_801539E0();
    }
    if (mOwner->GetUnk12A7_20()) {
        mOwner->SetUnk12A7_20(0);
    }
    float frames = (float)time;
    mUnk14 = (mUnk08 - mOwner->GetPosition()) / frames;
    mUnk14.y -= 0.5f * (frames * (0.5f * (-98.1f / (float)(Config::instance_->mUnk030 * Config::instance_->mUnk030))));
    atn::Vector3 direction((mUnk08 - mOwner->GetPosition()).GetNormalize());
    direction.y = 0.0f;
    mOwner->SetRotation(GetRotation(direction));
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotionSpeed(0, 1.0f);
    if (mOwner->HasUnk1208()) {
        model.SetMotion(0, 0x221, 0.0f, 1, 0, 0.1f, 1);
        mUnk24 = 0;
    } else {
        model.SetMotion(0, 0x220, 0.0f, 1, 0, 0.1f, 1);
        mUnk24 = 1;
    }
    if (GameVoice::instance_ != 0) {
        GameVoice::instance_->fn_803EA77C(mOwner, 0x10, 0, 1.0f, 10.0f);
    }
}

int ControlThrown::VFunc01() {
    atn::Model& model = mOwner->mModel;
    mOwner->SetPosition(mOwner->mPosition + mUnk14);
    int rate = Config::instance_->mUnk030;
    float gravity = 0.5f * (-98.1f / (float)(rate * rate));
    mUnk14.y += atn::RenderConfig::instance_->mFrameStep * gravity;
    mUnk20--;
    switch (mUnk24) {
        case 0:
            if (mUnk20 < 0) {
                if (mOwner->HasUnk1208()) {
                    gmk::Cannonball* ball = mOwner->mUnk1208;
                    mOwner->fn_801750FC();
                    gmk::ScriptParam param;
                    param.mState = 6;
                    param.mUnk14 = mUnk08;
                    param.mUnk10 = 0;
                    param.mUnk04 = 1;
                    ball->ScriptTrigger(&param);
                }
                return 1;
            }
            break;
        case 1:
            if (mOwner->mType == 0 && mUnk28 > 0 && mUnk20 > 30) {
                GameUI::instance_->mUnk728 = 1;
                if (fn_8012476C(&Config::instance_->mUnk48C, 0x22) != 0) {
                    mUnk28--;
                }
                if (mUnk28 <= 0) {
                    mUnk2C = 1;
                }
            }
            if (mUnk2C != 0 && model.GetMotionFrame(0) >= 30.0f) {
                model.mUnk34C = 1;
                model.mMotionSets[0].mUnk20 = 1.0f;
                model.SetMotionSpeed(0, 1.0f);
                model.SetMotion(0, 0x222, 0.0f, 0, 0, 0.1f, 1);
                mUnk24 = 2;
            }
            break;
        case 2:
            if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
                model.mUnk34C = 1;
                model.mMotionSets[0].mUnk20 = 1.0f;
                model.SetMotionSpeed(0, 1.0f);
                model.SetMotion(0, 0x68, 0.0f, 1, 0, 0.1f, 1);
                mUnk24 = 3;
            }
            break;
        case 3:
            if (mUnk20 < 0) {
                return 1;
            }
            break;
    }
    return 0;
}

atn::Vector3 ControlThrown::VFunc03() const { return mUnk08; }

ControlThrownAway::ControlThrownAway(CharaTask* owner, const atn::Matrix3x4* a, int b)
    : ControlBase(owner), mUnk08(a), mUnk0C(b) {
    mOwner->mUnk560 = 0x72;
    mOwner->mUnkF1C = mUnk08;
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x224, 0.0f, 1, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

ControlThrownAway::~ControlThrownAway() {
    if (mOwner != 0) {
        mOwner->SetUnkF1C(0);
    }
}

int ControlThrownAway::VFunc01() {
    if (mOwner->mUnkF1C != 0) {
        atn::Vector3 rotation(atn::GetRotationMatrix(*mOwner->mUnkF1C) * atn::Vector3(0.0f, 0.0f, 1.0f));
        atn::DirectionToRotation(rotation);
        rotation.x = rotation.z = 0.0f;
        mOwner->SetRotation(rotation);
        mOwner->SetPosition(mOwner->GetUnkF1C()->GetTranslation());
    }
    mUnk0C--;
    if (mUnk0C < 0) {
        return 1;
    }
    return 0;
}

atn::Vector3 ControlThrownAway::VFunc03() const {
    atn::Vector3 position(mOwner->mPosition);
    position.y -= 10.0f;
    return position;
}

ControlThrownAvoid::ControlThrownAvoid(CharaTask* owner, const atn::Matrix3x4* node, const atn::Vector3& a)
    : ControlBase(owner), mUnk08(node), mUnk0C(a) {
    mOwner->mUnk560 = 0x73;
    mOwner->mUnkF1C = mUnk08;
    if (mOwner->mUnkF1C != 0) {
        atn::Vector3 rotation(atn::GetRotationMatrix(*mOwner->mUnkF1C) * atn::Vector3(0.0f, 0.0f, 1.0f));
        atn::DirectionToRotation(rotation);
        rotation.x = rotation.z = 0.0f;
        mOwner->SetRotation(rotation);
        mOwner->SetPosition(mOwner->GetUnkF1C()->GetTranslation());
    }
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x223, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

int ControlThrownAvoid::VFunc01() {
    atn::Model& model = mOwner->mModel;
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        return 1;
    }
    if (model.GetMotionFrame(0) >= 8.0f) {
        mOwner->mUnkF1C = 0;
        float speed = PSVECMag((const Vec*)&mUnk0C);
        atn::Vector3 rotation(GetRotation(mUnk0C));
        fn_801426A4(mOwner, rotation, speed, 1.5f);
    } else if (mOwner->mUnkF1C != 0) {
        atn::Matrix3x4 matrix(*mOwner->mUnkF1C);
        matrix.m[0][3] = 0.0f;
        matrix.m[1][3] = 0.0f;
        matrix.m[2][3] = 0.0f;
        atn::Vector3 rotation;
        rotation = atn::Vector3(0.0f, 0.0f, 1.0f);
        PSMTXMultVec(matrix.m, (const Vec*)&rotation, (Vec*)&rotation);
        atn::DirectionToRotation(rotation);
        rotation.x = rotation.z = 0.0f;
        mOwner->SetRotation(rotation);
        CharaTask* owner = mOwner;
        owner->SetPosition(atn::GetTranslation(*owner->mUnkF1C));
    }
    return 0;
}

atn::Vector3 ControlThrownAvoid::VFunc03() const {
    atn::Vector3 position(0.0f, -5.0f, 0.5f);
    position.fn_80011410(atn::RotMatrixY(mOwner->mRotation.y));
    position += mOwner->mPosition;
    return position;
}

boost::function<void()> ControlThrownAvoid::VFunc02() const {
    return boost::bind(&CharaTask::SetProgramControl, mOwner, new (MEMORY_TAG_0, "", "", 0) ControlDropDown(mOwner, mUnk0C));
}

ControlCaughtSkelton::ControlCaughtSkelton(CharaTask* owner, CharaTask* holder) : ControlBase(owner), mUnk08(holder) {
    mOwner->mUnk560 = 0x71;
    mOwner->fn_8016DA4C();
    if (mOwner->GetUnk12A4_80()) {
        owner->fn_801539E0();
    }
    if (mOwner->GetUnk12A7_40()) {
        mOwner->fn_80155DAC(0);
    }
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotionSpeed(0, 1.0f);
    model.SetMotion(0, 0x28, 0.0f, 1, 0, 0.1f, 1);
    mUnk0C = mUnk08->mModel.GetNodeMatrix("rightwepoint");
    mOwner->SetPosition(mUnk0C->GetTranslation());
}

int ControlCaughtSkelton::VFunc01() {
    mOwner->SetPosition(mUnk0C->GetTranslation());
    mOwner->mRotation = mUnk08->mRotation;
    return 0;
}

ControlThrownSkelton::ControlThrownSkelton(CharaTask* owner, const atn::Vector3& target, const db::Skill* skill)
    : ControlBase(owner), mUnk08(skill), mUnk0C(target) {
    mOwner->mUnk560 = 0x71;
    mOwner->fn_8016DA4C();
    if (mOwner->GetUnk12A4_80()) {
        owner->fn_801539E0();
    }
    if (mOwner->GetUnk12A7_40()) {
        mOwner->fn_80155DAC(0);
    }
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotionSpeed(0, 1.0f);
    model.SetMotion(0, 2, 0.0f, 1, 0, 0.2f, 1);
    mUnk18 = mUnk0C - mOwner->GetPosition();
    mUnk18.fn_800F7FF0();
    atn::Vector3 rotation(GetRotation(mUnk18));
    rotation.x += 1.5707964f;
    mOwner->SetRotation(rotation);
    mOwner->mUnkF1C = 0;
}

int ControlThrownSkelton::VFunc01() {
    atn::ColliEntry entry;
    atn::Vector3 start(mOwner->GetPosition() + mUnk18 * 5.0f);
    atn::Vector3 end(mOwner->GetPosition() + mUnk18 * 30.0f);
    if (lbl_8087EE98->fn_8004ED34(&entry, start, end, mOwner->fn_80179D44(), &mOwner->mColliCapsule, 0)) {
        mOwner->SetPosition(entry.mUnk04);
        mUnk18.y = 0.0f;
        mOwner->SetRotation(GetRotation(mUnk18));
        BattleTask* battle = BattleTask::instance_;
        battle->Explode(mOwner, mUnk08, battle->GetHitId(), entry.mUnk04, mOwner->mRotation, 0.0f, 0, 30, -1, -1,
                        1.0f);
        return 1;
    }
    mOwner->SetPosition(mOwner->GetPosition() + mUnk18 * 10.0f);
    return 0;
}

boost::function<void()> ControlThrownSkelton::VFunc02() const {
    return boost::bind(&CharaTask::SetProgramControl, mOwner,
                       new (MEMORY_TAG_0, "", "", 0) ControlThrownBreakSkelton(mOwner));
}

ControlThrownBreakSkelton::ControlThrownBreakSkelton(CharaTask* owner) : ControlBase(owner) {
    mOwner->mUnk560 = 0x71;
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotionSpeed(0, 1.0f);
    model.SetMotion(0, 0x2E, 0.0f, 0, 0, 0.1f, 1);
}

int ControlThrownBreakSkelton::VFunc01() {
    if (mOwner->mModel.GetMotionFrame(0) >= mOwner->mModel.GetMotionEndFrame(0)) {
        return 1;
    }
    mOwner->ControlActionSub(0.0f, mOwner->mRotation, 1.0f, 0);
    return 0;
}

boost::function<void()> ControlThrownBreakSkelton::VFunc02() const {
    return boost::bind(&CharaTask::fn_8015EFAC, mOwner, 1);
}

ControlThreadCatch::ControlThreadCatch(CharaTask* owner, CharaTask* catcher, int playSound)
    : ControlBase(owner), mUnk08(0), mUnk0C(catcher), mUnk1C(90), mUnk24(playSound) {
    if (mOwner->mActionMode != 2) {
        mOwner->mActionMode = 0;
    }
    mOwner->mUnk560 = 0x74;
    mOwner->mColliCapsule.ClearFlags(1);
    mOwner->fn_8016DA4C();
    mOwner->fn_80164DCC(1);
    if (mOwner->GetUnk12A4_80()) {
        owner->fn_801539E0();
    }
    if (mOwner->GetUnk12A7_40()) {
        mOwner->fn_80155DAC(0);
    }
    mUnk10 = mOwner->GetPosition() - catcher->GetPosition();
    mUnk10.y = 0.0f;
    mUnk10.fn_800F7FF0();
    mUnk10 *= 15.0f;
    mOwner->fn_80198514(mUnk10);
    mOwner->SetRotation(GetRotation(mUnk10));
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x225, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

ControlThreadCatch::~ControlThreadCatch() { mUnk20.Stop(3, 0); }

int ControlThreadCatch::VFunc01() {
    if (mUnk08 == 0) {
        mOwner->fn_8013CB68(0.0f, GetRotation(mUnk10), mOwner->mMoveSpeed, 0);
        atn::Model& model = mOwner->mModel;
        if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
            model.mUnk34C = 1;
            model.mMotionSets[0].mUnk20 = 1.0f;
            model.SetMotion(0, 0x32, 0.0f, 1, 0, 0.1f, 1);
            model.SetMotionSpeed(0, 1.0f);
            mUnk08 = 1;
            mOwner->mUnk560 = 0x75;
            if (mUnk24 != 0) {
                mUnk20 = atn::SE::Play("SE_EM202_013", mOwner->mPosition, 1.0f, 0, -1);
            }
        }
    } else if (mUnk08 == 1) {
        if (mOwner->mType == 0) {
            GameUI::instance_->mUnk728 = 1;
            if (fn_8012476C(&Config::instance_->mUnk48C, 0x22) != 0) {
                mUnk1C -= 5;
            }
        }
        if (mUnk1C <= 0) {
            mOwner->mColliCapsule.SetFlags(1);
            return 1;
        }
        mUnk20.SetPosition(mOwner->mPosition);
    }
    return 0;
}

void ControlThreadCatch::VFunc05() { mOwner->mColliCapsule.SetFlags(1); }

boost::function<void()> ControlThreadCatch::VFunc02() const {
    return boost::bind(&CharaTask::SetProgramControl, mOwner, new (MEMORY_TAG_0, "", "", 0) ControlThreadRelease(mOwner));
}

ControlThreadDead::ControlThreadDead(CharaTask* owner, CharaTask* enemy) : ControlBase(owner), mUnk08(enemy) {
    mOwner->mUnk560 = 0x76;
    mOwner->mColliCapsule.ClearFlags(1);
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x226, 1.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    if (GameVoice::instance_ != 0) {
        GameVoice::instance_->fn_803EA77C(owner, 0xA, 0x1E, 1.0f, 10.0f);
    }
}

int ControlThreadDead::VFunc01() {
    if (mOwner->mModel.GetMotionFrame(0) >= mOwner->mModel.GetMotionEndFrame(0)) {
        mOwner->mColliCapsule.SetFlags(1);
        return 1;
    }
    return 0;
}

void ControlThreadDead::VFunc05() { mOwner->mColliCapsule.SetFlags(1); }

ControlThreadRelease::ControlThreadRelease(CharaTask* owner) : ControlBase(owner) {
    atn::Model& model = mOwner->mModel;
    if ((mOwner->mStatus.mUnk0C & 0x20) == 0x20) {
        model.mUnk34C = 1;
        model.mMotionSets[0].mUnk20 = 1.0f;
        model.SetMotion(0, 0x32, 0.0f, 1, 0, 0.1f, 1);
        model.SetMotionSpeed(0, 1.0f);
        mUnk08 = 1;
    } else {
        mOwner->mUnk560 = 0x77;
        model.mUnk34C = 1;
        model.mMotionSets[0].mUnk20 = 1.0f;
        model.SetMotion(0, 0x3C, 0.0f, 0, 0, 0.1f, 1);
        model.SetMotionSpeed(0, 1.0f);
        mUnk08 = 0;
    }
}

int ControlThreadRelease::VFunc01() {
    if (mUnk08 != 0) {
        return 1;
    }
    atn::Model& model = mOwner->mModel;
    return model.GetMotionFrame(0) >= model.GetMotionEndFrame(0);
}

ControlBoundShade::ControlBoundShade(CharaTask* owner, int time, int skillId, int count)
    : ControlBase(owner), mUnk08(0), mUnk0C(time), mUnk10(0), mUnk14(count), mUnk18(skillId) {
    mOwner->mUnk560 = 0x7A;
    if (mOwner->mType == 0) {
        mOwner->mPrevCtrlMode = 1;
    } else {
        mOwner->mPrevCtrlMode = 2;
    }
    if (mOwner->GetUnk12A4_80()) {
        mOwner->fn_801539E0();
    }
    if (mOwner->GetUnk12A7_40()) {
        mOwner->fn_80155DAC(0);
    }
    if (mOwner->GetUnk12A7_20()) {
        mOwner->SetUnk12A7_20(0);
    }
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x84, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

int ControlBoundShade::VFunc01() {
    atn::Model& model = mOwner->mModel;
    if (mUnk08 == 0) {
        if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
            mUnk08++;
            model.mUnk34C = 1;
            model.mMotionSets[0].mUnk20 = 1.0f;
            model.SetMotion(0, 0x1E4, 0.0f, 1, 0, 0.1f, 1);
            model.SetMotionSpeed(0, 1.0f);
        }
    } else {
        mUnk10++;
        if (mUnk10 > mUnk0C) {
            return 1;
        }
        if (mOwner->mType == 0) {
            GameUI::instance_->mUnk728 = 1;
            if (fn_8012476C(&Config::instance_->mUnk48C, 0x22) != 0) {
                mUnk14--;
            }
            if (mUnk14 <= 0) {
                return 1;
            }
        }
    }
    return 0;
}

boost::function<void()> ControlBoundShade::VFunc02() const {
    if (mUnk14 > 0) {
        return DoubleFunction(boost::bind(&CharaTask::fn_8016EB48, mOwner, false, false, false),
                              boost::bind(&CharaTask::fn_80164454, mOwner, mUnk18, mOwner, mOwner, 0));
    }
    return boost::bind(&CharaTask::SetControlMode, mOwner, mOwner->mPrevCtrlMode);
}

int ControlThrownSimple::VFunc01() {
    CharaTask* owner = mOwner;
    owner->mPosition = owner->mPosition + mUnk14;
    int rate = Config::instance_->mUnk030;
    float step = atn::RenderConfig::instance_->mFrameStep;
    float gravity = 0.5f * (-98.1f / (float)(rate * rate));
    mUnk14.y += step * gravity;
    mUnk20--;
    return 0;
}

atn::Vector3 ControlThrownSimple::VFunc03() const { return mUnk08; }

ControlAbsorbedHP::ControlAbsorbedHP(CharaTask* owner, CharaTask* attacker, const db::Skill* skill)
    : ControlBase(owner), mUnk14(30), mUnk18(3) {
    mOwner->mActionMode = 0;
    mOwner->mUnk560 = 0x82;
    mUnk1C = attacker;
    mUnk20 = skill;
    atn::Vector3 offset(0.0f, 0.0f, 15.0f);
    atn::Matrix3x4 matrix;
    PSMTXRotRad(matrix.m, 'y', mUnk1C->mRotation.y);
    PSMTXMultVec(matrix.m, (const Vec*)&offset, (Vec*)&offset);
    mUnk08 = mUnk1C->GetPosition() + offset;
    atn::Vector3 rotation(atn::Vector3(0.0f, PI + mUnk1C->mRotation.y, 0.0f));
    mOwner->SetRotation(rotation);
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotionSpeed(0, 1.0f);
    model.SetMotion(0, 0x227, 0.0f, 0, 0, 0.1f, 1);
}

int ControlAbsorbedHP::VFunc01() {
    atn::Model& model = mOwner->mModel;
    if ((mOwner->mStatus.mUnk0C & 0x20) == 0x20) {
        mOwner->SetDead();
        return 1;
    }
    if (model.GetMotionNo(0) == 0x227) {
        if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
            model.mUnk34C = 1;
            model.mMotionSets[0].mUnk20 = 1.0f;
            model.SetMotionSpeed(0, 1.0f);
            model.SetMotion(0, 0x228, 0.0f, 1, 0, 0.1f, 1);
        }
        atn::Vector3 position;
        position = mOwner->mPosition;
        position = atn::Lerp(position, mUnk08, 0.3f);
        mOwner->SetPosition(position);
    } else {
        mUnk18--;
        if (mUnk18 < 0) {
            mUnk18 = 30;
            DamageResult result;
            fn_8003EA3C(&result, mUnk20, mUnk1C, mOwner, 0, &lbl_807C6B90, 0, 0);
            atn::Vector3 position(mOwner->fn_80148B0C(0)->mPosition);
            position += atn::Vector3(0.0f, 15.0f, 0.0f);
            BattleTask::instance_->fn_80108C10(result, position, mUnk1C, mOwner, 0, 0);
            mUnk1C->mStatus.fn_8012DF7C(-result.mAmount, 0, 0);
            position = mUnk1C->fn_80148B0C(0)->mPosition;
            position += atn::Vector3(0.0f, 15.0f, 0.0f);
            wchar_t text[32];
            swprintf(text, sizeof(text) / sizeof(text[0]), L"%d", result.mAmount);
            fn_8054D798(lbl_8087F8A8, 1, text, position, 0, 0, 1, false, 0, 0, 1, -1, -1);
        }
        if (mOwner->mType == 0) {
            GameUI::instance_->mUnk728 = 1;
            if (fn_8012476C(&Config::instance_->mUnk48C, 0x22) != 0) {
                mUnk14--;
            }
        }
    }
    return mUnk14 <= 0;
}

boost::function<void()> ControlAbsorbedHP::VFunc02() const {
    if (mUnk14 > 0) {
        atn::Vector3 direction(0.0f, 0.0f, -1.0f);
        atn::Matrix3x4 matrix;
        PSMTXRotRad(matrix.m, 'y', mOwner->mRotation.y);
        PSMTXMultVec(matrix.m, (const Vec*)&direction, (Vec*)&direction);
        return boost::bind(&CharaTask::SetProgramControl, mOwner,
                           new (MEMORY_TAG_0, "", "", 0) ControlKnockdown(mOwner, direction, -1, 0));
    }
    return boost::bind(&CharaTask::SetProgramControl, mOwner,
                       new (MEMORY_TAG_0, "", "", 0) ControlAbsorbedHPReleased(mOwner));
}

inline ControlAbsorbedHPReleased::ControlAbsorbedHPReleased(CharaTask* owner) : ControlBase(owner) {
    mOwner->mUnk560 = 0x83;
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x229, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

int ControlAbsorbedHPReleased::VFunc01() {
    atn::Model& model = mOwner->mModel;
    return model.GetMotionFrame(0) >= model.GetMotionEndFrame(0);
}

ControlCliffhangZanGurg::ControlCliffhangZanGurg(CharaTask* owner, const atn::Vector3 a, const atn::Vector3 b, const atn::Vector3 c)
    : ControlBase(owner), mUnk08(0), mUnk0C(0), mUnk10(a), mUnk1C(b), mUnk34(c) {
    mOwner->mUnk560 = 0x85;
    mOwner->fn_8016DA4C();
    if (mOwner->GetUnk12A7_40()) {
        mOwner->fn_80155DAC(0);
    }
    if (mOwner->GetUnk12A4_80()) {
        mOwner->fn_801539E0();
    }
    if (mOwner->GetUnk12A7_20()) {
        mOwner->SetUnk12A7_20(0);
    }
    mUnk28 = (mUnk1C - mUnk10).GetNormalize();
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x3A, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

int ControlCliffhangZanGurg::VFunc01() {
    atn::Model& model = *mOwner->GetModel();
    if (mUnk08 == 0) {
        atn::Vector3 position(atn::Lerp(mUnk10, mUnk1C, model.GetMotionFrame(0) / 20.0f));
        mOwner->SetPosition(position);
        atn::Vector3 rotation(mOwner->mRotation);
        rotation.y = GetRotation(atn::Lerp(mUnk28, mUnk34, model.GetMotionFrame(0) / 20.0f)).y;
        mOwner->SetRotation(rotation);
        if (model.GetMotionFrame(0) >= 20.0f) {
            mUnk08 = 1;
            model.mUnk34C = 1;
            model.mMotionSets[0].mUnk20 = 1.0f;
            model.SetMotion(0, 0x22A, 0.0f, 0, 0, 0.1f, 1);
            model.SetMotionSpeed(0, 1.0f);
        }
    } else if (mUnk08 == 1) {
        GameUI::instance_->mUnk738 = 1;
        if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
            mUnk0C++;
        }
        mOwner->SetPosition(mUnk1C);
        if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
            mUnk08 = 2;
            model.mUnk34C = 1;
            model.mMotionSets[0].mUnk20 = 1.0f;
            model.SetMotion(0, 0x22B, 0.0f, 0, 0, 0.1f, 1);
            model.SetMotionSpeed(0, 1.0f);
        }
    } else if (mUnk08 == 2) {
        GameUI::instance_->mUnk738 = 1;
        if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
            mUnk0C++;
        }
    }
    return 0;
}

atn::Vector3 ControlCliffhangZanGurg::VFunc03() const {
    atn::Model& model = mOwner->mModel;
    int node = model.GetNodeNoByName("hips", 0);
    const atn::Matrix3x4* matrix = node < 0 ? 0 : &model.mUnk008.mNodeMtx[node];
    atn::Vector3 position(matrix->GetTranslation());
    position.y -= 15.0f;
    return position;
}

ControlEndCliffhangZanGurg::ControlEndCliffhangZanGurg(CharaTask* owner, const atn::Vector3 a)
    : ControlBase(owner), mUnk08(a) {
    mOwner->mUnk560 = 0x86;
    mOwner->fn_8016DA4C();
    mUnk14 = mOwner->mPosition - mUnk08;
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x22C, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

int ControlEndCliffhangZanGurg::VFunc01() {
    atn::Model& model = mOwner->mModel;
    float frame = model.GetMotionFrame(0);
    float end = model.GetMotionEndFrame(0);
    atn::Vector3 position(mUnk08 + atn::RotMatrixY(atn::Lerp(0.0f, 2.0943952f, frame / end)) * mUnk14);
    atn::Vector3 rotation(GetRotation(mUnk08 - position));
    mOwner->SetPosition(position);
    mOwner->SetRotation(rotation);
    if (frame == end) {
        return 1;
    }
    return 0;
}

atn::Vector3 ControlEndCliffhangZanGurg::VFunc03() const {
    atn::Model& model = mOwner->mModel;
    float frame = model.GetMotionFrame(0);
    float end = model.GetMotionEndFrame(0);
    atn::Vector3 position(model.GetNodeMatrix("hips")->GetTranslation());
    position.y -= 15.0f;
    position = atn::Lerp(position, mOwner->GetPosition(), frame / end);
    return position;
}

ControlStickZanGurgStand::ControlStickZanGurgStand(CharaTask* owner, const atn::Vector3 a, const atn::Vector3 b)
    : ControlBase(owner), mUnk08(a), mUnk14(b) {
    mOwner->mUnk560 = 0x87;
    mOwner->fn_8016DA4C();
    if (mOwner->GetUnk12A7_40()) {
        mOwner->fn_80155DAC(0);
    }
    if (mOwner->GetUnk12A4_80()) {
        mOwner->fn_801539E0();
    }
    if (mOwner->GetUnk12A7_20()) {
        mOwner->SetUnk12A7_20(0);
    }
    mOwner->SetRotation(GetRotation(mUnk14));
    mOwner->SetPosition(mUnk08);
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x22D, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

int ControlStickZanGurgStand::VFunc01() {
    atn::Model& model = mOwner->mModel;
    float frame = model.GetMotionFrame(0);
    if (frame < 45.0f) {
        atn::Vector3 position(mOwner->mPosition);
        position += mUnk14 * 0.44444445f;
        mOwner->SetPosition(position);
    } else if (45.0f <= frame && frame < 70.0f) {
        atn::Vector3 rotation(mOwner->mRotation);
        rotation.y += 0.12566371f;
        mOwner->SetRotation(rotation);
    } else if (70.0f <= frame && frame < 80.0f) {
        atn::Vector3 position(mOwner->mPosition);
        position += mUnk14 * 3.0f;
        mOwner->SetPosition(position);
    }
    return frame >= model.GetMotionEndFrame(0);
}

atn::Vector3 ControlStickZanGurgStand::VFunc03() const {
    atn::Model& model = mOwner->mModel;
    int node = model.GetNodeNoByName("hips", 0);
    const atn::Matrix3x4* matrix = node < 0 ? 0 : &model.mUnk008.mNodeMtx[node];
    atn::Vector3 position(matrix->GetTranslation());
    position.y -= 15.0f;
    return position;
}

boost::function<void()> ControlStickZanGurgStand::VFunc02() const {
    return boost::bind(&CharaTask::SetProgramControl, mOwner, new (MEMORY_TAG_0, "", "", 0) ControlGetUp(mOwner));
}

ControlStickZanGurgCliff::ControlStickZanGurgCliff(CharaTask* owner, const atn::Vector3 a, const atn::Vector3 b)
    : ControlBase(owner), mUnk08(a), mUnk14(b) {
    mOwner->mUnk560 = 0x88;
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x22E, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

int ControlStickZanGurgCliff::VFunc01() {
    atn::Model& model = mOwner->mModel;
    float frame = model.GetMotionFrame(0);
    if (atn::fn_80011220(frame - 45.0f) < FLT_EPSILON) {
        model.mUnk34C = 1;
        model.mMotionSets[0].mUnk20 = 1.0f;
        model.SetMotion(0, 0x22D, 1.0f, 0, 0, 0.1f, 1);
        model.SetMotionSpeed(0, 1.0f);
        model.SetMotionFrame(0, 45.0f);
    }
    if (frame < 45.0f) {
        atn::Vector3 position;
        position = mOwner->mPosition;
        position += mUnk14 * 0.44444445f;
        mOwner->SetPosition(position);
    } else if (45.0f <= frame && frame < 70.0f) {
        atn::Vector3 rotation;
        rotation = mOwner->mRotation;
        rotation.y += 0.12566371f;
        mOwner->SetRotation(rotation);
    } else if (70.0f <= frame && frame < 80.0f) {
        atn::Vector3 position;
        position = mOwner->mPosition;
        position += mUnk14 * 3.0f;
        mOwner->SetPosition(position);
    } else if (80.0f <= frame && frame < 82.0f) {
        mOwner->SetDead();
    }
    return model.GetMotionFrame(0) >= model.GetMotionEndFrame(0);
}

atn::Vector3 ControlStickZanGurgCliff::VFunc03() const {
    atn::Model& model = mOwner->mModel;
    int node = model.GetNodeNoByName("hips", 0);
    const atn::Matrix3x4* matrix = node < 0 ? 0 : &model.mUnk008.mNodeMtx[node];
    atn::Vector3 position(matrix->GetTranslation());
    position.y -= 15.0f;
    return position;
}

boost::function<void()> ControlStickZanGurgCliff::VFunc02() const {
    return boost::bind(&CharaTask::SetProgramControl, mOwner, new (MEMORY_TAG_0, "", "", 0) ControlGetUp(mOwner));
}

ControlReflectLaser::~ControlReflectLaser() {
    if (atn::EffectManager::instance_ != 0) {
        atn::EffectManager::instance_->GroupClear(this, -2, 0);
    }
}

int ControlReflectLaser::VFunc01() {
    if (mUnk4C != 0) {
        return 1;
    }
    int result = 0;
    atn::Model* model = mOwner->GetModel();
    float end = model->GetMotionEndFrame(0) - 4.0f;
    if (model->GetMotionFrame(0) > end) {
        model->SetMotionSpeed(0, 0.02f);
    }
    mOwner->fn_80198514(mOwner->fn_8014052C() * -0.05f);
    mOwner->ControlActionSub(0.0f, mOwner->GetDirection(), 1.0f, 0);
    atn::Vector3 position(mOwner->GetPosition());
    position.y += 13.0f;
    position += mOwner->fn_8014052C() * 4.0f;
    atn::Vector3 rotation(atn::fn_80011034(mUnk08));
    if (mOwner->IsPlayer()) {
        if (mOwner->fn_80178078() > 0.4f) {
            atn::Vector3 stick(mOwner->fn_80178018());
            atn::Vector3 forward(0.0f, 0.0f, 1.0f);
            forward.fn_80011410(atn::EulerMatrix(stick));
            float nearest = 1.0e16f;
            CharaTask* target = 0;
            for (EnemyTask* enemy = EnemyManager::GetInstance()->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
                if (enemy->IsUnkD()) {
                    atn::Vector3 direction(enemy->GetPosition() - position);
                    float length = direction.fn_8000D3A4();
                    direction.y = 0.0f;
                    direction.fn_800F7FF0();
                    if (forward.fn_801A03E8(direction) > 0.5f && length < nearest) {
                        nearest = length;
                        target = enemy;
                    }
                }
            }
            if (target != 0) {
                atn::Vector3 direction(target->GetPosition() - position);
                direction.fn_800F7FF0();
                atn::Vector3 turn(atn::fn_80011034(direction) - rotation);
                turn.fn_8012A218(atn::NormalizeAngle);
                float maxY = 0.04712389f;
                float maxX = 0.02199115f;
                turn.y = turn.y >= 0.0f ? (turn.y < maxY ? turn.y : maxY) : (turn.y > -maxY ? turn.y : -maxY);
                turn.x = turn.x >= 0.0f ? (turn.x < maxX ? turn.x : maxX) : (turn.x > -maxX ? turn.x : -maxX);
                rotation += turn;
                mUnk08.Set(0.0f, 0.0f, 1.0f);
                mUnk08.fn_80011410(atn::EulerMatrix(rotation));
            }
        }
        atn::ColliEntry entry;
        atn::Vector3 start(position);
        atn::Vector3 goal(position + mUnk08 * 1000.0f);
        if (fn_801404F8()->fn_8004ED34(&entry, start, goal, 6, mOwner->fn_80198C00(), 0) && entry.mOwner != 0 &&
            entry.mOwner->fn_801A03F4()) {
            CharaTask* chara = static_cast<CharaTask*>(entry.mOwner->GetOwner());
            if (chara != 0 && chara->IsUnkG() && chara->IsUnkD()) {
                int hitId = BattleTask::GetInstance()->GetHitId();
                const db::Skill* skill = db::GetSkill(0x76F);
                BattleTask::GetInstance()->Explode(mOwner, skill, hitId, entry.mUnk04, lbl_807C7030, 0.0f, 0, 30, -1, -1,
                                                   1.0f);
            }
        }
    }
    if (mOwner->IsPlayer() && !fn_801240B4(Config::GetInstance()->GetUnk48C(), 7)) {
        result = 1;
    }
    float length = 0.1f + mUnk48;
    mUnk48 = length < 100.0f ? length : 100.0f;
    mUnk14 = atn::TransMatrix(position);
    mUnk14.Rotate(rotation);
    mUnk14.Scale(1.0f, 1.0f, mUnk48);
    return result;
}

}  // namespace chr
