#include "Event/ActionMisc.h"

#include <algorithm>
#include <cstring>

#include "Config.h"
#include "EnvSeManager.h"
#include "GameBgm.h"
#include "GameMessageWindow.h"
#include "GameTask.h"
#include "GameUI.h"
#include "GameVoice.h"
#include "MapManager.h"
#include "MapTask.h"
#include "Event/Manager.h"
#include "Event/Sequence.h"
#include "atn/ColliBase.h"
#include "atn/AudioDevice.h"
#include "atn/Crc.h"
#include "atn/EffectManager.h"
#include "atn/ColliUtil.h"
#include "atn/Model.h"
#include "atn/Pad.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"
#include "atn/SE.h"
#include "atn/SoundCore.h"
#include "atn/SoundManager.h"

#include <cwchar>

#include <boost/bind.hpp>


// Members used here of classes whose layout is not known yet.
struct EnvSoundSetting {
    unsigned char mUnk00[0x48];  // +0x00
    int mUnk48;                  // +0x48
};

struct Singleton8087F9F0 {
    unsigned char mUnk00[0xF4];  // +0x00
    int mUnkF4;                  // +0xF4: frames of the next fade
};

struct TextLog;

extern "C" {
int fn_80531E84(NewStaffRoll* staffRoll);
extern EnvSoundSetting* lbl_8087F0A0;
extern TextLog* lbl_8087F008;
extern Singleton8087F9F0* lbl_8087F9F0;
extern atn::Vector2 lbl_807C8AB0[3];
extern const atn::Vector3 lbl_807C7030;  // zero vector

// Sound. The functions that take an atn::SoundHandle are its methods; the comments give their real names.
void fn_805A2FD8(Singleton8087F9F0* object, int);
int fn_805A38F4(const char* name, int, int);
void fn_803601E4(EnvSeManager* manager, int, float);
void fn_803606CC(EnvSeManager* manager, int, int, int frame);
void fn_80360780(EnvSeManager* manager, int, int, int frame);

int fn_803CE160(int, int, int);
CharaTask* fn_8022960C(Event::Dialog* dialog, const Event::Actor* actor);

// Messages
wchar_t* fn_800DC3C8(wchar_t* str, const wchar_t* separators, wchar_t** next);  // wcstok
void fn_800DBC1C(TextLog* log);
void fn_80228CA0(Event::Dialog* dialog, int section, const wchar_t* text, int, int, int, int, int, float length,
                 float scale, int line);
void fn_80228AF4(Event::Dialog* dialog, int section, const Event::Actor* actor, int, int, int length, int);
void fn_80228AF8(Event::Dialog* dialog, int section, const Event::Actor* actor, int, int, int length, int);


// Event::Sequence
// Slots that keep the group of an effect, so that a later action can stop it.
int fn_8053B02C(Event::Cut* cut);
}

namespace Event {

int ActionEffectPlay::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START: {
        Sequence* sequence = action->fn_805381CC();
        int effectId = action->GetParamInt(0);
        int actorId = action->GetParamInt(1);
        unsigned int nodeId = action->GetParamInt(2);
        atn::Vector3 offset;
        offset.x = action->GetParamFloat(3);
        offset.y = action->GetParamFloat(4);
        offset.z = action->GetParamFloat(5);
        float scale = action->GetParamFloat(6);
        int param7 = action->GetParamInt(7);
        atn::Vector3 angle;
        angle.x = 0.017453292f * action->GetParamFloat(8);
        angle.y = 0.017453292f * action->GetParamFloat(9);
        angle.z = 0.017453292f * action->GetParamFloat(10);
        if (action->GetParamInt(12) != 0) {
            int param13 = action->GetParamInt(13);
            int slot = action->GetParamInt(14);
            if (param13 != 0) {
                break;
            }
            sequence->SetContinueEffect(slot, effectId, (int)action);
        }
        EffectData* effect = sequence->mEffects.Find(effectId);
        Actor* actor = sequence->mActors.Find(actorId);
        if (actor->GetState() == 6) {
            offset = sequence->fn_80541BDC(offset);
        }
        atn::Vector3 position = actor->fn_80010374() + offset;
        atn::Vector3 rotation = lbl_807C7030;
        rotation += angle;
        atn::ModelBase* model = actor->fn_8001296C();
        const atn::Matrix3x4* matrix = actor->fn_80012AC4(nodeId);
        atn::crc32("[weapon]");  // the game does not use the result
        atn::EffectManager::instance_->mUnkB8 = 4;
        if (effect->GetType() == 2) {
            const atn::EffFile* eff = effect->GetEff();
            atn::eff::nbEffGroup(sequence, (int)action);
            if (matrix != 0) {
                atn::EffectManager::instance_->PlayEx(eff, -1, 5, matrix, &offset, &rotation, scale, 0, param7 != 0, -1,
                                                      1);
            } else {
                atn::EffectManager::instance_->PlayEx(eff, -1, 0, 0, &position, &rotation, scale, 0, 0, -1, 1);
            }
        } else {
            const atn::EfpFile* efp = effect->GetEfp();
            atn::eff::nbEffGroup(sequence, (int)action);
            atn::EffectManager::instance_->PlayEfp(*efp, model, offset, rotation, scale);
        }
        atn::EffectManager::instance_->mUnkB8 = 0;
        break;
    }
    case MODE_END:
    case MODE_STOP: {
        Sequence* sequence = action->fn_805381CC();
        int group = (int)action;
        int useSlot = action->GetParamInt(12);
        int param13 = action->GetParamInt(13);
        if (useSlot != 0) {
            int slot = action->GetParamInt(14);
            if (param13 == 0) {
                break;
            }
            group = sequence->GetContinueEffect(slot, action->GetParamInt(0));
            if (group == -1) {
                break;
            }
        }
        if ((action->fn_8000D3A4() > 0 && useSlot == 0) || (useSlot != 0 && param13 == 1)) {
            int param11 = action->GetParamInt(11);
            atn::EffectManager::instance_->mUnkB8 = 4;
            atn::EffectManager::instance_->GroupClear(sequence, group, param11 == 0);
            atn::EffectManager::instance_->mUnkB8 = 0;
        }
        break;
    }
    case MODE_IMPORT: {
        Sequence* sequence = action->fn_805381CC();
        Actor* actor = sequence->mActors.Find(action->GetParamInt(1));
        if (actor->GetState() == 6) {
            action->fn_80538DC8(3);
        }
        break;
    }
    }
    return 0;
}

int ActionAnimationPlay::vfunc0(Action* action) {
    action->fn_805381A4();
    Sequence* sequence = action->fn_805381CC();
    int id = action->GetParamInt(0);
    AnimationData* data = sequence->mAnimations.Find(id);
    if (data->GetType() == 1) {
        atn::D2A_Task* object = data->GetObject();
        if (atn::Pad::instance_ != 0) {
            int classic = atn::Pad::instance_->fn_800A58D0(atn::Pad::PORT_0);
            const char* name = "contorolClassic";
            atn::d2a::VarManager* vars = &object->mData.mVars;
            float value = classic != 0 ? 1.0f : 0.0f;
            vars->SetVariableFloatCrc(atn::crc32(name), value);
        }
    }
    return 0;
}

