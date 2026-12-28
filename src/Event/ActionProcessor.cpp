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
#include "db/EventTable.h"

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
    if (action->GetType() == ACTION_BEHAVIOR) {
        return GetBehavior(action->GetParamInt(0));
    }
    return sProcessors[action->GetType()];
}

void CreateProcessors() {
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

void DeleteProcessors() {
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
        mFlag.mPrepareWhenLoaded = 1;
        mFlag.mPlayWhenReady = 1;
    } else if (GetState() == STATE_UNPREPARED) {
        Prepare();
        mFlag.mPlayWhenReady = 1;
    } else if (GetState() == STATE_PREPARING) {
        mFlag.mPlayWhenReady = 1;
    } else if (GetState() == STATE_READY || GetState() == STATE_FINISHED) {
        if (IsPrepareComplete()) {
            mFrame = 0.0f;
            mLastFrame = 0.0f;
            SetState(STATE_PLAY);
        } else {
            SetState(STATE_PREPARING);
            mFlag.mPlayWhenReady = 1;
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
        StopActions();
        mFrame = 0.0f;
        mLastFrame = 0.0f;
        mLastCutIndex = -1;
        SetState(STATE_STOP);
    } else if (GetState() == STATE_FINISHED) {
        mFrame = 0.0f;
        mLastFrame = 0.0f;
        mLastCutIndex = -1;
        SetState(STATE_FINISHED);
    }
    Manager::GetInstance()->SetSpeed(1.0f);
    if (keepActors) {
        mFlag.mKeepActors = 1;
    }
}

void Sequence::RestoreKeptActors() {
    if (mFlag.mKeepActors == 1) {
        RestoreActors();
    }
}

void Sequence::ExecTransition(int stopActions) {
    if (mTransition.mType != Transition::TYPE_NONE) {
        if (mTransition.mType == Transition::TYPE_JUMP) {
            if (mTransition.mCut != mCurrentCutIndex) {
                if (stopActions) {
                    StopActions();
                }
                if (GetCut(mCurrentCutIndex)->mSkip != Event::Cut::SKIP_FAST ||
                    GetCut(mTransition.mCut)->mSkip != Event::Cut::SKIP_FAST) {
                    Manager::GetInstance()->ClearCommands();
                    Manager::GetInstance()->AddCommand(1, 1);
                }
                mCurrentCutIndex = mTransition.mCut;
                if (strlen(Manager::GetInstance()->mMultiAudioName.c_str()) != 0) {
                    if (Manager::GetInstance()->GetMultiAudioResumeDelayed() != 0) {
                        Manager::GetInstance()->SetMultiAudioResumeDelayed(0);
                    } else if (Manager::GetInstance()->HasSoundFlags(Manager::PAUSED_ANY)) {
                        Manager::GetInstance()->ResumeMultiAudio();
                    }
                }
            }
            mLastFrame = mTransition.mFrame;
            mFrame = mTransition.mFrame;
            for (int i = 0; i < mActors.GetCount(); i++) {
                Actor* actor = &mActors[i];
                if (actor != 0) {
                    actor->ClearMotions();
                }
            }
            if (mId == db::EVENT_ELZA_WAKES_UP || mId == db::EVENT_ELZA_ROOM_2 ||
                (mId == db::EVENT_LEAD_FRIENDS && GetCurrentCut() != 0 && GetCurrentCut()->GetId() == 0) ||
                (mId == db::EVENT_STAFF_ROLL && GetCurrentCut() != 0 && GetCurrentCut()->GetId() == 3)) {
                mFlag.mIsCameraFree = 0;
            }
        } else {
            if (mTransition.mCut != mCurrentCutIndex) {
                if (stopActions) {
                    StopActions();
                }
                if (GetCut(mCurrentCutIndex)->mSkip != Event::Cut::SKIP_FAST ||
                    GetCut(mTransition.mCut)->mSkip != Event::Cut::SKIP_FAST) {
                    Manager::GetInstance()->ClearCommands();
                    Manager::GetInstance()->AddCommand(1, 1);
                }
                mCurrentCutIndex = mTransition.mCut;
                mLastFrame = 0.0f;
            }
            mFrame = mTransition.mFrame;
        }
        mTransition.mType = Transition::TYPE_NONE;
    }
}

void Sequence::UpdateFade() {
    Cut* cut = GetCurrentCut();
    if (cut != 0 && (mType == TYPE_MAIN || mType == TYPE_IN_GAME)) {
        int fadeIn = cut->mInDuration;
        if (mLastCutIndex != mCurrentCutIndex) {
            switch (cut->mInEffect) {
            case 0:
                Manager::GetInstance()->EndFadeColor();
                break;
            case 1:
                Manager::GetInstance()->StartFadeColor(fadeIn, 0xFF000000, 0);
                break;
            case 2:
                Manager::GetInstance()->StartFadeColor(fadeIn, 0xFFFFFFFF, 0x00FFFFFF);
                break;
            case 3:
                Manager::GetInstance()->ScheduleCapture(fadeIn);
                break;
            }
        }
        int fadeOut = cut->mOutDuration;
        if (mFrame >= (float)(cut->mLength - fadeOut) && mLastFrame < (float)(cut->mLength - fadeOut)) {
            switch (cut->mOutEffect) {
            case 1:
                Manager::GetInstance()->StartFadeColor(fadeOut, 0, 0xFF000000);
                break;
            case 2:
                Manager::GetInstance()->StartFadeColor(fadeOut, 0x00FFFFFF, 0xFFFFFFFF);
                break;
            }
        }
        if (fadeOut != 0 && mFrame >= (float)(cut->mLength - fadeOut / 2) &&
            mLastFrame < (float)(cut->mLength - fadeOut / 2)) {
            if (cut->mOutEffect == 3) {
                Manager::GetInstance()->ScheduleCapture(fadeOut);
            }
        }
        Manager::GetInstance()->StartScheduledCapture();
    }
    mLastCutIndex = mCurrentCutIndex;
}

void Sequence::SetWaitingAction(Action* action) {
    if (mWaitingAction == 0 && action != 0) {
        Manager::GetInstance()->PauseFades(1);
    } else if (mWaitingAction != 0 && action == 0) {
        Manager::GetInstance()->PauseFades(0);
    }
    mWaitingAction = action;
}

// Goes on with the action that stopped the sequence; is it still not finished. Inlined below, the name is descriptive.
inline int Sequence::RunWaitingAction() {
    if (mWaitingAction != 0) {
        ActionProcessor* processor = GetProcessor(mWaitingAction);
        if (processor == 0) {
            return 0;
        }
        if (processor->Update(mWaitingAction) == 3) {
            return 1;
        }
        SetWaitingAction(0);
    }
    return 0;
}


void Sequence::UpdateActions() {
    mFlag.mIsCameraFree = 1;
    if (SetConfig::GetInstance() != 0 && SetConfig::GetInstance()->mEventUI.mEventCameraControl == 0) {
        mFlag.mIsCameraFree = 0;
    }
    if (RunWaitingAction()) {
        return;
    }
    ExecTransition(1);
    mFrame += Manager::GetInstance()->GetFrameStep();
    if (mLastFrame > mFrame) {
        mLastFrame = 0.0f;
    }
    UpdateFade();
    if (mType == TYPE_MAIN || mType == TYPE_IN_GAME) {
        Manager::GetInstance()->UpdateFlashEnd();
        Manager::GetInstance()->PreloadNextVoice(0, 0);
        Manager::GetInstance()->UpdateMultiAudio();
    }
    Cut* cut = GetCurrentCut();
    if (cut != 0) {
        for (int i = 0; i < cut->GetSectionCount(); i++) {
            Section* section = cut->GetSection(i);
            if (section->mEnabled != 0) {
                if (section->GetType() == ActionType::CATEGORY_ACTOR) {
                    mCurrentActor = GetActors().Find(section->GetId());
                } else {
                    mCurrentActor = 0;
                }
                for (int j = 0; j < section->GetChannelCount(); j++) {
                    Channel* channel = section->GetChannel(j);
                    if (channel->mEnabled != 0) {
                        for (int k = 0; k < channel->GetActionCount(); k++) {
                            Action* action = channel->GetAction(k);
                            action->mIndex = k;
                            ActionProcessor* processor = GetProcessor(action);
                            if (processor != 0) {
                                float start = action->mStartFrame;
                                float fadeInEnd = action->mStartFrame + action->GetFadeIn();
                                float fadeOutStart = action->GetEndFrame() - action->GetFadeOut();
                                float end = action->GetEndFrame();
                                int isStart = IsPassed(start);
                                int isFadeInEnd = IsPassed(fadeInEnd);
                                int isFadeOutStart = IsPassed(fadeOutStart);
                                int isEnd = IsPassed(end);
                                int result = 0;
                                if (isStart && isEnd) {
                                    processor->Notify(action, ActionProcessor::MODE_START);
                                    processor->Notify(action, 1);
                                    result = processor->Update(action);
                                    processor->Notify(action, ActionProcessor::MODE_FADE_OUT);
                                    processor->Notify(action, ActionProcessor::MODE_END);
                                } else {
                                    if (isStart) {
                                        processor->Notify(action, ActionProcessor::MODE_START);
                                    }
                                    if (isFadeInEnd) {
                                        processor->Notify(action, 1);
                                    }
                                    if (mLastFrame >= start && mFrame <= end) {
                                        result = processor->Update(action);
                                    }
                                    if (isFadeOutStart) {
                                        processor->Notify(action, ActionProcessor::MODE_FADE_OUT);
                                    }
                                    if (isEnd) {
                                        processor->Notify(action, ActionProcessor::MODE_END);
                                    }
                                }
                                if (result == 3) {
                                    SetWaitingAction(action);
                                }
                            }
                        }
                    }
                }
            }
        }
        ExecTransition(0);
        if (mType == TYPE_MAIN || mType == TYPE_IN_GAME) {
            Manager::GetInstance()->ApplyAutoLightFix(cut);
        }
        Cut* current = GetCurrentCut();
        if (current != 0 && mFrame > (float)current->mLength) {
            mFrame = current->mLength;
            if (mFlag.mCEvent != 1 || (mDialog != 0 && !mDialog->WaitForButton())) {
                if (current->GetNextCutId() != -1) {
                    JumpToCut(GetCutIndex(FindCut(current->GetNextCutId())), 0);
                    if (mType == TYPE_MAIN || mType == TYPE_IN_GAME) {
                        Manager::GetInstance()->RemoveLights();
                        Manager::GetInstance()->RestoreBrightness();
                        Manager::GetInstance()->RestoreSurroundLight();
                        Manager::GetInstance()->HideGradation(0);
                        Manager::GetInstance()->HideGradation(1);
                        Manager::GetInstance()->ResetAutoLightFix();
                    }
                    if (mDialog != 0) {
                        mDialog->Update();
                    }
                    if (current->GetNextCutId() != current->GetId()) {
                        UpdateActions();
                    }
                } else if (Config::Order()->mIsDemo != 0 && mId == db::EVENT_RETURN_TO_ABYSS) {
                    GameTask::Order()->StartFadeColor(-1, 0, 0, 0.0f);
                    SetState(STATE_PAUSE);
                } else {
                    SetState(STATE_FINISH);
                }
            }
        }
    }
    mLastFrame = mFrame;
}

void Sequence::StopActions() {
    Cut* cut = GetCurrentCut();
    if (cut == 0) {
        return;
    }
    for (int i = 0; i < cut->GetSectionCount(); i++) {
        Section* section = cut->GetSection(i);
        if (section->mEnabled == 0) {
            return;
        }
        if (section->GetType() == ActionType::CATEGORY_ACTOR) {
            mCurrentActor = GetActors().Find(section->GetId());
        } else {
            mCurrentActor = 0;
        }
        for (int j = 0; j < section->GetChannelCount(); j++) {
            Channel* channel = section->GetChannel(j);
            if (channel->mEnabled == 0) {
                return;
            }
            for (int k = 0; k < channel->GetActionCount(); k++) {
                Action* action = channel->GetAction(k);
                ActionProcessor* processor = GetProcessor(action);
                if (processor != 0) {
                    float start = action->GetStartFrame();
                    float end = action->GetEndFrame();
                    if (start <= mLastFrame && end >= mLastFrame) {
                        processor->Notify(action, ActionProcessor::MODE_STOP);
                    }
                }
            }
        }
    }
}

void Sequence::SkipToEnd() {
    int finished = 0;
    while (!finished) {
        Cut* cut = GetCurrentCut();
        mFrame = cut->mLength;
        for (int i = 0; i < cut->GetSectionCount(); i++) {
            Section* section = cut->GetSection(i);
            if (section->mEnabled == 0) {
                return;
            }
            if (section->GetType() == ActionType::CATEGORY_ACTOR) {
                mCurrentActor = GetActors().Find(section->GetId());
            } else {
                mCurrentActor = 0;
            }
            for (int j = 0; j < section->GetChannelCount(); j++) {
                Channel* channel = section->GetChannel(j);
                if (channel->mEnabled == 0) {
                    return;
                }
                for (int k = 0; k < channel->GetActionCount(); k++) {
                    Action* action = channel->GetAction(k);
                    ActionProcessor* processor = GetProcessor(action);
                    if (processor != 0) {
                        float start = action->GetStartFrame();
                        float end = action->GetEndFrame();
                        if ((start <= mLastFrame && end >= mFrame) || (start > mLastFrame && start <= mFrame) ||
                            (end > mLastFrame && end <= mFrame)) {
                            processor->Notify(action, ActionProcessor::MODE_SKIP);
                        }
                    }
                }
            }
        }
        if (cut->GetNextCutId() != -1) {
            JumpToCut(GetCutIndex(FindCut(cut->GetNextCutId())), 0);
        }
        if (mTransition.mType != Transition::TYPE_NONE) {
            if (mTransition.mType == Transition::TYPE_JUMP) {
                if (mTransition.mCut != mCurrentCutIndex) {
                    mCurrentCutIndex = mTransition.mCut;
                }
                mLastFrame = mTransition.mFrame;
                mFrame = mTransition.mFrame;
                for (int i = 0; i < mActors.GetCount(); i++) {
                    Actor* actor = &mActors[i];
                    if (actor != 0) {
                        actor->ClearMotions();
                    }
                }
            } else {
                if (mTransition.mCut != mCurrentCutIndex) {
                    mCurrentCutIndex = mTransition.mCut;
                    mLastFrame = 0.0f;
                }
                mFrame = mTransition.mFrame;
            }
            mTransition.mType = Transition::TYPE_NONE;
        } else {
            finished = 1;
        }
    }
    SetState(STATE_FINISH);
}

}  // namespace Event
