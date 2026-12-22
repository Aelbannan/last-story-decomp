#include "Event/ActionMisc.h"

#include "Event/Manager.h"
#include "Event/Sequence.h"
#include "GameBgm.h"
#include "GameMessageWindow.h"
#include "atn/AudioDevice.h"
#include "atn/ModelBase.h"
#include "std/ios_base/Init.h"

class EnvSeManager;
class GameTask;

// Members used here of classes whose layout is not known yet.
struct GameSettingState {
    unsigned char mUnk000[0x324];         // +0x000
    Event::ColorMatrixParam mColorMatrix;  // +0x324
    unsigned char mUnk374[0x30];          // +0x374
    float mUnk3A4;                        // +0x3A4
};

struct SoundSystem {
    unsigned char mUnk0000[0x34C8];  // +0x0000
    int mUnk34C8;                    // +0x34C8
    int mUnk34CC;                    // +0x34CC
    int mUnk34D0;                    // +0x34D0: category of the next sound
};

struct GameSystem {
    unsigned char mUnk000[0x174];  // +0x000
    int mUnk174;                   // +0x174
    unsigned char mUnk178[0x1C];   // +0x178
    int mUnk194;                   // +0x194
};

struct FieldMessage {
    unsigned char mUnk0000[0x2640];  // +0x0000
    int mUnk2640;                    // +0x2640
};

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

struct GamePad;
struct MapScene;
struct TextLog;
struct Collision;