int ActionAnimationPlay::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START: {
        action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        int id = action->GetParamInt(0);
        float rate = action->GetParamFloat(1);
        int loop = action->GetParamInt(2);
        AnimationData* data = sequence->mAnimations.Find(id);
        if (data->GetType() == 1) {
            atn::D2A_Task* object = data->GetObject();
            if (object->IsFreezeTask()) {
                object->MeltTask();
            }
            if (rate >= 0.0f) {
                object->SetTimer(0.0f);
            } else {
                object->SetTimer(object->GetLastFrame());
            }
            object->SetTimerStep(rate);
            object->SetLoop(loop);
        }
        break;
    }
    case MODE_END:
    case MODE_STOP: {
        action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        AnimationData* data = sequence->mAnimations.Find(action->GetParamInt(0));
        if (data->GetType() == 1) {
            atn::D2A_Task* object = data->GetObject();
            if (!object->IsFreezeTask()) {
                object->FreezeTask();
            }
        }
        break;
    }
    }
    return 0;
}

int ActionCheck::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START:
        action->mWork.mInt = 0;
        break;
    case MODE_UNK5: {
        Sequence* sequence = action->fn_805381CC();
        if (action->GetParamInt(0) == 0) {
            sequence->fn_80541370(action->GetParamInt(1));
            return 1;
        }
    }
    case MODE_END:
    case MODE_STOP: {
        int type = action->GetParamInt(0);
        if (type == 2 || type == 3) {
            Action::CheckState state = action->mWork.mCheck;
            if (action->GetParamInt(6) != 0 && !state.mDone) {
                int cut = action->GetParamInt(5);
                Sequence* sequence = action->fn_805381CC();
                sequence->fn_80541370(cut);
                return 1;
            }
        }
        if (type == 1) {
            Manager::s_Instance->fn_804817D4();
            Manager::s_Instance->mUnk1EB0 = 1;
        }
        break;
    }
    case MODE_IMPORT:
        if (action->GetParamInt(0) == 1) {
            Sequence* sequence = action->fn_805381CC();
            Actor* actor = sequence->mActors.Find(action->GetParamInt(2));
            if (actor->GetState() == 6) {
                action->fn_80538DC8(4);
            }
        }
        break;
    }
    return 0;
}

int ActionCheck::vfunc0(Action* action) {
    static const atn::Pad::AnalogStick sSticks[2] = {atn::Pad::ANALOG_STICK_0, atn::Pad::ANALOG_STICK_1};
    static const atn::Pad::AnalogStick sTurnSticks[6] = {atn::Pad::ANALOG_STICK_4, atn::Pad::ANALOG_STICK_5,
                                                         atn::Pad::ANALOG_STICK_6, atn::Pad::ANALOG_STICK_7,
                                                         atn::Pad::ANALOG_STICK_8, atn::Pad::ANALOG_STICK_9};
    action->fn_805381A4();
    Sequence* sequence = action->fn_805381CC();
    int type = action->GetParamInt(0);
    switch (type) {
    case 0:
        sequence->fn_80541370(action->GetParamInt(1));
        return 1;
    case 1: {
        // The player has to look at a sphere.
        sequence->mUnk98Bit18 = 0;
        atn::Sphere sphere;
        sphere.mCenter = action->fn_805384D0(2);
        sphere.mRadius = action->GetParamFloat(7);
        atn::Vector3 center = atn::RenderManager::instance_->GetScreenPosition(sphere.mCenter);
        atn::Vector3 top =
            atn::RenderManager::instance_->GetScreenPosition(sphere.mCenter + atn::Vector3(0.0f, sphere.mRadius, 0.0f));
        atn::Vector3 bottom =
            atn::RenderManager::instance_->GetScreenPosition(sphere.mCenter + atn::Vector3(0.0f, -sphere.mRadius, 0.0f));
        atn::Vector3 toTop = center - top;
        toTop.z = 0.0f;
        float size = toTop.fn_8000D3A4();
        atn::Vector3 toBottom = center - bottom;
        toTop.z = 0.0f;
        if (size > toBottom.fn_8000D3A4()) {
            size = toBottom.fn_8000D3A4();
        }
        float radius = 50.0f * sphere.mRadius / size;
        sphere.mRadius = atn::Lerp(sphere.mRadius, radius, 0.8f);
        Manager::s_Instance->mUnk1EA8 = 0;
        Manager::s_Instance->fn_80481800(1);
        Manager::s_Instance->mUnk1E94 = sphere;
        atn::RenderManager::instance_->mUnk54964 = 1;
        atn::ColliSegment segment;
        segment.mStart = Manager::s_Instance->fn_80484074()->mPosition;
        segment.mEnd = Manager::s_Instance->fn_80484074()->mTarget;
        segment.mEnd -= segment.mStart;
        segment.mEnd.fn_800F7FF0();
        segment.mEnd *= 800.0f;
        segment.mEnd += segment.mStart;
        if (!atn::fn_80051B70(segment, sphere) && Manager::s_Instance->mUnk2448 == 0) {
            break;
        }
        Manager::s_Instance->mUnk1EA8 = 1;
        bool isStill = true;
        for (unsigned int i = 0; i < 2; i++) {
            if (fabsf(atn::Pad::instance_->Analog(atn::Pad::PORT_0, sSticks[i], 0)) < 0.3f) {
                continue;
            }
            isStill = false;
            break;
        }
        int last = action->mWork.mInt;
        unsigned int frames;
        if (isStill) {
            frames = last + 1;
            if (frames > 3) {
                sequence->fn_80541370(action->GetParamInt(1));
                Manager::s_Instance->fn_804817D4();
                Manager::s_Instance->fn_80481800(0);
                Manager::s_Instance->SetUnk004C(sphere.mCenter);
                Manager::s_Instance->mUnk0058 = sphere.mRadius;
                Manager::s_Instance->mUnk23B4 = 1;
                return 1;
            }
        } else {
            frames = 0;
        }
        action->mWork.mInt = frames;
        break;
    }
    case 2: {
        // The player has to press or hold a button.
        sequence->mUnk98Bit18 = 0;
        atn::Pad::Key key = (atn::Pad::Key)action->GetParamInt(1);
        int type = action->GetParamInt(2);
        int count = action->GetParamInt(3);
        int frames = action->GetParamInt(4);
        if (count == 0) {
            count = 1;
        }
        Action::CheckState state = action->mWork.mCheck;
        if (type == 0) {
            if (atn::Pad::instance_->Press(atn::Pad::PORT_0, key) != 0 || Manager::s_Instance->mUnk2448 != 0) {
                state.mCount++;
            }
        } else if (type == 1) {
            if (atn::Pad::instance_->Press(atn::Pad::PORT_0, key) != 0 || Manager::s_Instance->mUnk2448 != 0) {
                state.mCount++;
            } else {
                state.mFrame++;
            }
            if (state.mFrame >= frames) {
                state.mCount = state.mFrame = 0;
            }
        } else if (type == 2) {
            if (atn::Pad::instance_->fn_800A5584(atn::Pad::PORT_0, key) != 0 || Manager::s_Instance->mUnk2448 != 0) {
                state.mCount++;
            }
        } else if (type == 3) {
            if (atn::Pad::instance_->fn_800A5584(atn::Pad::PORT_0, key) != 0 || Manager::s_Instance->mUnk2448 != 0) {
                state.mCount++;
            } else {
                state.mFrame++;
            }
            if (state.mFrame >= frames) {
                state.mCount = state.mFrame = 0;
            }
        } else if (type == 4) {
            if (atn::Pad::instance_->On(atn::Pad::PORT_0, key) != 0 || Manager::s_Instance->mUnk2448 != 0) {
                state.mFrame++;
            } else {
                state.mFrame = 0;
            }
            if (state.mFrame >= frames) {
                state.mCount++;
            }
        }
        if (state.mCount >= count) {
            if (sequence->mUnk190 != 5406 ||
                (Manager::s_Instance->mUnk2400 != 0 && fn_80531E84(Manager::s_Instance->mUnk2400) != 0)) {
                state.mDone = 1;
            }
        }
        action->mWork.mCheck = state;
        int isLate = action->GetParamInt(6);
        if (state.mDone == 1 && isLate == 0) {
            sequence->fn_80541370(action->GetParamInt(5));
            return 1;
        }
        break;
    }
    case 3: {
        // The player has to move a stick to and fro.
        sequence->mUnk98Bit18 = 0;
        int stick = action->GetParamInt(1);
        int type = action->GetParamInt(2);
        int count = action->GetParamInt(3);
        int frames = action->GetParamInt(4);
        if (count == 0) {
            count = 1;
        }
        Action::CheckState state = action->mWork.mCheck;
        if (type == 0) {
            bool isTurned = false;
            float value = atn::Pad::instance_->Analog(atn::Pad::PORT_0, sTurnSticks[stick], 0);
            if (fabsf(value) > 0.1f) {
                int side = value < 0.0f ? 0 : 1;
                int lastSide = state.mSide;
                if (side != lastSide) {
                    isTurned = true;
                    state.mSide = side == 1;
                }
            }
            if (isTurned || Manager::s_Instance->mUnk2448 != 0) {
                state.mCount++;
            } else {
                state.mFrame++;
            }
            if (state.mFrame >= frames) {
                state.mCount = state.mFrame = 0;
            }
        }
        if (state.mCount >= count) {
            state.mDone = 1;
        }
        action->mWork.mCheck = state;
        int isLate = action->GetParamInt(6);
        if (state.mDone == 1 && isLate == 0) {
            sequence->fn_80541370(action->GetParamInt(5));
            return 1;
        }
        break;
    }
    }
    return 0;
}

