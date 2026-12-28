#pragma once
#ifndef GMK_FIREWORKS_H
#define GMK_FIREWORKS_H

#include "GimmickCommon.h"
#include "atn/CoverageMap.h"
#include "atn/EfpFile.h"
#include "atn/static_string.h"
#include "atn/static_vector.h"

namespace gmk {

// sizeof 0x330 (allocation in 0x8041CD54). Vtable 0x8078DE58.
class Fireworks : public GimmickCommon {
public:
    // Light of an effect, a line EFPLIGHT of the file. sizeof 0x0C. The name is descriptive.
    struct EfpLight {
        EfpLight() : mUnk00(0), mUnk04(30), mUnk08(2500.0f) {}

        int mUnk00;    // +0x00, 0
        int mUnk04;    // +0x04, 30
        float mUnk08;  // +0x08, 2500
    };

    Fireworks(atn::Task* parent, int id, int no);  // 0x8041CDD8
    virtual ~Fireworks();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot8();
    virtual int ScriptTrigger(ScriptParam* param);

    static Fireworks* SetTask(atn::Task* parent, int id, int no);  // 0x8041CD54

private:
    atn::EfpFile mEfp[6];                     // +0xF4
    atn::static_string<32, char> mSe[6];      // +0x13C
    float mUnk1FC;                            // +0x1FC
    float mUnk200;                            // +0x200
    float mUnk204;                            // +0x204
    float mUnk208;                            // +0x208
    float mUnk20C;                            // +0x20C
    float mUnk210;                            // +0x210
    int mUnk214;                              // +0x214, 60
    int mUnk218;                              // +0x218
    int mUnk21C;                              // +0x21C, -1
    int mUnk220;                              // +0x220
    int mUnk224;                              // +0x224, 300
    int mUnk228;                              // +0x228
    int mUnk22C;                              // +0x22C
    EfpLight mEfpLight[6];                    // +0x230
    atn::static_vector<EfpLight, 8> mUnk278;  // +0x278
    atn::CoverageMap mLight;                  // +0x2DC
    unsigned char mUnk32C[4];                 // +0x32C, unknown
};

}  // namespace gmk

#endif  // GMK_FIREWORKS_H
