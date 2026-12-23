#pragma once
#ifndef SHOPIDENTIFY_H
#define SHOPIDENTIFY_H

#include "ShopBase.h"
#include "std/vector.h"

namespace atn {
class D2A_Task;
}  // namespace atn

// sizeof 0x25C38. Creator 0x80588688, constructor 0x80588714, destructor 0x80588868, vtable 0x80796994.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class ShopIdentify : public ShopBase {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk25B74;
    struct Unk25C28;

    ShopIdentify(atn::Task* parent, int arg1, int arg2);
    virtual ~ShopIdentify();          // slot 0, 0x80588868
    virtual bool Query();             // slot 1, 0x80588908
    virtual void LoopExecute();       // slot 2, 0x80588B1C
    virtual void Draw();              // slot 3, 0x80588BE4
    virtual void VFunc05(int state);  // slot 5, 0x80588E28
    virtual void VFunc06(int state);  // slot 6, 0x8058910C
    virtual void VFunc07(int state);  // slot 7, 0x80589274
    virtual int GetShopType();        // slot 13, 0x8058A3A8
    virtual void VFunc14();           // slot 14, 0x8058A394

    atn::D2A_Task* mUnk25B68;         // +0x25B68, /data/d2anime/shop_identify_top_base.d2a
    atn::D2A_Task* mUnk25B6C;         // +0x25B6C, /data/d2anime/shop_identify_content.d2a
    atn::D2A_Task* mUnk25B70;         // +0x25B70, /data/d2anime/shop_material_list_base.d2a
    Unk25B74* mUnk25B74[10];          // +0x25B74, indexed at 0x80588D98; length up to the next known member
    atn::D2A_Task* mUnk25B9C;         // +0x25B9C, /data/d2anime/shop_identify.d2a
    unsigned char mUnk25BA0[0x78];    // +0x25BA0, unknown
    int mUnk25C18;                    // +0x25C18, 0x80588764
    int mUnk25C1C;                    // +0x25C1C, 0x80588770
    int mUnk25C20;                    // +0x25C20, 0x80588778
    int mUnk25C24;                    // +0x25C24, 0x8058877C
    std::vector<Unk25C28> mUnk25C28;  // +0x25C28, destroyed at 0x805888CC, element type unknown (stride 0x10)
    unsigned char mUnk25C34[0x4];     // +0x25C34, unknown
};

#endif  // SHOPIDENTIFY_H