int ActionNotify::vfunc1(Action* action, int mode) {
    if (mode == MODE_UNK5 || mode == MODE_START) {
        if (GameTask::instance_ == 0) {
            return 2;
        }
        int index = action->fn_805381CC()->mUnk1AC;
        if (index == -1) {
            return 2;
        }
        int value = GameTask::instance_->GetLocalFlag(index);
        int type = action->GetParamInt(0);
        int operand = action->GetParamInt(1);
        if (type == 0) {
            value = operand;
        } else if (type == 1) {
            value += operand;
        } else if (type == 2) {
            value -= operand;
        } else if (type == 3) {
            value *= operand;
        } else if (type == 4) {
            value /= operand;
        }
        GameTask::instance_->SetLocalFlag(index, value);
    }
    return 0;
}

int ActionMessageChoice::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START:
        if (Manager::s_Instance->mDraw2DMode <= 0) {
            action->fn_805381A4();
            Sequence* sequence = action->fn_805381CC();
            GameMessage* text = sequence->mMessages.Find(action->GetParamInt(0));
            sequence->mMessageWindow->OpenChoice(text);
        }
        break;
    case MODE_END:
    case MODE_STOP: {
        action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        sequence->fn_80541370(action->GetParamInt(4));
        sequence->mMessageWindow->CloseChoice();
        break;
    }
    }
    return 0;
}

int ActionMessageChoice::vfunc0(Action* action) {
    action->fn_805381A4();
    GameMessageWindow* window;
    Sequence* sequence = action->fn_805381CC();
    window = sequence->mMessageWindow;
    if (window->GetChoice()->IsAnswered()) {
        int cuts[3];
        cuts[0] = action->GetParamInt(1);
        cuts[1] = action->GetParamInt(2);
        cuts[2] = action->GetParamInt(3);
        int answer = window->GetChoice()->GetAnswer();
        if (answer >= 0 && answer < 3) {
            sequence->fn_80541370(cuts[answer]);
        }
        window->CloseChoice();
    }
    return 0;
}

int ActionMessageWindow::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START:
        if (Manager::s_Instance->mDraw2DMode <= 0) {
            action->fn_805381A4();
            Sequence* sequence = action->fn_805381CC();
            GameMessage* text = sequence->mMessages.Find(action->GetParamInt(0));
            GameMessageWindow* window = sequence->mMessageWindow;
            if (window->IsOpen()) {
                window->ChangeMessage(text, 0);
            } else {
                window->Open(text, 0);
            }
        }
        break;
    case MODE_END:
    case MODE_STOP: {
        action->fn_805381A4();
        GameMessageWindow* window = action->fn_805381CC()->mMessageWindow;
        if (action->GetParamInt(1) == 0 && window->IsOpen()) {
            window->Close(0);
        }
        break;
    }
    }
    return 0;
}

int ActionMessagePrint::vfunc0(Action* action) {
    return 0;
}

int ActionMessagePrint::vfunc1(Action* action, int mode) {
    if (mode == MODE_START && Manager::s_Instance->mDraw2DMode <= 0) {
        action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        int param0 = action->GetParamInt(0);
        int id = action->GetParamInt(1);
        int place = action->GetParamInt(4);
        int param5 = action->GetParamInt(5);
        int param6 = action->GetParamInt(6);
        int param7 = action->GetParamInt(7);
        float x = 0.5f;
        float y = 0.5f;
        if ((unsigned int)place <= 2) {
            x = lbl_807C8AB0[place].x;
            y = lbl_807C8AB0[place].y;
        }
        GameMessage* text = sequence->mMessages.Find(id);
        if (place == 0 && param5 == 0 && sequence->mUnk50 == 3 && GameUI::instance_ != 0 && GameUI::instance_->mUnk2640 != 0) {
            GameUI::instance_->fn_803E3BE8(text, action->fn_8000D3A4(), 0.0f);
        } else {
            int flags = 1;
            if (param7 != 0) {
                flags |= 0x1000000;
            }
            float start = action->fn_802239F8();
            float length = action->fn_8000D3A4();
            sequence->SetText(param0, text, place, param5, param6, flags, start, length, x, y);
        }
    }
    return 0;
}

