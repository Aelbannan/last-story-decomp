#pragma once
#ifndef SHOPBUYSELL_H
#define SHOPBUYSELL_H

#include "ShopBase.h"

namespace atn {
class D2A_Task;
}  // namespace atn

// sizeof 0x25C98. Creator 0x80584FE8, constructor 0x80585084, destructor 0x8058530C, vtable 0x80796864.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class ShopBuySell : public ShopBase {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk25B90;
    struct Unk25B94;
    struct Unk25BE4;
    struct Unk25BE8;
    struct Unk25C38;
    struct Unk25C3C;

    ShopBuySell(atn::Task* parent, int arg1, int arg2);
    virtual ~ShopBuySell();           // slot 0, 0x8058530C
    virtual bool Query();             // slot 1, 0x8058537C
    virtual void LoopExecute();       // slot 2, 0x805855CC
    virtual void Draw();              // slot 3, 0x80585694
    virtual void VFunc05(int state);  // slot 5, 0x80585994
    virtual void VFunc06(int state);  // slot 6, 0x80585C70
    virtual int GetShopType();        // slot 13, 0x80586DAC

    atn::D2A_Task* mUnk25B68;       // +0x25B68, /data/d2anime/shop_sell_top_base.d2a, /data/d2anime/shop_material_top_base.d2a
    atn::D2A_Task* mUnk25B6C;       // +0x25B6C, /data/d2anime/shop_material_status_base.d2a
    atn::D2A_Task* mUnk25B70[7];    // +0x25B70, indexed at 0x80586774; length up to the next known member
    atn::Task* mUnk25B8C;           // +0x25B8C, 0x805854C8
    Unk25B90* mUnk25B90;            // +0x25B90, 0x80585738
    Unk25B94* mUnk25B94;            // +0x25B94, 0x80585768
    unsigned char mUnk25B98[0x48];  // +0x25B98, unknown
    atn::Task* mUnk25BE0;           // +0x25BE0, 0x80585500
    Unk25BE4* mUnk25BE4;            // +0x25BE4, 0x80585748
    Unk25BE8* mUnk25BE8;            // +0x25BE8, 0x80585778
    unsigned char mUnk25BEC[0x48];  // +0x25BEC, unknown
    atn::Task* mUnk25C34;           // +0x25C34, 0x80585538
    Unk25C38* mUnk25C38;            // +0x25C38, 0x80585758
    Unk25C3C* mUnk25C3C;            // +0x25C3C, 0x80585788
    unsigned char mUnk25C40[0x48];  // +0x25C40, unknown
    int mUnk25C88;                  // +0x25C88, 0x805850BC
    int mUnk25C8C;                  // +0x25C8C, 0x805850C0
    int mUnk25C90;                  // +0x25C90, 0x805850C4
    int mUnk25C94;                  // +0x25C94, 0x805850C8
};

#endif  // SHOPBUYSELL_H
