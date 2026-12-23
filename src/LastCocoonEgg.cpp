#include "LastCocoonEgg.h"

#include <float.h>
#include <macros.h>
#include <math.h>
#include <string.h>

#include <boost/tokenizer.hpp>

#include "BattleTask.h"
#include "Event/CommonData.h"
#include "GameScene.h"
#include "GameTask.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "Random.h"
#include "atn/ColliBase.h"
#include "atn/ColliUtil.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/Keyboard.h"
#include "atn/Material.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/SE.h"
#include "db/CharaParam.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

class PopupTask;

typedef boost::tokenizer<boost::char_separator<char> > Tokenizer;

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
void fn_8008B978(atn::ModelBase* model, int a);
void fn_80094958(atn::ModelBase* model, const char* material, const atn::Color& a, const atn::Color& b,
                 const atn::Color& c);  // colors of a material
atn::Material* fn_80094B6C(atn::ModelBase* model, const char* material);
void fn_80097E80(atn::Model* model, int a);
int fn_80101340(BattleTask* battle, const CharaTask* target);  // counts something that belongs to the target
void fn_8054D798(PopupTask* task, int type, const wchar_t* text, const atn::Vector3& position, int a,
                 unsigned int flags, int c, bool d, const CharaTask* attacker, const CharaTask* target, int g, int h,
                 int i);
}

extern PopupTask* lbl_8087F8A8;  // the instance (0x8054A6EC)

static atn::Color sLightColor(0.8f, 0.8f, 0.8f, 1.0f);

// The next functions are inlined; their names are descriptive.
static inline atn::Color ToColor(GXColor color) {
    atn::Color result;
    result.r = color.r / 255.0f;
    result.g = color.g / 255.0f;
    result.b = color.b / 255.0f;
    result.a = color.a / 255.0f;
    return result;
}

static inline atn::Vector4 Lerp(const atn::Vector4& a, const atn::Vector4& b, float rate) {
    return (b - a) * rate + a;
}

static inline void RotateYXZ(atn::Matrix3x4& matrix, const atn::Vector3& rotation) {
    atn::Matrix3x4 result;
    PSMTXConcat(matrix.m, atn::EulerMatrixYXZ(rotation).m, result.m);
    matrix = result;
}

static inline atn::Vector3 GetFront(const atn::Vector3& rotation) {
    atn::Vector3 front(0.0f, 0.0f, 1.0f);
    front.fn_80011410(atn::RotMatrixY(rotation.y));
    return front;
}

inline void LastCocoonEgg::ResetAction(int action) {
    mUnk14BC = 0;
    mUnk14C0 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mActionMode = action;
    SetControlMode(3);
}

inline void LastCocoonEgg::EndAction() {
    ResetAction(0);
    mUnk2558 = 0;
    mUnk14CC = 1;
}

inline void LastCocoonEgg::SetCatchMotion(int motionNo, float frame, int loop, float speed) {
    mUnk14EC.mUnk34C = 1;
    mUnk14EC.mMotionSets[0].mUnk20 = 1.0f;
    mUnk14EC.SetMotionSpeed(0, speed);
    mUnk14EC.SetMotion(0, motionNo, frame, loop, 1, 0.1f, 1);
}

inline void LastCocoonEgg::ReleaseChara() {
    if (mUnk1908 != 0) {
        if (mUnk1908->IsUnkD()) {
            atn::Vector3 direction = mUnk1908->mPosition - mPosition;
            direction.y = 0.0f;
            direction.fn_800F7FF0();
            direction *= 8.0f;
            mUnk1908->mUnk6B8 = direction;
            mUnk1908->fn_8015AC48(-1);
        } else {
            mUnk1908->SetUnkF1C(0);
        }
        mUnk1908 = 0;
    }
    mUnk14E8 = 0;
    mUnk14E4 = 0;
}

inline void LastCocoonEgg::PlayGuardEffect() {
    fn_80232B7C(0, 0);
    atn::EffectManager::instance_->PlayEfp(mUnk1934, &mModel, 1.0f);
}

inline LastCocoonEgg::DrainEffect* LastCocoonEgg::FindUnusedDrain() {
    for (int i = 0; i < 32; i++) {
        if (mDrainEffects[i].mUsed == 0) {
            return &mDrainEffects[i];
        }
    }
    return 0;
}