int ActionEnvSound::vfunc1(Action* action, int mode) {
    if (mode == MODE_START) {
        Sequence* sequence = action->fn_805381CC();
        int type = action->GetParamInt(0);
        if (type == 0) {
            if (Manager::s_Instance->mSkip == 0) {
                int slot = action->GetParamInt(1);
                StringData* name = sequence->mSounds.Find(action->GetParamInt(2));
                float volume = action->GetParamFloat(3);
                float param4 = action->GetParamFloat(4);
                float pitch = action->GetParamFloat(5);
                atn::SoundHandle* sound = sequence->GetEnvSound(slot);
                if (name != 0 && sound != 0) {
                    sound->Stop(0, 0);
                    atn::SoundManager::instance_->mUnk34D0 = 3;
                    atn::SoundManager::instance_->mUnk34C8 = 0;
                    *sound = atn::SE::Play(name->GetName().c_str(), volume, 0, -1);
                    atn::SoundManager::instance_->mUnk34C8 = 1;
                    atn::SoundManager::instance_->mUnk34D0 = 0;
                    if (action->mFadeIn > 0) {
                        sound->FadeIn(action->mFadeIn);
                    }
                    sound->SetPitch(pitch, 0);
                }
            }
        } else if (type == 1) {
            atn::SoundHandle* sound = sequence->GetEnvSound(action->GetParamInt(1));
            if (sound != 0) {
                sound->Stop(action->mFadeOut, 0);
            }
        } else if (type == 2) {
            int id = action->GetParamInt(1);
            if (EnvSeManager::instance_ != 0) {
                fn_80360780(EnvSeManager::instance_, id, 4, action->mFadeIn + action->mFadeOut);
            }
        } else if (type == 3) {
            int id = action->GetParamInt(1);
            if (EnvSeManager::instance_ != 0) {
                fn_803606CC(EnvSeManager::instance_, id, 4, action->mFadeIn + action->mFadeOut);
            }
        } else if (type == 4) {
            int value = action->GetParamInt(1);
            if (lbl_8087F0A0 != 0) {
                lbl_8087F0A0->mUnk48 = value;
            }
        }
    }
    return 0;
}

// A sound that fades out at the end of the action.
static inline bool HasFadeOut(Action* action) {
    return action->GetParamInt(10) == 0 && action->mWork.mSound != 0;
}

int ActionSoundPlay::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START: {
        atn::SoundCore* core = 0;
        if (Manager::s_Instance->mSkip == 0) {
            action->fn_805381A4();
            Sequence* sequence = action->fn_805381CC();
            StringData* name = sequence->mSounds.Find(action->GetParamInt(0));
            int hasPosition = action->GetParamInt(1);
            atn::Vector3 position = action->fn_805384D0(2);
            float volume = action->GetParamFloat(7);
            float param8 = action->GetParamFloat(8);
            float pitch = action->GetParamFloat(9);
            int keep = action->GetParamInt(10);
            int param11 = action->GetParamInt(11);
            if (name != 0) {
                if (name->GetName() == "SONG_PLAY") {
                    if (lbl_8087F9F0 != 0) {
                        lbl_8087F9F0->mUnkF4 = action->mFadeIn;
                        fn_805A2FD8(lbl_8087F9F0, 1);
                        lbl_8087F9F0->mUnkF4 = 0;
                    }
                    core = 0;
                } else if (name->GetName() == "SONG_STOP") {
                    if (lbl_8087F9F0 != 0) {
                        lbl_8087F9F0->mUnkF4 = action->mFadeOut;
                        fn_805A2FD8(lbl_8087F9F0, 0);
                        lbl_8087F9F0->mUnkF4 = 0;
                    }
                    core = 0;
                } else {
                    atn::AudioDevice* device = atn::AudioDevice::GetInstance();
                    unsigned int number = device != 0 ? device->fn_80049B74(name->GetName().c_str()) : 0;
                    if (number != 0 && (number == atn::AudioDevice::GetInstance()->fn_80049B74("SE_EV0605_001") ||
                                        number == atn::AudioDevice::GetInstance()->fn_80049B74("SE_EV2527_001"))) {
                        atn::SoundManager::instance_->mUnk34D0 = 5;
                    } else {
                        atn::SoundManager::instance_->mUnk34D0 = 3;
                    }
                    atn::SoundHandle sound;
                    if (fn_805A38F4(name->GetName().c_str(), 3, 0) != 0) {
                        if (hasPosition != 0) {
                            sound = atn::SE::Play(name->GetName().c_str(), position, volume, 0, -1);
                            sound.SetFxSend(param8, 0.0f, 0.0f);
                        } else {
                            sound = atn::SE::Play(name->GetName().c_str(), volume, 0, -1);
                        }
                    }
                    atn::SoundManager::instance_->mUnk34D0 = 0;
                    if (action->mFadeIn > 0) {
                        sound.FadeIn(action->mFadeIn);
                    }
                    if (param11 != 0) {
                        sound.SetOutputLine(2);
                    }
                    sound.SetPitch(pitch, 0);
                    if (keep != 0) {
                        core = 0;
                    } else {
                        core = sound.GetCore();
                        if (core != 0) {
                            core->mRefCount++;
                        } else {
                            core = 0;
                        }
                    }
                }
            }
        }
        action->mWork.mSound = core;
        break;
    }
    case MODE_FADE_OUT:
        if (HasFadeOut(action)) {
            atn::SoundHandle sound;
            sound.Set(action->mWork.mSound);
            sound.GetCore()->mRefCount--;
            sound.Stop(action->mFadeOut, 0);
        }
        break;
    case MODE_IMPORT: {
        Sequence* sequence = action->fn_805381CC();
        Actor* actor = sequence->mActors.Find(action->GetParamInt(2));
        if (actor->GetState() == 6) {
            action->fn_80538DC8(4);
        }
        break;
    }
    }
    return 0;
}

int ActionSoundPlay::vfunc0(Action* action) {
    if (action->mWork.mSound != 0) {
        atn::SoundHandle sound;
        sound.Set(action->mWork.mSound);
        sound.GetCore()->mRefCount--;
        int frame = action->fn_805381CC()->mUnk198;
        float volume = action->GetParamFloat(7);
        sound.SetVolume(volume * action->fn_8053A2EC(action->fn_805393A8(frame)), 0);
    }
    return 0;
}

int ActionMusicPlay::vfunc1(Action* action, int mode) {
    if (mode == MODE_UNK5 || mode == MODE_START) {
        action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        int number = action->GetParamInt(0);
        float volume = action->GetParamFloat(1);
        int frame = action->mFadeIn + action->mFadeOut;
        if (GameBgm::instance_ != 0) {
            if (Manager::s_Instance->mSkip != 0) {
                if (sequence->mUnk190 == 0x5E6) {
                    frame = frame / 2;
                } else {
                    frame = frame * 2 / 3;
                }
            }
            GameBgm::instance_->ChangeBgm(number, volume, frame, 1, 0);
        }
    }
    return 0;
}

