#pragma once
#ifndef SHOPBUYSELL_H
#define SHOPBUYSELL_H

#include "ShopBase.h"

namespace atn {
class D2A_Task;
class D2A_TaskInstance;
}  // namespace atn

// sizeof 0x25C98. Creator 0x80584FE8, constructor 0x80585084, destructor 0x8058530C, vtable 0x80796864.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
// The names of the members are descriptive, except those with the word of a layout, csv file or debug label behind them.
class ShopBuySell : public ShopBase {
public:
    typedef atn::D2A_TaskInstance Layout;

    enum { MEMBER_MAX = 7, PARAM_MAX = 3 };

    static ShopBuySell* fn_80584FE8(atn::Task* parent, int shopType, int arg2, int arg3);  // 0x80584FE8, creates lbl_8087F9C8

    ShopBuySell(atn::Task* parent, int shopType, int arg2, int arg3);
    virtual ~ShopBuySell();           // slot 0, 0x8058530C
    virtual bool Query();             // slot 1, 0x8058537C
    virtual void LoopExecute();       // slot 2, 0x805855CC
    virtual void Draw();              // slot 3, 0x80585694
    virtual void VFunc05(int state);  // slot 5, 0x80585994
    virtual void VFunc06(int state);  // slot 6, 0x80585C70
    virtual int GetShopType();        // slot 13, 0x80586DAC

private:
    void fn_80585D0C();                                  // 0x80585D0C: state 4, top menu
    void fn_80585E84();                                  // 0x80585E84: state 7, buy list
    void fn_80585FD8();                                  // 0x80585FD8: state 8, buy count
    void fn_805860F4();                                  // 0x805860F4: draws states 2 and 3
    void fn_80586220();                                  // 0x80586220: draws the buy list
    void fn_80586624(int itemId);                        // 0x80586624: draws party status comparison
    void fn_805866F8(int itemId, int playerType, int row);  // 0x805866F8: draws one member's status comparison

    atn::D2A_Task* mTopBase;                       // +0x25B68, /data/d2anime/shop_sell_top_base.d2a, /data/d2anime/shop_material_top_base.d2a
    atn::D2A_Task* mStatusBase;                    // +0x25B6C, /data/d2anime/shop_material_status_base.d2a
    atn::D2A_Task* mStatusList[MEMBER_MAX];        // +0x25B70, /data/d2anime/shop_material_status_list.d2a
    Layout* mStatusUp[MEMBER_MAX][PARAM_MAX];      // +0x25B8C, data/d2anime/shop_status_up_loop.d2a
    Layout* mStatusDown[MEMBER_MAX][PARAM_MAX];    // +0x25BE0, data/d2anime/shop_status_down_loop.d2a
    Layout* mStatusEven[MEMBER_MAX][PARAM_MAX];    // +0x25C34, data/d2anime/shop_status_even_loop.d2a
    int mIsLoaded;                                 // +0x25C88, 0x805850BC: 1 when everything is loaded
    int mMenuCursor;                               // +0x25C8C, 0x805850C0, cursor in top menu
    int mListCursor;                               // +0x25C90, 0x805850C4, cursor in buy list
    int mListTop;                                  // +0x25C94, 0x805850C8, first visible line in buy list
};

extern ShopBuySell* lbl_8087F9C8;  // the instance, the original name is unknown

#endif  // SHOPBUYSELL_H