inline void LastCocoonEgg::SetCaughtChara(CharaTask* chara) {
    mUnk1908 = chara;
    if (chara != 0 && mUnk1904 != 0) {
        atn::Vector3 direction = chara->mPosition - mPosition;
        direction.y = 0.0f;
        direction.fn_800F7FF0();
        mUnk18EC = mUnk1908->GetPosition() - direction * 30.0f;
        mUnk18F8 = atn::fn_80011034(direction);
        mUnk18BC = atn::TransMatrix(mUnk18EC);
        RotateYXZ(mUnk18BC, mUnk18F8);
        mUnk1914 = mUnk1908->mPosition;
        mUnk1914 += direction * mUnk14D0 * 2.0f;
        mUnk1914.y += 30.0f;
        mUnk1908->fn_801595BC(mUnk1904, 10, 472, -1);
    }
}

inline atn::Vector3 LastCocoonEgg::GetCenter() const {
    return atn::Vector3(mPosition.x, 10.0f + mPosition.y, mPosition.z);
}

LastCocoonEgg::LastCocoonEgg(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mUnk14B8(0), mUnk14BC(0), mUnk14C0(0), mUnk14C4(0), mUnk14C8(0), mUnk14CC(1),
      mUnk14D0(1.0f), mUnk14D4(0.05f), mUnk14D8(0.0f), mUnk14DC(1.0f), mUnk14E0(0), mUnk14E4(0), mUnk14EC(0, 0x23A),
      mUnk190C(0), mUnk1910(0), mUnk1914(0.0f, 0.0f, 0.0f), mUnk194C(2), mUnk1980(0), mUnk1984(0),
      mUnk2558(0), mUnk255C(0.1f), mDebugDisp(0), mThrowPower(40.0f), mGrowScaling(1) {
    mUnk12A5_40 = 1;
    GetStatus()->mUnkE8.fn_802660FC(0x10);
    GetStatus()->mUnkE8.fn_802660FC(2);
    GetStatus()->mUnkE8.fn_802660FC(8);
    GetStatus()->mUnkE8.fn_802660FC(0x20);
    Event::String path("database/chara/special/");
    Event::String name("db_last_cocoon.csv");
    Event::String text(point->mUserData);
    Tokenizer tokens(text, boost::char_separator<char>(";"));
    for (Tokenizer::iterator it = tokens.begin(); it != tokens.end(); ++it) {
        if (strncmp(it->c_str(), "db_name=", 8) == 0) {
            name = it->c_str() + 8;
        }
    }
    Event::String fileName(path + name);
    mParamFile.VFunc01(fileName.c_str());
    fn_8008B978(&mUnk14EC, 1);
    mUnk14EC.LoadRequest("/data/model/em314_00_bs00.model", 0);
    mUnk14EC.LoadMotion(0x13F, "/data/motion/em314_atn00a_00.motion");
    mUnk14EC.LoadMotion(0x140, "/data/motion/em314_atn00b_00.motion");
    mUnk14EC.LoadMotion(0x141, "/data/motion/em314_atn00c_00.motion");
    mUnk18EC = lbl_807C7030;
    mUnk18F8 = lbl_807C7030;
    mUnk18BC.SetIdentity();
    mUnk1904 = 0;
    mUnk1908 = 0;
    mPlayerStates.clear();
    mUnk1920 = 0;
    mUnk1924 = 30;
    mUnk1928.LoadRequest("ef_bs039a.efp");
    mUnk1934.LoadRequest("ef_bs039d.efp");
    mUnk1940.LoadRequest("ef_bs039e.efp");
    mUnk1950.LoadRequest("ef_bs040a.efp");
    mUnk195C.LoadRequest("ef_bs040c.efp");
    mUnk1988.LoadRequest("ef_bs034c.efp");
    mUnk1994.LoadRequest("ef_bs034b_01.eff");
    mUnk252C.LoadRequest("ef_bs045a.efp");
    mUnk2538.LoadRequest("ef_bs045e.efp");
}

LastCocoonEgg::~LastCocoonEgg() {}

bool LastCocoonEgg::Query() {
    if (!IsLoading() && !mParamFile.IsLoading() && !mUnk14EC.IsLoading() && !mUnk1928.IsLoading() &&
        !mUnk1934.IsLoading() && !mUnk1940.IsLoading() && !mUnk1950.IsLoading() && !mUnk195C.IsLoading() &&
        !mUnk1988.IsLoading() && !mUnk1994.IsLoading() && !mUnk252C.IsLoading() && !mUnk2538.IsLoading()) {
        mStatus.mUnk18 |= 0x1C0;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0x15;
        mStatus.mUnk18 |= 0x400000;
        mStatus.mUnk18 |= 0xC208;
        mStatus.mUnk18 |= 0x3880000;
        fn_8045817C();
        if (mParamFile.GetBuffer() != 0 && GameTask::GetInstance() != 0) {
            if (GameTask::GetInstance()->GetScene() != 0) {
                // Nothing is read from the file.
                atn::Csv csv(mParamFile.GetBuffer(), mParamFile.GetSize());
                do {
                    csv.GetNextCell();
                } while (csv.NextLine());
            }
        }
        mUnk1904 = mUnk14EC.GetNodeMatrix("catch_point");
        mStatus.mHP = 1.0f;
        SetUnk1454(0);
        PlayerState state;
        state.mCount = 0.0f;
        state.mFrame = 0;
        state.mHitCount = 0;
        for (PlayerTask* player = PlayerManager::GetInstance()->GetHead(); player != 0; player = player->GetNext()) {
            state.mChara = player;
            state.mPrevFlag = 0;
            switch (db::GetPlayerTypeFromCharaId(player->GetCharaId())) {
                case 0:
                    state.mFlagId = 180;
                    break;
                case 3:
                    state.mFlagId = 181;
                    break;
                case 4:
                    state.mFlagId = 182;
                    break;
                case 5:
                    state.mFlagId = 184;
                    break;
                case 6:
                    state.mFlagId = 183;
                    break;
                default:
                    state.mFlagId = 180;
                    break;
            }
            mPlayerStates.push_back(state);
        }
        mUnk2560.mBloom = atn::RenderConfig::GetInstance()->GetBloom();
        mUnk2560.mColor = atn::RenderConfig::GetInstance()->GetUnk324();
        mUnk2630.mBloom = mUnk2560.mBloom;
        mUnk2630.mColor = mUnk2560.mColor;
        for (int i = 0; i < 4; i++) {
            mUnk2700[i].mBloom = mUnk2560.mBloom;
            mUnk2700[i].mColor = mUnk2560.mColor;
        }
        mUnk2700[0].mBloom.mScale[0] = 2;
        mUnk2700[0].mBloom.mScale[1] = 2;
        mUnk2700[0].mBloom.mScale[2] = 2;
        mUnk2700[0].mBloom.mColor[0] = atn::Color(0xFF234794);
        mUnk2700[0].mColor.mRow[0] = atn::Vector4(0.9f, 0.1f, 0.1f, 0.0f);
        mUnk2700[0].mColor.mRow[1] = atn::Vector4(0.1f, 0.9f, 0.1f, 0.0f);
        mUnk2700[0].mColor.mRow[2] = atn::Vector4(0.1f, 0.1f, 1.0f, 0.0f);
        mUnk2700[1].mBloom.mScale[0] = 2;
        mUnk2700[1].mBloom.mScale[1] = 2;
        mUnk2700[1].mBloom.mScale[2] = 2;
        mUnk2700[1].mBloom.mColor[0] = atn::Color(0xFF800000);
        mUnk2700[1].mColor.mRow[0] = atn::Vector4(2.0f, 0.1f, 0.1f, 0.0f);
        mUnk2700[1].mColor.mRow[1] = atn::Vector4(0.1f, 0.7f, 0.1f, 0.0f);
        mUnk2700[1].mColor.mRow[2] = atn::Vector4(0.1f, 0.1f, 0.7f, 0.0f);
        mUnk2700[2].mBloom.mScale[0] = 2;
        mUnk2700[2].mBloom.mScale[1] = 2;
        mUnk2700[2].mBloom.mScale[2] = 2;
        mUnk2700[2].mBloom.mColor[0] = atn::Color(0xFFFFFFFF);
        mUnk2700[2].mColor.mRow[0] = atn::Vector4(0.9f, 0.1f, 0.1f, 0.0f);
        mUnk2700[2].mColor.mRow[1] = atn::Vector4(0.1f, 0.9f, 0.1f, 0.0f);
        mUnk2700[2].mColor.mRow[2] = atn::Vector4(0.1f, 0.1f, 1.0f, 0.0f);
        mUnk2700[3].mBloom.mScale[0] = 2;
        mUnk2700[3].mBloom.mScale[1] = 2;
        mUnk2700[3].mBloom.mScale[2] = 2;
        mUnk2700[3].mBloom.mColor[0] = atn::Color(0xFF004000);
        mUnk2700[3].mColor.mRow[0] = atn::Vector4(0.9f, 0.1f, 0.1f, 0.0f);
        mUnk2700[3].mColor.mRow[1] = atn::Vector4(0.1f, 0.9f, 0.1f, 0.0f);
        mUnk2700[3].mColor.mRow[2] = atn::Vector4(0.1f, 0.1f, 1.0f, 0.0f);
        return true;
    }
    return false;
}

void LastCocoonEgg::LoopExecute() {
    fn_80455E20();
    if (mDebugDisp != 0) {
        if (atn::Keyboard::GetInstance()->Press(atn::Keyboard::PORT_0, 'M') && mUnk14E4 == 0) {
            fn_804570F4(mUnk14B8);
        }
        if (atn::Keyboard::GetInstance()->Press(atn::Keyboard::PORT_0, 'K')) {
            fn_80456E1C(mUnk14B8);
        }
        if (atn::Keyboard::GetInstance()->Press(atn::Keyboard::PORT_0, 'N')) {
            fn_80456F04();
        }
    }
    mUnk14C0++;
    mUnk14E8++;
    if (mAIData.mUnkC0 == 0 || mUnk14B8 == 0) {
        SetControlMode(3);
        mUnk14E0 = 0;
        mUnk14C0 = 0;
        mUnk14E8 = 0;
        if (mAIData.mUnkC0 == 0) {
            mStatus.mHP = 1.0f;
        }
    } else {
        if (mUnk1920 == 0 && mUnk1924 >= 0) {
            fn_80455D80();
        }
        if (mUnk1980 == 0 && mStatus.fn_8029F3AC() >= 1.0f) {
            fn_80456F94();
        }
        mUnk14E0 = 1;
        if (mUnk14B8 != 0) {
            switch (mActionMode) {
                case 6:
                    fn_80456194();
                    break;
                case 7:
                    fn_804562E4();
                    break;
                case 8:
                    fn_80456DB8();
                    break;
                default:
                    fn_8045617C();
                    if (mCtrlMode == 3) {
                        fn_80455F2C();
                    }
                    break;
            }
        }
        switch (mUnk14E4) {
            case 1:
                fn_804576D4();
                break;
            case 2:
                fn_80457C48();
                break;
            case 3:
                fn_80457E98();
                break;
            default:
                if (mActionMode != 8) {
                    if (mUnk1910 > 0) {
                        mUnk1910--;
                        if (mUnk1910 == 0) {
                            mUnk190C = 0;
                        }
                    }
                    for (unsigned int i = 0; i < mPlayerStates.size(); i++) {
                        if ((mPlayerStates[i].mChara->GetPosition() - mPosition).GetSquareLength() < 50.0f * 50.0f &&
                            mUnk190C != mPlayerStates[i].mChara) {
                            fn_804570F4(mPlayerStates[i].mChara);
                            mUnk190C = mPlayerStates[i].mChara;
                            mUnk1910 = 120;
                            break;
                        }
                    }
                }
                break;
        }
        if (mActionMode != 8) {
            mUnk14D0 = 1.0f + mStatus.fn_8029F3AC();
            mUnk14D0 = floorf(2.0f * mUnk14D0) / 2.0f;
        }
        fn_80455638();
        mShake.Update();
    }
    fn_8014C540();
    fn_80454F08();
    fn_804560A4();
    fn_80454D4C();
    fn_8045531C();
}

void LastCocoonEgg::Draw() {
    DrawRegister();
    if (mAIData.mUnkC0 == 1) {
        mUnk2630.mBloom.mEnabled = 1;
        mUnk2630.mBloom.mColor[0] =
            Lerp(mUnk2630.mBloom.mColor[0], mUnk2700[mUnk2558].mBloom.mColor[0], mUnk255C);
        atn::RenderConfig::instance_->mBloom = mUnk2630.mBloom;
        mUnk2630.mColor.mUnk00 = 1;
        const atn::ColorMatrixParam& target = mUnk2700[mUnk2558].mColor;
        mUnk2630.mColor.mRow[0] = Lerp(mUnk2630.mColor.mRow[0], target.mRow[0], mUnk255C);
        mUnk2630.mColor.mRow[1] = Lerp(mUnk2630.mColor.mRow[1], target.mRow[1], mUnk255C);
        mUnk2630.mColor.mRow[2] = Lerp(mUnk2630.mColor.mRow[2], target.mRow[2], mUnk255C);
        atn::RenderConfig::instance_->mColorMatrix = mUnk2630.mColor;
    }
}

void LastCocoonEgg::Damaged(AttackInfo& info, int a) {
    DamagedSub(info);
}

void LastCocoonEgg::DamagedSub(AttackInfo& info) {
    if (mUnk1980 != 0) {
        info.mUnk64.mAmount = 0;
        info.mUnk64.mKind = 1;
        info.mUnk90 = 1;
        info.mUnk94 |= 8;
        return;
    }
    for (unsigned int i = 0; i < mPlayerStates.size(); i++) {
        if (info.mAttacker == mPlayerStates[i].mChara) {
            mPlayerStates[i].mHitCount++;
        }
    }
    mUnk1924--;
    if (mUnk1924 < 0) {
        fn_80456F94();
        atn::Vector3 position = fn_80148B0C(0)->mPosition;
        position += atn::Vector3(0.0f, 15.0f, 0.0f);
        fn_8054D798(lbl_8087F8A8, 0, L"Shield Break!!", position, 0, 0, 1, 0, 0, 0, 1, -1, -1);
    } else {
        PlayGuardEffect();
        info.mUnk64.mAmount = 0;
        info.mUnk64.mKind = 1;
        info.mUnk90 = 1;
        info.mUnk94 |= 8;
    }
}

atn::Vector3 LastCocoonEgg::GetTargetPosition(int a) const {
    atn::Vector3 position = mPosition;
    if (a == 0) {
        position = mPosition;
    } else {
        position = mDamageSpheres[0].mPosition;
    }
    return position;
}

void LastCocoonEgg::fn_80454D4C() {
    if (mUnk14E4 != 0) {
        mUnk14EC.fn_80316E38(mUnk18BC);
        mUnk14EC.ResetLodNo();
        fn_80097E80(&mUnk14EC, 1);
        mUnk14EC.fn_8000D430(atn::Model::MotionCallback());
    }
}

void LastCocoonEgg::fn_80454F08() {
    if (mAIData.mUnkC0 != 0) {
        if (mUnk14CC != 0) {
            mUnk14C8++;
        }
        if (mUnk14C8 >= 240) {
            mUnk14C8 = 0;
        }
        float y = sinf(2.0f * (float)M_PI * (mUnk14C8 / 240.0f));
        y *= 3.0f;
        const GameScene::Point* point = GameTask::instance_->GetScene()->FindPoint(601);
        if (point != 0) {
            mPosition = point->mPosition;
        } else {
            mPosition = lbl_807C7030;
        }
        mPosition.y = 15.0f + y;
        mPosition += mShake.GetOffset();
        if (mGrowScaling != 0) {
            atn::Vector3 scale(mUnk14D0, mUnk14D0, mUnk14D0);
            mScale = atn::Lerp(mScale, scale, mUnk14D4);
        }
    }
    fn_80144710();
    mModel.ResetLodNo();
    mModel.fn_8000D430(atn::Model::MotionCallback());
}

void LastCocoonEgg::fn_8045531C() {
    const atn::Material* material = fn_80094B6C(&mModel, "light");
    if (material != 0) {
        atn::Color color(0.0f, 0.0f, 0.0f, 1.0f);
        if (mUnk14E0 != 0) {
            if (mActionMode == 8) {
                atn::Color current = ToColor(material->mUnk18);
                color = Lerp(current, atn::Color(1.0f, 1.0f, 1.0f, 1.0f), 0.1f);
            } else {
                mUnk14D8 += mUnk14DC;
                if (mUnk14D8 > 120.0f) {
                    mUnk14D8 -= 120.0f;
                }
                float rate = 0.5f * sinf(2.0f * (float)M_PI * (mUnk14D8 / 120.0f)) + 0.5f;
                color = sLightColor * rate;
            }
            color.a = 1.0f;
        }
        fn_80094958(&mModel, "light", color, ToColor(material->mUnk20), ToColor(material->mUnk1C));
    }
}

void LastCocoonEgg::fn_80455638() {
    for (unsigned int i = 0; i < mPlayerStates.size(); i++) {
        PlayerState& state = mPlayerStates[i];
        int flag = (state.mChara->mStatus.mUnk0C >> 17) & 1;
        if (state.mPrevFlag == 0 && flag != 0) {
            GameTask::instance_->SetLocalFlag(state.mFlagId, 1);
        }
        state.mPrevFlag = flag;
        state.mCount = 0.0f;
        if (state.mChara->IsUnkD()) {
            state.mCount = fn_80101340(BattleTask::instance_, state.mChara);
        }
        if (state.mCount <= 0.0f) {
            state.mFrame = 0;
        } else {
            state.mFrame++;
            if (state.mFrame % 40 == 0) {
                DamageResult result;
                DrainEffect* effect = FindUnusedDrain();
                if (effect != 0) {
                    float amount = MIN(50.0f * state.mCount, state.mChara->mStatus.mHP - 1.0f);
                    result.mKind = 1;
                    result.mAmount = amount;
                    state.mChara->mStatus.fn_8012DF7C(result.mAmount, 0, 0);
                    BattleTask::instance_->fn_80108C10(result,
                                                       state.mChara->mPosition + atn::Vector3(0.0f, 15.0f, 0.0f), this,
                                                       state.mChara, 0, 0);
                    atn::EffectManager::instance_->PlayEfp(mUnk1988, &state.mChara->mModel, 1.0f);
                    effect->mStart = state.mChara->mModel.GetNodeMatrix("spine")->GetTranslation();
                    effect->mTarget = mPosition;
                    effect->mTarget.y += 10.0f * mUnk14D0;
                    effect->mPosition = effect->mStart;
                    effect->mAmount = amount;
                    effect->mMatrix.SetIdentity();
                    effect->mMatrix.SetTranslation(effect->mPosition);
                    effect->mUsed = 1;
                    fn_80232B7C(effect, 0);
                    atn::EffectManager::instance_->PlayEx(&mUnk1994, -1, 5, &effect->mMatrix, 0, 0, 1.0f, 0, 0, -1, 1);
                    atn::SE::Play("SE_EM206_024", mPosition, 1.0f, 0, -1);
                }
            }
        }
    }
    for (int i = 0; i < 32; i++) {
        if (mDrainEffects[i].mUsed != 0) {
            DrainEffect* effect = &mDrainEffects[i];
            atn::Vector3 move = effect->mTarget - effect->mStart;
            move.y = 0.0f;
            move.fn_800F7FF0();
            atn::Vector3 rest = effect->mTarget - effect->mPosition;
            rest.y = 0.0f;
            if (rest.GetSquareLength() < 1.5f * 1.5f) {
                move *= rest.fn_8000D3A4();
            } else {
                move *= 1.5f;
            }
            effect->mPosition += move;
            effect->mPosition.y = atn::Lerp(effect->mPosition.y, effect->mTarget.y, 0.2f);
            effect->mMatrix.SetIdentity();
            effect->mMatrix.SetTranslation(effect->mPosition);
            if ((effect->mPosition - effect->mTarget).GetSquareLength() < 1.0f) {
                atn::EffectManager::instance_->GroupClear(effect, 0, 0);
                DamageResult result;
                result.mKind = 1;
                result.mAmount = -effect->mAmount;
                atn::Vector3 position = fn_80148B0C(0)->mPosition;
                position += atn::Vector3(0.0f, 15.0f, 0.0f);
                mStatus.fn_8012DF7C(result.mAmount, 0, 0);
                BattleTask::instance_->fn_80108C10(result, position, this, this, 0, 0);
                effect->mUsed = 0;
            }
        }
    }
}

void LastCocoonEgg::fn_80455D80() {
    fn_80232B7C(this, 1000);
    atn::EffectManager::instance_->PlayEfp(mUnk1928, &mModel, 1.0f);
    mUnk1920 = 1;
}

void LastCocoonEgg::fn_80455E20() {
    mAIData.mPrevTarget = mAIData.mTarget;
    float maxLength = 0.0f;
    CharaTask* target = 0;
    for (unsigned int i = 0; i < mPlayerStates.size(); i++) {
        float length = (mPlayerStates[i].mChara->mPosition - mPosition).GetSquareLength();
        if (length > maxLength) {
            if (!mPlayerStates[i].mChara->mStatus.fn_8013A16C(0x20000)) {
                maxLength = length;
                target = mPlayerStates[i].mChara;
            }
        }
    }
    if (target == 0) {
        target = PlayerManager::instance_->GetHead();
    }
    mUnk1454 = 0;
    mUnk14B8 = target;
    mAIData.mTarget = target;
}

void LastCocoonEgg::fn_80455F2C() {
    if (mUnk14C0 > 45) {
        if (mUnk194C < 2) {
            mUnk194C++;
            fn_80456E1C(mUnk14B8);
        } else {
            mUnk194C = 0;
            fn_80456F04();
        }
    }
}

void LastCocoonEgg::fn_804560A4() {
    float radius = mUnk5B0 * mUnk14D0;
    mUnk614 = mPosition + mUnk5A4;
    mUnk620 = radius;
    atn::Vector3 start = mUnk614;
    atn::Vector3 end = start;
    end.y += MAX(mUnk14D0 * mUnk5B4 - 2.0f * radius, 1.0f);
    mColliCapsule.Set(start, end, radius);
}

void LastCocoonEgg::fn_8045617C() {
    if (mCtrlMode != 6) {
        SetControlMode(3);
    }
}

void LastCocoonEgg::fn_80456194() {
    if (mUnk14BC == 0) {
        if (mUnk14C0 > 20) {
            mUnk14C0 = 0;
            mUnk14BC = 1;
            mUnk1968 = mUnk14B8->mPosition;
            mUnk1974 = mUnk14B8->mRotation;
            mUnk1974.x = mUnk1974.z = 0.0f;
            atn::EffectManager::instance_->PlayEfp(mUnk195C, mUnk1968, mUnk1974, 1.0f);
        }
    } else if (mUnk14C0 > 15) {
        BattleTask::GetInstance()->Explode(this, db::GetSkill(0x5AA), mUnk590, mUnk1968, mUnk1974, 0.0f, 0, 30, -1, -1,
                                       1.0f);
        EndAction();
    }
}

void LastCocoonEgg::fn_804562E4() {
    if (mUnk14BC == 0) {
        if (mUnk14C0 < 60) {
            mUnk14DC = 9.0f * (mUnk14C0 / 60.0f) + 1.0f;
        } else {
            mUnk14C0 = 0;
            mUnk14BC = 1;
            mUnk14CC = 0;
            fn_80232B7C(this, 1001);
            atn::EffectManager::instance_->PlayEfp(mUnk252C, &mModel, 1.0f);
        }
    } else if (mUnk14BC == 1) {
        if (mUnk14C0 < 45) {
            mUnk14DC = 1.0f;
            return;
        }
        atn::EffectManager::instance_->GroupClear(this, 1001, 0);
        atn::EffectManager::GetInstance()->PlayEfp(mUnk2538, &mModel, 1.0f);
        atn::SE::Play("SE_EM206_023", mPosition, 1.0f, 0, -1);
        mUnk12CC = 1.0f;
        for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
            if (player->IsUnkD()) {
                atn::Vector3 target = player->GetModel()->GetNodeMatrix("hips")->GetTranslation();
                atn::Vector3 direction = (target - GetCenter()).GetNormalize();
                atn::Vector3 position = GetCenter();
                atn::ColliEntry entry;
                atn::ColliSegment segment;
                segment.mStart = position + atn::Vector3(direction) * 30.0f;
                segment.mEnd = position;
                if (atn::fn_80053BD0(&entry, segment, mColliCapsule.mShape)) {
                    position = entry.mUnk04;
                }
                BattleTask::GetInstance()->Throw(this, db::GetSkill(0x5AB), position, direction, 0, 0x24, 0, 0.0f, 1.0f);
            }
        }
        for (int i = 0; i < 6; i++) {
            float angle = 2.0f * (float)M_PI * i / 6.0f;
            atn::Vector3 front = GetFront(mRotation);
            front.fn_80011410(atn::RotMatrixY(angle));
            atn::Matrix3x4 matrix = atn::EulerMatrix(atn::fn_80011034(front));
            const db::Skill* skill = db::GetSkill(0x5AC);
            for (int j = 0; j < skill->mUnk48; j++) {
                atn::Vector3 direction(0.0f, 0.0f, 1.0f);
                direction.fn_80011410(
                    atn::RotMatrixY(atn::math::DegreeToRadian(mStatus.mUnkE8.mUnk2C) * RANDOM_RATE()));
                direction.fn_80011410(atn::RotMatrixZ(2.0f * (float)M_PI * RANDOM_RATE()));
                direction.fn_80011410(matrix);
                atn::Vector3 position = GetCenter();
                atn::ColliEntry entry;
                atn::ColliSegment segment;
                segment.mStart = position + atn::Vector3(direction) * 50.0f;
                segment.mEnd = position;
                if (atn::fn_80053BD0(&entry, segment, mColliCapsule.mShape)) {
                    position = entry.mUnk04;
                }
                BattleTask::GetInstance()->Throw(this, db::GetSkill(0x5AB), position, direction, 0, 0x24, 0, 0.0f, 1.0f);
            }
        }
        mUnk12CC = 0.0f;
        EndAction();
    }
}