int ActionAudioEffect::vfunc1(Action* action, int mode) {
    if (mode == MODE_START) {
        action->fn_805381A4();
        action->fn_805381CC();
        int number = action->GetParamInt(0);
        if (EnvSeManager::instance_ != 0) {
            fn_803601E4(EnvSeManager::instance_, number, 1.0f);
        }
    }
    return 0;
}

int ActionMultiAudio::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START:
        if (action->GetParamInt(0) == 0) {
            action->fn_805381A4();
            Sequence* sequence = action->fn_805381CC();
            int id = action->GetParamInt(1);
            float volume = action->GetParamFloat(2);
            StringData* name = sequence->mSounds.Find(id);
            if (name != 0) {
                Manager::s_Instance->fn_80488050(sequence, action);
                int frame = action->mFadeIn > 0 ? action->mFadeIn : 60;
                if (Manager::s_Instance->mSkip == 0) {
                    Manager::s_Instance->fn_80488A74(name->GetName().c_str(), frame, volume);
                }
            }
        }
        break;
    case MODE_END:
        if (action->GetParamInt(0) != 0) {
            Manager::s_Instance->StopMultiAudio(action->mFadeOut);
        }
        break;
    }
    return 0;
}

int ActionVoicePlay::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START: {
        action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        StringData* name = sequence->mSounds.Find(action->GetParamInt(0));
        if (name == 0 || name->GetName().length() == 0) {
            break;
        }
        atn::AudioDevice* device = atn::AudioDevice::GetInstance();
        if (device != 0 && !device->HasSound(name->GetName().c_str())) {
            break;
        }
        atn::Vector3 position = action->fn_805384D0(2);
        float volume = action->GetParamFloat(7);
        action->GetParamFloat(8);
        float pitch = action->GetParamFloat(9);
        int keep = action->GetParamInt(10);
        int lipSync = action->GetParamInt(11);
        if (GameVoice::instance_->fn_803EB2A4(name->GetName().c_str()) == 0) {
            Manager::s_Instance->fn_80489A2C();
        }
        if (Config::instance_->mUnk174 >= 3) {
            volume = 0.0f;
        }
        atn::SoundHandle sound;
        Actor* actor = sequence->mActors.Find(action->GetParamInt(2));
        CharaTask* chara = actor != 0 ? actor->GetChara() : 0;
        if (sequence->mUnk98Bit23 == 1) {
            chara = fn_8022960C(sequence->mDialog, actor);
        }
        if (name != 0) {
            if (lipSync != 0 && chara != 0) {
                sound = GameVoice::instance_->fn_803EA09C(chara, name->GetName().c_str(), 0, 1, 0, volume);
            } else {
                sound = GameVoice::instance_->fn_803E9608(name->GetName().c_str(), 0, 1, volume);
            }
        }
        Manager::s_Instance->fn_80489A50(action, 0);
        if (action->mFadeIn > 0) {
            sound.FadeIn(action->mFadeIn);
        }
        sound.SetPitch(pitch, 0);
        if (Manager::s_Instance->mSkip != 0) {
            sound.SetVolume(0.0f, 10);
        }
        atn::SoundCore* core = 0;
        if (keep == 0 && sound.GetCore() != 0) {
            sound.GetCore()->mRefCount++;
            core = sound.GetCore();
        }
        action->mWork.mSound = core;
        break;
    }
    case MODE_FADE_OUT:
        if (HasFadeOut(action)) {
            atn::SoundHandle sound;
            sound.Set(action->mWork.mSound);
            sound.GetCore()->mRefCount--;
            sound.Stop(action->mFadeOut, 0);
        }
        break;
    case MODE_IMPORT: {
        Sequence* sequence = action->fn_805381CC();
        Actor* actor = sequence->mActors.Find(action->GetParamInt(2));
        if (actor->GetState() == 6) {
            action->fn_80538DC8(4);
        }
        break;
    }
    }
    return 0;
}

int ActionMultiAudio::vfunc0(Action* action) {
    if (action->GetParamInt(0) == 0) {
        if (Manager::s_Instance->IsMultiAudioLoading()) {
            return 3;
        }
    }
    return 0;
}

int ActionMoviePlay::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START: {
        Sequence* sequence = action->fn_805381CC();
        int id = action->GetParamInt(0);
        int param2 = action->GetParamInt(2);
        float volume = action->GetParamFloat(3);
        MovieData* data = sequence->mMovies.Find(id);
        atn::VideoTHP* player = data != 0 ? data->GetPlayer() : 0;
        if (player != 0) {
            if (param2 != 0) {
                player->mUnk0C = 1;
            } else {
                player->mUnk0C = 0;
            }
            player->VFunc13(action->mFadeIn, volume);
            int stopBgm = 1;
            if (GameBgm::instance_ != 0 && GameBgm::instance_->GetNumber() > 0) {
                atn::Bgm* bgm = GameBgm::instance_->mUnk74[0];
                if (bgm != 0 && bgm->mUnk08.GetCore() != 0 && bgm->mUnk08.fn_800CB4A4() == 0 &&
                    fn_803CE160(0, 0, 0) == 0) {
                    stopBgm = 0;
                }
            }
            if (sequence->mUnk190 == 0x151F) {
                stopBgm = 0;
            }
            Manager::s_Instance->fn_804881B8(sequence, "", 1.0f, 10, stopBgm, 1, 1, 1, 1, 0x400000);
            if (sequence->mUnk190 == 0x5E6 && GameBgm::instance_ != 0) {
                if (GameBgm::instance_->mUnk74[0] != 0) {
                    GameBgm::instance_->mUnk74[0]->Stop(0);
                }
                if (GameBgm::instance_->mUnk74[1] != 0) {
                    GameBgm::instance_->mUnk74[1]->Stop(0);
                }
            }
        }
        Manager::s_Instance->fn_8048E9A4(player, 10);
        break;
    }
    case MODE_FADE_OUT:
        if (action->mFadeOut > 0) {
            Sequence* sequence = action->fn_805381CC();
            MovieData* data = sequence->mMovies.Find(action->GetParamInt(0));
            if (data != 0) {
                atn::VideoTHP* player = data->GetPlayer();
                if (player != 0) {
                    player->VFunc13(action->mFadeOut, 0.0f);
                }
            }
        }
        break;
    case MODE_END:
    case MODE_STOP:
    case MODE_UNK5: {
        Sequence* sequence = action->fn_805381CC();
        MovieData* data = sequence->mMovies.Find(action->GetParamInt(0));
        if (data != 0) {
            atn::VideoTHP* player = data->GetPlayer();
            if (player != 0 && player->mUnk08 == 4) {
                player->mUnk08 = 1;
            }
        }
        Manager::s_Instance->fn_8048EC7C();
        if (Config::instance_->mUnk194 != 0 && sequence->mUnk190 == 0x19D) {
            GameTask::instance_->fn_80370B78(-1, 0, 0, 0.0f);
            sequence->SetState(11);
        } else {
            sequence->SetState(13);
        }
        break;
    }
    }
    return 0;
}

