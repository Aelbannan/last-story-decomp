#include "Config.h"
#include "Event/ActionActor.h"
#include "Event/ActionActorBehavior.h"
#include "Event/ActionCamera.h"
#include "Event/ActionMisc.h"
#include "Event/Dialog.h"
#include "Event/Manager.h"
#include "Event/Sequence.h"
#include "GameTask.h"
#include "SetConfig.h"
#include "Event/Behavior.h"
#include "atn/MemoryManager.h"

// The objects that run the actions of an event, and the methods of Event::Sequence that use them. The name of the
// file is descriptive, that of the class ActionProcessor is known from its RTTI.
namespace Event {

// One object of every class, from the last class to the first (the order in .sbss, 0x8087F8B0).
ActionActorMaterial* ActionActorMaterial::instance_;
ActionActorWind* ActionActorWind::instance_;
ActionActorSetting* ActionActorSetting::instance_;
ActionActorNode* ActionActorNode::instance_;
ActionActorHeading* ActionActorHeading::instance_;
ActionActorPose* ActionActorPose::instance_;
ActionActorEyes* ActionActorEyes::instance_;
ActionActorFacial* ActionActorFacial::instance_;
ActionActorMotion* ActionActorMotion::instance_;
ActionActorPosition* ActionActorPosition::instance_;
ActionActorBehavior* ActionActorBehavior::instance_;
ActionCameraInertia* ActionCameraInertia::instance_;
ActionCameraMotion* ActionCameraMotion::instance_;
ActionCameraFocus* ActionCameraFocus::instance_;
ActionCameraSetting* ActionCameraSetting::instance_;
ActionCameraShake* ActionCameraShake::instance_;
ActionCameraEffect* ActionCameraEffect::instance_;
ActionCameraMode* ActionCameraMode::instance_;
ActionCutAdjust* ActionCutAdjust::instance_;
ActionDialogText* ActionDialogText::instance_;
ActionDialogSpeaker* ActionDialogSpeaker::instance_;
ActionGameSetting* ActionGameSetting::instance_;
ActionMapReflect* ActionMapReflect::instance_;
ActionLocatorHide* ActionLocatorHide::instance_;
ActionCameraChange* ActionCameraChange::instance_;
ActionColorGradation* ActionColorGradation::instance_;
ActionColorMatrix* ActionColorMatrix::instance_;
ActionBrightness* ActionBrightness::instance_;
ActionLightSurround* ActionLightSurround::instance_;
ActionSpotLight* ActionSpotLight::instance_;
ActionPointLight* ActionPointLight::instance_;
ActionCloudMap* ActionCloudMap::instance_;
ActionAmbientLight* ActionAmbientLight::instance_;
ActionSunLight* ActionSunLight::instance_;
ActionGodRay* ActionGodRay::instance_;
ActionMoviePlay* ActionMoviePlay::instance_;
ActionMultiAudio* ActionMultiAudio::instance_;
ActionVoicePlay* ActionVoicePlay::instance_;
ActionAudioEffect* ActionAudioEffect::instance_;
ActionMusicPlay* ActionMusicPlay::instance_;
ActionEnvSound* ActionEnvSound::instance_;
ActionSoundPlay* ActionSoundPlay::instance_;
ActionMessagePrint* ActionMessagePrint::instance_;
ActionMessageWindow* ActionMessageWindow::instance_;
ActionMessageChoice* ActionMessageChoice::instance_;
ActionNotify* ActionNotify::instance_;
ActionCheck* ActionCheck::instance_;
ActionAnimationPlay* ActionAnimationPlay::instance_;
ActionEffectPlay* ActionEffectPlay::instance_;

// The same objects by the type of the action. Type 31 is ActionActorBehavior, whose first parameter selects the object.
enum { ACTION_BEHAVIOR = 31, ACTION_TYPE_NUM = 55 };
static ActionProcessor* sProcessors[ACTION_TYPE_NUM];

// Inlined in the next two functions, the name is descriptive.
static inline void ClearProcessors() {
    for (int i = 0; i < ACTION_TYPE_NUM; i++) {
        sProcessors[i] = 0;
    }
}

static inline ActionProcessor* GetProcessor(Action* action) {
    if (action->mType == ACTION_BEHAVIOR) {
        return fn_8010DB54(action->GetParamInt(0));
    }
    return sProcessors[action->mType];
}

void fn_8054E578() {
    ActionEffectPlay::Create();
    ActionAnimationPlay::Create();
    ActionMessageChoice::Create();
    ActionMessageWindow::Create();
    ActionMessagePrint::Create();
    ActionSoundPlay::Create();
    ActionEnvSound::Create();
    ActionMusicPlay::Create();
    ActionAudioEffect::Create();
    ActionVoicePlay::Create();
    ActionMultiAudio::Create();
    ActionMoviePlay::Create();
    ActionCheck::Create();
    ActionNotify::Create();
    ActionGodRay::Create();
    ActionSunLight::Create();
    ActionAmbientLight::Create();
    ActionCloudMap::Create();
    ActionPointLight::Create();
    ActionSpotLight::Create();
    ActionLightSurround::Create();
    ActionBrightness::Create();
    ActionColorMatrix::Create();
    ActionColorGradation::Create();
    ActionLocatorHide::Create();
    ActionCameraChange::Create();
    ActionMapReflect::Create();
    ActionGameSetting::Create();
    ActionCameraMode::Create();
    ActionCameraEffect::Create();
    ActionCameraShake::Create();
    ActionCameraSetting::Create();
    ActionCameraFocus::Create();
    ActionCameraMotion::Create();
    ActionCameraInertia::Create();
    ActionActorBehavior::Create();
    ActionActorPosition::Create();
    ActionActorMotion::Create();
    ActionActorFacial::Create();
    ActionActorEyes::Create();
    ActionActorPose::Create();
    ActionActorHeading::Create();
    ActionActorNode::Create();
    ActionActorSetting::Create();
    ActionActorWind::Create();
    ActionActorMaterial::Create();
    ActionDialogSpeaker::Create();
    ActionDialogText::Create();
    ActionCutAdjust::Create();
    ClearProcessors();
    sProcessors[7] = ActionEffectPlay::instance_;
    sProcessors[15] = ActionAnimationPlay::instance_;
    sProcessors[10] = ActionMessageChoice::instance_;
    sProcessors[11] = ActionMessageWindow::instance_;
    sProcessors[12] = ActionMessagePrint::instance_;
    sProcessors[1] = ActionSoundPlay::instance_;
    sProcessors[2] = ActionEnvSound::instance_;
    sProcessors[4] = ActionMusicPlay::instance_;
    sProcessors[3] = ActionAudioEffect::instance_;
    sProcessors[5] = ActionVoicePlay::instance_;
    sProcessors[43] = ActionMultiAudio::instance_;
    sProcessors[6] = ActionMoviePlay::instance_;
    sProcessors[8] = ActionCheck::instance_;
    sProcessors[9] = ActionNotify::instance_;
    sProcessors[48] = ActionGodRay::instance_;
    sProcessors[16] = ActionSunLight::instance_;
    sProcessors[18] = ActionAmbientLight::instance_;
    sProcessors[17] = ActionCloudMap::instance_;
    sProcessors[47] = ActionPointLight::instance_;
    sProcessors[49] = ActionSpotLight::instance_;
    sProcessors[50] = ActionLightSurround::instance_;
    sProcessors[51] = ActionBrightness::instance_;
    sProcessors[19] = ActionColorMatrix::instance_;
    sProcessors[52] = ActionColorGradation::instance_;
    sProcessors[20] = ActionLocatorHide::instance_;
    sProcessors[29] = ActionCameraChange::instance_;
    sProcessors[46] = ActionMapReflect::instance_;
    sProcessors[21] = ActionGameSetting::instance_;
    sProcessors[22] = ActionCameraMode::instance_;
    sProcessors[26] = ActionCameraEffect::instance_;
    sProcessors[25] = ActionCameraShake::instance_;
    sProcessors[27] = ActionCameraSetting::instance_;
    sProcessors[24] = ActionCameraFocus::instance_;
    sProcessors[28] = ActionCameraMotion::instance_;
    sProcessors[30] = ActionCameraInertia::instance_;
    sProcessors[31] = ActionActorBehavior::instance_;
    sProcessors[37] = ActionActorPosition::instance_;
    sProcessors[33] = ActionActorMotion::instance_;
    sProcessors[32] = ActionActorFacial::instance_;
    sProcessors[44] = ActionActorEyes::instance_;
    sProcessors[34] = ActionActorPose::instance_;
    sProcessors[35] = ActionActorHeading::instance_;
    sProcessors[45] = ActionActorNode::instance_;
    sProcessors[38] = ActionActorSetting::instance_;
    sProcessors[39] = ActionActorWind::instance_;
    sProcessors[54] = ActionActorMaterial::instance_;
    sProcessors[41] = ActionDialogSpeaker::instance_;
    sProcessors[42] = ActionDialogText::instance_;
    sProcessors[53] = ActionCutAdjust::instance_;
}

void fn_8054F384() {
    ActionEffectPlay::Delete();
    ActionAnimationPlay::Delete();
    ActionMessageChoice::Delete();
    ActionMessageWindow::Delete();
    ActionMessagePrint::Delete();
    ActionSoundPlay::Delete();
    ActionEnvSound::Delete();
    ActionMusicPlay::Delete();
    ActionAudioEffect::Delete();
    ActionVoicePlay::Delete();
    ActionMultiAudio::Delete();
    ActionMoviePlay::Delete();
    ActionCheck::Delete();
    ActionNotify::Delete();
    ActionGodRay::Delete();
    ActionSunLight::Delete();
    ActionAmbientLight::Delete();
    ActionCloudMap::Delete();
    ActionPointLight::Delete();
    ActionSpotLight::Delete();
    ActionLightSurround::Delete();
    ActionBrightness::Delete();
    ActionColorMatrix::Delete();
    ActionColorGradation::Delete();
    ActionLocatorHide::Delete();
    ActionCameraChange::Delete();
    ActionMapReflect::Delete();
    ActionGameSetting::Delete();
    ActionCameraMode::Delete();
    ActionCameraEffect::Delete();
    ActionCameraShake::Delete();
    ActionCameraSetting::Delete();
    ActionCameraFocus::Delete();
    ActionCameraMotion::Delete();
    ActionCameraInertia::Delete();
    ActionActorBehavior::Delete();
    ActionActorPosition::Delete();
    ActionActorMotion::Delete();
    ActionActorFacial::Delete();
    ActionActorEyes::Delete();
    ActionActorPose::Delete();
    ActionActorHeading::Delete();
    ActionActorNode::Delete();
    ActionActorSetting::Delete();
    ActionActorWind::Delete();
    ActionActorMaterial::Delete();
    ActionDialogSpeaker::Delete();
    ActionDialogText::Delete();
    ActionCutAdjust::Delete();
    ClearProcessors();
}

void Sequence::Play() {
    if (GetState() == STATE_LOADED) {
        mUnk98Bit21 = 1;
        mUnk98Bit20 = 1;
    } else if (GetState() == STATE_UNPREPARED) {
        fn_8053F6F0();
        mUnk98Bit20 = 1;
    } else if (GetState() == STATE_PREPARING) {
        mUnk98Bit20 = 1;
    } else if (GetState() == STATE_READY || GetState() == STATE_FINISHED) {
        if (IsPrepareComplete()) {
            mUnk198 = 0.0f;
            mUnk19C = 0.0f;
            SetState(STATE_PLAY);
        } else {
            SetState(STATE_PREPARING);
            mUnk98Bit20 = 1;
        }
    } else if (GetState() == STATE_PAUSED) {
        SetState(STATE_PLAYING);
    }
    MeltTask();
    Manager::GetInstance()->SetSpeed(1.0f);
}

void Sequence::Pause() {
    if (GetState() == STATE_PLAYING) {
        SetState(STATE_PAUSE);
    }
    Manager::GetInstance()->SetSpeed(0.0f);
}

void Sequence::Stop(int keepActors) {
    if (GetState() == STATE_PLAYING || GetState() == STATE_PAUSED) {
        fn_80550A7C();
        mUnk198 = 0.0f;
        mUnk19C = 0.0f;
        mUnk1A4 = -1;
        SetState(STATE_STOP);
    } else if (GetState() == STATE_FINISHED) {
        mUnk198 = 0.0f;
        mUnk19C = 0.0f;
        mUnk1A4 = -1;
        SetState(STATE_FINISHED);
    }
    Manager::GetInstance()->SetSpeed(1.0f);
    if (keepActors) {
        mUnk98Bit16 = 1;
    }
}

void Sequence::fn_8054FBCC() {
    if (mUnk98Bit16 == 1) {
        fn_8053EF74();
    }
}

void Sequence::fn_8054FBE4(int stopActions) {
    if (mTransition.mType != 0) {
        if (mTransition.mType == 1) {
            if (mTransition.mCut != mCurrentCutIndex) {
                if (stopActions) {
                    fn_80550A7C();
                }
                if (GetCut(mCurrentCutIndex)->mUnk10 != 3 || GetCut(mTransition.mCut)->mUnk10 != 3) {
                    Manager::GetInstance()->ClearCommands();
                    Manager::GetInstance()->fn_8047F994(1, 1);
                }
                mCurrentCutIndex = mTransition.mCut;
                if (strlen(Manager::GetInstance()->mUnk1F38.c_str()) != 0) {
                    if (Manager::GetInstance()->GetUnk1F5C() != 0) {
                        Manager::GetInstance()->SetUnk1F5C(0);
                    } else if (Manager::GetInstance()->HasSoundFlags(0x80000000)) {
                        Manager::GetInstance()->fn_80488D6C();
                    }
                }
            }
            mUnk19C = mTransition.mFrame;
            mUnk198 = mTransition.mFrame;
            for (int i = 0; i < mActors.GetCount(); i++) {
                Actor* actor = &mActors[i];
                if (actor != 0) {
                    actor->ClearMotions();
                }
            }
            if (mUnk190 == 1511 || mUnk190 == 2113 ||
                (mUnk190 == 3604 && GetCurrentCut() != 0 && GetCurrentCut()->mUnk0C == 0) ||
                (mUnk190 == 5406 && GetCurrentCut() != 0 && GetCurrentCut()->mUnk0C == 3)) {
                mUnk98Bit18 = 0;
            }
        } else {
            if (mTransition.mCut != mCurrentCutIndex) {
                if (stopActions) {
                    fn_80550A7C();
                }
                if (GetCut(mCurrentCutIndex)->mUnk10 != 3 || GetCut(mTransition.mCut)->mUnk10 != 3) {
                    Manager::GetInstance()->ClearCommands();
                    Manager::GetInstance()->fn_8047F994(1, 1);
                }
                mCurrentCutIndex = mTransition.mCut;
                mUnk19C = 0.0f;
            }
            mUnk198 = mTransition.mFrame;
        }
        mTransition.mType = 0;
    }
}

void Sequence::fn_8054FFE4() {
    Cut* cut = GetCurrentCut();
    if (cut != 0 && (mUnk50 == 1 || mUnk50 == 3)) {
        int fadeIn = cut->mUnk1C;
        if (mUnk1A4 != mCurrentCutIndex) {
            switch (cut->mUnk18) {
            case 0:
                Manager::GetInstance()->fn_8047F8B0();
                break;
            case 1:
                Manager::GetInstance()->fn_8047F850(fadeIn, 0xFF000000, 0);
                break;
            case 2:
                Manager::GetInstance()->fn_8047F850(fadeIn, 0xFFFFFFFF, 0x00FFFFFF);
                break;
            case 3:
                Manager::GetInstance()->fn_8047F88C(fadeIn);
                break;
            }
        }
        int fadeOut = cut->mUnk24;
        if (mUnk198 >= (float)(cut->mUnk2C - fadeOut) && mUnk19C < (float)(cut->mUnk2C - fadeOut)) {
            switch (cut->mUnk20) {
            case 1:
                Manager::GetInstance()->fn_8047F850(fadeOut, 0, 0xFF000000);
                break;
            case 2:
                Manager::GetInstance()->fn_8047F850(fadeOut, 0x00FFFFFF, 0xFFFFFFFF);
                break;
            }
        }
        if (fadeOut != 0 && mUnk198 >= (float)(cut->mUnk2C - fadeOut / 2) &&
            mUnk19C < (float)(cut->mUnk2C - fadeOut / 2)) {
            if (cut->mUnk20 == 3) {
                Manager::GetInstance()->fn_8047F88C(fadeOut);
            }
        }
        Manager::GetInstance()->fn_8047F6E4();
    }
    mUnk1A4 = mCurrentCutIndex;
}

void Sequence::fn_805501E0(Action* action) {
    if (mUnk1C0 == 0 && action != 0) {
        Manager::GetInstance()->fn_8047F8C0(1);
    } else if (mUnk1C0 != 0 && action == 0) {
        Manager::GetInstance()->fn_8047F8C0(0);
    }
    mUnk1C0 = action;
}

// Goes on with the action that stopped the sequence; is it still not finished. Inlined below, the name is descriptive.
inline int Sequence::RunWaitingAction() {
    if (mUnk1C0 != 0) {
        ActionProcessor* processor = GetProcessor(mUnk1C0);
        if (processor == 0) {
            return 0;
        }
        if (processor->vfunc0(mUnk1C0) == 3) {
            return 1;
        }
        fn_805501E0(0);
    }
    return 0;
}


void Sequence::fn_80550258() {
    mUnk98Bit18 = 1;
    if (SetConfig::GetInstance() != 0 && SetConfig::GetInstance()->mUnk78.mUnk0C == 0) {
        mUnk98Bit18 = 0;
    }
    if (RunWaitingAction()) {
        return;
    }
    fn_8054FBE4(1);
    mUnk198 += Manager::GetInstance()->GetFrameStep();
    if (mUnk19C > mUnk198) {
        mUnk19C = 0.0f;
    }
    fn_8054FFE4();
    if (mUnk50 == 1 || mUnk50 == 3) {
        Manager::GetInstance()->fn_80481A20();
        Manager::GetInstance()->fn_80489A50(0, 0);
        Manager::GetInstance()->fn_80488DB8();
    }
    Cut* cut = GetCurrentCut();
    if (cut != 0) {
        for (int i = 0; i < cut->GetSectionCount(); i++) {
            Section* section = cut->GetSection(i);
            if (section->mUnk14 != 0) {
                if (section->mUnk0C == 3) {
                    mUnk1BC = GetActors().Find(section->mUnk10);
                } else {
                    mUnk1BC = 0;
                }
                for (int j = 0; j < section->GetChannelCount(); j++) {
                    Channel* channel = section->GetChannel(j);
                    if (channel->mUnk10 != 0) {
                        for (int k = 0; k < channel->GetActionCount(); k++) {
                            Action* action = channel->GetAction(k);
                            action->mUnk3C = k;
                            ActionProcessor* processor = GetProcessor(action);
                            if (processor != 0) {
                                float start = action->mStartFrame;
                                float fadeInEnd = action->mStartFrame + action->mFadeIn;
                                float fadeOutStart = action->mEndFrame - action->mFadeOut;
                                float end = action->mEndFrame;
                                int isStart = IsPassed(start);
                                int isFadeInEnd = IsPassed(fadeInEnd);
                                int isFadeOutStart = IsPassed(fadeOutStart);
                                int isEnd = IsPassed(end);
                                int result = 0;
                                if (isStart && isEnd) {
                                    processor->vfunc1(action, ActionProcessor::MODE_START);
                                    processor->vfunc1(action, 1);
                                    result = processor->vfunc0(action);
                                    processor->vfunc1(action, ActionProcessor::MODE_FADE_OUT);
                                    processor->vfunc1(action, ActionProcessor::MODE_END);
                                } else {
                                    if (isStart) {
                                        processor->vfunc1(action, ActionProcessor::MODE_START);
                                    }
                                    if (isFadeInEnd) {
                                        processor->vfunc1(action, 1);
                                    }
                                    if (mUnk19C >= start && mUnk198 <= end) {
                                        result = processor->vfunc0(action);
                                    }
                                    if (isFadeOutStart) {
                                        processor->vfunc1(action, ActionProcessor::MODE_FADE_OUT);
                                    }
                                    if (isEnd) {
                                        processor->vfunc1(action, ActionProcessor::MODE_END);
                                    }
                                }
                                if (result == 3) {
                                    fn_805501E0(action);
                                }
                            }
                        }
                    }
                }
            }
        }
        fn_8054FBE4(0);
        if (mUnk50 == 1 || mUnk50 == 3) {
            Manager::GetInstance()->fn_8048F9B0(cut);
        }
        Cut* current = GetCurrentCut();
        if (current != 0 && mUnk198 > (float)current->mUnk2C) {
            mUnk198 = current->mUnk2C;
            if (mUnk98Bit23 != 1 || (mDialog != 0 && !mDialog->fn_802291BC())) {
                if (current->GetNextCutId() != -1) {
                    fn_80541524(GetCutIndex(FindCut(current->GetNextCutId())), 0);
                    if (mUnk50 == 1 || mUnk50 == 3) {
                        Manager::GetInstance()->fn_80484FBC();
                        Manager::GetInstance()->fn_804870F4();
                        Manager::GetInstance()->fn_80486F50();
                        Manager::GetInstance()->fn_8048F184(0);
                        Manager::GetInstance()->fn_8048F184(1);
                        Manager::GetInstance()->fn_8048FC7C();
                    }
                    if (mDialog != 0) {
                        mDialog->fn_802297AC();
                    }
                    if (current->GetNextCutId() != current->fn_80221E00()) {
                        fn_80550258();
                    }
                } else if (Config::Order()->mUnk194 != 0 && mUnk190 == 413) {
                    GameTask::Order()->StartFadeColor(-1, 0, 0, 0.0f);
                    SetState(STATE_PAUSE);
                } else {
                    SetState(STATE_FINISH);
                }
            }
        }
    }
    mUnk19C = mUnk198;
}

void Sequence::fn_80550A7C() {
    Cut* cut = GetCurrentCut();
    if (cut == 0) {
        return;
    }
    for (int i = 0; i < cut->GetSectionCount(); i++) {
        Section* section = cut->GetSection(i);
        if (section->mUnk14 == 0) {
            return;
        }
        if (section->mUnk0C == 3) {
            mUnk1BC = GetActors().Find(section->mUnk10);
        } else {
            mUnk1BC = 0;
        }
        for (int j = 0; j < section->GetChannelCount(); j++) {
            Channel* channel = section->GetChannel(j);
            if (channel->mUnk10 == 0) {
                return;
            }
            for (int k = 0; k < channel->GetActionCount(); k++) {
                Action* action = channel->GetAction(k);
                ActionProcessor* processor = GetProcessor(action);
                if (processor != 0) {
                    float start = action->mStartFrame;
                    float end = action->mEndFrame;
                    if (start <= mUnk19C && end >= mUnk19C) {
                        processor->vfunc1(action, ActionProcessor::MODE_STOP);
                    }
                }
            }
        }
    }
}

void Sequence::fn_80550CE4() {
    int finished = 0;
    while (!finished) {
        Cut* cut = GetCurrentCut();
        mUnk198 = cut->mUnk2C;
        for (int i = 0; i < cut->GetSectionCount(); i++) {
            Section* section = cut->GetSection(i);
            if (section->mUnk14 == 0) {
                return;
            }
            if (section->mUnk0C == 3) {
                mUnk1BC = GetActors().Find(section->mUnk10);
            } else {
                mUnk1BC = 0;
            }
            for (int j = 0; j < section->GetChannelCount(); j++) {
                Channel* channel = section->GetChannel(j);
                if (channel->mUnk10 == 0) {
                    return;
                }
                for (int k = 0; k < channel->GetActionCount(); k++) {
                    Action* action = channel->GetAction(k);
                    ActionProcessor* processor = GetProcessor(action);
                    if (processor != 0) {
                        float start = action->mStartFrame;
                        float end = action->mEndFrame;
                        if ((start <= mUnk19C && end >= mUnk198) || (start > mUnk19C && start <= mUnk198) ||
                            (end > mUnk19C && end <= mUnk198)) {
                            processor->vfunc1(action, ActionProcessor::MODE_UNK5);
                        }
                    }
                }
            }
        }
        if (cut->GetNextCutId() != -1) {
            fn_80541524(GetCutIndex(FindCut(cut->GetNextCutId())), 0);
        }
        if (mTransition.mType != 0) {
            if (mTransition.mType == 1) {
                if (mTransition.mCut != mCurrentCutIndex) {
                    mCurrentCutIndex = mTransition.mCut;
                }
                mUnk19C = mTransition.mFrame;
                mUnk198 = mTransition.mFrame;
                for (int i = 0; i < mActors.GetCount(); i++) {
                    Actor* actor = &mActors[i];
                    if (actor != 0) {
                        actor->ClearMotions();
                    }
                }
            } else {
                if (mTransition.mCut != mCurrentCutIndex) {
                    mCurrentCutIndex = mTransition.mCut;
                    mUnk19C = 0.0f;
                }
                mUnk198 = mTransition.mFrame;
            }
            mTransition.mType = 0;
        } else {
            finished = 1;
        }
    }
    SetState(STATE_FINISH);
}

}  // namespace Event
