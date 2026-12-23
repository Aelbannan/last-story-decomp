#pragma once
#ifndef ATN_EFFECTMANAGER_H
#define ATN_EFFECTMANAGER_H

#include "atn/Color.h"
#include "atn/IRender.h"
#include "atn/Task.h"
#include "atn/Vector3.h"

// Sets the key and group of the effects that the next Play calls create. The key can be any address: it is
// only stored here and compared by EffectManager::GroupCheck and GroupClear.
namespace atn {
namespace eff {
void nbEffGroup(const void* key, int group);  // 0x80232B7C
}
}  // namespace atn

namespace atn {

class EffFile;
class EfpFile;
class ModelBase;
class ModelInstance;

struct EffectManagerMember4C {
    char mPad[0x64];
};

// Is told about every effect that starts or ends (0x8023A680, 0x80239DAC). The class name is in the type information at
// 0x80795848, the other names are descriptive.
class EffectManagerCallback {
public:
    // sizeof 0x64.
    struct Param {
        Param() {}

        int mType;            // +0x00, 0: PlayEx, 1: effects are ended
        const EffFile* mEff;  // +0x04
        int mUnk08;           // +0x08, arguments of PlayEx up to +0x44
        int mUnk0C;           // +0x0C
        const void* mUnk10;   // +0x10
        Vector3 mPosition;    // +0x14
        Vector3 mRotation;    // +0x20
        float mScale;         // +0x2C
        Color mColor;         // +0x30
        unsigned int mUnk40;  // +0x40
        unsigned int mUnk44;  // +0x44
        unsigned int mUnk48;  // +0x48, result of PlayEx
        const void* mKey;     // +0x4C
        int mGroup;           // +0x50, -2: any
        int mUnk54;           // +0x54, EffectManager::mUnkEC
        unsigned int mUnk58;  // +0x58, result of 0x802346B4
        int mUnk5C;           // +0x5C
        int mUnk60;           // +0x60, EffectManager::mUnkB8
    };

    virtual void VFunc00(const Param& param) = 0;  // slot 0, name unknown
};

// sizeof 0xF8 (0x802397D4), constructor 0x80239828.
class EffectManager : public atn::Task, public IRender {
public:
    struct UnkE0;  // sizeof 0x64, copied member by member at 0x802399A8

    virtual ~EffectManager();
    virtual int GetObjectType();
    virtual void LoopExecute();
    virtual void Draw();
    virtual void EmptySlot4();

    // The key and group number identify the caller; they are set by 0x80232B7C before Play*. Group -2 means any.
    int GroupCheck(const void* key, int group);                        // 0x80239D58
    void GroupClear(const void* key, int group, unsigned int arg2);    // 0x80239DAC
    void GroupSetFlag(const void* key, int group, unsigned int flag);  // 0x8023A02C
    void fn_8023A184(const void* key, int group, const Color* color);   // 0x8023A184, sets the color
    void fn_8023A108(const void* key, int group, int count);            // 0x8023A108
    void fn_8023A254(const void* key, int group, float speed);          // 0x8023A254
    void fn_8023A614(int group);                                        // 0x8023A614
    void PlayEx(const EffFile* eff, int arg1, int arg2, const void* arg3, const Vector3* position,
                const Vector3* rotation, float scale, const Color* color, unsigned int arg8, unsigned int arg9,
                int arg10);  // 0x8023A680
    void PlayEfp(const EfpFile& efp, const ModelBase* model, const ModelInstance* instance, const Vector3& position,
                 const Vector3& rotation, float scale, const Color& color, int arg7, int arg8, int arg9);