int ActionMoviePlay::vfunc0(Action* action) {
    Sequence* sequence = action->fn_805381CC();
    int id = action->GetParamInt(0);
    MovieData* data = sequence->mMovies.Find(id);
    if (!Manager::s_Instance->mUnk2404Bit7) {
        if (!Manager::s_Instance->IsMovieWaiting()) {
            Manager::s_Instance->fn_8048E9E0();
        } else {
            return 3;
        }
    } else if (data != 0) {
        atn::VideoTHP* player = data->GetPlayer();
        if (player != 0 && player->mUnk08 == 2) {
            vfunc1(action, MODE_END);
        }
    }
    return 0;
}

int ActionGodRay::vfunc1(Action* action, int mode) {
    if (mode == MODE_START) {
        int param0 = action->GetParamInt(0);
        float param1 = action->GetParamFloat(1);
        Manager::s_Instance->fn_80486BEC(param0, param1);
    }
    return 0;
}

int ActionSunLight::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START: {
        action->fn_805381CC();
        atn::Vector3 direction = action->fn_80538B1C(2);
        Manager::s_Instance->fn_804846FC(direction, action->GetParamInt(5));
        break;
    }
    case MODE_IMPORT:
        action->fn_80538FD8(2);
        break;
    }
    return 0;
}

int ActionAmbientLight::vfunc1(Action* action, int mode) {
    if (mode == MODE_START) {
        Manager::s_Instance->fn_80484A78(action->GetParamInt(1));
    }
    return 0;
}

// Position of an actor or one of its nodes with an offset, seen from above.
atn::Vector2 ActionCloudMap::fn_80560FEC(Action* action) {
    Sequence* sequence = action->fn_805381CC();
    int id = action->GetParamInt(0);
    int nodeId = action->GetParamInt(1);
    atn::Vector3 offset = action->fn_805381F4(2);
    float scale = action->GetParamFloat(5);
    Actor* actor = sequence->mActors.Find(id);
    if (actor == 0) {
        return atn::Vector2(0.0f, 0.0f);
    }
    atn::Vector3 position = actor->fn_80010374();
    if (actor->GetState() == 6) {
        offset = sequence->fn_80541BDC(offset);
    }
    atn::ModelBase* model = actor->fn_8001296C();
    if (model != 0) {
        atn::Matrix3x4* mtx = model->GetNodeMtx(nodeId);
        if (mtx != 0) {
            position = atn::Vector3(mtx->m[0][3], mtx->m[1][3], mtx->m[2][3]);
        }
    }
    position += offset;
    atn::Vector2 result(position.x, position.z);
    return result;
}

int ActionCloudMap::vfunc0(Action* action) {
    float scale = action->GetParamFloat(5);
    atn::Vector2 position = fn_80560FEC(action);
    atn::Vector2 size(scale, scale);
    Manager::s_Instance->fn_80484D64(size, position);
    return 0;
}

int ActionCloudMap::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START: {
        float scale = action->GetParamFloat(5);
        atn::Vector2 position = fn_80560FEC(action);
        atn::Vector2 size(scale, scale);
        float rate = action->mFadeIn > 0 ? 1.0f / action->mFadeIn : 1.0f;
        size.x *= rate;
        size.y *= rate;
        Manager::s_Instance->fn_80484BF4();
        Manager::s_Instance->mUnk1F0C = 1;
        Manager::s_Instance->fn_80484D40(size, position, rate);
        break;
    }
    case MODE_FADE_OUT:
        if (action->mFadeOut > 0) {
            float scale = action->GetParamFloat(5);
            atn::Vector2 position = fn_80560FEC(action);
            atn::Vector2 size(scale, scale);
            float rate = action->mFadeOut > 0 ? 1.0f / action->mFadeOut : 1.0f;
            Manager::s_Instance->mUnk1F0C = 0;
            Manager::s_Instance->fn_80484D40(size, position, rate);
        }
        break;
    case MODE_END:
        Manager::s_Instance->fn_80484E88();
        break;
    }
    return 0;
}

int ActionPointLight::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START: {
        int index = action->GetParamInt(0);
        atn::Vector3 position = action->fn_805384D0(1);
        float radius = action->GetParamFloat(6);
        Manager::s_Instance->fn_80485028(index, position, radius, action->GetParamInt(7));
        break;
    }
    case MODE_IMPORT: {
        Sequence* sequence = action->fn_805381CC();
        int id = action->GetParamInt(1);
        Actor* actor = sequence->mActors.Find(id);
        if (actor->GetState() == 6) {
            action->fn_80538DC8(3);
        }
        break;
    }
    }
    return 0;
}

int ActionSpotLight::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START: {
        atn::Vector3 position = action->fn_805384D0(0);
        atn::Vector3 direction = action->fn_80538B1C(5);
        float param8 = action->GetParamFloat(8);
        float param9 = action->GetParamFloat(9);
        Manager::s_Instance->fn_80485964(position, direction, param8, param9, action->GetParamInt(10));
        break;
    }
    case MODE_IMPORT: {
        Sequence* sequence = action->fn_805381CC();
        int id = action->GetParamInt(0);
        Actor* actor = sequence->mActors.Find(id);
        if (actor->GetState() == 6) {
            action->fn_80538DC8(2);
        }
        break;
    }
    }
    return 0;
}

int ActionLightSurround::vfunc1(Action* action, int mode) {
    if (mode == MODE_START) {
        Manager::s_Instance->fn_80486DAC(action->GetParamInt(0));
    }
    return 0;
}

int ActionBrightness::vfunc1(Action* action, int mode) {
    if (mode == MODE_START) {
        Manager::s_Instance->fn_80487064(action->GetParamInt(0));
    }
    return 0;
}