extern "C" {
extern GameSystem* gPlayEffectDrawGlobal__3gmk;
extern Collision* lbl_8087EE98;
extern GamePad* lbl_8087EF70;
extern GameSettingState* lbl_8087EFA8;
extern SoundSystem* lbl_8087EFE8;
extern EnvSoundSetting* lbl_8087F0A0;
extern EnvSeManager* lbl_8087F418;
extern GameTask* lbl_8087F430;
extern GameBgm* lbl_8087F448;
extern TextLog* lbl_8087F008;
extern FieldMessage* lbl_8087F490;
extern atn::Vector2 lbl_807C8AB0[3];

float PSVECMag(const atn::Vector3* vec);

// Sound. The functions that take an atn::SoundHandle are its methods; the comments give their real names.
void Reset__Q23gmk13PlayEffectSubFii(atn::SoundHandle* sound, int frame, int);     // Stop(int, int)
void fn_800CB440(atn::SoundHandle* sound, const atn::SoundHandle& other);          // assignment
int fn_800CB4A4(atn::SoundCore* const* sound);                                     // name not known
void fn_800CB518(atn::SoundHandle* sound, int frame);                              // FadeIn(int)
void fn_800CB688(atn::SoundHandle* sound, float pitch, int frame);                 // SetPitch(float, int)
void fn_8004B1EC(atn::Bgm* bgm, int frame);
atn::SoundHandle fn_800C31F4(const char* name, float volume, int, int);
void fn_803601E4(EnvSeManager* manager, int, float);
void fn_803606CC(EnvSeManager* manager, int, int, int frame);
void fn_80360780(EnvSeManager* manager, int, int, int frame);
void fn_8037D4C0(GameBgm* bgm, int number, float volume, int frame, int, int);

// Game
int fn_8004ECC0(Collision* collision, atn::Vector3* hit, const atn::Vector3* from, const atn::Vector3* to, int, int, int);
int fn_8001260C(const Event::Actor* actor);
int fn_800A555C(GamePad* pad, int player, int button);
int fn_800A58D0(GamePad* pad, int player);
unsigned int fn_800DC6B4(const char* name);  // atn::crc32(const char*)
void fn_801FECE0(Event::AnimationPlayer* player, unsigned int name, float value);
int fn_80370A78(GameTask* task, int index);
void fn_80370AE4(GameTask* task, int index, int value);
void fn_80370B78(GameTask* task, int, float, int, int);
int fn_803CE160(int, int, int);

// Messages
wchar_t* wcscpy(wchar_t* dst, const wchar_t* src);
unsigned int wcslen(const wchar_t* str);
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
void fn_803E3BE8(FieldMessage* message, Event::MessageTable::Entry* text, int length, float);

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
void fn_8048E9A4(Event::Manager* manager, atn::VideoTHP* player, int);
void fn_8048E9E0(Event::Manager* manager);
void fn_8048EC7C(Event::Manager* manager);
void fn_8048EE78(Event::Manager* manager, int index, int, float, float, float, float, float, float);
void fn_8048F184(Event::Manager* manager, int index);

// Event::Sequence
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

int ActionAnimationPlay::vfunc0(Action* action) {
    action->fn_805381A4();
    Sequence* sequence = action->fn_805381CC();
    int id = action->GetParamInt(0);
    AnimationData* data = sequence->mAnimations.Find(id);
    if (data->GetType() == 1) {
        AnimationObject* object = data->GetObject();
        if (lbl_8087EF70 != 0) {
            int classic = fn_800A58D0(lbl_8087EF70, 0);
            const char* name = "contorolClassic";
            AnimationPlayer* player = &object->mPlayer;
            float value = classic != 0 ? 1.0f : 0.0f;
            fn_801FECE0(player, fn_800DC6B4(name), value);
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
            AnimationObject* object = data->GetObject();
            if (object->IsStopped()) {
                object->mFlags &= ~4;
            }
            if (rate >= 0.0f) {
                object->mPlayer.mUnkA8 = 0.0f;
            } else {
                object->mPlayer.mUnkA8 = object->mPlayer.mUnk48;
            }
            object->mPlayer.mUnkAC = rate;
            object->mPlayer.mUnkA4Loop = loop;
        }
        break;
    }
    case MODE_END:
    case MODE_STOP: {
        action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        AnimationData* data = sequence->mAnimations.Find(action->GetParamInt(0));
        if (data->GetType() == 1) {
            AnimationObject* object = data->GetObject();
            if (!object->IsStopped()) {
                object->mFlags |= 4;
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
        if (lbl_8087F430 == 0) {
            return 2;
        }
        int index = action->fn_805381CC()->mUnk1AC;
        if (index == -1) {
            return 2;
        }
        int value = fn_80370A78(lbl_8087F430, index);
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
        fn_80370AE4(lbl_8087F430, index, value);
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
        if (place == 0 && param5 == 0 && sequence->mUnk50 == 3 && lbl_8087F490 != 0 && lbl_8087F490->mUnk2640 != 0) {
            fn_803E3BE8(lbl_8087F490, text, action->GetLength(), 0.0f);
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
                    Reset__Q23gmk13PlayEffectSubFii(sound, 0, 0);
                    lbl_8087EFE8->mUnk34D0 = 3;
                    lbl_8087EFE8->mUnk34C8 = 0;
                    fn_800CB440(sound, fn_800C31F4(name->GetName().c_str(), volume, 0, -1));
                    lbl_8087EFE8->mUnk34C8 = 1;
                    lbl_8087EFE8->mUnk34D0 = 0;
                    if (action->mFadeIn > 0) {
                        fn_800CB518(sound, action->mFadeIn);
                    }
                    fn_800CB688(sound, pitch, 0);
                }
            }
        } else if (type == 1) {
            atn::SoundHandle* sound = sequence->GetEnvSound(action->GetParamInt(1));
            if (sound != 0) {
                Reset__Q23gmk13PlayEffectSubFii(sound, action->mFadeOut, 0);
            }
        } else if (type == 2) {
            int id = action->GetParamInt(1);
            if (lbl_8087F418 != 0) {
                fn_80360780(lbl_8087F418, id, 4, action->mFadeIn + action->mFadeOut);
            }
        } else if (type == 3) {
            int id = action->GetParamInt(1);
            if (lbl_8087F418 != 0) {
                fn_803606CC(lbl_8087F418, id, 4, action->mFadeIn + action->mFadeOut);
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

int ActionMusicPlay::vfunc1(Action* action, int mode) {
    if (mode == MODE_UNK5 || mode == MODE_START) {
        action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        int number = action->GetParamInt(0);
        float volume = action->GetParamFloat(1);
        int frame = action->mFadeIn + action->mFadeOut;
        if (lbl_8087F448 != 0) {
            if (Manager::s_Instance->mSkip != 0) {
                if (sequence->mUnk190 == 0x5E6) {
                    frame = frame / 2;
                } else {
                    frame = frame * 2 / 3;
                }
            }
            fn_8037D4C0(lbl_8087F448, number, volume, frame, 1, 0);
        }
    }
    return 0;
}

int ActionAudioEffect::vfunc1(Action* action, int mode) {
    if (mode == MODE_START) {
        action->fn_805381A4();
        action->fn_805381CC();
        int number = action->GetParamInt(0);
        if (lbl_8087F418 != 0) {
            fn_803601E4(lbl_8087F418, number, 1.0f);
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
            if (lbl_8087F448 != 0 && lbl_8087F448->GetNumber() > 0) {
                atn::Bgm* bgm = lbl_8087F448->mUnk74[0];
                if (bgm != 0 && bgm->mUnk08 != 0 && fn_800CB4A4(&bgm->mUnk08) == 0 &&
                    fn_803CE160(0, 0, 0) == 0) {
                    stopBgm = 0;
                }
            }
            if (sequence->mUnk190 == 0x151F) {
                stopBgm = 0;
            }
            fn_804881B8(Manager::s_Instance, sequence, "", 1.0f, 10, stopBgm, 1, 1, 1, 1, 0x400000);
            if (sequence->mUnk190 == 0x5E6 && lbl_8087F448 != 0) {
                if (lbl_8087F448->mUnk74[0] != 0) {
                    fn_8004B1EC(lbl_8087F448->mUnk74[0], 0);
                }
                if (lbl_8087F448->mUnk74[1] != 0) {
                    fn_8004B1EC(lbl_8087F448->mUnk74[1], 0);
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
        if (gPlayEffectDrawGlobal__3gmk->mUnk194 != 0 && sequence->mUnk190 == 0x19D) {
            fn_80370B78(lbl_8087F430, -1, 0.0f, 0, 0);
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
        if (fn_800A555C(lbl_8087EF70, 0, 6)) {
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
        if (lbl_8087EFA8 != 0) {
            lbl_8087EFA8->mUnk3A4 = value;
        }
        break;
    }
    case MODE_END:
    case MODE_STOP:
        if (lbl_8087EFA8 != 0) {
            lbl_8087EFA8->mUnk3A4 = 1.0f;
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
