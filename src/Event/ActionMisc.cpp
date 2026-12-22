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
#include "Event/Manager.h"
#include "Event/Sequence.h"
#include "atn/ColliBase.h"
#include "atn/AudioDevice.h"
#include "atn/Crc.h"
#include "atn/EffectManager.h"
#include "atn/ModelBase.h"
#include "atn/Pad.h"
#include "atn/RenderConfig.h"
#include "atn/SE.h"
#include "atn/SoundManager.h"
#include "std/ios_base/Init.h"

#include <cwchar>


// Members used here of classes whose layout is not known yet.
struct EnvSoundSetting {
    unsigned char mUnk00[0x48];  // +0x00
    int mUnk48;                  // +0x48
};

// Object of the map that ActionLocatorHide looks up by name.
struct MapLocator {
    unsigned char mUnk00[0x88];  // +0x00
    unsigned int mHidden : 1;    // +0x88
    unsigned int mUnk88 : 31;
};

namespace atn {

class SoundCore {
public:
    unsigned char mUnk00[0xA4];  // +0x00
    int mRefCount;               // +0xA4: number of handles
};

}  // namespace atn

struct Singleton8087F9F0 {
    unsigned char mUnk00[0xF4];  // +0x00
    int mUnkF4;                  // +0xF4: frames of the next fade
};

struct MapScene;
struct TextLog;