int ActionCameraChange::vfunc0(Action* action) {
    int interval = action->GetParamInt(5);
    int type = action->GetParamInt(0);
    if (type == 0) {
        if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_6)) {
            int cameras[4];
            int count = 3;
            int active = Manager::s_Instance->mActiveCamera;
            int selected = 0;
            for (int i = 0; i < 4; i++) {
                cameras[i] = action->GetParamInt(i + 1);
                if (active == cameras[i] - 1) {
                    selected = i;
                }
                if (cameras[i] == 0) {
                    count = i;
                    break;
                }
            }
            selected++;
            if (selected > count) {
                selected = 0;
            }
            Manager::s_Instance->SetActiveCamera(cameras[selected] - 1);
        }
    } else if (type == 1) {
        int wait = action->mWork.mInt;
        if (wait == 0) {
            float nearest = 1000000.0f;
            int selected = 0;
            for (int i = 0; i < 4; i++) {
                int number = action->GetParamInt(i + 1);
                if (number != 0) {
                    Camera* camera = &Manager::s_Instance->mCameras[number - 1];
                    atn::Vector3 diff = camera->mTarget - camera->mPosition;
                    float distance = diff.fn_8000D3A4();
                    if (distance < nearest) {
                        nearest = distance;
                        selected = number - 1;
                    }
                }
            }
            if (selected != Manager::s_Instance->mActiveCamera) {
                Manager::s_Instance->SetActiveCamera(selected);
                wait = interval;
            }
        } else {
            wait--;
        }
        action->mWork.mInt = wait;
    } else if (type == 2) {
        int wait = action->mWork.mInt;
        if (wait == 0) {
            int selected = 0;
            for (int i = 0; i < 4; i++) {
                int number = action->GetParamInt(i + 1);
                if (number != 0) {
                    Camera* camera = &Manager::s_Instance->mCameras[number - 1];
                    const atn::ColliBase* ignored = 0;
                    if (camera->mTargetPlace.mActor != 0) {
                        ignored = camera->mTargetPlace.mActor->fn_8001260C();
                    }
                    atn::Vector3 hit;
                    int hitFront = lbl_8087EE98->fn_8004ECC0(&hit, camera->mPosition, camera->mTarget, 0, ignored, 0);
                    int hitBack = lbl_8087EE98->fn_8004ECC0(&hit, camera->mTarget, camera->mPosition, 0, ignored, 0);
                    if (hitFront == 0 && hitBack == 0) {
                        selected = number - 1;
                        break;
                    }
                }
            }
            if (selected != Manager::s_Instance->mActiveCamera) {
                Manager::s_Instance->SetActiveCamera(selected);
                wait = interval;
            }
        } else {
            wait--;
        }
        action->mWork.mInt = wait;
    }
    return 0;
}

int ActionCameraChange::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START:
        action->mWork.mInt = 0;
        break;
    case MODE_END:
    case MODE_STOP:
        Manager::s_Instance->mActiveCamera = 0;
        break;
    }
    return 0;
}

// Matrices for the types 1 to 12 of ActionColorMatrix.
static atn::Vector4 sColorMatrices[12][4] = {
    // unchanged
    {atn::Vector4(1.0f, 0.0f, 0.0f, 0.0f), atn::Vector4(0.0f, 1.0f, 0.0f, 0.0f),
     atn::Vector4(0.0f, 0.0f, 1.0f, 0.0f), atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
    // grey
    {atn::Vector4(0.299f, 0.299f, 0.299f, 0.0f), atn::Vector4(0.587f, 0.587f, 0.587f, 0.0f),
     atn::Vector4(0.114f, 0.114f, 0.114f, 0.0f), atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
    // sepia
    {atn::Vector4(0.393f, 0.349f, 0.272f, 0.0f), atn::Vector4(0.769f, 0.686f, 0.534f, 0.0f),
     atn::Vector4(0.189f, 0.168f, 0.131f, 0.0f), atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
    // negative
    {atn::Vector4(-1.0f, 0.0f, 0.0f, 0.0f), atn::Vector4(0.0f, -1.0f, 0.0f, 0.0f),
     atn::Vector4(0.0f, 0.0f, -1.0f, 0.0f), atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
    // darker
    {atn::Vector4(1.0f, 0.0f, 0.0f, 0.0f), atn::Vector4(0.0f, 1.0f, 0.0f, 0.0f),
     atn::Vector4(0.0f, 0.0f, 1.0f, 0.0f), atn::Vector4(-0.5f, -0.5f, -0.5f, 1.0f)},
    {atn::Vector4(1.0f, 0.0f, 0.0f, 0.0f), atn::Vector4(0.0f, 1.0f, 0.0f, 0.0f),
     atn::Vector4(0.0f, 0.0f, 1.0f, 0.0f), atn::Vector4(-0.2f, -0.2f, -0.2f, 1.0f)},
    {atn::Vector4(1.0f, 0.0f, 0.0f, 0.0f), atn::Vector4(0.0f, 1.0f, 0.0f, 0.0f),
     atn::Vector4(0.0f, 0.0f, 1.0f, 0.0f), atn::Vector4(0.2f, 0.2f, 0.2f, 1.0f)},
    // brighter
    {atn::Vector4(1.0f, 0.0f, 0.0f, 0.0f), atn::Vector4(0.0f, 1.0f, 0.0f, 0.0f),
     atn::Vector4(0.0f, 0.0f, 1.0f, 0.0f), atn::Vector4(0.5f, 0.5f, 0.5f, 1.0f)},
    // less contrast
    {atn::Vector4(0.5f, 0.0f, 0.0f, 0.0f), atn::Vector4(0.0f, 0.5f, 0.0f, 0.0f),
     atn::Vector4(0.0f, 0.0f, 0.5f, 0.0f), atn::Vector4(0.25f, 0.25f, 0.25f, 0.0f)},
    {atn::Vector4(0.8f, 0.0f, 0.0f, 0.0f), atn::Vector4(0.0f, 0.8f, 0.0f, 0.0f),
     atn::Vector4(0.0f, 0.0f, 0.8f, 0.0f), atn::Vector4(0.1f, 0.1f, 0.1f, 0.0f)},
    {atn::Vector4(1.2f, 0.0f, 0.0f, 0.0f), atn::Vector4(0.0f, 1.2f, 0.0f, 0.0f),
     atn::Vector4(0.0f, 0.0f, 1.2f, 0.0f), atn::Vector4(-0.1f, -0.1f, -0.1f, 0.0f)},
    // more contrast
    {atn::Vector4(2.0f, 0.0f, 0.0f, 0.0f), atn::Vector4(0.0f, 2.0f, 0.0f, 0.0f),
     atn::Vector4(0.0f, 0.0f, 2.0f, 0.0f), atn::Vector4(-0.5f, -0.5f, -0.5f, 0.0f)},
};

void ActionColorMatrix::fn_80561B54(MapPartsArea::Area* area, void* param) {
    area->mScene.GetColorMatrix() = *(const atn::RenderConfig::ColorMatrix*)param;
}

int ActionColorMatrix::vfunc0(Action* action) {
    Sequence* sequence = action->fn_805381CC();
    if (sequence == 0) {
        return 0;
    }
    float rate = action->GetFadeRate(sequence->mUnk198, action->fn_802239F8(), action->fn_80223A00());
    atn::RenderConfig::ColorMatrix param;
    param.mEnabled = 1;
    atn::RenderConfig::ColorMatrix last;
    last.mEnabled = 1;
    Manager* manager = Manager::s_Instance;
    for (int i = 0; i < 4; i++) {
        last.mRow[i] = manager->mColorMatrix.mRow[i];
    }
    int type = action->GetParamInt(0);
    if (type == 0) {
        for (int i = 0; i < 4; i++) {
            float x = action->GetParamFloat(i * 3 + 1);
            float y = action->GetParamFloat(i * 3 + 2);
            float z = action->GetParamFloat(i * 3 + 3);
            param.mRow[i] = atn::Vector4(x, y, z, 1.0f);
        }
    } else if (type == 1) {
        Manager::s_Instance->fn_80484088(last, rate);
        return 0;
    } else {
        for (int i = 0; i < 4; i++) {
            param.mRow[i] = sColorMatrices[type - 1][i];
        }
    }
    for (int i = 0; i < 4; i++) {
        param.mRow[i].x = param.mRow[i].x * rate + last.mRow[i].x * (1.0f - rate);
        param.mRow[i].y = param.mRow[i].y * rate + last.mRow[i].y * (1.0f - rate);
        param.mRow[i].z = param.mRow[i].z * rate + last.mRow[i].z * (1.0f - rate);
        param.mRow[i].w = param.mRow[i].w * rate + last.mRow[i].w * (1.0f - rate);
    }
    atn::RenderManager::instance_->fn_800C16B4()->GetColorMatrix() = param;
    MapManager::instance_->fn_80491528(boost::bind(&ActionColorMatrix::fn_80561B54, this, _1, _2), &param);
    return 0;
}

int ActionColorMatrix::vfunc1(Action* action, int mode) {
    if (mode == MODE_START) {
        atn::RenderConfig::ColorMatrix param = *Manager::s_Instance->fn_80483F70();
        param.mEnabled = 1;
        Manager* manager = Manager::s_Instance;
        manager->mColorMatrix = param;
    }
    return 0;
}

int ActionColorGradation::vfunc1(Action* action, int mode) {
    if (mode == MODE_START) {
        int enable = action->GetParamInt(0);
        int index = action->GetParamInt(1);
        float param2 = action->GetParamFloat(2);
        float param3 = action->GetParamFloat(3);
        float param4 = action->GetParamFloat(4);
        float param5 = action->GetParamFloat(5);
        float param6 = action->GetParamFloat(6);
        int param7 = action->GetParamInt(7);
        float param8 = action->GetParamFloat(8);
        if (enable != 0) {
            Manager::s_Instance->fn_8048EE78(index, param7, param2, param3, param4, param5, param6, param8);
        } else {
            Manager::s_Instance->fn_8048F184(index);
        }
    }
    return 0;
}

int ActionLocatorHide::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START: {
        Sequence* sequence = action->fn_805381CC();
        MapTask* map = Manager::s_Instance->fn_80480438();
        for (int i = 0; i < 12; i++) {
            StringData* name = sequence->mSounds.Find(action->GetParamInt(i));
            if (name != 0) {
                MapPartsLocatorSet::Building* locator = map->fn_804A0614(name->GetName());
                if (locator != 0) {
                    locator->mUnk88_31 = 1;
                }
            }
        }
        break;
    }
    case MODE_END:
    case MODE_STOP: {
        Sequence* sequence = action->fn_805381CC();
        MapTask* map = Manager::s_Instance->fn_80480438();
        for (int i = 0; i < 12; i++) {
            StringData* name = sequence->mSounds.Find(action->GetParamInt(i));
            if (name != 0) {
                MapPartsLocatorSet::Building* locator = map->fn_804A0614(name->GetName());
                if (locator != 0) {
                    locator->mUnk88_31 = 0;
                }
            }
        }
        break;
    }
    }
    return 0;
}

void ActionMapReflect::fn_805628BC(MapPartsArea::Area* area, const void* action) {
    area->mScene.mReflect = ((const Action*)action)->GetParamInt(0);
}

int ActionMapReflect::vfunc1(Action* action, int mode) {
    if (mode == MODE_START) {
        atn::Scene* scene = atn::RenderManager::instance_->fn_800C16B4();
        scene->mReflect = action->GetParamInt(0);
        MapManager::instance_->fn_80491528(boost::bind(&ActionMapReflect::fn_805628BC, this, _1, _2), action);
    }
    return 0;
}

int ActionGameSetting::vfunc0(Action* action) {
    return 0;
}

int ActionGameSetting::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START: {
        float value = action->GetParamFloat(0);
        if (atn::RenderConfig::instance_ != 0) {
            atn::RenderConfig::instance_->mFrameStep = value;
        }
        break;
    }
    case MODE_END:
    case MODE_STOP:
        if (atn::RenderConfig::instance_ != 0) {
            atn::RenderConfig::instance_->mFrameStep = 1.0f;
        }
        break;
    }
    return 0;
}

