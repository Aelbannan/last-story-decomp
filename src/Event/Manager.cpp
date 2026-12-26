#include "Event/Manager.h"

#include <algorithm>
#include <boost/bind.hpp>
#include <cstdio>
#include <cstring>
#include <math.h>

#include "BattleTask.h"
#include "CharaTask.h"
#include "ColliAttrManager.h"
#include "Config.h"
#include "CrowdManager.h"
#include "EnemyManager.h"
#include "EnvSeManager.h"
#include "Event/Action.h"
#include "Event/ActionProcessor.h"
#include "Event/PostSequence.h"
#include "Event/Sequence.h"
#include "Event/SequenceRoot.h"
#include "FriendManager.h"
#include "GameBgm.h"
#include "GameScene.h"
#include "GameTask.h"
#include "GameVoice.h"
#include "GimmickManager.h"
#include "Inventory.h"
#include "MapManager.h"
#include "MapTask.h"
#include "MemoryTag.h"
#include "NewStaffRoll.h"
#include "NpcManager.h"
#include "NpcTask.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "SkillEffectManager.h"
#include "atn/AudioDevice.h"
#include "atn/ConstantCurve.h"
#include "atn/D2A_Task.h"
#include "atn/DrawHelper.h"
#include "atn/EffectManager.h"
#include "atn/FadeCapture.h"
#include "atn/FadeColor.h"
#include "atn/File.h"
#include "atn/MatrixUtil.h"
#include "atn/Mindows.h"
#include "atn/MindowsFolder.h"
#include "atn/Pad.h"
#include "atn/Quaternion.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"
#include "atn/SE.h"
#include "atn/SinusCurve.h"
#include "atn/SoundManager.h"
#include "atn/StringUtil.h"
#include "atn/TextAnimation.h"
#include "atn/VideoTHP.h"
#include "db/CharaParam.h"
#include "db/MapTable.h"

#include <nw4r/math/math_triangular.h>

// Entry of the event table, sizeof 0x60 (0x8020F71C).
struct EventTableEntry {
    int mId;                    // +0x00
    char mFileName[0x5C];       // +0x04
};
struct EventTable;

// Lights that are added to those of the scene, 0x8007A154 removes one.
struct LightList {
    void Add(atn::Light light) { mLights.push_back(light); }

    std::vector<atn::Light> mLights;  // +0x00
};

extern "C" {
EventTable* fn_8020F130();
EventTableEntry* fn_8020F71C(EventTable* table, int id);
void fn_8010D98C();
void fn_8007A154(LightList* list, int index);
extern const atn::Vector2 lbl_807C7028;  // (0, 0)
extern LightList* lbl_8087EEF8;

int fn_805A38F4(const char* name, int, int);
void fn_8049D52C(char* name, int type, int id, int sub);  // name of a map
void fn_803C3894(GameScene* scene, char* file, unsigned int size, int kind);
void fn_805477CC(atn::Task* parent);  // creates NpcManager::instance_
void fn_80334B38(atn::Task* parent);  // creates EnemyManager::instance_

// Method of Event::Sequence.
void fn_80576034(Event::Sequence* sequence, const char* fileName, int);
}

namespace atn {
inline Light* RenderManager::fn_804848C4() const { return mScene->GetLight(0); }
}  // namespace atn

// Places of the text of ActionMessagePrint; the original name is unknown.
atn::Vector2 lbl_807C8AB0[3] = {
    atn::Vector2(0.5f, 0.81f),
    atn::Vector2(0.5f, 0.5f),
    atn::Vector2(0.95f, 0.8f),
};