    // Written out at every call in the game: the white color is built after the other arguments, which an
    // inline function explains. The name of that function is unknown.
    void PlayEfp(const EfpFile& efp, const Vector3& position, const Vector3& rotation, float scale) {
        PlayEfp(efp, 0, 0, position, rotation, scale, Color(1.0f, 1.0f, 1.0f, 1.0f), -1, -1, 1);
    }
    // Inlined at 0x80259D2C, where the manager is loaded before the color.
    void PlayEfp(const EfpFile& efp, const Vector3& position, const Vector3& rotation, float scale, const Color& color) {
        PlayEfp(efp, 0, 0, position, rotation, scale, color, -1, -1, 1);
    }
    // 0x80276AE4
    void PlayEfp(const EfpFile& efp, const ModelBase* model, const Vector3& position, const Vector3& rotation,
                 float scale, int arg7 = -1, int arg8 = -1, int arg9 = 1) {
        PlayEfp(efp, model, 0, position, rotation, scale, Color(1.0f, 1.0f, 1.0f, 1.0f), arg7, arg8, arg9);
    }
    // Inlined at 0x803FFF40, where the manager is loaded before the color.
    void PlayEfp(const EfpFile& efp, const ModelInstance* instance, const Vector3& position, const Vector3& rotation,
                 float scale, const Color& color) {
        PlayEfp(efp, 0, instance, position, rotation, scale, color, -1, -1, 1);
    }
    // The order in which callers build the zero vectors shows this extra level.
    void PlayEfp(const EfpFile& efp, const ModelBase* model, float scale) {
        PlayEfp(efp, model, Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f), scale);
    }

    // The order of the arguments at 0x802F68C8 shows an inline function here too.
    void PlayEx(const EffFile* eff, const Vector3* position, const Vector3* rotation, float scale) {
        PlayEx(eff, -1, 0, 0, position, rotation, scale, 0, 0, -1, 1);
    }

    // Weak at 0x8026607C, where the last argument is given; name unknown.
    void fn_8026607C(const EfpFile& efp, const ModelBase* model, int arg9) {
        PlayEfp(efp, model, Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f), 1.0f, -1, -1, arg9);
    }

    void fn_800F84D0(int a) { mUnkB8 = a; }  // 0x800F84D0, weak, name unknown

    void ClearUnkEC(int flags) { mUnkEC &= ~flags; }  // inlined at 0x80250DCC, the name is descriptive
    // 0x8026607C; the last argument of the call above is given by the caller.
    void PlayEfp(const EfpFile& efp, const ModelBase* model, int arg3) {
        PlayEfp(efp, model, 0, Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f), 1.0f,
                Color(1.0f, 1.0f, 1.0f, 1.0f), -1, -1, arg3);
    }

    static EffectManager* GetInstance() { return instance_; }                // 0x800F7FA0
    void fn_8031564C(int a) { mUnkC4 = a; }  // 0x8031564C, weak function, name unknown
    void fn_80373084(int a) { mUnkE8 = a; }  // 0x80373084, weak function, name unknown
    void fn_800F7FA8(const void* key, int group) { eff::nbEffGroup(key, group); }  // 0x800F7FA8
    // Weak functions in the game, the names are descriptive.
    void SetUnkD0(int a) { mUnkD0 = a; }  // 0x800F7F98
    void SetUnkB8(int a) { mUnkB8 = a; }  // 0x800F84D0

    static EffectManager* instance_;  // 0x8087F3C0

    EffectManagerMember4C mField4C;
    unsigned int mFlagsB0;
    int mUnkB4;               // +0xB4
    int mUnkB8;               // +0xB8, set around some GroupClear and PlayEfp calls
    int mUnkBC;               // +0xBC
    unsigned int mFieldC0;
    int mUnkC4;               // +0xC4
    int mUnkC8;               // +0xC8
    EffectManagerCallback* mUnkCC;  // +0xCC, GameTask::mReplayBuffer (0x8036CBBC)
    int mUnkD0;               // +0xD0, set around one PlayEx call (0x8010743C)
    unsigned int mUnkD4;      // +0xD4, capacity passed to the constructor
    unsigned int mUnkD8;      // +0xD8, elements used in the array at +0xE0
    unsigned int mUnkDC;      // +0xDC, elements allocated in it
    UnkE0* mUnkE0;            // +0xE0, owned array
    int mUnkE4;               // +0xE4, 1
    int mUnkE8;               // +0xE8
    int mUnkEC;               // +0xEC
    int mUnkF0;               // +0xF0
    int mUnkF4;               // +0xF4
};

}  // namespace atn

// Returns EffectManager::instance_. The name is unknown.
extern "C" atn::EffectManager* fn_800F7FA0();
#endif  // ATN_EFFECTMANAGER_H
