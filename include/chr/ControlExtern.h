#pragma once
#ifndef CHR_CONTROL_EXTERN_H
#define CHR_CONTROL_EXTERN_H

#include "atn/Model.h"
#include "atn/SoundHandle.h"
#include "atn/Vector3.h"

class CharaStatus;
class CharaTask;
class GameBgm;
class GimmickCommon;
class Np131LivingArmor;

namespace MP {
class Manager2;
}

// Singletons used by the chr controls that have no header yet. Their class names are unknown;
// only the members used here are listed.

// Behind the pointer at 0x8087EFA8, sizeof 0x424 (0x800B95C4).
class Singleton8087EFA8 {
public:
    int mUnk000[0x90];  // +0x000, not recovered
    int mUnk240;        // +0x240
    int mUnk244[0x58];  // +0x244, not recovered
    float mUnk3A4;      // +0x3A4, frame step
    int mUnk3A8[0x1F];  // +0x3A8, not recovered
};

// Behind the pointer at 0x8087F490, sizeof 0x28B0 (0x803CE910).
class Singleton8087F490 {
public:
    int mUnk0000[0x1CE];  // +0x0000, not recovered
    int mUnk0738;         // +0x0738
    int mUnk073C[0x85D];  // +0x073C, not recovered
};

// Behind the pointer at 0x8087F0A8, sizeof 0x1144.
class Singleton8087F0A8 {
public:
    int mUnk000[0xC];     // +0x000, not recovered
    int mUnk030;          // +0x030, frames per second
    int mUnk034[0x116];   // +0x034, not recovered
    int mUnk48C[0x32E];   // +0x48C, state read by 0x801231D0; not recovered
};

// Behind the pointer at 0x8087F048, sizeof 0x3E3B0 (0x800F13BC); starts effects.
class Singleton8087F048;

extern Singleton8087EFA8* lbl_8087EFA8;
extern Singleton8087F048* lbl_8087F048;
extern Singleton8087F490* lbl_8087F490;

extern "C" Singleton8087F0A8* gPlayEffectDrawGlobal__3gmk;  // current symbol of 0x8087F0A8

// Functions that are not decompiled yet, called through their current symbols.
extern "C" {
// atn::Model::SetMotion(int set, int motionNo, float frame, int loop, int force, float blendSpeed, int flag)
void fn_80097C08(atn::Model* model, int set, int motionNo, float frame, int loop, int force, float blendSpeed,
                 int flag);
// atn::Model::GetMotionEndFrame(int set) const
float fn_80097D7C(const atn::Model* model, int set);
// atn::SoundHandle::Stop(int, int)
void Reset__Q23gmk13PlayEffectSubFii(atn::SoundHandle* handle, int fadeFrames, int a);
int fn_80092814(const atn::ModelBase* model, const char* name, int a);  // index of a node
atn::SoundHandle fn_800C344C(const char* name, const atn::Vector3* position, int a, int b, float volume);
void fn_801065E4(Singleton8087F048* effects, CharaTask* chara);
void fn_80107798(Singleton8087F048* effects, const atn::ModelBase* model, int a);
void fn_80107A68(Singleton8087F048* effects, const atn::ModelBase* model);
void fn_80107FD8(Singleton8087F048* effects, const atn::ModelBase* a, const atn::ModelBase* b);
void fn_80108080(Singleton8087F048* effects, const atn::ModelBase* model);
void fn_8013310C(CharaStatus* status, unsigned int condition, int time);
void fn_8013322C(CharaStatus* status, unsigned int condition);
void fn_8013CB68(CharaTask* chara, float a, const atn::Vector3& direction, float moveSpeed, int b);
int fn_801231D0(const int* state, int button);
void fn_801446F0(CharaTask* chara);
void fn_801539E0(CharaTask* chara);
void fn_80154344(CharaTask* chara, int a);
void fn_8015495C(CharaTask* chara, int a, int b, int c, int d);
void fn_80155DAC(CharaTask* chara, int a);
void fn_8016DA4C(CharaTask* chara);
void fn_8016E4C4(CharaTask* chara, int a);
void fn_80176DFC(CharaTask* chara, int a, int b, int c);
int fn_80179D44(const CharaTask* chara);
void fn_8017AC3C(CharaTask* chara, CharaTask* target);
void fn_8037D49C(GameBgm* bgm, int frames, float volume);
void fn_804DA694(MP::Manager2* manager);
void fn_8054770C(Np131LivingArmor* armor, GimmickCommon* gimmick);
}

#endif  // CHR_CONTROL_EXTERN_H
