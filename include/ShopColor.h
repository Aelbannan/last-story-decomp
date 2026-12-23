#pragma once
#ifndef SHOPCOLOR_H
#define SHOPCOLOR_H

#include "ShopBase.h"
#include "std/vector.h"

namespace atn {
class D2A_Task;
}  // namespace atn

// sizeof 0x25BC8. Creator 0x80586DB4, constructor 0x80586E40, destructor 0x80586FD0, vtable 0x807968E8.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class ShopColor : public ShopBase {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk25B78;
    struct Unk25BBC;

    ShopColor(atn::Task* parent, int arg1, int arg2);
    virtual ~ShopColor();                      // slot 0, 0x80586FD0
    virtual bool Query();                      // slot 1, 0x80587070
    virtual void LoopExecute();                // slot 2, 0x80587250
    virtual void Draw();                       // slot 3, 0x805873BC
    virtual void VFunc05(int state);           // slot 5, 0x80587B74
    virtual void VFunc06(int state);           // slot 6, 0x80587C5C
    virtual void VFunc12(int arg1, int arg2);  // slot 12, 0x80587628
    virtual int GetShopType();                 // slot 13, 0x80588680

    atn::D2A_Task* mUnk25B68;         // +0x25B68, /data/d2anime/camp_info.d2a
    atn::D2A_Task* mUnk25B6C;         // +0x25B6C, /data/d2anime/shop_color_top_base.d2a
    atn::D2A_Task* mUnk25B70;         // +0x25B70, /data/d2anime/shop_color_content.d2a
    atn::D2A_Task* mUnk25B74;         // +0x25B74, /data/d2anime/shop_material_list_base.d2a
    Unk25B78* mUnk25B78[10];          // +0x25B78, indexed at 0x80587578; length up to the next known member
    atn::Task* mUnk25BA0;             // +0x25BA0, 0x805871E4
    unsigned char mUnk25BA4[0x8];     // +0x25BA4, unknown
    int mUnk25BAC;                    // +0x25BAC, 0x80586E90
    int mUnk25BB0;                    // +0x25BB0, 0x80586E9C
    int mUnk25BB4;                    // +0x25BB4, 0x80586EA4
    int mUnk25BB8;                    // +0x25BB8, 0x80586EA8
    std::vector<Unk25BBC> mUnk25BBC;  // +0x25BBC, destroyed at 0x80587034, element type unknown (stride 0x24)
};

#endif  // SHOPCOLOR_H
