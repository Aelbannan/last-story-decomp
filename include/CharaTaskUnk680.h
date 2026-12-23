#pragma once
#ifndef CHARATASKUNK680_H
#define CHARATASKUNK680_H

#include "CharaTask.h"
#include "Inventory.h"
#include "atn/Model.h"
#include "atn/SimpleVector.h"

// One piece of armor with its model, sizeof 0x43C (0x80150100). Its real name is not known.
struct CharaTask::Unk680 {
    Unk680(int kind, int number, int slot, CharaTask* owner, const Inventory::Unk8450::Unk00C* colors, int arg6, int hidden,
           int arg8, int arg9);  // 0x805634D4
    ~Unk680();                   // 0x805638C0

    void fn_80563A20(const char* name);  // 0x80563A20: reads the model
    void fn_80563A64(atn::SimpleVector<unsigned int>& files, atn::SimpleVector<atn::CompositeIntensityTintMulti::Result*>& textures) const;  // 0x80563A64
    int fn_80564060();                   // 0x80564060: is it still loading
    void fn_805659B8();                  // 0x805659B8
    void fn_80565B9C();                  // 0x80565B9C
    void fn_80565F38();                  // 0x80565F38: draws the model
    void fn_80566014();                  // 0x80566014
    void fn_8056639C(int a);             // 0x8056639C
    void fn_805663FC();                  // 0x805663FC
    void fn_8056640C();                  // 0x8056640C

    int GetNumber() const { return mNumber; }  // inlined in 0x8038B148, the name is descriptive
    int GetKind() const { return GetNumber() % 1000 / 10; }  // inlined in 0x8038B148, the name is descriptive

    int mKind;                    // +0x000, EquipParam::mCategory, index in CharaTask::mUnk680
    int mNumber;                  // +0x004, EquipParam::mNumber, or -1
    unsigned char mUnk008[0x1C];  // +0x008, unknown
    atn::Model mModel;            // +0x024
    unsigned char mUnk3F4[0x20];  // +0x3F4, unknown
    const EquipParam* mParam;     // +0x414, added to the status by 0x8012B988
    unsigned char mUnk418[0x24];  // +0x418, unknown
};

#endif  // CHARATASKUNK680_H