void LastCocoonEgg::fn_80456DB8() {
    if (mUnk14BC == 0) {
        if (mUnk14C0 > 90) {
            mUnk14C0 = 0;
            mUnk14BC = 1;
            mUnk2558 = 2;
            mUnk255C = 0.05f;
        }
    } else if (mUnk14BC == 1) {
        if (mUnk14C0 > 60) {
            GameTask::instance_->SetLocalFlag(90, 1);
        }
    }
}

void LastCocoonEgg::fn_80456E1C(CharaTask* target) {
    ResetAction(6);
    atn::SE::Play("SE_EM206_027", mPosition, 1.0f, 0, -1);
    atn::EffectManager::instance_->PlayEfp(mUnk1950, &mModel, 1.0f);
}

void LastCocoonEgg::fn_80456F04() {
    ResetAction(7);
    mShake.Start(50, 1.5f * mUnk14D0, 1.5f * mUnk14D0);
    mUnk2558 = 1;
}

void LastCocoonEgg::fn_80456F94() {
    ResetAction(8);
    atn::EffectManager::instance_->GroupClear(this, 1000, 0);
    fn_80232B7C(0, 0);
    atn::EffectManager::instance_->PlayEfp(mUnk1940, &mModel, atn::Vector3(0.0f, 0.0f, 0.0f),
                                               atn::Vector3(0.0f, 0.0f, 0.0f), 1.0f);
    mUnk1980 = 1;
    mUnk2558 = 3;
    mUnk255C = 0.3f;
    mUnk14D0 = 4.0f;
    mUnk14D4 = 0.05f;
    mShake.Start(88, 2.0f, 2.0f);
    GameTask::instance_->GetCamera().SetShake(60, 1.5f, 1.5f);
}

