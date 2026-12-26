#pragma once
#ifndef RANDOMMERCHANTCHARA_H
#define RANDOMMERCHANTCHARA_H

#include "CharaTask.h"
#include "MemoryTag.h"
#include "std/basic_string.h"

extern "C" void fn_8011D424(CharaFaceControl* face, atn::Model* model);

// Character of gmk::RandomMerchant, which is its parent task (0x80431458). sizeof 0x1428
// (operator new(0x1428) at 0x80431524), no members of its own. The constructor passes type 1 and
// character 0. Vtable 0x8078ECA8 (55 slots, none added), base list: CharaTask.
class RandomMerchantChara : public CharaTask {
public:
    static RandomMerchantChara* SetTask(atn::Task* parent, const std::string& name) {
        if (parent != 0) {
            return new (MEMORY_TAG_1, "", "", 0) RandomMerchantChara(parent, name);
        }
        return 0;
    }

    RandomMerchantChara(atn::Task* parent, const std::string& name) : CharaTask(parent, 1, 0) {
        fn_80136544(name.c_str());
        fn_8011D424(&mFaceControl, &mModel);
        mUnk137C |= 1;
    }
    virtual ~RandomMerchantChara() {}                  // slot 0, 0x80432C90
    virtual bool Query() { return IsLoading() == 0; }  // slot 1, 0x80432C68
    virtual void LoopExecute() { Update(); }           // slot 2, 0x80432C64
    virtual void Draw() { DrawRegister(); }            // slot 3, 0x80432C60
};

#endif  // RANDOMMERCHANTCHARA_H