namespace Event {

Manager* Manager::s_Instance;

// The cut that is played after a cut: the target of its first "check" action (type 8) that leaves it, else the cut
// that follows.
static Cut* fn_8047B768(const Sequence* sequence, const Cut* cut) {
    Cut* next = 0;
    Cut* follow = sequence->FindCut(cut->fn_8053B02C());
    int frame = 0;
    for (int i = 0; i < cut->GetSectionCount(); i++) {
        Section* section = cut->GetSection(i);
        if (section->mUnk14 != 0 && section->mUnk0C == 1) {
            for (int j = 0; j < section->GetChannelCount(); j++) {
                Channel* channel = section->GetChannel(j);
                if (channel->mUnk10 != 0 && channel->mUnk0C == 8) {
                    for (int k = 0; k < channel->GetActionCount(); k++) {
                        Action* action = channel->GetAction(k);
                        if (action->mStartFrame < frame) {
                            continue;
                        }
                        int type = action->GetParamInt(0);
                        if (type == 0) {
                            int id = action->GetParamInt(1);
                            if (id & 0x8000) {
                                int cutId = id & ~0x8000;
                                if (sequence->FindCut(cutId) != cut) {
                                    next = sequence->FindCut(cutId);
                                }
                            } else {
                                Label* label = sequence->FindLabel(id);
                                if (label->mCut != cut) {
                                    next = label->mCut;
                                } else {
                                    frame = label->mUnk10;
                                }
                            }
                        } else if (type == 1) {
                            int id = action->GetParamInt(1);
                            if (id & 0x8000) {
                                int cutId = id & ~0x8000;
                                if (sequence->FindCut(cutId) != cut) {
                                    next = sequence->FindCut(cutId);
                                }
                            } else {
                                Label* label = sequence->FindLabel(id);
                                if (label->mCut != cut) {
                                    next = label->mCut;
                                } else {
                                    frame = label->mUnk10;
                                }
                            }
                        } else if (type == 2 || type == 3) {
                            int id = action->GetParamInt(5);
                            if (id & 0x8000) {
                                int cutId = id & ~0x8000;
                                if (sequence->FindCut(cutId) != cut) {
                                    next = sequence->FindCut(cutId);
                                }
                            } else {
                                Label* label = sequence->FindLabel(id);
                                if (label->mCut != cut) {
                                    next = label->mCut;
                                }
                                if (label->mCut == cut) {
                                    frame = label->mUnk10;
                                }
                            }
                        }
                        if (next != 0) {
                            break;
                        }
                    }
                    if (next != 0) {
                        break;
                    }
                }
            }
            if (next != 0) {
                break;
            }
        }
    }
    if (next == 0 && follow != cut) {
        next = follow;
    }
    return next;
}

// Length of a cut in frames: up to the first "check" (8) or "cut adjust" (53) action that ends it, without the frames
// that the others skip.
static int fn_8047BBBC(const Sequence* sequence, const Cut* cut) {
    if (sequence == 0 || cut == 0) {
        return 0;
    }
    sequence->FindCut(cut->fn_8053B02C());  // the result is not used
    int frame = 0;
    int end = cut->mUnk2C;
    int skipped = 0;
    int isEnd = 0;
    for (int i = 0; i < cut->GetSectionCount(); i++) {
        Section* section = cut->GetSection(i);
        if (section->mUnk14 != 0 && section->mUnk0C == 1) {
            for (int j = 0; j < section->GetChannelCount(); j++) {
                Channel* channel = section->GetChannel(j);
                if (channel->mUnk10 != 0 && (channel->mUnk0C == 53 || channel->mUnk0C == 8)) {
                    for (int k = 0; k < channel->GetActionCount(); k++) {
                        Action* action = channel->GetAction(k);
                        if (action->mStartFrame < frame) {
                            continue;
                        }
                        if (action->mType == 8) {
                            int type = action->GetParamInt(0);
                            if (type == 0) {
                                int id = action->GetParamInt(1);
                                if (id & 0x8000) {
                                    int cutId = id & ~0x8000;
                                    if (sequence->FindCut(cutId) != cut) {
                                        end = action->mStartFrame;
                                        isEnd = 1;
                                        break;
                                    }
                                } else {
                                    Label* label = sequence->FindLabel(id);
                                    if (label->mCut != cut) {
                                        end = action->mStartFrame;
                                        isEnd = 1;
                                        break;
                                    }
                                    frame = label->mUnk10;
                                    skipped += frame - action->mStartFrame;
                                }
                            } else if (type == 1) {
                                int id = action->GetParamInt(1);
                                if (id & 0x8000) {
                                    int cutId = id & ~0x8000;
                                    if (sequence->FindCut(cutId) != cut) {
                                        end = action->mStartFrame;
                                        isEnd = 1;
                                        break;
                                    }
                                } else {
                                    Label* label = sequence->FindLabel(id);
                                    if (label->mCut != cut) {
                                        end = action->mStartFrame;
                                        isEnd = 1;
                                        break;
                                    }
                                    frame = label->mUnk10;
                                    skipped += frame - action->mStartFrame;
                                }
                            } else if (type == 2 || type == 3) {
                                int id = action->GetParamInt(5);
                                if (id & 0x8000) {
                                    int cutId = id & ~0x8000;
                                    if (sequence->FindCut(cutId) != cut) {
                                        end = action->mStartFrame;
                                        isEnd = 1;
                                        break;
                                    }
                                } else {
                                    Label* label = sequence->FindLabel(id);
                                    if (label->mCut != cut) {
                                        end = action->mStartFrame;
                                        isEnd = 1;
                                        break;
                                    }
                                    frame = label->mUnk10;
                                    skipped += frame - action->mStartFrame;
                                }
                            }
                        } else if (action->mType == 53) {
                            if (action->mEndFrame - action->mStartFrame <= 0) {
                                end = action->mStartFrame;
                                isEnd = 1;
                                break;
                            }
                            skipped += action->mEndFrame - action->mStartFrame;
                            frame = action->mEndFrame;
                        }
                    }
                    if (isEnd) {
                        break;
                    }
                }
            }
            if (isEnd) {
                break;
            }
        }
    }
    return end - skipped;
}

// The first "multi-audio play" action (43) whose first parameter is 0.
static Action* fn_8047BFF4(Sequence* sequence) {
    for (Cut* cut = Sequence::GetFirstCut(sequence); cut != 0; cut = fn_8047B768(sequence, cut)) {
        for (int i = 0; i < cut->GetSectionCount(); i++) {
            Section* section = cut->GetSection(i);
            if (section->mUnk0C == 1) {
                for (int j = 0; j < section->GetChannelCount(); j++) {
                    Channel* channel = section->GetChannel(j);
                    if (channel->mUnk0C == 43) {
                        for (int k = 0; k < channel->GetActionCount(); k++) {
                            Action* action = channel->GetAction(k);
                            if (action->GetParamInt(0) == 0) {
                                return action;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

// Turns the second direction towards the first.
static atn::Vector3 fn_8047C1D8(const atn::Vector3& a, const atn::Vector3& b, float rate) {
    atn::Quaternion to = atn::EulerQuaternion(atn::fn_80011034(a));
    atn::Quaternion from = atn::EulerQuaternion(atn::fn_80011034(b));
    from = atn::Slerp(from, to, rate);
    atn::Vector3 result(0.0f, 0.0f, 1.0f);
    atn::Matrix3x4 matrix;
    PSMTXQuat(matrix.m, (const ::Quaternion*)&from);
    PSMTXMultVec(matrix.m, (const Vec*)&result, (Vec*)&result);
    return result;
}

inline void Manager::SceneBackup::Get(atn::Scene* scene) {
    mFog = scene->GetFog();
    mAmbient = scene->GetAmbientLight();
    mUnk02C = scene->fn_801856AC();
    mUnk03C = scene->fn_8047C778();
    mUnk04C = scene->GetGodRay();
    mUnk094 = scene->GetShadow();
    mUnk0BC = scene->GetColorMatrix();
    mUnk10C = scene->fn_8047C848();
    mUnk148 = scene->mReflect;
    mLight = *scene->GetLight(0);
}

void Manager::SceneBackup::Set(atn::Scene* scene) {
    scene->GetFog() = mFog;
    scene->GetAmbientLight() = mAmbient;
    scene->fn_801856AC() = mUnk02C;
    scene->fn_8047C778() = mUnk03C;
    scene->GetGodRay() = mUnk04C;
    scene->GetShadow() = mUnk094;
    scene->GetColorMatrix() = mUnk0BC;
    scene->fn_8047C848() = mUnk10C;
    scene->fn_8047CB6C(mUnk148);
    *scene->GetLight(0) = mLight;
}

void Manager::SceneBackup::SetLerp(atn::Scene* scene, float rate) {
    scene->GetFog() = mFog;
    scene->GetAmbientLight() = atn::Lerp(mAmbient, scene->GetAmbientLight(), rate);
    scene->fn_801856AC() = atn::Lerp(mUnk02C, scene->fn_801856AC(), rate);
    scene->fn_8047C778() = atn::Lerp(mUnk03C, scene->fn_8047C778(), rate);
    scene->GetGodRay().mColor = atn::Lerp(mUnk04C.mColor, scene->GetGodRay().mColor, rate);
    scene->GetGodRay().mUnk38 = atn::Lerp(mUnk04C.mUnk38, scene->GetGodRay().mUnk38, rate);
    scene->GetGodRay().mUnk24 = atn::Lerp(mUnk04C.mUnk24, scene->GetGodRay().mUnk24, rate);
    scene->GetShadow() = mUnk094;
    for (unsigned int i = 0; i < 4; i++) {
        scene->GetColorMatrix().mRow[i] = atn::Lerp(mUnk0BC.mRow[i], scene->GetColorMatrix().mRow[i], rate);
    }
    scene->fn_8047C848() = mUnk10C;
    scene->fn_8047CB6C(mUnk148);
    scene->GetLight(0)->SetDirection(
        fn_8047C1D8(mLight.GetDirection(), scene->GetLight(0)->GetDirection(), rate));
    scene->GetLight(0)->SetColor(atn::Lerp(mLight.GetColor(), scene->GetLight(0)->GetColor(), rate));
}

void Manager::StartPreloadVoice() {
    if (Config::instance_->mPreloadEventVoice != 0 && atn::AudioDevice::GetInstance() != 0 &&
        atn::AudioDevice::GetInstance()->IsOpen()) {
        if (mSequence != 0 && mSequence->mUnk190 == 5406) {
            return;
        }
        if (GameVoice::instance_ != 0) {
            GameVoice::instance_->fn_803EB4A8(0, 0);
        }
        mUnk2378 = -1;
        if (mVoiceActions.size() != 0) {
            fn_80489A50(mVoiceActions[0].mAction, 1);
        }
        mUnk237C = 1;
    }
}

void Manager::EndPreloadVoice() {
    mUnk2378 = -1;
    if (GameVoice::instance_ != 0) {
        GameVoice::instance_->fn_803EB4A8(0, 1);
    }
    mUnk237C = 0;
}

Manager::Manager(atn::Task* parent)
    : atn::Task(parent), mSequence(0), mFrameStep(1.0f), mSkip(0), mActiveCamera(0), mUnk1A3C(0), mDebugCamera(0),
      mDebugInfoDisplay(0), mUnk1A48(0), mUnk1A4C(1), mUnk1A50(62), mUnk1A54(0), mFastForwardSpeed(8.0f), mScene(0),
      mUnk1A84(0.0f), mUnk1A88(0), mUnk1A8C(5), mUnk1A90(0), mUnk1A94(0), mUnk1A98(0), mFadeCapture(0),
      mUnk1E74(0), mUnk1E78(0), mUnk1E88(0.0f), mUnk1E8C(0.0f), mDrawViewEventSphere(0), mUnk1EA4(0), mUnk1EA8(0), mUnk1EAC(0),
      mUnk1EB0(0), mUnk1EB4(30.0f), mUnk1F1C(0), mUnk1F34(0), mUnk1F58(0), mUnk1F5C(0), mMultiAudioStartOffset(0),
      mMultiAudioStartDelay(2), mUnk1F68(0.0f), mUnk1F6C(0.0f), mUnk1F70(0), mUnk237C(0), mUnk2380(0),
      mSimulateWave(0), mFixEventDelay(1), mDraw2DMode(0), mUnk2390(0), mUnk2400(0), mUnk2448(0) {
    fn_8054E578();
    fn_8010D98C();
    for (int i = 0; i < 16; i++) {
        mUnk0074[i] = 0;
    }
    mUnk1AB0.mUnk000 = 0;
    mUnk1AB0.mUnk001 = 0;
    mUnk1DE4 = -1;
    mUnk1DE8 = 0;
    mUnk1DF8 = 0;
    for (int i = 0; i < 3; i++) {
        mUnk1DEC[i] = 0;
    }
    mUnk1A7C = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_c_black_mask.d2a", 0);
    mUnk1A7C->SetTaskPause(1);
    mUnk1A80 = atn::D2A_Task::SetTask(this, "/event2/d2anime/ui_event_start_flash.d2a", 0);
    mUnk1A80->SetTaskPause(1);
    mFadeColor = atn::FadeColor::fn_8006A250(this, 0, 0, 0);
    mFadeColor->SetTaskPause(1);
    mUnk1AA0 = 0;
    mUnk1AA4 = 0;
    mUnk1AAC = 0;
    SequenceRoot::Create(this);
    PostSequence::Create(this);
    atn::TextAnimation::SetTask(this);

    atn::MindowsFolder* folder = mFolder.CreateFolder("Event");
    folder->AddBool("DebugCamera", &mDebugCamera, 0, 0);
    folder->AddBool("DebugInfoDisplay", &mDebugInfoDisplay, 0, 0);
    folder->AddBool("DrawViewEventSphere", &mDrawViewEventSphere, 0, 0);
    folder->AddBool("SimulateWave", &mSimulateWave, 0, 0);
    folder->AddBool("FixEventDelay", &mFixEventDelay, 0, 0);
    folder->AddInt("MAStartOffset", &mMultiAudioStartOffset, 0, 9999, 1, 0, 0);
    folder->AddInt("MAStartDelay", &mMultiAudioStartDelay, 0, 9999, 1, 0, 0);
    folder->AddInt("Draw2DMode", &mDraw2DMode, 0, 5, 1, 0, 0);
    atn::MindowsFolder* autoLightFix = folder->AddFolder("AutoLightFix");
    autoLightFix->AddInt("Type", &mAutoLightFix.mType, 0, 3, 1, 0, 0);
    autoLightFix->AddFloat("Ratio", &mAutoLightFix.mRatio, 0.0f, 1.0f, 0.1f, 0, 0);
    autoLightFix->AddFloat("KeyIntensity", &mAutoLightFix.mKeyIntensity, 0.0f, 1.0f, 0.1f, 0, 0);
    autoLightFix->AddFloat("AmbientIntensity", &mAutoLightFix.mAmbientIntensity, 0.0f, 1.0f, 0.1f, 0, 0);
    folder->AddFloat("AcceptAnimeScale", &mAcceptAnimeScale, 0.0f, 10.0f, 0.1f, 0, 0);
    folder->AddFloat("AcceptAnimeSpeed", &mAcceptAnimeSpeed, 0.0f, 10.0f, 0.1f, 0, 0);
    folder->AddFloat("FastForwardSpeed", &mFastForwardSpeed, 1.0f, 100.0f, 0.1f, 0, 0);

    mUnk1EB8.fn_800C1814("/data/texture/gm044_000a.texture");
    mUnk1EB8.mUnk00 = 0;
    mUnk1EB8.mUnk04 = atn::Vector2(0.0f, 0.0f);
    mUnk1EB8.mUnk0C = atn::Vector2(0.0f, 0.0f);
    mUnk1F0C = 1;
    mColorMatrix.mEnabled = 0;
    mColorMatrix.mRow[0] = atn::Vector4(1.0f, 0.0f, 0.0f, 0.0f);
    mColorMatrix.mRow[1] = atn::Vector4(0.0f, 1.0f, 0.0f, 0.0f);
    mColorMatrix.mRow[2] = atn::Vector4(0.0f, 0.0f, 1.0f, 0.0f);
    mColorMatrix.mRow[3] = atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f);
    mUnk2404Bit7 = 0;
    mMapFrozen = 0;
    mPlayerFrozen = 0;
    mEnemyFrozen = 0;
    mNpcFrozen = 0;
    mCrowdFrozen = 0;
    mGradations[0] = atn::D2A_Task::SetTask(this, "/data/d2anime/ev_gradation.d2a", 0);
    mGradations[0]->SetTaskPause(1);
    mGradations[1] = atn::D2A_Task::SetTask(this, "/data/d2anime/ev_gradation.d2a", 0);
    mGradations[1]->SetTaskPause(1);
    mUnk0048 = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_aspect_event.d2a", 0);
    mUnk0048->SetTaskPause(1);
    mUnk004C = atn::Vector3(lbl_807C7030);
    mAcceptAnimeScale = 5.0f;
    mAcceptAnimeSpeed = 2.0f;
    mSeek = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_seek.d2a", 0);
    mSeek->SetTaskPause(1);
    mUnk2424 = lbl_807C7028;
    mUnk242C = lbl_807C7028;
    mUnk2434 = 0.0f;
    mSeekArrow = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_seek_arow.d2a", 0);
    mSeekArrow->SetTaskPause(1);
    mUnk243C = atn::Vector3(0.0f, 0.0f, 1.0f);
    mUnk23B4 = 0;
    if (Config::instance_->mPreloadEventMA == 0) {
        mMultiAudioStartOffset = 0;
    }
}

Manager::~Manager() {
    s_Instance = 0;
    fn_8048E904();
    fn_8054F384();
}

Manager* Manager::SetTask(atn::Task* parent) {
    if (s_Instance == 0) {
        s_Instance = new (MEMORY_TAG_4, "", "", 0) Manager(parent);
    }
    return s_Instance;
}

void Manager::fn_8047E528() {
    for (std::vector<Sequence*>::iterator it = mSequences.begin(); it != mSequences.end(); ++it) {
        (*it)->DeleteTask();
    }
    mSequences.clear();
    for (int i = 0; i < 16; i++) {
        mUnk0074[i] = 0;
    }
    mSequence = 0;
}

Sequence* Manager::GetSequence(int id) {
    if (mSequence != 0 && id == mSequence->mUnk190) {
        return mSequence;
    }
    for (int i = 0; i < (int)mSequences.size(); i++) {
        Sequence* sequence = mSequences[i];
        if (id == sequence->mUnk190) {
            return sequence;
        }
    }
    return 0;
}

int Manager::Request(int id) {
    if (GetSequence(id) == 0) {
        EventTableEntry* entry = fn_8020F71C(fn_8020F130(), id);
        if (entry == 0) {
            return 0;
        }
        char fileName[256];
        sprintf(fileName, "event2/%s.event", entry->mFileName);
        Sequence* sequence = Sequence::SetTask(SequenceRoot::instance_);
        mSequences.push_back(sequence);
        sequence->mUnk190 = id;
        fn_80576034(sequence, fileName, 0);
    }
    return 1;
}

int Manager::fn_8047E964(int id, int wait) {
    if (wait && !mUnk23B8.full()) {
        mUnk23B8.push_back(Request23B8(id));
    } else {
        Sequence* sequence = GetSequence(id);
        if (sequence == 0) {
            return 0;
        }
        sequence->fn_8053F6F0();
    }
    return 1;
}

void Manager::PrepareSound(int id) {
    Sequence* sequence = GetSequence(id);
    if (sequence != 0 && sequence->mUnk98Bit17 != 1 && (sequence->mUnk50 == 1 || sequence->mUnk50 == 3)) {
        if (Config::instance_->mPreloadEventMA != 0) {
            mUnk1F38.clear();
            mUnk1F5C = 0;
            PrepareMultiAudio(sequence, 0, 0, 0);
        }
        s_Instance->CreateVoiceList(sequence);
        s_Instance->StartPreloadVoice();
        sequence->mUnk98Bit17 = 1;
    }
}

int Manager::Play(int id, atn::Vector3 position, float rotation, int arg4) {
    Sequence* sequence = GetSequence(id);
    if (sequence == 0) {
        return 0;
    }
    if (sequence->mUnk50 == 1 || sequence->mUnk50 == 3) {
        if (mSequence != 0) {
            return 0;
        }
        mUnk00B8.clear();
        fn_8047F994(1, 0);
        mSequence = sequence;
        mActiveCamera = 0;
        mUnk1A3C = 0;
        mUnk1EA4 = 0;
        mUnk1EB0 = 0;
        mUnk1EA8 = 0;
        if (sequence->mUnk50 == 1) {
            if (BattleTask::instance_ != 0) {
                BattleTask::instance_->fn_801011B8();
            }
            if (SkillEffectManager::instance_ != 0) {
                SkillEffectManager::instance_->fn_8059C330(0);
            }
            atn::EffectManager::instance_->fn_8023A60C(0);
            atn::EffectManager::instance_->fn_8023A60C(3);
            atn::EffectManager::instance_->fn_8023A60C(5);
        }
        PrepareSound(id);
        for (int i = 0; i < (int)sequence->mCuts.size(); i++) {
            Cut* cut = sequence->GetCut(i);
            if (sequence->mUnk98Bit23 == 1) {
                cut->mUnk10 = 0;
            } else if (sequence->mMovies.GetCount() > 0) {
                if (cut->mUnk10 != 0) {
                    cut->mUnk10 = 2;
                }
            } else if (cut->mUnk10 == 1 || cut->mUnk10 == 2) {
                cut->mUnk10 = 3;
            }
            if ((id == 9105 || id == 9203) && cut->mUnk10 != 0) {
                cut->mUnk10 = 0;
            }
        }
        if (mUnk1A90 != 0) {
            mUnk1A90 = 0;
        }
    } else {
        for (int i = 0; i < 16; i++) {
            if (mUnk0074[i] == 0) {
                mUnk0074[i] = sequence;
                break;
            }
        }
    }
    sequence->SetCurrentCut(sequence->GetCutIndex(sequence->FindCut(sequence->mUnk94)));
    sequence->mUnk1AC = arg4;
    sequence->fn_8054F9E0();
    for (atn::static_deque<Request23B8, 8>::iterator it = mUnk23B8.begin(); it != mUnk23B8.end(); ++it) {
        if (id == it->mId) {
            mUnk23B8.erase(it);
            break;
        }
    }
    return 1;
}

int Manager::Stop(int id, int skip) {
    Sequence* sequence = GetSequence(id);
    if (sequence == 0) {
        return 0;
    }
    if (sequence->mUnk50 == 1 || sequence->mUnk50 == 3) {
        mSequence = 0;
        mUnk00B8.clear();
        if (mSequence == 0) {
            if (!skip) {
                if (mUnk1E78 != 0 || mUnk1F1C != 0) {
                    if (mUnk1F1C & 0x200000) {
                        fn_80488534(sequence, 60);
                    } else {
                        fn_80488534(sequence, 15);
                    }
                }
                mMultiAudio.Stop(60);
                mMultiAudio.mUnk08.Release();
            }
            EndPreloadVoice();
            ClearVoiceList();
        }
    } else {
        for (int i = 0; i < 16; i++) {
            if (mUnk0074[i] == sequence) {
                mUnk0074[i] = 0;
                break;
            }
        }
    }
    if (skip) {
        int id = sequence->mUnk190;
        Sequence* found = GetSequence(id);
        if (found != 0 && (found->mUnk50 == 1 || found->mUnk50 == 3)) {
            mUnk2380 = id;
        }
    }
    sequence->fn_8054FB14(skip);
    sequence->LoopExecute();
    sequence->fn_80540668(skip);
    return 1;
}

int Manager::IsPrepared(int id) {
    Sequence* sequence = GetSequence(id);
    if (sequence == 0) {
        return 1;
    }
    return sequence->GetState() >= 5 || sequence->GetState() == 0;
}

int Manager::fn_8047F2EC(int id) {
    Sequence* sequence = GetSequence(id);
    if (sequence == 0) {
        return 0;
    }
    return sequence->GetState() == 10;
}

int Manager::IsFinished(int id) {
    Sequence* sequence = GetSequence(id);
    if (sequence == 0) {
        return 1;
    }
    return sequence->fn_8047F400() || sequence->GetState() == 0;
}

int Manager::fn_8047F420(int id) {
    Sequence* sequence = GetSequence(id);
    if (sequence == 0) {
        return 1;
    }
    return sequence->mUnk50 == 1;
}

int Manager::fn_8047F498(int id) {
    Sequence* sequence = GetSequence(id);
    if (sequence == 0) {
        return 1;
    }
    return sequence->mUnk50 == 3;
}

int Manager::fn_8047F510(int id) {
    Sequence* sequence = GetSequence(id);
    if (sequence == 0) {
        return 1;
    }
    return sequence->mUnk98Bit23;
}

int Manager::fn_8047F580() {
    if (mUnk2380 > 0) {
        const int& id = mUnk2380;
        Sequence* sequence = GetSequence(id);
        if (sequence != 0) {
            if (mUnk1E78 != 0 || mUnk1F1C != 0) {
                if (mUnk1F1C & 0x200000) {
                    fn_80488534(sequence, 60);
                } else {
                    fn_80488534(sequence, 15);
                }
            }
            mMultiAudio.Stop(60);
            mMultiAudio.mUnk08.Release();
            sequence->fn_8054FBCC();
            sequence->fn_805406A4();
            if (sequence == mSequence) {
                mSequence = 0;
            }
        }
        mUnk2380 = 0;
        return 1;
    }
    return 0;
}

int Manager::fn_8047F6B0(int frame) {
    mUnk1AA4 = frame;
    if (mUnk1AA0 == 0) {
        mUnk1AA0 = 1;
    } else if (mUnk1AA0 == 2) {
        mUnk1AA0 = 3;
    }
    return mUnk1AA0;
}

void Manager::fn_8047F6E4() {
    if (mUnk1AAC != 0) {
        if (mUnk1AA0 == 0) {
            mUnk1AA0 = 1;
        } else if (mUnk1AA0 == 2) {
            mUnk1AA0 = 3;
        }
        if (mUnk1AA0 == 3) {
            mUnk1AAC = 0;
        }
    }
}

void Manager::fn_8047F730() {
    atn::FadeCapture* fade = GameTask::instance_ != 0 ? GameTask::instance_->mFadeCapture : mFadeCapture;
    if (mUnk1AA0 == 1) {
        fade->mHold = 0;
        fade->mStart = 0;
        fade->mColorStart = 0xFFFFFFFF;
        fade->mColorEnd = 0x00FFFFFF;
        fade->mUnk78 = 18;
        fade->mDuration = mUnk1AA4;
        fade->mStep = 1;
        fade->fn_8006A900();
        mUnk1AA0 = 2;
    } else if (mUnk1AA0 == 3) {
        fade->MeltTask();
        fade->mTime = 0;
        fade->mDepth = -100.0f;
        fade->mActive = 1;
        mUnk1AA0 = 4;
    } else if (mUnk1AA0 == 4) {
        fade->mStep = (int)(0.2f + mFrameStep);
        if (fade->fn_8006A204()) {
            fade->mStep = 1;
            fade->mActive = 0;
            mUnk1AA0 = 0;
        }
    }
}

void Manager::fn_8047F850(int duration, unsigned int colorStart, unsigned int colorEnd) {
    mFadeColor->mDuration = duration;
    mFadeColor->mColorStart = colorStart;
    mFadeColor->mColorEnd = colorEnd;
    mFadeColor->mTime = 0;
    mFadeColor->mActive = 1;
    mFadeColor->mStart = 0;
}

void Manager::fn_8047F88C(int frame) {
    if (frame > 0) {
        mUnk1AAC = 1;
        mUnk1AA4 = frame;
    }
}

void Manager::fn_8047F8A4(float depth) {
    mFadeColor->mDepth = depth;
}

void Manager::fn_8047F8B0() {
    mFadeColor->mActive = 0;
}

void Manager::fn_8047F8C0(int pause) {
    if (mFadeColor != 0) {
        mFadeColor->SetTaskPause(pause);
    }
    if (mFadeCapture != 0) {
        mFadeCapture->SetTaskPause(pause);
    }
}

void Manager::fn_8047F91C() {
    Sequence* sequence = mSequence;
    if (sequence != 0) {
        sequence->fn_80550CE4();
        Stop(sequence->mUnk190, 0);
        sequence->SetState(14);
        fn_8048EC7C();
    }
}

void Manager::SetSpeed(float speed) {
    mFrameStep = speed;
    atn::RenderConfig::instance_->mFrameStep = speed;
}

void Manager::fn_8047F994(int command, int now) {
    if (command == 0 && Config::instance_->mUnk194 != 0 && mSequence != 0 && mSequence->mUnk190 == 413) {
        GameTask::instance_->fn_80370B78(-1, 0, 0, 0.0f);
        mSequence->SetState(11);
        return;
    }
    mUnk00B8.push_back(command);
    if (now) {
        fn_8047FCC0();
    }
}

// Passed to boost::bind; the name is descriptive.
static void StopSoundHandle(atn::SoundCore& core, int fadeFrames) {
    core.mHandle.Stop(fadeFrames);
}

void Manager::fn_8047FAD0() {
    atn::RenderConfig::MotionBlur motionBlur;
    motionBlur.mUnk00 = 1;
    motionBlur.mUnk04 = 0;
    motionBlur.mUnk08 = 0;
    motionBlur.mUnk0C = 1.0f;
    motionBlur.mUnk10 = 0.0f;
    atn::RenderConfig::instance_->mMotionBlur = motionBlur;
    SetSpeed(mFastForwardSpeed);
    mSkip = 1;
    if (strlen(mUnk1F38.c_str()) != 0) {
        mMultiAudio.Stop(30);
        mMultiAudio.mUnk08.Release();
        mUnk1F34 = 0;
    }
    atn::SoundManager::instance_->fn_800D0DB0(boost::bind(StopSoundHandle, _1, 10), 2);
    if (GameVoice::instance_ != 0) {
        GameVoice::instance_->fn_803EB4A8(1, 0);
    }
}

void Manager::fn_8047FCC0() {
    while (!mUnk00B8.empty()) {
        int command = mUnk00B8.front();
        mUnk00B8.pop_front();
        if (command == 2) {
            fn_8047F91C();
        } else if (command == 0) {
            Sequence* sequence = mSequence;
            if (sequence != 0 && sequence->mUnk50 == 1 && sequence->GetState() == 10) {
                switch (sequence->fn_80541214()->mUnk10) {
                case 1:
                    if (mSequence != 0) {
                        Sequence* current = mSequence;
                        Cut* cut = current->fn_80541214();
                        if (cut != 0) {
                            current->fn_80541538(current->GetCutIndex(cut), cut->mUnk2C);
                        }
                    }
                    break;
                case 2:
                    fn_8047F91C();
                    break;
                case 3:
                    fn_8047FAD0();
                    break;
                }
                Cut* cut = sequence->fn_80541214();
                atn::SoundManager::instance_->StopCategory(3, 10, cut->mUnk10 == 3);
            }
        } else if (command == 1) {
            if (mSkip != 0) {
                atn::RenderConfig::instance_->mMotionBlur = mUnk1AB0.mMotionBlur;
                SetSpeed(1.0f);
                mSkip = 0;
                Sequence* sequence = mSequence;
                if (strlen(mUnk1F38.c_str()) != 0) {
                    if (sequence == 0 || sequence->mUnk190 != 5403 || sequence->fn_80541214() == 0 ||
                        (sequence->fn_80541214()->mUnk0C != 7 && sequence->fn_80541214()->mUnk0C != 8)) {
                        PrepareResumeMultiAudio(60);
                    }
                }
            }
        }
    }
}

CharaTask* Manager::fn_8047FF70(int kind, int charaId, const atn::Vector3& position, float rotation) {
    if (charaId >= 199900 && charaId <= 199999) {
        charaId = db::GetCharaIdFromPlayerType(Inventory::instance_->mUnk64A0[charaId % 100]);
    }
    CharaTask* chara;
    if (kind == 0) {
        chara = PlayerManager::instance_->fn_8000D9F0();
        if (mUnk1A60.size() != 0) {
            chara->SetTaskPause(0);
        }
    } else {
        chara = NpcTask::SetTask(NpcManager::instance_, charaId);
        chara->fn_8016DF3C(kind);
        if (chara->mParam != 0) {
            for (int i = 0; i < 4; i++) {
                chara->EquipArms(chara->mParam->mUnkD4[i], chara->mParam->mUnkD8[i], -1);
            }
        }
    }
    if (chara == 0) {
        return 0;
    }
    chara->mPosition = position;
    chara->mRotation = atn::Vector3(0.0f, rotation, 0.0f);
    chara->mStatus.mUnkE8.mUnk9C |= 1;
    chara->SetControlMode(9);
    chara->mColliCapsule.SetFlags(1);
    mUnk1A70.push_back(chara);
    return chara;
}

int Manager::fn_804803A4() {
    if (mUnk1DE4 >= 0) {
        return 0;
    }
    for (int i = 0; i < (int)mUnk1A60.size(); i++) {
        if (!mUnk1A60[i]->IsQueriedTask()) {
            return 0;
        }
    }
    for (int i = 0; i < (int)mUnk1A70.size(); i++) {
        if (!mUnk1A70[i]->IsQueriedTask()) {
            return 0;
        }
    }
    return 1;
}

MapTask* Manager::fn_80480438() {
    if (mUnk1A60.size() != 0) {
        return mUnk1A60[0];
    }
    return GameTask::instance_ != 0 ? GameTask::instance_->GetCurrentMap() : 0;
}

void Manager::fn_80480468(Sequence* sequence, unsigned int flags) {
    if (mUnk1DEC[0] == sequence->GetMapNo().mType && mUnk1DEC[1] == sequence->GetMapNo().mId &&
        mUnk1DEC[2] == sequence->GetMapNo().mSub) {
        if (mUnk1DEC[0] != 1) {
            flags |= 0x10000000;
        }
    }
    if (flags != 0) {
        for (int i = 0; i < (int)mUnk1A70.size(); i++) {
            mUnk1A70[i]->DeleteTask();
        }
        mUnk1A70.clear();
        if (!(flags & 0x10000000)) {
            if (mScene != 0) {
                mScene->DeleteTask();
                mScene = 0;
            }
            for (int i = 0; i < (int)mUnk1A60.size(); i++) {
                mUnk1A60[i]->DeleteTask();
            }
            mUnk1A60.clear();
        }
    }
    mUnk1DE4 = 2;
    mUnk1DE8 = sequence;
    mUnk1DF8 = flags;
}

void Manager::fn_804805B4() {
    mUnk23B8.clear();
    mUnk1A70.clear();
    fn_8047F580();
}

static std::string fn_804805CC(int id, int a, int b) {
    return atn::Format("map\\tw%02d\\tw%02d_%02d_%02d.map", id, id, a, b);
}

void Manager::fn_804805F0(Sequence* sequence, unsigned int flags) {
    int type = sequence->GetMapNo().mType;
    int id = sequence->GetMapNo().mId;
    int sub = sequence->GetMapNo().mSub;
    const MapIdTable* table = db::GetMapIdTableFromId(type, id, sub);
    if ((flags & 0x10) && (flags & 0x10000000) == 0 && table != 0) {
        char fileName[0x100];
        char name[0x100];
        unsigned int size;
        fn_8049D52C(name, type, id, sub);
        sprintf(fileName, "/game_scene/%s.gs", name);
        char* file = atn::FileReadBuffer(fileName, size, false);
        mScene = GameScene::SetTask(this, type, id, sub);
        mScene->FreezeTask();
        fn_803C3894(mScene, file, size, 0);
        atn::FileFreeBuffer(file, false);
        if (type == 1 && Config::instance_->mLoadTownSubScript != 0) {
            sprintf(fileName, "/game_scene/tw_subquest.gs");
            if (atn::FileExist(fileName)) {
                char* subFile = atn::FileReadBuffer(fileName, size, false);
                fn_803C3894(mScene, subFile, size, 1);
                atn::FileFreeBuffer(subFile, false);
            }
            sprintf(fileName, "/game_scene/tw_hintnpc.gs");
            if (atn::FileExist(fileName)) {
                char* subFile = atn::FileReadBuffer(fileName, size, false);
                fn_803C3894(mScene, subFile, size, 2);
                atn::FileFreeBuffer(subFile, false);
            }
        }
        if (GimmickManager::instance_ == 0) {
            GimmickManager::SetTask(this);
        }
        mScene->fn_803CA530();
    }
    if ((flags & 0x100) && (flags & 0x10000000) == 0 && table != 0 && (flags & 0x200) == 0) {
        const atn::static_vector<MapTask*, 64>& maps = MapManager::instance_->GetMaps();
        for (int i = 0; i < (int)maps.size(); i++) {
            MapManager::instance_->RemoveMap(maps[i]);
        }
        if (type == 1) {
            std::string fileName = atn::Format("database\\map\\tw%02d_%02d.twn", id, sub);
            mUnk1A60.push_back(MapTask::SetTask(this, fileName.c_str()));
            mUnk1A60[0]->mType = type;
            mUnk1A60[0]->mId = id;
            mUnk1A60[0]->mSubId = sub;
            for (int i = 0; i < (int)(sequence->mUnk5C.size() / 2); i++) {
                fileName = fn_804805CC(id, sequence->mUnk5C[i * 2 + 1], sequence->mUnk5C[i * 2]);
                mUnk1A60.push_back(MapTask::SetTask(this, fileName.c_str()));
            }
        } else {
            mUnk1A60.push_back((MapTask*)MapTask::SetTask(this, type, id, sub));
        }
        if (atn::AudioDevice::GetInstance() != 0) {
            atn::AudioDevice::GetInstance()->fn_8004895C();
            atn::AudioDevice::GetInstance()->fn_80049654();
            const char* groups[2] = {"GROUP_SYSTEM", "GROUP_PC001"};
            atn::AudioDevice::GetInstance()->fn_8004829C(groups, 2);
        }
        if (table != 0) {
            atn::SE::LoadBank(table->mUnk68);
        }
        if (ColliAttrManager::instance_ == 0) {
            ColliAttrManager::SetTask(this);
        }
        ColliAttrManager::instance_->CreateColliAttrListFromMapID(type, id, sub);
        if (GameBgm::instance_ == 0) {
            GameBgm::SetTask(this);
        }
        if (GameVoice::instance_ == 0) {
            GameVoice::SetTask(this);
        }
    }
    if (flags & 0x4000) {
        if (PlayerManager::instance_ == 0) {
            PlayerManager::SetTask(this);
        }
        if (Inventory::instance_ == 0) {
            Inventory::fn_80442F10();
        }
        PlayerManager::instance_->fn_80549F18(type);
        fn_8047FF70(0, 1, lbl_807C7030, 0.0f);
    }
    if (flags & 0x1000) {
        if (NpcManager::instance_ == 0) {
            fn_805477CC(this);
        }
        if (EnemyManager::instance_ == 0) {
            fn_80334B38(this);
        }
        if (FriendManager::instance_ == 0) {
            FriendManager::SetTask(this);
        }
        if (Inventory::instance_ == 0) {
            Inventory::fn_80442F10();
        }
        GameScene* scene = mScene;
        if (scene != 0) {
            if (flags & 0x2000) {
                for (int i = 0; i < (int)scene->mUnk80.size(); i++) {
                    if (sequence->fn_80541D00(1, scene->mUnk80[i].mId)) {
                        CharaTask* chara = fn_8047FF70(1, scene->mUnk80[i].mCharaId, scene->mUnk80[i].mPosition,
                                                       scene->mUnk80[i].mRotationY);
                        chara->mUnk58 = scene->mUnk80[i].mId;
                    }
                }
                for (int i = 0; i < (int)scene->mUnk88.size(); i++) {
                    if (sequence->fn_80541D00(2, scene->mUnk88[i].mId)) {
                        CharaTask* chara = fn_8047FF70(2, scene->mUnk88[i].mCharaId, scene->mUnk88[i].mPosition,
                                                       scene->mUnk88[i].mRotationY);
                        chara->mUnk58 = scene->mUnk88[i].mId;
                    }
                }
                for (int i = 0; i < (int)scene->mUnk90.size(); i++) {
                    if (sequence->fn_80541D00(3, scene->mUnk90[i].mId)) {
                        CharaTask* chara = fn_8047FF70(3, scene->mUnk90[i].mCharaId, scene->mUnk90[i].mPosition,
                                                       scene->mUnk90[i].mRotationY);
                        chara->mUnk58 = scene->mUnk90[i].mId;
                    }
                }
            } else {
                for (int i = 0; i < (int)scene->mUnk80.size(); i++) {
                    CharaTask* chara = fn_8047FF70(1, scene->mUnk80[i].mCharaId, scene->mUnk80[i].mPosition,
                                                   scene->mUnk80[i].mRotationY);
                    chara->mUnk58 = scene->mUnk80[i].mId;
                }
                for (int i = 0; i < (int)scene->mUnk88.size(); i++) {
                    CharaTask* chara = fn_8047FF70(2, scene->mUnk88[i].mCharaId, scene->mUnk88[i].mPosition,
                                                   scene->mUnk88[i].mRotationY);
                    chara->mUnk58 = scene->mUnk88[i].mId;
                }
                for (int i = 0; i < (int)scene->mUnk90.size(); i++) {
                    CharaTask* chara = fn_8047FF70(3, scene->mUnk90[i].mCharaId, scene->mUnk90[i].mPosition,
                                                   scene->mUnk90[i].mRotationY);
                    chara->mUnk58 = scene->mUnk90[i].mId;
                }
            }
        }
    }
}

void Manager::fn_804814F8() {
    Sequence* sequence = mSequence;
    Cut* cut = sequence != 0 ? sequence->fn_80541214() : 0;
    if (cut != 0 && sequence->GetState() == 10) {
        if (cut->mUnk14 != 0 && mUnk1A7C->IsFreezeTask()) {
            if (mUnk1A7C->IsFreezeTask() != 0) {
                mUnk1A7C->SetTimer(1.0f);
                mUnk1A7C->SetTimerStep(1.0f);
                mUnk1A7C->MeltTask();
            }
        } else if (cut->mUnk14 == 0 && !mUnk1A7C->IsFreezeTask()) {
            if (mUnk1A90 == 0) {
                mUnk1A90 = 1;
                mUnk1A8C = 5;
            }
        }
    }
    if (!mUnk1A7C->IsFreezeTask() && mUnk1A7C->GetTimerStep() < 0.0f && mUnk1A7C->GetTimer() <= 1.0f) {
        mUnk1A7C->FreezeTask();
    }
    if (mUnk1A90 != 0) {
        if (mUnk1A8C == -1) {
            mUnk1A90 = 0;
            mUnk1A7C->SetTimerStep(-1.0f);
        } else {
            mUnk1A8C--;
        }
    }
}

int Manager::fn_80481654() {
    return !mUnk1A7C->IsFreezeTask();
}

int Manager::fn_80481668() {
    return !mUnk1A7C->IsFreezeTask() && mUnk1A7C->GetTimerStep() >= 0.0f;
}

void Manager::fn_8048169C(int now) {
    if (now == 0) {
        if (mUnk1A90 == 0) {
            mUnk1A90 = 1;
            mUnk1A8C = 5;
        }
    } else {
        mUnk1A7C->SetTimer(0.0f);
        mUnk1A7C->FreezeTask();
        mUnk1A90 = 0;
        mUnk1A8C = -1;
    }
}

void Manager::fn_804816F4() {
    if (mUnk1A80->IsFreezeTask()) {
        mUnk1A80->SetTimer(0.0f);
        mUnk1A80->SetTimerStep(1.0f);
        mUnk1A80->MeltTask();
        atn::RenderConfig::Unk374 param;
        param.mUnk04 = atn::RenderConfig::instance_->mUnk374.mUnk04;
        param.mEnabled = 1;
        param.mAngle = 0.0f;
        param.mColor.Set(0.7f, 0.9f, 0.95f, 1.0f);
        param.mScale = -2.0f;
        param.mZoom = 0.05f;
        atn::RenderConfig::instance_->SetUnk374(param);
    }
}

void Manager::fn_804817D4() {
    if (!mUnk1A80->IsFreezeTask()) {
        mUnk1A80->FreezeTask();
        mUnk1A88 = 1;
    }
}

void Manager::fn_80481800(int value) {
    mUnk1EA4 = value;
    if (value != 0) {
        mUnk1EB0 = 0;
    }
}

void Manager::fn_80481818() {
    if (mUnk1A88 == 1) {
        atn::RenderConfig::Unk374 param = atn::RenderConfig::instance_->GetUnk374();
        if (param.mEnabled == 0) {
            mUnk1A88 = 0;
            return;
        }
        mUnk1A88 = 2;
        mUnk1A84 = mSequence->mUnk198;
        if (mUnk23B4 != 0) {
            atn::SE::Play("SE_UICOM_011", 1.0f, 0, -1);
            mUnk0048->FreezeTask();
            atn::Vector2 position(320.0f, 224.0f);
            atn::Vector2 scale(mAcceptAnimeScale, mAcceptAnimeScale);
            mUnk0048->mData.mVars.SetVariablePos("basePos", position.x, 0);
            mUnk0048->mData.mVars.SetVariablePos("basePos", position.y, 1);
            mUnk0048->mData.mVars.SetVariablePos("basePos", scale.x, 2);
            mUnk0048->mData.mVars.SetVariablePos("basePos", scale.y, 3);
            mUnk0048->SetTimerStep(mAcceptAnimeSpeed);
            mUnk0048->SetTimer(0.0f);
            mUnk0048->SetLoop(0);
            mUnk0048->MeltTask();
            mUnk23B4 = 0;
        }
    }
}


void Manager::fn_80481A20() {
    if (mUnk1A88 == 2) {
        float time = mSequence->mUnk198 - mUnk1A84;
        atn::RenderConfig::Unk374 param = atn::RenderConfig::instance_->GetUnk374();
        if (param.mEnabled == 0) {
            mUnk1A88 = 0;
            return;
        }
        param.mZoom = atn::Lerp(0.05f, -0.6f, MIN(MAX(time / 20.0f, 0.0f), 1.0f));
        if (time >= 20.0f) {
            mUnk1A88 = 0;
            param.mEnabled = 0;
        }
        atn::RenderConfig::instance_->SetUnk374(param);
    }
}

// Functions for MapManager::fn_80491528. The second argument is the data of the caller.

static void fn_80481B9C(MapArea* area, void* data) {
    Manager::Unk1AB0* backups = (Manager::Unk1AB0*)data;
    Manager::AreaBackup backup;
    backup.mBackup.Get(&area->mScene);
    backup.mArea = area->mNameCrc;
    backups->mUnk110.push_back(backup);
}

// Data of fn_804827D8 and fn_80482E4C.
struct AreaRestore {
    AreaRestore(Manager::Unk1AB0* backups) : mBackups(backups), mIndex(0), mLerp(false) {}  // 0x80483E80
    AreaRestore(Manager::Unk1AB0* backups, float rate)                                      // 0x80487BB4
        : mBackups(backups), mIndex(0), mLerp(true), mRate(rate) {}

    Manager::Unk1AB0* mBackups;  // +0x00
    int mIndex;                  // +0x04: used by fn_80482E4C
    bool mLerp;                  // +0x08
    float mRate;                 // +0x0C
};

static void fn_804827D8(MapArea* area, void* data) {
    AreaRestore* restore = (AreaRestore*)data;
    for (unsigned int i = 0; i < restore->mBackups->mUnk110.size(); i++) {
        if (area->mNameCrc == restore->mBackups->mUnk110[i].mArea) {
            if (restore->mLerp) {
                restore->mBackups->mUnk110[i].mBackup.SetLerp(&area->mScene, restore->mRate);
            } else {
                restore->mBackups->mUnk110[i].mBackup.Set(&area->mScene);
            }
            return;
        }
    }
}

static void fn_80482B24(MapArea* area, void* data) {
    area->mScene.SetUnk074((Unk800C16C0*)data);
    area->mScene.mUnk0C8 = -1;
}

// Data of fn_80482B54.
struct ColorMatrixBlend {
    ColorMatrixBlend(atn::RenderConfig::ColorMatrix& param, float rate) : mIndex(0), mRate(rate) { mParam = param; }

    std::vector<atn::RenderConfig::ColorMatrix> mAreas;  // +0x00
    int mIndex;                                 // +0x0C
    atn::RenderConfig::ColorMatrix mParam;               // +0x10
    float mRate;                                // +0x60
};

static void fn_80482B54(MapArea* area, void* data) {
    ColorMatrixBlend* blend = (ColorMatrixBlend*)data;
    if (blend->mIndex < (int)blend->mAreas.size()) {
        atn::RenderConfig::ColorMatrix param = blend->mAreas[blend->mIndex];
        atn::RenderConfig::ColorMatrix target = blend->mParam;
        float rate = blend->mRate;
        for (int i = 0; i < 4; i++) {
            param.mRow[i].x = param.mRow[i].x * rate + target.mRow[i].x * (1.0f - rate);
            param.mRow[i].y = param.mRow[i].y * rate + target.mRow[i].y * (1.0f - rate);
            param.mRow[i].z = param.mRow[i].z * rate + target.mRow[i].z * (1.0f - rate);
            param.mRow[i].w = param.mRow[i].w * rate + target.mRow[i].w * (1.0f - rate);
        }
        area->mScene.mUnk260 = 1;
        area->mScene.mColorMatrix = param;
        blend->mIndex++;
    }
}

static void fn_80482D90(MapArea* area, void* data) {
    atn::Light* source = (atn::Light*)data;
    atn::Light* light = area->mScene.GetLight(0);
    light->SetDirection(source->GetDirection());
    light->SetColor(source->GetColor());
}

static void fn_80482DF4(MapArea* area, void* data) {
    atn::RenderConfig::GodRay* source = (atn::RenderConfig::GodRay*)data;
    area->mScene.mGodRay.mColor = source->mColor;
    area->mScene.mGodRay.mUnk20 = source->mUnk20;
    area->mScene.mGodRay.mUnk1C = source->mUnk1C;
}

static void fn_80482E28(MapArea* area, void* data) {
    area->mScene.mUnk01C = *(atn::Color*)data;
}

static void fn_80482E4C(MapArea* area, void* data) {
    AreaRestore* restore = (AreaRestore*)data;
    if (restore->mIndex < (int)restore->mBackups->mUnk110.size()) {
        atn::Color color = restore->mBackups->mUnk110[restore->mIndex].mBackup.mUnk02C;
        area->mScene.mUnk01C = color;
        restore->mIndex++;
    }
}

static void fn_80482EB4(MapArea* area, void* data) {
    area->mScene.mAmbient = *(atn::Color*)data;
}

// The map of the game, or the first one without a game. Inlined in the next two functions; the name is descriptive.
static inline MapTask* GetCurrentMap() {
    MapTask* map = 0;
    if (GameTask::instance_ != 0 && GameTask::instance_->GetCurrentMap() != 0) {
        map = GameTask::instance_->GetCurrentMap();
    }
    if (map == 0 && MapManager::instance_ != 0 && MapManager::instance_->GetMapCount() != 0) {
        map = MapManager::instance_->GetMap(0);
    }
    return map;
}

void Manager::fn_80482ED8() {
    if (mUnk1AB0.mUnk000 != 0) {
        return;
    }
    atn::RenderConfig* config = atn::RenderConfig::instance_;
    if (config == 0) {
        return;
    }
    atn::RenderManager* manager = atn::RenderManager::instance_;
    if (manager != 0) {
        mUnk1AB0.mBloom = config->mBloom;
        mUnk1AB0.mDof = config->mDof;
        mUnk1AB0.mMotionBlur = config->mMotionBlur;
        mUnk1AB0.mUnk0DC = config->mUnk374;
        config->SetUnk374(atn::RenderConfig::Unk374());
        mUnk1AB0.mUnk100 = config->mRain;
        mUnk1AB0.mUnk120.Get(manager->fn_800C16B4());
        mUnk1AB0.mUnk110.clear();
        MapManager::instance_->fn_80491528(fn_80481B9C, &mUnk1AB0);
        mUnk1AB0.mUnk11C = atn::RenderManager::instance_->fn_800C16B4()->mUnk074;
        MapTask* map = GetCurrentMap();
        if (map != 0) {
            mUnk1AB0.mUnk2BC = map->mBrightness;
        }
        mUnk1AB0.mUnk2B4 = GameBgm::instance_ != 0 ? GameBgm::instance_->GetNumber() : -1;
        mUnk1AB0.mUnk2B8 = GameBgm::instance_ != 0 ? GameBgm::instance_->mCurrent.mVolume : 0.0f;
        mUnk1AB0.mUnk000 = 1;
    }
}

void Manager::fn_80483714(int changeBgm, int keep) {
    if (mUnk1AB0.mUnk000 == 0) {
        return;
    }
    atn::RenderConfig* config = atn::RenderConfig::instance_;
    if (config == 0) {
        return;
    }
    atn::RenderManager* manager = atn::RenderManager::instance_;
    if (manager != 0) {
        RestoreMotionBlur();
        config->mBloom = mUnk1AB0.mBloom;
        config->mDof = mUnk1AB0.mDof;
        config->SetUnk374(mUnk1AB0.mUnk0DC);
        config->mRain = mUnk1AB0.mUnk100;
        mUnk1AB0.mUnk001 = 0;
        mUnk1AB0.mUnk120.Set(manager->fn_800C16B4());
        AreaRestore restore(&mUnk1AB0);
        MapManager::instance_->fn_80491528(fn_804827D8, &restore);
        MapTask* map = GetCurrentMap();
        if (map != 0) {
            map->mBrightness = mUnk1AB0.mUnk2BC;
        }
        if (mSkip != 0) {
            SetSpeed(1.0f);
            mSkip = 0;
        }
        atn::RenderManager::instance_->fn_800C16B4()->SetUnk074(mUnk1AB0.mUnk11C);
        atn::TextAnimation::instance_->fn_800DAA3C(0);
        if (keep == 0) {
            fn_80483E94(changeBgm);
            mUnk1AB0.mUnk000 = 0;
        }
    }
}

void Manager::fn_80483E94(int changeBgm) {
    if (mUnk1AB0.mUnk000 == 0) {
        return;
    }
    if (changeBgm != 0 && mUnk1AB0.mUnk2B4 != -1 && GameBgm::instance_ != 0) {
        GameBgm::instance_->ChangeBgm(mUnk1AB0.mUnk2B4, mUnk1AB0.mUnk2B8, 60, 1, 0);
    }
    if (atn::SoundManager::instance_ != 0) {
        atn::SoundManager::instance_->StopCategory(3, 60, 0);
    }
    if (EnvSeManager::instance_ != 0) {
        EnvSeManager::instance_->fn_80360780(1, 4, 60);
        EnvSeManager::instance_->fn_803606CC(1, 4, 60);
    }
    if (ColliAttrManager::instance_ != 0 && ColliAttrManager::instance_->mEnableSe == 0) {
        ColliAttrManager::instance_->mEnableSe = 1;
    }
    mUnk1AB0.mUnk000 = 0;
}

atn::RenderConfig::ColorMatrix* Manager::fn_80483F70() {
    atn::Sphere sphere;
    sphere.mCenter = s_Instance->fn_80484074()->mTarget;
    sphere.mRadius = 30.0f;
    atn::RenderConfig::ColorMatrix* param = &atn::RenderConfig::instance_->mColorMatrix;
    if (MapManager::instance_ != 0) {
        MapArea* area = MapManager::instance_->FindArea(sphere);
        if (area != 0) {
            *param = area->mScene.GetColorMatrix();
        }
    }
    return param;
}

void Manager::fn_80484088(atn::RenderConfig::ColorMatrix& param, float rate) {
    ColorMatrixBlend blend(param, rate);
    for (int i = 0; i < (int)mUnk1AB0.mUnk110.size(); i++) {
        blend.mAreas.push_back(mUnk1AB0.mUnk110[i].mBackup.mUnk0BC);
    }
    MapManager::instance_->fn_80491528(fn_80482B54, &blend);
}

void Manager::fn_804846FC(const atn::Vector3& direction, unsigned int argb) {
    atn::Light* light = atn::RenderManager::instance_->fn_800C16B4()->GetLight(0);
    light->SetDirection(direction);
    light->SetColor(atn::Color(argb));
    MapManager::instance_->fn_80491528(fn_80482D90, light);
}

atn::Light Manager::fn_804848D0() {
    s_Instance->fn_80480438();
    atn::Sphere sphere;
    sphere.mCenter = s_Instance->fn_80484074()->mTarget;
    sphere.mRadius = 30.0f;
    MapArea* area = MapManager::instance_->FindArea(sphere);
    if (area != 0) {
        return *area->mScene.GetLight(0);
    }
    return *atn::RenderManager::instance_->fn_804848C4();
}

void Manager::fn_80484A78(unsigned int argb) {
    atn::Color color(argb);
    MapManager::instance_->fn_80491528(fn_80482EB4, &color);
}

void Manager::fn_80484BF4() {
    atn::RenderManager::instance_->fn_800C16B4()->SetUnk074(&mUnk1EB8);
    atn::Scene* scene = atn::RenderManager::instance_->fn_800C16B4();
    scene->mUnk0C8 = -1;
    MapManager::instance_->fn_80491528(fn_80482B24, &mUnk1EB8);
}

void Manager::fn_80484D40(atn::Vector2 position, atn::Vector2 speed, float rate) {
    mUnk1F08 = rate;
    mUnk1EB8.mUnk04.x = speed.x;
    mUnk1EB8.mUnk04.y = speed.y;
    mUnk1EB8.mUnk0C = position;
}

void Manager::fn_80484D64(atn::Vector2 position, atn::Vector2 speed) {
    mUnk1EB8.mUnk04.x = speed.x;
    mUnk1EB8.mUnk04.y = speed.y;
    if (mUnk1F0C != 0) {
        if (mUnk1EB8.mUnk0C.x < position.x && mUnk1EB8.mUnk0C.y < position.y) {
            mUnk1EB8.mUnk0C += position * mUnk1F08;
        } else {
            mUnk1EB8.mUnk0C = position;
        }
    } else if (mUnk1EB8.mUnk0C.x > 0.0f && mUnk1EB8.mUnk0C.y > 0.0f) {
        mUnk1EB8.mUnk0C -= position * mUnk1F08;
    } else {
        mUnk1EB8.mUnk0C -= position * 0.0f;
    }
}

void Manager::fn_80484E88() {
    atn::RenderManager::instance_->fn_800C16B4()->SetUnk074(0);
    if (MapManager::instance_ != 0) {
        MapManager::instance_->fn_80491528(fn_80482B24, 0);
    }
}

void Manager::fn_80484FBC() {
    int count = lbl_8087EEF8->mLights.size();
    for (int i = 0; i < count; i++) {
        fn_8007A154(lbl_8087EEF8, 0);
    }
    mUnk1F10.clear();
}

// Numbers of the lights without one of their own.
static const int LIGHT_SPOT = -1;
static const int LIGHT_DIRECTIONAL = -2;

void Manager::fn_80485028(int id, const atn::Vector3& position, float radius, unsigned int argb) {
    for (int i = 0; i < (int)mUnk1F10.size(); i++) {
        if (id == mUnk1F10[i]) {
            mUnk1F10.erase(mUnk1F10.begin() + i);
            fn_8007A154(lbl_8087EEF8, i);
            break;
        }
    }
    mUnk1F10.push_back(id);
    atn::Light light;
    light.fn_800791B4(position, radius, atn::Color(argb));
    lbl_8087EEF8->Add(light);
}

void Manager::fn_80485964(const atn::Vector3& position, const atn::Vector3& direction, float arg3, float arg4,
                          unsigned int argb) {
    for (int i = 0; i < (int)mUnk1F10.size(); i++) {
        if (mUnk1F10[i] == LIGHT_SPOT) {
            mUnk1F10.erase(mUnk1F10.begin() + i);
            fn_8007A154(lbl_8087EEF8, i);
            break;
        }
    }
    mUnk1F10.push_back(LIGHT_SPOT);
    atn::Light light;
    light.fn_80079210(position, direction, arg3, arg4, atn::Color(argb));
    lbl_8087EEF8->Add(light);
}

void Manager::fn_804862C4(const atn::Vector3& direction, unsigned int argb) {
    for (int i = 0; i < (int)mUnk1F10.size(); i++) {
        if (mUnk1F10[i] == LIGHT_DIRECTIONAL) {
            mUnk1F10.erase(mUnk1F10.begin() + i);
            fn_8007A154(lbl_8087EEF8, i);
            break;
        }
    }
    mUnk1F10.push_back(LIGHT_DIRECTIONAL);
    atn::Light light;
    light.fn_800790D0(direction, atn::Color(argb));
    lbl_8087EEF8->Add(light);
}

void Manager::fn_80486BEC(unsigned int argb, float value) {
    atn::RenderConfig::GodRay& param = atn::RenderManager::instance_->fn_800C16B4()->mGodRay;
    param.mColor = atn::Color(argb);
    param.mUnk1C = value;
    param.mUnk20 = value;
    MapManager::instance_->fn_80491528(fn_80482DF4, &param);
}

void Manager::fn_80486DAC(unsigned int argb) {
    atn::Color& color = atn::RenderManager::instance_->fn_800C16B4()->mUnk01C;
    color = atn::Color(argb);
    MapManager::instance_->fn_80491528(fn_80482E28, &color);
}

void Manager::fn_80486F50() {
    AreaRestore restore(&mUnk1AB0);
    MapManager::instance_->fn_80491528(fn_80482E4C, &restore);
}

void Manager::fn_80487064(unsigned int brightness) {
    if (brightness <= 3) {
        MapTask* map = GetCurrentMap();
        if (map != 0) {
            map->mBrightness = brightness;
        }
    }
}

void Manager::fn_804870F4() {
    MapTask* map = GetCurrentMap();
    if (map != 0) {
        map->mBrightness = mUnk1AB0.mUnk2BC;
    }
}

bool Manager::Query() {
    if (GameTask::instance_ == 0 && mFadeCapture == 0) {
        mFadeCapture = atn::FadeCapture::SetTask(this, 10, 0xFFFFFFFF, 0x00FFFFFF, 0);
        mFadeCapture->SetTaskPause(1);
        mFadeCapture->mUnk78 = 0x12;
    }
    if (!mUnk1A7C->IsQueriedTask()) {
        return false;
    }
    if (!mUnk1A80->IsQueriedTask()) {
        return false;
    }
    if (!mFadeColor->IsQueriedTask()) {
        return false;
    }
    if (mFadeCapture != 0 && !mFadeCapture->IsQueriedTask()) {
        return false;
    }
    if (mUnk1EB8.fn_800C1990()) {
        return false;
    }
    if (!mGradations[0]->IsQueriedTask()) {
        return false;
    }
    if (!mGradations[1]->IsQueriedTask()) {
        return false;
    }
    if (!mSeek->IsQueriedTask()) {
        return false;
    }
    if (!mSeekArrow->IsQueriedTask()) {
        return false;
    }
    if (!mUnk0048->IsQueriedTask()) {
        return false;
    }
    mUnk1A7C->SetTaskPause(0);
    mUnk1A7C->FreezeTask();
    mUnk1A7C->SetLoop(0);
    mUnk1A80->SetTaskPause(0);
    mUnk1A80->FreezeTask();
    mUnk1A80->SetLoop(0);
    mFadeColor->SetTaskPause(0);
    mFadeColor->mActive = 0;
    mGradations[0]->SetTaskPause(0);
    mGradations[0]->FreezeTask();
    mGradations[0]->SetLoop(0);
    mGradations[1]->SetTaskPause(0);
    mGradations[1]->FreezeTask();
    mGradations[1]->SetLoop(0);
    mUnk0048->SetTaskPause(0);
    mUnk0048->FreezeTask();
    mUnk0048->SetLoop(0);
    if (mFadeCapture != 0) {
        mFadeCapture->SetTaskPause(0);
        mFadeCapture->FreezeTask();
        mFadeCapture->mFlagAtEnd = 1;
    }
    mSeek->SetTaskPause(0);
    mSeek->SetLoop(0);
    mSeek->FreezeTask();
    mSeekArrow->SetTaskPause(0);
    mSeekArrow->SetLoop(1);
    mSeekArrow->FreezeTask();
    return true;
}

void Manager::LoopExecute() {
    if (mUnk1AB0.mUnk001 != 0) {
        mUnk1AB0.mUnk004 -= 0.1f;
        if (mUnk1AB0.mUnk004 <= 0.0f) {
            mUnk1AB0.mUnk120.Set(atn::RenderManager::GetInstance()->fn_800C16B4());
            AreaRestore restore(&mUnk1AB0);
            MapManager::GetInstance()->fn_80491528(fn_804827D8, &restore);
            mUnk1AB0.mUnk001 = 0;
        } else {
            mUnk1AB0.mUnk120.SetLerp(atn::RenderManager::GetInstance()->fn_800C16B4(), mUnk1AB0.mUnk004);
            AreaRestore restore(&mUnk1AB0, mUnk1AB0.mUnk004);
            MapManager::GetInstance()->fn_80491528(fn_804827D8, &restore);
        }
    }
    if (mUnk1DE8 != 0 && mUnk1DE4 >= 0) {
        if (mUnk1DE4 == 0) {
            mUnk1DEC[0] = mUnk1DE8->GetMapNo().mType;
            mUnk1DEC[1] = mUnk1DE8->GetMapNo().mId;
            mUnk1DEC[2] = mUnk1DE8->GetMapNo().mSub;
            fn_804805F0(mUnk1DE8, mUnk1DF8);
        }
        mUnk1DE4--;
    }
    if (mUnk1EA4 != 0) {
        mSeek->MeltTask();
        mSeekArrow->MeltTask();
        mUnk1EAC++;
        atn::Vector2 stick = lbl_807C7028;
        if (atn::Pad::GetInstance() != 0) {
            stick.x = -atn::Pad::GetInstance()->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_0, 0);
            stick.y = atn::Pad::GetInstance()->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_1, 0);
        }
        if (mUnk1EA8 != 0) {
            mSeek->SetVariableFloat("colorR", 195.0f);
            mSeek->SetVariableFloat("colorG", 65.0f);
            mSeek->SetVariableFloat("colorB", 80.0f);
            mSeek->SetTimerStep(1.0f);
            mUnk242C = lbl_807C7028;
        } else {
            mSeek->SetVariableFloat("colorR", 104.0f);
            mSeek->SetVariableFloat("colorG", 121.0f);
            mSeek->SetVariableFloat("colorB", 166.0f);
            mSeek->SetTimerStep(-1.0f);
            mUnk242C = stick * -6.0f;
        }
        mUnk2424 = atn::Lerp(mUnk2424, mUnk242C, 0.1f);
        mSeek->SetVariablePos("centerPos", mUnk2424.x, 0);
        mSeek->SetVariablePos("centerPos", mUnk2424.y, 1);
        mSeekArrow->SetVariablePos("centerPos", 320.0f + mUnk2424.x, 0);
        mSeekArrow->SetVariablePos("centerPos", 224.0f + mUnk2424.y, 1);
        atn::Vector3 direction(0.0f, 0.0f, 1.0f);
        if (mUnk1EAC >= 150) {
            if (mUnk1EA8 != 0) {
                mUnk2434 = MAX(0.0f, mUnk2434 - 0.1f);
            } else {
                mUnk2434 = MIN(1.0f, mUnk2434 + 0.1f);
                const atn::Camera& camera = atn::RenderManager::GetInstance()->GetCamera();
                atn::Vector3 front = camera.GetDirection();
                direction = mUnk1E94.mCenter - camera.GetPosition();
                if (direction.IsZero()) {
                    direction.Set(0.0f, 0.0f, 1.0f);
                }
                direction.fn_800F7FF0();
                atn::Matrix3x4 matrix = atn::RotMatrixY(atn::fn_80011034(front).y);
                direction = direction - front;
                direction.fn_80011410(atn::GetInverse(matrix));
                direction.z = 0.0f;
                if (direction.IsZero()) {
                    direction.Set(0.0f, 1.0f, 0.0f);
                }
                direction.fn_800F7FF0();
                direction.Set(-direction.x, 0.0f, direction.y);
            }
        } else {
            mUnk2434 = MAX(0.0f, mUnk2434 - 0.1f);
        }
        mSeekArrow->SetVariableFloat("arrowA", mUnk2434);
        mUnk243C = atn::Lerp(mUnk243C, direction, 0.15f);
        float angle = 0.0f;
        if (!mUnk243C.IsZero()) {
            angle = atn::RadToDeg(atn::fn_80011034(mUnk243C).y);
        }
        mSeek->SetVariableFloat("arrowRot", angle);
        mSeekArrow->SetVariableFloat("arrowRot", angle);
        if (mUnk1EB0 > 0) {
            mUnk1EB0++;
            if (mUnk1EB0 >= 3) {
                mUnk1EA4 = 0;
            }
        }
    } else {
        mSeek->fn_803D2A54();
        mSeek->FreezeTask();
        mUnk1EAC = 0;
        mUnk2424 = lbl_807C7028;
        mUnk242C = lbl_807C7028;
        mSeekArrow->FreezeTask();
        mUnk2434 = 0.0f;
        mUnk243C = atn::Vector3(0.0f, 0.0f, 1.0f);
    }
    if (!mUnk23B8.empty()) {
        Request23B8& request = mUnk23B8.front();
        if (atn::SoundManager::GetInstance() == 0 || atn::SoundManager::GetInstance()->fn_800D089C(8, 0) <= 0) {
            request.mUnk04++;
        } else {
            request.mUnk04 = 0;
        }
        if (request.mUnk04 > 10) {
            fn_8047E964(request.mId, 0);
            mUnk23B8.pop_front();
        }
    }
    if (mUnk1F6C > 0.0f) {
        mUnk1F6C -= atn::RenderConfig::GetInstance()->GetFrameStep();
        if (mUnk1F6C <= 0.0f) {
            mUnk1F6C = 0.0f;
        }
    }
    if (fn_80112F54() != 0 && !fn_80112F54()->fn_8047F400() && fn_80112F54()->fn_8047E5D4() == 3303 &&
        GameBgm::GetInstance() != 0 && !GameBgm::GetInstance()->fn_8037D34C()) {
        GameBgm::GetInstance()->fn_8037D3E8(1, 4, 0);
    }
}

void PostSequence::LoopExecute() {
    if (Manager::s_Instance->mUnk1A94 != 0) {
        atn::Camera& camera = Manager::s_Instance->mCameras[Manager::s_Instance->mUnk1A98];
        camera = *Manager::s_Instance->mUnk1A94;
        Manager::s_Instance->mCameras[Manager::s_Instance->mUnk1A98].fn_801162A4(1);
    }
    Sequence* sequence = Manager::s_Instance->mSequence;
    if (sequence != 0 && (sequence->GetState() == 10 || sequence->IsState11Or12())) {
        for (int i = 0; i < 4; i++) {
            Manager::s_Instance->mCameras[i].fn_801162A4(i == Manager::s_Instance->mActiveCamera);
        }
        if (sequence->mUnk98Bit29 == 1) {
            sequence->fn_8054FAD8();
            sequence->mUnk98Bit29 = 0;
        }
    }
    Manager::s_Instance->mUnk1A3C = Manager::s_Instance->mActiveCamera;
    Manager::s_Instance->fn_8047FCC0();
    Manager::s_Instance->fn_804814F8();
    Manager::s_Instance->fn_8047F730();
}

void Manager::Draw() {
    if (mSequence != 0) {
        if (mDebugInfoDisplay != 0) {
            mUnk1DFC.Draw(mUnk1E74);
        }
        if (mUnk1A48 != mDebugInfoDisplay) {
            if (mUnk1A48 != 0 && mDebugInfoDisplay == 0) {
                Config::instance_->mDrawSystemInfo = 0;
            }
            mUnk1A48 = mDebugInfoDisplay;
        }
        if (mDrawViewEventSphere != 0 && mUnk1EA4 != 0) {
            atn::DrawHelper::instance_->DrawLineSphere(mUnk1E94.mCenter, mUnk1E94.mRadius, 0.0f, 0xFFFFFF00);
        }
    }
}

void Manager::fn_80488050(Sequence* sequence, Action* action) {
    if (sequence == 0) {
        sequence = action->fn_805381CC();
    }
    int id = action->GetParamInt(1);
    float volume = action->GetParamFloat(2);
    int bgm = action->GetParamInt(3);
    int envSe = action->GetParamInt(4);
    int envSe2 = action->GetParamInt(5);
    int actors = action->GetParamInt(6);
    StringData* name = sequence->mSounds.Find(id);
    if (name != 0) {
        int frame = action->mFadeIn;
        fn_804881B8(sequence, name->GetName().c_str(), volume, frame, bgm, envSe, envSe2, actors, 0, 0x200000);
    }
}

void Manager::fn_804881B8(Sequence* sequence, const char* name, float volume, int frame, int bgm, int envSe, int envSe2,
                          int actors, int charas, unsigned int flags) {
    if ((mUnk1F1C & 0x80000000) != 0 && mUnk2380 > 0) {
        Sequence* last = GetSequence(mUnk2380);
        if (last != 0) {
            if ((mUnk1F1C & 0x200000) != 0) {
                fn_80488534(last, 60);
            } else {
                fn_80488534(last, 15);
            }
        }
    }
    flags |= mUnk1F1C;
    if (frame <= 0) {
        frame = 60;
    }
    if ((flags & 0x80000000) == 0) {
        mUnk1E78 = 1;
        mUnk1E7C = name;
        flags |= 0x80000000;
        mUnk1E88 = mUnk1E8C = 0.0f;
    }
    if ((flags & 1) == 0 && bgm != 0) {
        if (GameBgm::instance_ != 0) {
            GameBgm::instance_->fn_8037D3E8(1, 4, frame);
        }
        flags |= 1;
    }
    if ((flags & 2) == 0 && envSe != 0) {
        if (EnvSeManager::instance_ != 0) {
            EnvSeManager::instance_->fn_80360780(0, 4, frame);
        }
        flags |= 2;
    }
    if ((flags & 4) == 0 && envSe2 != 0) {
        if (EnvSeManager::instance_ != 0) {
            EnvSeManager::instance_->fn_803606CC(0, 4, frame);
        }
        flags |= 4;
    }
    if ((flags & 8) == 0 && actors != 0) {
        bool ready = true;
        for (int i = 0; i < sequence->mActors.GetCount(); i++) {
            if (sequence->mActors[i].GetState() == 0) {
                ready = false;
                break;
            }
        }
        if (ready) {
            for (int i = 0; i < sequence->mActors.GetCount(); i++) {
                Actor& actor = sequence->mActors[i];
                if (actor.IsChara()) {
                    actor.fn_80012774(0);
                }
            }
            if (ColliAttrManager::instance_ != 0) {
                ColliAttrManager::instance_->mEnableSe = 0;
            }
            flags |= 8;
        }
    }
    if ((flags & 0x10) == 0 && charas != 0) {
        PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
        while (player != 0) {
            player->mMotionCommand.mUnk11 = 0;
            player = player->GetNext();
        }
        EnemyTask* enemy = EnemyManager::instance_ != 0 ? EnemyManager::instance_->GetHead() : 0;
        while (enemy != 0) {
            enemy->mMotionCommand.mUnk11 = 0;
            enemy = enemy->GetNext();
        }
        NpcTask* npc = NpcManager::instance_ != 0 ? NpcManager::instance_->GetHead() : 0;
        while (npc != 0) {
            npc->mMotionCommand.mUnk11 = 0;
            npc = npc->GetNext();
        }
        if (ColliAttrManager::instance_ != 0) {
            ColliAttrManager::instance_->mEnableSe = 0;
        }
        flags |= 0x10;
    }
    mUnk1F1C = flags;
}

void Manager::fn_80488534(Sequence* sequence, int frame) {
    mUnk1E78 = 0;
    if (Config::instance_->mUnk194 != 0 && sequence->mUnk190 == 413) {
        return;
    }
    unsigned int flags = mUnk1F1C;
    if ((flags & 1) != 0 && GameBgm::instance_ != 0) {
        GameBgm::instance_->fn_8037D3E8(0, 4, frame);
    }
    if ((flags & 2) != 0 && EnvSeManager::instance_ != 0) {
        EnvSeManager::instance_->fn_80360780(1, 4, frame);
    }
    if ((flags & 4) != 0 && EnvSeManager::instance_ != 0) {
        EnvSeManager::instance_->fn_803606CC(1, 4, frame);
    }
    if ((flags & 8) != 0) {
        if (ColliAttrManager::instance_ != 0) {
            ColliAttrManager::instance_->mEnableSe = 1;
        }
        for (int i = 0; i < sequence->mActors.GetCount(); i++) {
            Actor& actor = sequence->mActors[i];
            if (actor.IsChara()) {
                actor.fn_80012774(1);
            }
        }
    }
    if ((flags & 0x10) != 0) {
        if (ColliAttrManager::instance_ != 0) {
            ColliAttrManager::instance_->mEnableSe = 1;
        }
        PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
        while (player != 0) {
            player->mMotionCommand.mUnk11 = 1;
            player = player->GetNext();
        }
        EnemyTask* enemy = EnemyManager::instance_ != 0 ? EnemyManager::instance_->GetHead() : 0;
        while (enemy != 0) {
            enemy->mMotionCommand.mUnk11 = 1;
            enemy = enemy->GetNext();
        }
        NpcTask* npc = NpcManager::instance_ != 0 ? NpcManager::instance_->GetHead() : 0;
        while (npc != 0) {
            npc->mMotionCommand.mUnk11 = 1;
            npc = npc->GetNext();
        }
    }
    mUnk1F1C = 0;
}

// Frames from the first cut to the start of another one. Inlined in the next functions; the name is descriptive.
static inline int GetCutStart(Sequence* sequence, Cut* end) {
    int frame = 0;
    for (Cut* cut = Sequence::GetFirstCut(sequence); cut != 0 && cut != end; cut = fn_8047B768(sequence, cut)) {
        frame += fn_8047BBBC(sequence, cut);
    }
    return frame;
}

void Manager::PrepareMultiAudio(Sequence* sequence, const char* name, int frame, int startTime) {
    if (name == 0) {
        Action* action = fn_8047BFF4(sequence);
        if (action == 0) {
            return;
        }
        StringData* data = sequence->mSounds.Find(action->GetParamInt(1));
        if (data == 0) {
            return;
        }
        int start = GetCutStart(sequence, action->fn_805381BC());
        mUnk1F58 = action->mStartFrame + start + mMultiAudioStartDelay;
        if (mUnk1F58 <= mMultiAudioStartDelay + 3 && sequence->GetState() != 10) {
            fn_80488050(sequence, action);
        }
        name = data->GetName().c_str();
    }
    if (mMultiAudio.mUnk08.GetCore() != 0) {
        mMultiAudio.Stop(frame);
        mMultiAudio.mUnk08.Release();
    }
    fn_805A38F4(name, 4, 0);
    atn::SoundManager::instance_->mUnk34D0 = 4;
    mMultiAudio.mUnk0C = 1;
    mMultiAudio.Load(name, startTime + mMultiAudioStartOffset);
    atn::SoundManager::instance_->mUnk34D0 = 0;
    mUnk1F34 = 1;
    mUnk1F38 = name;
}

void Manager::fn_80488A74(const char* name, int frame, float volume) {
    atn::AudioDevice* device;
    if (mMultiAudio.mUnk08.GetCore() == 0 ||
        ((device = atn::AudioDevice::GetInstance()) != 0 &&
         device->fn_80049B74(name) != mMultiAudio.mUnk08.fn_800CB6F8())) {
        PrepareMultiAudio(mSequence, name, frame, 0);
    }
    mMultiAudio.Start(1.0f, 0);
    if (mMultiAudioStartDelay > 0) {
        mMultiAudio.mUnk08.SetPause(1, 4, 0);
        mUnk1F68 = mMultiAudioStartDelay;
    }
    mUnk1F5C = 0;
}

void Manager::PrepareResumeMultiAudio(int frame) {
    if (mSequence == 0 || mSequence->fn_80541214() == 0 || strlen(mUnk1F38.c_str()) == 0) {
        return;
    }
    Cut* cut = mSequence->fn_80541214();
    if (cut == 0) {
        return;
    }
    mUnk1F5C = 0;
    Cut* next = fn_8047B768(mSequence, cut);
    if (next != 0 && mSequence->mUnk198 > cut->mUnk2C - 60) {
        next = fn_8047B768(mSequence, next);
        mUnk1F5C = 1;
    }
    if (next != 0) {
        int time = 1000.0f * (GetCutStart(mSequence, next) - mUnk1F58) / 30.0f;
        PrepareMultiAudio(mSequence, mUnk1F38.c_str(), frame, mMultiAudioStartOffset + MAX(time, 0));
        if (time >= 0) {
            mMultiAudio.Start(1.0f, frame);
            mMultiAudio.mUnk08.SetPause(1, 4, 0);
        }
    }
}

void Manager::fn_80488D6C() {
    mMultiAudio.mUnk08.SetPause(0, 4, 0);
}

void Manager::StopMultiAudio(int frame) {
    mMultiAudio.Stop(frame);
    mMultiAudio.mUnk08.Release();
}

void Manager::fn_80488DB8() {
    if (mUnk1F68 > 0.0f) {
        mUnk1F68 -= atn::RenderConfig::GetInstance()->GetFrameStep();
        if (mUnk1F68 <= 0.0f) {
            mUnk1F68 = 0.0f;
            mMultiAudio.mUnk08.SetPause(0, 4, 0);
        }
    }
}

// Order of the voices. The name is descriptive.
struct VoiceActionLess {
    bool operator()(const Manager::VoiceAction& a, const Manager::VoiceAction& b) const { return a.mUnk04 < b.mUnk04; }
};

void Manager::CreateVoiceList(const Sequence* sequence) {
    ClearVoiceList();
    const Cut* cut = sequence->FindCut(sequence->mUnk94);
    int start = 0;
    while (cut != 0) {
        for (int i = 0; i < cut->GetSectionCount(); i++) {
            Section* section = cut->GetSection(i);
            if (section->mUnk14 != 0 && section->mUnk0C == 1) {
                for (int j = 0; j < section->GetChannelCount(); j++) {
                    Channel* channel = section->GetChannel(j);
                    if (channel->mUnk10 != 0 && channel->mUnk0C == 5 && channel->GetActionCount() > 0) {
                        for (int k = 0; k < channel->GetActionCount(); k++) {
                            Action* action = channel->GetAction(k);
                            const StringData* name = sequence->mSounds.Find(action->GetParamInt(0));
                            if (name == 0 || name->GetName().empty()) {
                                continue;
                            }
                            if (atn::AudioDevice::GetInstance() != 0 &&
                                !atn::AudioDevice::GetInstance()->HasSound(name->GetName().c_str())) {
                                continue;
                            }
                            if (!mVoiceActions.empty() && sequence->mUnk190 == 3609) {
                                const StringData* last = sequence->mSounds.Find(
                                    mVoiceActions.back().mAction->GetParamInt(0));
                                if (name->GetName() == last->GetName()) {
                                    continue;
                                }
                            }
                            mVoiceActions.push_back(VoiceAction(action, start + action->mStartFrame));
                        }
                    }
                }
            }
        }
        start += cut->mUnk2C;
        cut = fn_8047B768(sequence, cut);
    }
    std::sort(mVoiceActions.begin(), mVoiceActions.end(), VoiceActionLess());
    mUnk2378 = -1;
}

void Manager::fn_80489A2C() {
    mUnk2378 = -1;
    if (GameVoice::instance_ != 0) {
        GameVoice::instance_->fn_803EB4A8(0, 1);
    }
}

void Manager::fn_80489A50(Action* action, int now) {
    if (Config::instance_->mPreloadEventVoice == 0 || atn::AudioDevice::GetInstance() == 0 ||
        !atn::AudioDevice::GetInstance()->IsOpen()) {
        return;
    }
    if (GameVoice::instance_ != 0 &&
        (GameVoice::instance_->fn_803EB338() != 0 || GameVoice::instance_->fn_803EBA54() == 0)) {
        return;
    }
    if (mSequence == 0) {
        return;
    }
    Action* next = 0;
    if (action == 0) {
        if (mUnk2378 >= 0 || mUnk237C != 0) {
            int index = mUnk2378 + 1;
            if (index >= 0 && index < (int)mVoiceActions.size()) {
                next = mVoiceActions[index].mAction;
            }
        }
    } else {
        for (unsigned int i = 0; i < mVoiceActions.size(); i++) {
            VoiceAction& voice = mVoiceActions[i];
            if (action == voice.mAction) {
                if (now == 0) {
                    mUnk2378 = i;
                }
                int index = mUnk2378 + 1;
                if (index >= 0 && index < (int)mVoiceActions.size()) {
                    next = mVoiceActions[index].mAction;
                }
                break;
            }
        }
    }
    if (next != 0) {
        int id = next->GetParamInt(0);
        StringData* name = next->fn_805381E0()->mSounds.Find(id);
        if (name != 0 && fn_805A38F4(name->GetName().c_str(), 8, 0) != 0 && GameVoice::instance_ != 0 &&
            GameVoice::instance_->fn_803EB338() == 0 &&
            GameVoice::instance_->fn_803EB038(name->GetName().c_str(), 0) != 0) {
            mUnk2378++;
            if (mUnk237C == 0) {
                mUnk237C = 1;
            }
        }
    }
}

void Manager::fn_80489C98() {
    mUnk2390 = 1;
    Cut* cut;
    Sequence* sequence = mSequence;
    if (sequence != 0) {
        cut = sequence->fn_80541214();
        if (cut != 0) {
            sequence->fn_80541538(sequence->GetCutIndex(cut), cut->mUnk2C);
        }
    }
}

void Manager::MoveCurve::fn_80489D08(int type) {
    if (mCurve != 0) {
        delete mCurve;
        mCurve = 0;
    }
    if (mCurve2 != 0) {
        delete mCurve2;
        mCurve2 = 0;
    }
    if (mPoints != 0) {
        delete mPoints;
        mPoints = 0;
    }
    switch (type) {
    case 0:
        mCurve = new (MEMORY_TAG_1, "", "", 0) atn::ConstantCurve(1.0f);
        break;
    case 1:
        mCurve = new (MEMORY_TAG_1, "", "", 0) atn::SinusCurve(1.0f, 3.14159f, 0.0f);
        break;
    case 2:
        mCurve = new (MEMORY_TAG_1, "", "", 0) atn::SinusCurve(1.0f, 3.14159f, 0.0f);
        mCurve2 = new (MEMORY_TAG_1, "", "", 0) atn::ConstantCurve(0.5f);
        break;
    case 3:
        mCurve = new (MEMORY_TAG_1, "", "", 0) atn::SinusCurve(1.0f, 3.14159f, 3.14159f);
        mCurve2 = new (MEMORY_TAG_1, "", "", 0) atn::ConstantCurve(1.5f);
        break;
    case 4:
        mCurve = new (MEMORY_TAG_1, "", "", 0) atn::SinusCurve(1.0f, 1.5708f, 0.0f);
        break;
    case 5:
        mCurve = new (MEMORY_TAG_1, "", "", 0) atn::SinusCurve(1.0f, 1.5708f, 1.5708f);
        break;
    case 6:
        mCurve = new (MEMORY_TAG_1, "", "", 0) atn::SinusCurve(1.0f, 3.14159f, -1.5708f);
        mCurve2 = new (MEMORY_TAG_1, "", "", 0) atn::ConstantCurve(1.0f);
        break;
    case 7:
        mCurve = new (MEMORY_TAG_1, "", "", 0) atn::SinusCurve(1.0f, 3.14159f, 1.5708f);
        mCurve2 = new (MEMORY_TAG_1, "", "", 0) atn::ConstantCurve(1.0f);
        break;
    default:
        if (type >= 8) {
            mPoints = new (MEMORY_TAG_1, "", "", 0) Event::Sequence::BezierCurve;
        }
        break;
    }
    if (mCurve != 0) {
        if (mCurve2 != 0) {
            float area = mCurve->GetArea(0.0f, 1.0f);
            float area2 = mCurve2->GetArea(0.0f, 1.0f);
            mCurve->Scale(1.0f / (area + area2));
            mCurve2->Scale(1.0f / (area + area2));
        } else {
            mCurve->Scale(1.0f / mCurve->GetArea(0.0f, 1.0f));
        }
    } else if (mPoints != 0) {
        Sequence* sequence;
        if (Manager::GetInstance() != 0 && (sequence = Manager::GetInstance()->fn_80112F54()) != 0) {
            Event::Sequence::BezierCurve* source = sequence->FindCurve(type - 8);
            if (source != 0) {
                std::vector<atn::Vector3> points;
                for (int i = 0; i < source->GetCount(); i++) {
                    points.push_back(source->GetPoint(i));
                }
                mPoints->SetPoints(points);
            }
        }
    }
}

int Manager::fn_8048B048(int type) {
    int id = 1;
    for (int i = 0; i < (int)mUnk23A0.size(); i++) {
        if (mUnk23A0[i].mId >= id) {
            id = mUnk23A0[i].mId + 1;
        }
    }
    mUnk23A0.push_back(MoveCurve(id));
    mUnk23A0.back().fn_80489D08(type);
    return id;
}

int Manager::fn_8048B3B8(int type) {
    int id = 1;
    for (int i = 0; i < (int)mUnk2394.size(); i++) {
        if (mUnk2394[i].mId >= id) {
            id = mUnk2394[i].mId + 1;
        }
    }
    mUnk2394.push_back(MoveCurve(id));
    mUnk2394.back().fn_80489D08(type);
    return id;
}

float Manager::fn_8048B720(const MoveCurve& curve, float rate) {
    float result = rate;
    if (curve.mCurve != 0) {
        result = curve.mCurve->GetArea(0.0f, rate);
        if (curve.mCurve2 != 0) {
            result += curve.mCurve2->GetArea(0.0f, rate);
        }
    } else if (curve.mPoints != 0) {
        // Looks for the point with this x.
        rate = 0.5f;
        float step = 0.5f;
        atn::Vector3 point(0.0f, 0.0f, 0.0f);
        for (int i = 0; i < 10; i++) {
            point = curve.mPoints->GetPosition(rate);
            if (fabsf(result - point.x) < 0.001f) {
                break;
            }
            step *= 0.5f;
            if (result > point.x) {
                rate += step;
            } else {
                rate -= step;
            }
        }
        result = point.y;
    }
    return result;
}

float Manager::fn_8048BCA4(int id, float rate) {
    int index = -1;
    for (int i = 0; i < (int)mUnk23A0.size(); i++) {
        if (id == mUnk23A0[i].mId) {
            index = i;
        }
    }
    if (index == -1) {
        return 0.0f;
    }
    return fn_8048B720(mUnk23A0[index], rate);
}

float Manager::fn_8048BD04(int id, float rate) {
    int index = -1;
    for (int i = 0; i < (int)mUnk2394.size(); i++) {
        if (id == mUnk2394[i].mId) {
            index = i;
        }
    }
    if (index == -1) {
        return 0.0f;
    }
    return fn_8048B720(mUnk2394[index], rate);
}

void Manager::fn_8048BD64(int id) {
    for (int i = 0; i < (int)mUnk23A0.size(); i++) {
        if (id == mUnk23A0[i].mId) {
            fn_8048D3A4(i);
            mUnk23A0.erase(mUnk23A0.begin() + i);
            break;
        }
    }
}

void Manager::fn_8048C884(int id) {
    for (int i = 0; i < (int)mUnk2394.size(); i++) {
        if (id == mUnk2394[i].mId) {
            fn_8048DE54(i);
            mUnk2394.erase(mUnk2394.begin() + i);
            break;
        }
    }
}

void Manager::fn_8048D3A4(int index) {
    if (mUnk23A0[index].mCurve != 0) {
        delete mUnk23A0[index].mCurve;
        mUnk23A0[index].mCurve = 0;
    }
    if (mUnk23A0[index].mCurve2 != 0) {
        delete mUnk23A0[index].mCurve2;
        mUnk23A0[index].mCurve2 = 0;
    }
    if (mUnk23A0[index].mPoints != 0) {
        delete mUnk23A0[index].mPoints;
        mUnk23A0[index].mPoints = 0;
    }
}

void Manager::fn_8048DE54(int index) {
    if (mUnk2394[index].mCurve != 0) {
        delete mUnk2394[index].mCurve;
        mUnk2394[index].mCurve = 0;
    }
    if (mUnk2394[index].mCurve2 != 0) {
        delete mUnk2394[index].mCurve2;
        mUnk2394[index].mCurve2 = 0;
    }
    if (mUnk2394[index].mPoints != 0) {
        delete mUnk2394[index].mPoints;
        mUnk2394[index].mPoints = 0;
    }
}

void Manager::fn_8048E904() {
    for (int i = 0; i < (int)mUnk23A0.size(); i++) {
        fn_8048D3A4(i);
    }
    for (int i = 0; i < (int)mUnk2394.size(); i++) {
        fn_8048DE54(i);
    }
    mUnk23A0.clear();
    mUnk2394.clear();
}

void Manager::fn_8048E9A4(atn::VideoTHP* movie, int frame) {
    mUnk1F70 = movie;
    mUnk1F6C = 1.0f + frame;
}

void Manager::fn_8048E9E0() {
    if (mUnk2404Bit7) {
        return;
    }
    if (mUnk1F70 != 0) {
        mUnk1F70->VFunc06();
        mUnk1F70->mUnk08 = 3;
    }
    mUnk2404Bit7 = 1;
    if (GameTask::instance_ != 0 && GameTask::instance_->GetCurrentMap() != 0) {
        mMapFrozen = GameTask::instance_->GetCurrentMap()->IsFreezeTask();
        GameTask::instance_->GetCurrentMap()->FreezeTask();
    }
    if (PlayerManager::instance_ != 0) {
        mPlayerFrozen = PlayerManager::instance_->IsFreezeTask();
        PlayerManager::instance_->FreezeTask();
    }
    if (EnemyManager::instance_ != 0) {
        mEnemyFrozen = EnemyManager::instance_->IsFreezeTask();
        EnemyManager::instance_->FreezeTask();
    }
    if (NpcManager::instance_ != 0) {
        mNpcFrozen = NpcManager::instance_->IsFreezeTask();
        NpcManager::instance_->FreezeTask();
    }
    if (CrowdManager::sInstance != 0) {
        mCrowdFrozen = CrowdManager::sInstance->IsFreezeTask();
        CrowdManager::sInstance->FreezeTask();
    }
    if (atn::EffectManager::instance_ != 0) {
        mEffectFrozen = atn::EffectManager::instance_->IsFreezeTask();
        atn::EffectManager::instance_->FreezeTask();
    }
    if (GimmickManager::instance_ != 0) {
        mGimmickFrozen = GimmickManager::instance_->IsFreezeTask();
        GimmickManager::instance_->FreezeTask();
    }
    mUnk2408 = atn::RenderConfig::instance_->mUnk034;
    mUnk2405Bit7 = atn::RenderConfig::instance_->mUnk3AC != 0;
    if (mSequence != 0) {
        switch (mSequence->mUnk190) {
        case 405:
        case 507:
        case 1421:
        case 1510:
        case 9901: {
            int value = atn::RenderConfig::instance_->mUnk034;
            int next = value + 1;
            atn::RenderConfig::instance_->mUnk034 = MAX(value, MIN(next, 11));
            break;
        }
        case 2004: {
            int value = atn::RenderConfig::instance_->mUnk034;
            int next = value + 2;
            atn::RenderConfig::instance_->mUnk034 = MAX(value, MIN(next, 12));
            break;
        }
        }
    }
}

// Inlined for each task in 0x8048EC7C; the name is descriptive.
static inline void SetFreeze(atn::Task* task, int freeze) {
    if (freeze) {
        task->FreezeTask();
    } else {
        task->MeltTask();
    }
}

void Manager::fn_8048EC7C() {
    if (!mUnk2404Bit7) {
        return;
    }
    if (mUnk1F70 != 0) {
        mUnk1F70 = 0;
    }
    mUnk2404Bit7 = 0;
    if (GameTask::instance_ != 0 && GameTask::instance_->GetCurrentMap() != 0) {
        SetFreeze(GameTask::instance_->GetCurrentMap(), mMapFrozen);
    }
    if (PlayerManager::instance_ != 0) {
        SetFreeze(PlayerManager::instance_, mPlayerFrozen);
    }
    if (EnemyManager::instance_ != 0) {
        SetFreeze(EnemyManager::instance_, mEnemyFrozen);
    }
    if (NpcManager::instance_ != 0) {
        SetFreeze(NpcManager::instance_, mNpcFrozen);
    }
    if (CrowdManager::sInstance != 0) {
        SetFreeze(CrowdManager::sInstance, mCrowdFrozen);
    }
    if (atn::EffectManager::instance_ != 0) {
        SetFreeze(atn::EffectManager::instance_, mEffectFrozen);
    }
    if (GimmickManager::instance_ != 0) {
        SetFreeze(GimmickManager::instance_, mGimmickFrozen);
    }
    atn::RenderConfig::instance_->mUnk034 = mUnk2408;
    atn::RenderConfig::instance_->mUnk3AC = mUnk2405Bit7;
}

void Manager::fn_8048EE78(int index, unsigned int argb, float x, float y, float width, float height, float angle,
                          float rate) {
    if (index < 0 || index > 1) {
        return;
    }
    if (index == 0) {
        if (mGradations[0]->IsFreezeTask()) {
            mGradations[0]->SetVColor("col0001(1)", argb);
            mGradations[0]->mData.mVars.SetVariablePos("pos0001(1)", x, 0);
            mGradations[0]->mData.mVars.SetVariablePos("pos0001(1)", y, 1);
            mGradations[0]->mData.mVars.SetVariablePos("pos0001(1)", width, 2);
            mGradations[0]->mData.mVars.SetVariablePos("pos0001(1)", height, 3);
            mGradations[0]->mData.mVars.SetVariablePos("pos0001(1)", 0.8f, 4);
            mGradations[0]->mData.mVars.SetVariableFloat("rot0001(1)", angle);
            mGradations[0]->SetTimerStep(0.0f);
            mGradations[0]->SetTimer(rate * mGradations[0]->GetLastFrame());
            mGradations[0]->MeltTask();
        }
    } else {
        if (mGradations[1]->IsFreezeTask()) {
            mGradations[1]->SetVColor("col0001(1)", argb);
            mGradations[1]->mData.mVars.SetVariablePos("pos0001(1)", x, 0);
            mGradations[1]->mData.mVars.SetVariablePos("pos0001(1)", y, 1);
            mGradations[1]->mData.mVars.SetVariablePos("pos0001(1)", width, 2);
            mGradations[1]->mData.mVars.SetVariablePos("pos0001(1)", height, 3);
            mGradations[1]->mData.mVars.SetVariablePos("pos0001(1)", 0.8f, 4);
            mGradations[1]->mData.mVars.SetVariableFloat("rot0001(1)", angle);
            mGradations[1]->SetTimerStep(0.0f);
            mGradations[1]->SetTimer(rate * mGradations[1]->GetLastFrame());
            mGradations[1]->MeltTask();
        }
    }
}

void Manager::fn_8048F184(int index) {
    if (index < 0 || index > 1) {
        return;
    }
    if (index == 0) {
        if (!mGradations[0]->IsFreezeTask()) {
            mGradations[0]->FreezeTask();
        }
    } else {
        if (!mGradations[1]->IsFreezeTask()) {
            mGradations[1]->FreezeTask();
        }
    }
}

// Data of fn_8048F1DC, constructor 0x8048FC38.
struct AreaLightTurn {
    AreaLightTurn(const atn::Camera* camera, const Manager::Unk1AB0* backups, int type, float rate)
        : mCamera(camera), mBackups(backups), mType(type), mRate(rate) {}

    const atn::Camera* mCamera;         // +0x00
    const Manager::Unk1AB0* mBackups;   // +0x04
    int mType;                          // +0x08
    float mRate;                        // +0x0C
};

static void fn_8048F1DC(MapArea* area, void* data) {
    AreaLightTurn* turn = (AreaLightTurn*)data;
    if (turn->mType == 1) {
        for (unsigned int i = 0; i < turn->mBackups->mUnk110.size(); i++) {
            if (area->mNameCrc == turn->mBackups->mUnk110[i].mArea) {
                atn::Vector3 direction = fn_8047C1D8(turn->mCamera->GetDirection(),
                                                     turn->mBackups->mUnk110[i].mBackup.mLight.GetDirection(), turn->mRate);
                area->mScene.GetLight(0)->SetDirection(direction);
                break;
            }
        }
    }
}

// Data of fn_8048F844, constructor 0x8048FC4C.
struct AreaLightScale {
    AreaLightScale(const Manager::Unk1AB0* backups, float light, float ambient, Cut::AutoLightFixOff off)
        : mBackups(backups), mLight(light), mAmbient(ambient), mOff(off) {}

    const Manager::Unk1AB0* mBackups;  // +0x00
    float mLight;                      // +0x04
    float mAmbient;                    // +0x08
    Cut::AutoLightFixOff mOff;         // +0x0C
};

static void fn_8048F844(MapArea* area, void* data) {
    AreaLightScale* scale = (AreaLightScale*)data;
    for (unsigned int i = 0; i < scale->mBackups->mUnk110.size(); i++) {
        if (area->mNameCrc == scale->mBackups->mUnk110[i].mArea) {
            if (scale->mOff.mUnk00 == 0 && scale->mOff.mUnk01 == 0 && scale->mOff.mUnk02 == 0) {
                atn::Color color = scale->mBackups->mUnk110[i].mBackup.mLight.GetColor() * scale->mLight;
                area->mScene.GetLight(0)->SetColor(color);
            }
            if (scale->mOff.mUnk03 == 0) {
                area->mScene.mAmbient = scale->mBackups->mUnk110[i].mBackup.mAmbient * scale->mAmbient;
            }
            break;
        }
    }
}

void Manager::fn_8048F9B0(const Cut* cut) {
    Cut::AutoLightFixOff off = cut->fn_8048FC30();
    if (off.mUnk00 == 0 && off.mUnk01 == 0 && off.mUnk02 == 0) {
        switch (mAutoLightFix.mType) {
        case 1: {
            Camera* camera = Manager::GetInstance()->fn_80484074();
            atn::Vector3 direction = fn_8047C1D8(camera->GetDirection(), mUnk1AB0.mUnk120.mLight.GetDirection(),
                                                 mAutoLightFix.mRatio);
            atn::RenderManager::GetInstance()->fn_804848C4()->SetDirection(direction);
            AreaLightTurn turn(camera, &mUnk1AB0, mAutoLightFix.mType, mAutoLightFix.mRatio);
            MapManager::GetInstance()->fn_80491528(fn_8048F1DC, &turn);
            break;
        }
        case 2: {
            Camera* camera = Manager::GetInstance()->fn_80484074();
            fn_804862C4(camera->GetDirection(), (fn_804848D0().GetColor() * mAutoLightFix.mRatio).ToArgb());
            break;
        }
        }
    }
    if (mAutoLightFix.mKeyIntensity != 1.0f || mAutoLightFix.mAmbientIntensity != 1.0f) {
        if (off.mUnk00 == 0 && off.mUnk01 == 0 && off.mUnk02 == 0) {
            atn::RenderManager::GetInstance()->fn_804848C4()->SetColor(mUnk1AB0.mUnk120.mLight.GetColor() *
                                                                       mAutoLightFix.mKeyIntensity);
        }
        if (off.mUnk03 == 0) {
            atn::RenderManager::GetInstance()->fn_800C16B4()->GetAmbientLight() =
                mUnk1AB0.mUnk120.mAmbient * mAutoLightFix.mAmbientIntensity;
        }
        AreaLightScale scale(&mUnk1AB0, mAutoLightFix.mKeyIntensity, mAutoLightFix.mAmbientIntensity, off);
        MapManager::GetInstance()->fn_80491528(fn_8048F844, &scale);
    }
}

void Manager::fn_8048FC7C() {
    switch (mAutoLightFix.mType) {
    case 1: {
        Camera* camera = Manager::GetInstance()->fn_80484074();
        atn::RenderManager::GetInstance()->fn_804848C4()->SetDirection(mUnk1AB0.mUnk120.mLight.GetDirection());
        AreaLightTurn turn(camera, &mUnk1AB0, mAutoLightFix.mType, 0.0f);
        MapManager::GetInstance()->fn_80491528(fn_8048F1DC, &turn);
        break;
    }
    case 2:
        for (int i = 0; i < (int)mUnk1F10.size(); i++) {
            if (mUnk1F10[i] == -2) {
                mUnk1F10.erase(mUnk1F10.begin() + i);
                fn_8007A154(lbl_8087EEF8, i);
                break;
            }
        }
        break;
    }
}

void Manager::fn_8048FE88() {
    if (mUnk2400 == 0) {
        mUnk2400 = NewStaffRoll::SetTask(this);
        mUnk2400->SetTaskPause(1);
    }
}

void Manager::fn_8048FEF0() {
    if (mUnk2400 != 0) {
        mUnk2400->DeleteTask();
        mUnk2400 = 0;
    }
}

int Manager::fn_8048FF34() {
    if (mUnk2400 != 0 && !mUnk2400->IsQueriedTask()) {
        return 1;
    }
    return 0;
}

void PostSequence::Draw() {}

void SequenceRoot::Draw() {}

void SequenceRoot::LoopExecute() {}

}  // namespace Event
