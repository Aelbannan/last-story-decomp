#pragma once
#ifndef LASTCOCOONEGG_H
#define LASTCOCOONEGG_H

#include "EnemyTask.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Model.h"
#include "atn/Vector3.h"

namespace gs {
struct NpcSetPoint;
}

// Egg form of the last cocoon. sizeof 0x2A50 (operator new in 0x805A5378), constructor 0x80452F14, primary vtable
// 0x8078F630. Numbers behind the offsets are the values set by the constructor.
class LastCocoonEgg : public EnemyTask {
public:
    LastCocoonEgg(atn::Task* parent, const gs::NpcSetPoint* point);

    virtual ~LastCocoonEgg();                             // slot 0, 0x80453570
    virtual bool Query();                                 // slot 1, 0x8045374C
    virtual void LoopExecute();                           // slot 2, 0x804541A0
    virtual void Draw();                                  // slot 3, 0x8045456C
    virtual void Damaged(AttackInfo& info, int a);        // slot 13, 0x804549E8
    virtual void DamagedSub(AttackInfo& info);            // slot 14, 0x804549F8
    virtual atn::Vector3 GetTargetPosition(int a) const;  // slot 23, 0x80454D08

private:
    // Constructor 0x804533A8, sizeof 0x5C.
    struct Unk19AC {
        Unk19AC() : mUnk00(0) {}

        int mUnk00;                  // +0x00
        unsigned char mUnk04[0x58];  // +0x04
    };

    // Constructor 0x804533E4, sizeof 0xD0; only used for drawing (0x8045456C).
    struct Unk2560 {
        Unk2560();

        unsigned char mUnk00[0xD0];
    };

    atn::LH_Binary mParamFile;      // +0x14B0: a file of database/chara/special/
    int mUnk14B8;                   // +0x14B8: 0, state of the current action
    int mUnk14BC;                   // +0x14BC: 0, counter of the current action
    int mUnk14C0;                   // +0x14C0: 0
    int mUnk14C4;                   // +0x14C4: 0
    int mUnk14C8;                   // +0x14C8: 0
    int mUnk14CC;                   // +0x14CC: 1
    float mUnk14D0;                 // +0x14D0: 1
    float mUnk14D4;                 // +0x14D4: 0.05
    float mUnk14D8;                 // +0x14D8: 0
    float mUnk14DC;                 // +0x14DC: 1
    int mUnk14E0;                   // +0x14E0: 0
    int mUnk14E4;                   // +0x14E4: 0
    int mUnk14E8;                   // +0x14E8
    atn::Model mModel;              // +0x14EC: em314_00_bs00.model
    atn::Matrix3x4 mUnk18BC;        // +0x18BC
    atn::Vector3 mUnk18EC;          // +0x18EC: 0
    atn::Vector3 mUnk18F8;          // +0x18F8: 0
    int mUnk1904;                   // +0x1904: 0
    int mUnk1908;                   // +0x1908: 0
    int mUnk190C;                   // +0x190C: 0
    int mUnk1910;                   // +0x1910: 0
    atn::Vector3 mUnk1914;          // +0x1914: 0
    int mUnk1920;                   // +0x1920: 0
    int mUnk1924;                   // +0x1924: 30
    atn::EfpFile mUnk1928;          // +0x1928: ef_bs039a.efp
    atn::EfpFile mUnk1934;          // +0x1934: ef_bs039d.efp
    atn::EfpFile mUnk1940;          // +0x1940: ef_bs039e.efp
    int mUnk194C;                   // +0x194C: 2
    atn::EfpFile mUnk1950;          // +0x1950: ef_bs040a.efp
    atn::EfpFile mUnk195C;          // +0x195C: ef_bs040c.efp
    atn::Vector3 mUnk1968;          // +0x1968
    atn::Vector3 mUnk1974;          // +0x1974
    int mUnk1980;                   // +0x1980: 0
    int mUnk1984;                   // +0x1984: 0
    atn::EfpFile mUnk1988;          // +0x1988: ef_bs034c.efp
    atn::EffFile mUnk1994;          // +0x1994: ef_bs034b_01.eff
    int mUnk19A0[3];                // +0x19A0: a vector with the constructor 0x804533D0, the element type is unknown
    Unk19AC mUnk19AC[32];           // +0x19AC
    atn::EfpFile mUnk252C;          // +0x252C: ef_bs045a.efp
    atn::EfpFile mUnk2538;          // +0x2538: ef_bs045e.efp
    int mUnk2544;                   // +0x2544
    int mUnk2548;                   // +0x2548: 0, this and the next three are one object (0x804533B4)
    int mUnk254C;                   // +0x254C: 0
    float mUnk2550;                 // +0x2550: 0
    float mUnk2554;                 // +0x2554: 0
    int mUnk2558;                   // +0x2558: 0
    float mUnk255C;                 // +0x255C: 0.1
    Unk2560 mUnk2560[2];            // +0x2560
    Unk2560 mUnk2700[4];            // +0x2700
    atn::MindowsScopePtr mMindows;  // +0x2A40
    int mUnk2A44;                   // +0x2A44: 0
    float mUnk2A48;                 // +0x2A48: 40
    int mUnk2A4C;                   // +0x2A4C: 1
};

#endif  // LASTCOCOONEGG_H
