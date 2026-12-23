#pragma once
#ifndef MINIMAPTASK_H
#define MINIMAPTASK_H

#include "atn/D2A_Task.h"
#include "atn/IRender.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Model.h"
#include "atn/Texture.h"
#include "atn/Task.h"

// The constructor (0x8004B290) and the destructor (0x8004B338) are in another file; the class name is unknown.
struct MiniMapTaskUnk640 {
    MiniMapTaskUnk640();
    ~MiniMapTaskUnk640();

    unsigned char mUnk00[0x1F4];
};

// sizeof 0x1610 (operator new in 0x804A7EA4); layout from the constructor 0x804A7F18 and the destructor.
class MiniMapTask : public atn::Task, public atn::IRender {
public:
    virtual ~MiniMapTask();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual int VFunc01();                               // 0x804AC3E8, calls the same method of mModel
    virtual void Render(atn::RenderManager* pParam);     // 0x804ABA2C
    virtual void VFunc04(atn::RenderManager* pParam);    // 0x804AB060
    virtual void VFunc05();                              // 0x804AC3F8, calls the same method of mModel

    // Inlined in 0x8036A8C0; the name is descriptive.
    void ToggleUnk160C() { mUnk160C = !mUnk160C; }
    int mUnk4C;                      // +0x4C, set to 1
    atn::LH_Binary mUnk50;           // +0x50
    atn::Texture mUnk58;         // +0x58
    atn::Texture mUnk88;         // +0x88
    atn::Texture mUnkB8;         // +0xB8
    atn::Texture mUnkE8;         // +0xE8
    atn::Texture mUnk118;        // +0x118
    atn::Texture mUnk148;        // +0x148
    atn::Texture mUnk178;        // +0x178
    atn::Texture mUnk1A8;        // +0x1A8
    atn::Texture mUnk1D8;        // +0x1D8
    atn::Model mModel;               // +0x208
    atn::D2A_Task* mLayout;          // +0x5D8
    float mUnk5DC[25];               // +0x5DC
    MiniMapTaskUnk640 mUnk640;       // +0x640
    unsigned char mUnk834[0xD88];    // +0x834
    atn::MindowsScopePtr mFolder;    // +0x15BC
    float mUnk15C0;                  // +0x15C0, set to 3000.0f
    atn::Texture mUnk15C4;       // +0x15C4
    unsigned char mUnk15F4[0x18];    // +0x15F4
    int mUnk160C;                    // +0x160C, changed with a button (0x8036A8C0)
};

#endif  // MINIMAPTASK_H