void LastCocoonEgg::fn_804570F4(CharaTask* chara) {
    if (chara != 0) {
        mUnk14E8 = 0;
        mUnk14E4 = 1;
        SetCatchMotion(0x13F, 1.0f, 0, 0.7f);
        mUnk14EC.SetMotionFrame(0, 21.0f);
        SetCaughtChara(chara);
    }
}

void LastCocoonEgg::fn_804576D4() {
    if (mUnk1908 == 0 || !mUnk1908->IsUnkD() || mUnk1908->mCtrlMode != 6 || mUnk1908->GetUnk560() != 0x11) {
        ReleaseChara();
    } else if (mUnk14EC.GetMotionFrame(0) >= mUnk14EC.GetMotionEndFrame(0)) {
        mUnk14E8 = 0;
        mUnk14E4 = 2;
        SetCatchMotion(0x140, 0.0f, 1, 0.7f);
        if (mUnk1908 != 0) {
            mUnk1908->mModel.SetMotion(0, 472, 0.0f, 1, 0, 0.1f, 1);
        }
    } else {
        mUnk18EC = atn::Lerp(mUnk18EC, mUnk1914, 0.15f);
        mUnk18BC.SetIdentity();
        mUnk18BC = atn::TransMatrix(mUnk18EC);
        RotateYXZ(mUnk18BC, mUnk18F8);
    }
}