int ActionDialogSpeaker::vfunc1(Action* action, int mode) {
    if (mode == MODE_START) {
        Section* section = action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        Dialog* dialog = sequence->mDialog;
        if (dialog != 0) {
            int id = action->GetParamInt(0);
            int param1 = action->GetParamInt(1);
            int animated = action->GetParamInt(2);
            int param3 = action->GetParamInt(3);
            Actor* actor = sequence->mActors.Find(id);
            if (actor != 0) {
                int param4 = action->GetParamInt(4);
                if (animated != 0) {
                    fn_80228AF8(dialog, section->mUnk10, actor, param1, param3, action->fn_8000D3A4(), param4);
                } else {
                    fn_80228AF4(dialog, section->mUnk10, actor, param1, param3, action->fn_8000D3A4(), param4);
                }
            }
        }
    }
    return 0;
}

int ActionDialogText::vfunc1(Action* action, int mode) {
    if (mode == MODE_START) {
        Section* section = action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        Dialog* dialog = sequence->mDialog;
        if (dialog != 0) {
            int id = action->GetParamInt(0);
            int param1 = action->GetParamInt(1);
            int param2 = action->GetParamInt(2);
            int param3 = action->GetParamInt(3);
            int param4 = action->GetParamInt(4);
            int param5 = action->GetParamInt(5);
            float scale = 1.2f * action->GetParamFloat(6);
            GameMessage* message = sequence->mMessages.Find(id);
            if (message != 0) {
                wchar_t text[256];
                wcscpy(text, message->mText);
                // The two characters of an escaped line break become two line breaks.
                int length = wcslen(text);
                for (int i = 0; i < length - 1; i++) {
                    if (text[i] == L'\\' && text[i + 1] == L'n') {
                        text[i] = text[i + 1] = L'\n';
                    }
                }
                wchar_t* next;
                int number = 0;
                wchar_t* line = fn_800DC3C8(text, L"\n", &next);
                while (line != 0) {
                    fn_80228CA0(dialog, section->mUnk10, line, param1, param2, param3, param4, param5,
                                action->fn_8000D3A4(), scale, number);
                    param5 = 0;
                    wchar_t copy[256];
                    wcscpy(copy, line);
                    line = fn_800DC3C8(0, L"\n", &next);
                    number++;
                }
                if (Manager::s_Instance->mUnk2390 != 0) {
                    fn_800DBC1C(lbl_8087F008);
                }
            }
        }
    }
    return 0;
}

int ActionCutAdjust::vfunc1(Action* action, int mode) {
    if (mode == MODE_START) {
        action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        int start = action->mStartFrame;
        int length = action->mEndFrame - start;
        if (length == 0) {
            int id = fn_8053B02C(sequence->fn_80541214());
            sequence->fn_80541524(sequence->GetCutIndex(sequence->FindCut(id)), 0);
            return 1;
        }
        sequence->mUnk198 = (float)(start + length);
    }
    return 0;
}

}  // namespace Event
