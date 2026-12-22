#pragma once
#ifndef ATN_EFFECTMANAGER_H
#define ATN_EFFECTMANAGER_H

#include "atn/Color.h"
#include "atn/IRender.h"
#include "atn/Task.h"
#include "atn/Vector3.h"

namespace atn {

class EffFile;
class EfpFile;
class ModelBase;
class ModelInstance;

struct EffectManagerMember4C {
    char mPad[0x64];
};

class EffectManager : public atn::Task, public IRender {
public:
    virtual ~EffectManager();
    virtual int GetObjectType();
    virtual void LoopExecute();
    virtual void Draw();
    virtual void EmptySlot4();

    // The key and group number identify the caller; they are set by 0x80232B7C before Play*. Group -2 means any.
    int GroupCheck(const void* key, int group);                        // 0x80239D58
    void GroupClear(const void* key, int group, unsigned int arg2);    // 0x80239DAC
    void GroupSetFlag(const void* key, int group, unsigned int flag);  // 0x8023A02C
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
    void PlayEfp(const EfpFile& efp, const ModelBase* model, const Vector3& position, const Vector3& rotation,
                 float scale) {
        PlayEfp(efp, model, 0, position, rotation, scale, Color(1.0f, 1.0f, 1.0f, 1.0f), -1, -1, 1);
    }
    // The order in which callers build the zero vectors shows this extra level.
    void PlayEfp(const EfpFile& efp, const ModelBase* model, float scale) {
        PlayEfp(efp, model, Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f), scale);
    }

    static EffectManager* instance_;  // 0x8087F3C0

    EffectManagerMember4C mField4C;
    unsigned int mFlagsB0;
    int mUnkB4;               // +0xB4
    int mUnkB8;               // +0xB8, set around some GroupClear and PlayEfp calls
    int mUnkBC;               // +0xBC
    unsigned int mFieldC0;
};

}  // namespace atn

// Sets the key and group of the effects that the next Play calls create. Its name is unknown.
extern "C" void fn_80232B7C(const atn::Task* key, int group);

#endif  // ATN_EFFECTMANAGER_H