extern "C" {
extern EnvSoundSetting* lbl_8087F0A0;
extern TextLog* lbl_8087F008;
extern Singleton8087F9F0* lbl_8087F9F0;
extern atn::Vector2 lbl_807C8AB0[3];
extern const atn::Vector3 lbl_807C7030;  // zero vector

float PSVECMag(const atn::Vector3* vec);

// Sound. The functions that take an atn::SoundHandle are its methods; the comments give their real names.
int fn_800CB4A4(const atn::SoundHandle* sound);                                     // name not known
void fn_8004B1EC(atn::Bgm* bgm, int frame);
void fn_800CB654(atn::SoundHandle* sound, float, float, float);                    // name not known
unsigned int fn_80049B74(atn::AudioDevice* device, const char* name);  // one more than the number of a sound, or 0
void fn_805A2FD8(Singleton8087F9F0* object, int);
int fn_805A38F4(const char* name, int, int);
void fn_803601E4(EnvSeManager* manager, int, float);
void fn_803606CC(EnvSeManager* manager, int, int, int frame);
void fn_80360780(EnvSeManager* manager, int, int, int frame);
void fn_8037D4C0(GameBgm* bgm, int number, float volume, int frame, int, int);

// Game
int fn_8004ECC0(atn::ColliList* list, atn::Vector3* hit, const atn::Vector3* from, const atn::Vector3* to, int, int, int);
int fn_8001260C(const Event::Actor* actor);
int fn_800A58D0(atn::Pad* pad, int player);
void fn_80370B78(GameTask* task, int, float, int, int);
int fn_803CE160(int, int, int);
CharaTask* fn_800128FC(const Event::Actor* actor);
CharaTask* fn_8022960C(Event::DialogHead* head, const Event::Actor* actor);
atn::SoundHandle fn_803E9608(GameVoice* voice, const char* name, int, int, float volume);
atn::SoundHandle fn_803EA09C(GameVoice* voice, CharaTask* chara, const char* name, int, int, int, float volume);
int fn_803EB2A4(GameVoice* voice, const char* name);

// Messages
wchar_t* fn_800DC3C8(wchar_t* str, const wchar_t* separators, wchar_t** next);  // wcstok
void fn_800DBC1C(TextLog* log);
void fn_80228CA0(Event::DialogHead* head, int channel, const wchar_t* text, int, int, int, int, int, float length,
                 float scale, int line);
void fn_80228AF4(Event::DialogHead* head, int channel, const Event::Actor* actor, int, int, int length, int);
void fn_80228AF8(Event::DialogHead* head, int channel, const Event::Actor* actor, int, int, int length, int);
Event::MessageTable::Entry* fn_803B3B38(Event::MessageTable* table, int id);
int fn_803B4C24(const GameMessageChoice* choice);
void fn_803B5774(GameMessageWindow* window, Event::MessageTable::Entry* text, int);
void fn_803B57B0(GameMessageWindow* window, int);
void fn_803B57EC(GameMessageWindow* window);
void fn_803B5830(GameMessageWindow* window, Event::MessageTable::Entry* text, int);
void fn_803B58D8(GameMessageWindow* window, Event::MessageTable::Entry* text);
void fn_803E3BE8(GameUI* ui, Event::MessageTable::Entry* text, int length, float);

// Event::Manager
MapScene* fn_80480438(Event::Manager* manager);
MapLocator* fn_804A0614(MapScene* scene, const Event::String& name);
void fn_804817D4(Event::Manager* manager);
Event::ColorMatrixParam* fn_80483F70(Event::Manager* manager);
void fn_804846FC(Event::Manager* manager, const atn::Vector3& direction, int);
void fn_80484A78(Event::Manager* manager, int);
void fn_80484BF4(Event::Manager* manager);
void fn_80484D40(Event::Manager* manager, atn::Vector2 size, atn::Vector2 position, float rate);
void fn_80484D64(Event::Manager* manager, atn::Vector2 size, atn::Vector2 position);
void fn_80484E88(Event::Manager* manager);
void fn_80485028(Event::Manager* manager, int index, const atn::Vector3& position, float radius, int);
void fn_80485964(Event::Manager* manager, const atn::Vector3& position, const atn::Vector3& direction, float, float,
                 int);
void fn_80486BEC(Event::Manager* manager, int, float);
void fn_80486DAC(Event::Manager* manager, int);
void fn_80487064(Event::Manager* manager, int);
void fn_80488050(Event::Manager* manager, Event::Sequence* sequence, Event::Action* action);
void fn_804881B8(Event::Manager* manager, Event::Sequence* sequence, const char* name, float volume, int frame, int, int,
                 int, int, int, int);
void fn_80488A74(Event::Manager* manager, const char* name, int frame, float volume);
void fn_80488D80(Event::Manager* manager, int frame);
int fn_80489A2C(Event::Manager* manager);
void fn_80489A50(Event::Manager* manager, Event::Action* action, int);
void fn_8048E9A4(Event::Manager* manager, atn::VideoTHP* player, int);
void fn_8048E9E0(Event::Manager* manager);
void fn_8048EC7C(Event::Manager* manager);
void fn_8048EE78(Event::Manager* manager, int index, int, float, float, float, float, float, float);
void fn_8048F184(Event::Manager* manager, int index);

const atn::Matrix3x4* fn_80012AC4(const Event::Actor* actor, unsigned int nodeId);  // 0 is the actor itself

// Event::Sequence
// Slots that keep the group of an effect, so that a later action can stop it.
void fn_805430A4(Event::Sequence* sequence, unsigned int slot, int effectId, int group);
int fn_805430C0(Event::Sequence* sequence, unsigned int slot, int effectId);
int fn_8053B02C(Event::Cut* cut);
void fn_8053E8CC(Event::Sequence* sequence, int);
int fn_8054119C(Event::Sequence* sequence, Event::Cut* cut);
Event::Cut* fn_80541214(Event::Sequence* sequence);
void fn_80541370(Event::Sequence* sequence, int cut);
void fn_80541524(Event::Sequence* sequence, int index, int);
void fn_8054154C(Event::Sequence* sequence, int, Event::MessageTable::Entry* text, int, int, int, int flags, float start,
                 float length, float x, float y);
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
            fn_805430A4(sequence, slot, effectId, (int)action);
        }
        EffectData* effect = sequence->mEffects.Find(effectId);
        Actor* actor = sequence->mActors.Find(actorId);
        if (actor->GetState() == 6) {
            offset = fn_80541BDC(sequence, offset);
        }
        atn::Vector3 position = fn_80010374(actor) + offset;
        atn::Vector3 rotation = lbl_807C7030;
        rotation += angle;
        atn::ModelBase* model = fn_8001296C(actor);
        const atn::Matrix3x4* matrix = fn_80012AC4(actor, nodeId);
        atn::crc32("weapon");  // the game does not use the result
        atn::EffectManager::instance_->mUnkB8 = 4;
        if (effect->GetType() == 2) {
            const atn::EffFile* eff = effect->GetEff();
            fn_80232B7C(sequence, (int)action);
            if (matrix != 0) {
                atn::EffectManager::instance_->PlayEx(eff, -1, 5, matrix, &offset, &rotation, scale, 0, param7 != 0, -1,
                                                      1);
            } else {
                atn::EffectManager::instance_->PlayEx(eff, -1, 0, 0, &position, &rotation, scale, 0, 0, -1, 1);
            }
        } else {
            const atn::EfpFile* efp = effect->GetEfp();
            fn_80232B7C(sequence, (int)action);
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
            group = fn_805430C0(sequence, slot, action->GetParamInt(0));
            if (group == -1) {
                break;
            }
        }
        if ((action->GetLength() > 0 && useSlot == 0) || (useSlot != 0 && param13 == 1)) {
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
            int classic = fn_800A58D0(atn::Pad::instance_, 0);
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
            fn_80541370(sequence, action->GetParamInt(1));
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
                fn_80541370(sequence, cut);
                return 1;
            }
        }
        if (type == 1) {
            fn_804817D4(Manager::s_Instance);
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
        if (Manager::s_Instance->mUnk238C <= 0) {
            action->fn_805381A4();
            Sequence* sequence = action->fn_805381CC();
            MessageTable::Entry* text = fn_803B3B38(&sequence->mMessages, action->GetParamInt(0));
            fn_803B58D8(sequence->mMessageWindow, text);
        }
        break;
    case MODE_END:
    case MODE_STOP: {
        action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        fn_80541370(sequence, action->GetParamInt(4));
        fn_803B57EC(sequence->mMessageWindow);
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
    if (fn_803B4C24(window->GetChoice())) {
        int cuts[3];
        cuts[0] = action->GetParamInt(1);
        cuts[1] = action->GetParamInt(2);
        cuts[2] = action->GetParamInt(3);
        int answer = window->GetChoice()->mUnk7C;
        if (answer >= 0 && answer < 3) {
            fn_80541370(sequence, cuts[answer]);
        }
        fn_803B57EC(window);
    }
    return 0;
}

int ActionMessageWindow::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START:
        if (Manager::s_Instance->mUnk238C <= 0) {
            action->fn_805381A4();
            Sequence* sequence = action->fn_805381CC();
            MessageTable::Entry* text = fn_803B3B38(&sequence->mMessages, action->GetParamInt(0));
            GameMessageWindow* window = sequence->mMessageWindow;
            if (window->IsOpen()) {
                fn_803B5830(window, text, 0);
            } else {
                fn_803B5774(window, text, 0);
            }
        }
        break;
    case MODE_END:
    case MODE_STOP: {
        action->fn_805381A4();
        GameMessageWindow* window = action->fn_805381CC()->mMessageWindow;
        if (action->GetParamInt(1) == 0 && window->IsOpen()) {
            fn_803B57B0(window, 0);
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
    if (mode == MODE_START && Manager::s_Instance->mUnk238C <= 0) {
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
        MessageTable::Entry* text = fn_803B3B38(&sequence->mMessages, id);
        if (place == 0 && param5 == 0 && sequence->mUnk50 == 3 && GameUI::instance_ != 0 && GameUI::instance_->mUnk2640 != 0) {
            fn_803E3BE8(GameUI::instance_, text, action->GetLength(), 0.0f);
        } else {
            int flags = 1;
            if (param7 != 0) {
                flags |= 0x1000000;
            }
            float start = action->mStartFrame;
            float length = action->GetLength();
            fn_8054154C(sequence, param0, text, place, param5, param6, flags, start, length, x, y);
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

// std::string::compare(const char*): std::string has no such method in this project yet.
static inline int Compare(const String& string, unsigned int count, const char* other, unsigned int otherLength) {
    const char* data;
    int size;
    if ((string.mHeap.flags >> 31) == 0) {
        data = string.mInline.buffer;
        size = string.mInline.lengthByte & 0x7F;
    } else {
        data = string.mHeap.data;
        size = string.mHeap.length;
    }
    unsigned int length = std::min((unsigned int)size, count);
    int result = memcmp(data, other, std::min(length, otherLength));
    if (result == 0) {
        result = length < otherLength ? -1 : (length == otherLength ? 0 : 1);
    }
    return result;
}

static inline int Compare(const String& string, const char* other) {
    unsigned int otherLength = strlen(other);
    return Compare(string, string.length(), other, otherLength);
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
                if (Compare(name->GetName(), "SONG_PLAY") == 0) {
                    if (lbl_8087F9F0 != 0) {
                        lbl_8087F9F0->mUnkF4 = action->mFadeIn;
                        fn_805A2FD8(lbl_8087F9F0, 1);
                        lbl_8087F9F0->mUnkF4 = 0;
                    }
                    core = 0;
                } else if (Compare(name->GetName(), "SONG_STOP") == 0) {
                    if (lbl_8087F9F0 != 0) {
                        lbl_8087F9F0->mUnkF4 = action->mFadeOut;
                        fn_805A2FD8(lbl_8087F9F0, 0);
                        lbl_8087F9F0->mUnkF4 = 0;
                    }
                    core = 0;
                } else {
                    atn::AudioDevice* device = atn::AudioDevice::GetInstance();
                    unsigned int number = device != 0 ? fn_80049B74(device, name->GetName().c_str()) : 0;
                    if (number != 0 && (number == fn_80049B74(atn::AudioDevice::GetInstance(), "SE_EV0605_001") ||
                                        number == fn_80049B74(atn::AudioDevice::GetInstance(), "SE_EV2527_001"))) {
                        atn::SoundManager::instance_->mUnk34D0 = 5;
                    } else {
                        atn::SoundManager::instance_->mUnk34D0 = 3;
                    }
                    atn::SoundHandle sound;
                    if (fn_805A38F4(name->GetName().c_str(), 3, 0) != 0) {
                        if (hasPosition != 0) {
                            sound = atn::SE::Play(name->GetName().c_str(), position, volume, 0, -1);
                            fn_800CB654(&sound, param8, 0.0f, 0.0f);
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
            fn_8037D4C0(GameBgm::instance_, number, volume, frame, 1, 0);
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
                fn_80488050(Manager::s_Instance, sequence, action);
                int frame = action->mFadeIn > 0 ? action->mFadeIn : 60;
                if (Manager::s_Instance->mSkip == 0) {
                    fn_80488A74(Manager::s_Instance, name->GetName().c_str(), frame, volume);
                }
            }
        }
        break;
    case MODE_END:
        if (action->GetParamInt(0) != 0) {
            fn_80488D80(Manager::s_Instance, action->mFadeOut);
        }
        break;
    }
    return 0;
}

static inline bool HasSound(atn::AudioDevice* device, const char* name) {
    int number = fn_80049B74(device, name) - 1;
    return number != -1;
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
        if (device != 0 && !HasSound(device, name->GetName().c_str())) {
            break;
        }
        atn::Vector3 position = action->fn_805384D0(2);
        float volume = action->GetParamFloat(7);
        action->GetParamFloat(8);
        float pitch = action->GetParamFloat(9);
        int keep = action->GetParamInt(10);
        int lipSync = action->GetParamInt(11);
        if (fn_803EB2A4(GameVoice::instance_, name->GetName().c_str()) == 0) {
            fn_80489A2C(Manager::s_Instance);
        }
        if (Config::instance_->mUnk174 >= 3) {
            volume = 0.0f;
        }
        atn::SoundHandle sound;
        Actor* actor = sequence->mActors.Find(action->GetParamInt(2));
        CharaTask* chara = actor != 0 ? fn_800128FC(actor) : 0;
        if (sequence->mUnk98Bit23 == 1) {
            chara = fn_8022960C(sequence->mDialogHead, actor);
        }
        if (name != 0) {
            if (lipSync != 0 && chara != 0) {
                sound = fn_803EA09C(GameVoice::instance_, chara, name->GetName().c_str(), 0, 1, 0, volume);
            } else {
                sound = fn_803E9608(GameVoice::instance_, name->GetName().c_str(), 0, 1, volume);
            }
        }
        fn_80489A50(Manager::s_Instance, action, 0);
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
                if (bgm != 0 && bgm->mUnk08.GetCore() != 0 && fn_800CB4A4(&bgm->mUnk08) == 0 &&
                    fn_803CE160(0, 0, 0) == 0) {
                    stopBgm = 0;
                }
            }
            if (sequence->mUnk190 == 0x151F) {
                stopBgm = 0;
            }
            fn_804881B8(Manager::s_Instance, sequence, "", 1.0f, 10, stopBgm, 1, 1, 1, 1, 0x400000);
            if (sequence->mUnk190 == 0x5E6 && GameBgm::instance_ != 0) {
                if (GameBgm::instance_->mUnk74[0] != 0) {
                    fn_8004B1EC(GameBgm::instance_->mUnk74[0], 0);
                }
                if (GameBgm::instance_->mUnk74[1] != 0) {
                    fn_8004B1EC(GameBgm::instance_->mUnk74[1], 0);
                }
            }
        }
        fn_8048E9A4(Manager::s_Instance, player, 10);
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
        fn_8048EC7C(Manager::s_Instance);
        if (Config::instance_->mUnk194 != 0 && sequence->mUnk190 == 0x19D) {
            fn_80370B78(GameTask::instance_, -1, 0.0f, 0, 0);
            fn_8053E8CC(sequence, 11);
        } else {
            fn_8053E8CC(sequence, 13);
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
            fn_8048E9E0(Manager::s_Instance);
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
        fn_80486BEC(Manager::s_Instance, param0, param1);
    }
    return 0;
}

int ActionSunLight::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START: {
        action->fn_805381CC();
        atn::Vector3 direction = action->fn_80538B1C(2);
        fn_804846FC(Manager::s_Instance, direction, action->GetParamInt(5));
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
        fn_80484A78(Manager::s_Instance, action->GetParamInt(1));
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
    atn::Vector3 position = fn_80010374(actor);
    if (actor->GetState() == 6) {
        offset = fn_80541BDC(sequence, offset);
    }
    atn::ModelBase* model = fn_8001296C(actor);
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
    fn_80484D64(Manager::s_Instance, size, position);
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
        fn_80484BF4(Manager::s_Instance);
        Manager::s_Instance->mUnk1F0C = 1;
        fn_80484D40(Manager::s_Instance, size, position, rate);
        break;
    }
    case MODE_FADE_OUT:
        if (action->mFadeOut > 0) {
            float scale = action->GetParamFloat(5);
            atn::Vector2 position = fn_80560FEC(action);
            atn::Vector2 size(scale, scale);
            float rate = action->mFadeOut > 0 ? 1.0f / action->mFadeOut : 1.0f;
            Manager::s_Instance->mUnk1F0C = 0;
            fn_80484D40(Manager::s_Instance, size, position, rate);
        }
        break;
    case MODE_END:
        fn_80484E88(Manager::s_Instance);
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
        fn_80485028(Manager::s_Instance, index, position, radius, action->GetParamInt(7));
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
        fn_80485964(Manager::s_Instance, position, direction, param8, param9, action->GetParamInt(10));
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
        fn_80486DAC(Manager::s_Instance, action->GetParamInt(0));
    }
    return 0;
}

int ActionBrightness::vfunc1(Action* action, int mode) {
    if (mode == MODE_START) {
        fn_80487064(Manager::s_Instance, action->GetParamInt(0));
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
                    float distance = PSVECMag(&diff);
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
                    int ignored = 0;
                    if (camera->mActor != 0) {
                        ignored = fn_8001260C(camera->mActor);
                    }
                    atn::Vector3 hit;
                    int hitFront = fn_8004ECC0(lbl_8087EE98, &hit, &camera->mPosition, &camera->mTarget, 0, ignored, 0);
                    int hitBack = fn_8004ECC0(lbl_8087EE98, &hit, &camera->mTarget, &camera->mPosition, 0, ignored, 0);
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

int ActionColorMatrix::vfunc1(Action* action, int mode) {
    if (mode == MODE_START) {
        ColorMatrixParam param = *fn_80483F70(Manager::s_Instance);
        param.mUnk00 = 1;
        Manager::s_Instance->mColorMatrix = param;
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
            fn_8048EE78(Manager::s_Instance, index, param7, param2, param3, param4, param5, param6, param8);
        } else {
            fn_8048F184(Manager::s_Instance, index);
        }
    }
    return 0;
}

int ActionLocatorHide::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START: {
        Sequence* sequence = action->fn_805381CC();
        MapScene* scene = fn_80480438(Manager::s_Instance);
        for (int i = 0; i < 12; i++) {
            StringData* name = sequence->mSounds.Find(action->GetParamInt(i));
            if (name != 0) {
                MapLocator* locator = fn_804A0614(scene, name->GetName());
                if (locator != 0) {
                    locator->mHidden = 1;
                }
            }
        }
        break;
    }
    case MODE_END:
    case MODE_STOP: {
        Sequence* sequence = action->fn_805381CC();
        MapScene* scene = fn_80480438(Manager::s_Instance);
        for (int i = 0; i < 12; i++) {
            StringData* name = sequence->mSounds.Find(action->GetParamInt(i));
            if (name != 0) {
                MapLocator* locator = fn_804A0614(scene, name->GetName());
                if (locator != 0) {
                    locator->mHidden = 0;
                }
            }
        }
        break;
    }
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
        Channel* channel = action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        DialogHead* head = sequence->mDialogHead;
        if (head != 0) {
            int id = action->GetParamInt(0);
            int param1 = action->GetParamInt(1);
            int animated = action->GetParamInt(2);
            int param3 = action->GetParamInt(3);
            Actor* actor = sequence->mActors.Find(id);
            if (actor != 0) {
                int param4 = action->GetParamInt(4);
                if (animated != 0) {
                    fn_80228AF8(head, channel->mUnk10, actor, param1, param3, action->GetLength(), param4);
                } else {
                    fn_80228AF4(head, channel->mUnk10, actor, param1, param3, action->GetLength(), param4);
                }
            }
        }
    }
    return 0;
}

int ActionDialogText::vfunc1(Action* action, int mode) {
    if (mode == MODE_START) {
        Channel* channel = action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        DialogHead* head = sequence->mDialogHead;
        if (head != 0) {
            int id = action->GetParamInt(0);
            int param1 = action->GetParamInt(1);
            int param2 = action->GetParamInt(2);
            int param3 = action->GetParamInt(3);
            int param4 = action->GetParamInt(4);
            int param5 = action->GetParamInt(5);
            float scale = 1.2f * action->GetParamFloat(6);
            MessageTable::Entry* message = fn_803B3B38(&sequence->mMessages, id);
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
                    fn_80228CA0(head, channel->mUnk10, line, param1, param2, param3, param4, param5,
                                action->GetLength(), scale, number);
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
            int id = fn_8053B02C(fn_80541214(sequence));
            fn_80541524(sequence, fn_8054119C(sequence, sequence->FindCut(id)), 0);
            return 1;
        }
        sequence->mUnk198 = (float)(start + length);
    }
    return 0;
}

}  // namespace Event
