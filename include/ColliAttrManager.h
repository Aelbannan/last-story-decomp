#pragma once
#ifndef COLLIATTRMANAGER_H
#define COLLIATTRMANAGER_H

#include "atn/EfpFile.h"
#include "atn/SimpleArray.h"
#include "atn/Task.h"
#include "atn/static_string.h"
#include "gmk/PlayEffectPart.h"

// sizeof 0x68 (allocation in 0x801839FC). Primary vtable 0x8077CC50, instance pointer 0x8087F0A0.
class ColliAttrManager : public atn::Task {
public:
    // sizeof 0x70, constructor 0x80183F88, destructor 0x80183AAC.
    struct ColliAttrData {
        ColliAttrData();
        ~ColliAttrData();

        int mId;                                 // +0x00, compared with the attribute id (0x801840D8)
        gmk::PlayEffectPartA mEffects[1];        // +0x04, constructed as an array of one
        atn::static_string<32, char> mUnk10[3];  // +0x10, copied from the attribute table (0x80183FFC)
    };

    explicit ColliAttrManager(atn::Task* parent);
    virtual ~ColliAttrManager();  // 0x80183B2C
    virtual bool Query();         // 0x80183C54
    virtual void LoopExecute();   // 0x80183C58
    virtual void Draw();          // 0x80183CFC, empty

    static ColliAttrManager* SetTask(atn::Task* parent);  // 0x801839FC, creates and returns instance_
    void CreateColliAttrListFromMapID(int arg0, int arg1, int arg2);  // 0x80183D00

    static ColliAttrManager* instance_;  // 0x8087F0A0

private:
    int mUnk48;                              // +0x48, 1 at construction; 0 makes 0x80184548 return early
    int mLoading;                            // +0x4C, set while any effect below is still loading
    atn::SimpleArray<ColliAttrData> mAttrs;  // +0x50
    int mUnk58;                              // +0x58, -1 at construction
    atn::EfpFile mEfp;                       // +0x5C
};

#endif  // COLLIATTRMANAGER_H
