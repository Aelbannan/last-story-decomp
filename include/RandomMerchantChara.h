#pragma once
#ifndef RANDOMMERCHANTCHARA_H
#define RANDOMMERCHANTCHARA_H

#include "CharaTask.h"

// Character of gmk::RandomMerchant, which is its parent task (0x80431458). sizeof 0x1428
// (operator new(0x1428) at 0x80431524), no members of its own. The constructor passes type 1 and
// character 0. Vtable 0x8078ECA8 (55 slots, none added), base list: CharaTask.
class RandomMerchantChara : public CharaTask {
public:
    explicit RandomMerchantChara(atn::Task* parent) : CharaTask(parent, 1, 0) {}
    virtual ~RandomMerchantChara() {}  // slot 0, 0x80432C90
    virtual bool Query();              // slot 1, 0x80432C68
    virtual void LoopExecute();        // slot 2, 0x80432C64
    virtual void Draw();               // slot 3, 0x80432C60
};

#endif  // RANDOMMERCHANTCHARA_H