void LastCocoonEgg::fn_80457C48() {
    if (mUnk1908 == 0 || !mUnk1908->IsUnkD() || mUnk1908->mCtrlMode != 6 || mUnk1908->GetUnk560() != 0x11) {
        ReleaseChara();
    } else if (mUnk14E8 > 90) {
        mUnk14E8 = 0;
        mUnk14E4 = 3;
        SetCatchMotion(0x141, 0.0f, 0, 1.0f);
    }
}

void LastCocoonEgg::fn_80457E98() {
    if (mUnk1908 == 0 || !mUnk1908->IsUnkD() || mUnk1908->mCtrlMode != 6 || mUnk1908->GetUnk560() != 0x11) {
        ReleaseChara();
    } else {
        if (mUnk14EC.GetMotionFrame(0) >= mUnk14EC.GetMotionEndFrame(0)) {
            mUnk14E8 = 0;
            mUnk14E4 = 0;
        }
        if (atn::fn_80011220(mUnk14EC.GetMotionFrame(0) - 24.0f) < FLT_EPSILON && mUnk1908 != 0) {
            atn::Vector3 direction = GetFront(mRotation) * mThrowPower;
            mUnk1908->fn_8015AC48(-1);
            mUnk1908->fn_8015E7A0(direction, 0x39, 0);
            mUnk1908 = 0;
        }
    }
}

void LastCocoonEgg::fn_8045817C() {
    atn::MindowsFolder* folder = mMindows.CreateFolder("LastCocoonEgg");
    folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
    folder->AddBool("GrowScaling", &mGrowScaling, 0, 0);
    folder->AddFloat("ThrowPower", &mThrowPower, 1.0f, 10000.0f, 10.0f, 0, 0);
}
