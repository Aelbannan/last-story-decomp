#pragma once
#ifndef SHOPCOLOR_H
#define SHOPCOLOR_H

#include "ShopBase.h"
#include "std/vector.h"

namespace atn {
class D2A_Task;
class D2A_TaskInstance;
}  // namespace atn

// sizeof 0x25BC8. Creator 0x80586DB4, constructor 0x80586E40, destructor 0x80586FD0, vtable 0x807968E8.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
// The names of the members are descriptive, except those with the word of a layout,
// csv file or debug label behind them.
class ShopColor : public ShopBase {
public:
    // More values of mState, names descriptive from UpdateColorList and mColorInfo.
    enum { STATE_COLOR_LIST = 7, STATE_COLOR_INFO = 8 };

    typedef atn::D2A_TaskInstance Layout;

    enum { ROW_MAX = 10, NEED_MAX = 3 };

    // One dye entry from the shop CSV. sizeof 0x24. The type name is descriptive.
    struct DyeEntry {
        int mItemId;              // +0x00, color item id
        int mNeedItem[NEED_MAX];  // +0x04, required material item ids
        int mNeedNum[NEED_MAX];   // +0x10, required material counts
        int mIsOwned;             // +0x1C, 1 if the player already owns mItemId
        int mUnk20;               // +0x20, 1 if mIsOwned or any required material is owned; never read
    };

    // 0x80586DB4, name descriptive, creates gShopColor
    static ShopColor* CreateInstance(atn::Task* parent, int shopNo, int town);

    ShopColor(atn::Task* parent, int shopNo, int town);
    virtual ~ShopColor();                                     // slot 0, 0x80586FD0
    virtual bool Query();                                     // slot 1, 0x80587070
    virtual void Execute();                                   // slot 2, 0x80587250
    virtual void Draw();                                      // slot 3, 0x805873BC
    virtual void ChangeState(int state);                      // slot 5, 0x80587B74
    virtual void AcceptQuestion(int state);                   // slot 6, 0x80587C5C
    virtual void ParseFile(const char* text, unsigned int size);  // slot 12, 0x80587628
    virtual int GetShopType();                                // slot 13, 0x80588680

private:
    void UpdateTopMenu();                // 0x80587D14, name descriptive: state 4, top menu choice
    void UpdateColorList();              // 0x80587E40, name descriptive: state 7, color list choice
    // 0x80588008, name descriptive: checks requirements and crafts color, returns error message or 0
    int MakeColor(DyeEntry* entry);
    void DrawColorList();                // 0x805880F4, name descriptive: draws the color list
    void DrawMaterials(DyeEntry* entry);  // 0x805883DC, name descriptive: draws required materials and help

public:
    atn::D2A_Task* mColorInfo;        // +0x25B68, /data/d2anime/camp_info.d2a
    atn::D2A_Task* mTopBase;          // +0x25B6C, /data/d2anime/shop_color_top_base.d2a
    atn::D2A_Task* mColorContent;     // +0x25B70, /data/d2anime/shop_color_content.d2a
    atn::D2A_Task* mColorListBase;    // +0x25B74, /data/d2anime/shop_material_list_base.d2a
    Layout* mColorList[ROW_MAX];      // +0x25B78, /data/d2anime/shop_color_list.d2a
    Layout* mNeedList[NEED_MAX];      // +0x25BA0, /data/d2anime/shop_color_list.d2a
    int mIsLoaded;                    // +0x25BAC, 0x80586E90, 1 when everything is loaded
    int mMenuCursor;                  // +0x25BB0, 0x80586E9C, cursor in top menu
    int mListCursor;                  // +0x25BB4, 0x80586EA4, cursor in color list
    int mListTop;                     // +0x25BB8, 0x80586EA8, scroll offset in color list
    std::vector<DyeEntry> mEntries;   // +0x25BBC, destroyed at 0x80587034: the list
};

extern ShopColor* gShopColor;    // the instance, the name is descriptive

#endif  // SHOPCOLOR_H
