#pragma once
#ifndef NEWCAMPPARTSOPTION_H
#define NEWCAMPPARTSOPTION_H

#include "NewCampPartsBase.h"
#include "atn/LH_Binary.h"
#include "atn/static_string.h"
#include "atn/static_vector.h"

namespace atn {
class D2A_Task;
class D3Anime;
class D3AnimeInstance;
}  // namespace atn

// Reference to a menu text. The names are descriptive.
struct MenuTextId {
    int mList;   // +0x00, 0 or 1, see fn_80116FC0
    int mIndex;  // +0x04, -1 for none
};

struct ItemText;

// sizeof 0x14C0. Creator 0x80521E20, constructor 0x80521E84, destructor 0x805227D0, vtable 0x80793610.
// The settings page of the camp menu.
class NewCampPartsOption : public NewCampPartsBase {
public:
    // The enumerators are descriptive.
    enum State {
        STATE_PAGE,         // choose a page
        STATE_COMMAND,      // page 0
        STATE_CONTROLLER,   // page 1
        STATE_CONTROLLER2,  // page 2
        STATE_CAMERA,       // page 3
        STATE_SCREEN,       // page 4
        STATE_SOUND,        // page 5
        STATE_BRIGHTNESS,   // opened from the last line of page 5
        STATE_DEFAULT       // asks whether all settings are set back
    };

    // Pages +0xF0.
    enum { PAGE_COMMAND, PAGE_CONTROLLER, PAGE_CONTROLLER2, PAGE_CAMERA, PAGE_SCREEN, PAGE_SOUND, PAGE_NUM };

    // Layouts of an item (0x805266C0).
    enum ItemType {
        ITEM_NONE,
        ITEM_SELECT0,
        ITEM_SELECT1,
        ITEM_SELECT3,
        ITEM_SELECT4,
        ITEM_SELECT5,
        ITEM_SELECT6,
        ITEM_SELECT7,
        ITEM_SELECT8,
        ITEM_SELECT9,
        ITEM_BAR,
        ITEM_BAR2
    };

    enum { PART_NUM = 7, PART_BACK = 2, PART_PAGE = 3, COMMAND_NUM = 2, LAYOUT_NUM = 2, BRIGHTNESS_MAX = 5 };

    // One setting, sizeof 0x20, constructor 0x80526694.
    struct Item {
        Item() : mType(0), mIndex(0), mValue(0), mNum(0), mIsEnabled(1), mIsShown(1), mAnime(0), mNames(0) {}

        // Inlined everywhere; the names are descriptive.
        bool IsBar() const {
            switch (mType) {
                case ITEM_BAR:
                case ITEM_BAR2:
                    return true;
            }
            return false;
        }
        int IsMoving() const;
        void SetNames(int value);
        void SetBar(int value);
        void StartMove(int direction);

        void Update(int isSelected, atn::D3Anime* page);  // 0x8052635C

        int mType;                     // +0x00, ItemType
        int mIndex;                    // +0x04, place in the page
        int mValue;                    // +0x08
        int mNum;                      // +0x0C, number of values
        int mIsEnabled;                // +0x10
        int mIsShown;                  // +0x14
        atn::D3AnimeInstance* mAnime;  // +0x18
        const MenuTextId* mNames;      // +0x1C, names of the values, 0 for a bar
    };

    // sizeof 0xC, constructor 0x80526660, destructor 0x805226A8.
    struct Page {
        Page() : mAnime(0), mNum(0) { mItems.reset(); }

        // Inlined everywhere; the names are descriptive.
        int IsLoading() const;
        void StartLoad(int arg);
        void Start(const ItemText* texts);
        void SetTaskPause(int pause);
        void SetVisible(int visible);

        void SetItem(int index, int type, atn::Task* parent);  // 0x805266C0

        atn::D3Anime* mAnime;     // +0x00
        int mNum;                 // +0x04, number of items
        boost::scoped_array<Item> mItems;  // +0x08
    };

    // Names of one command for the pictures of the controller, sizeof 0x110, constructor 0x80522714, destructor
    // 0x80522768.
    struct CommandName {
        atn::static_string<16, char> mName;                            // +0x00, variable of the layout
        atn::static_string<32, wchar_t> mTexts[LAYOUT_NUM][COMMAND_NUM];  // +0x10, by controller and setting
    };

    // The list of the names. A class of its own explains the second test for null in 0x805227D0; the names are
    // descriptive.
    class CommandNameList {
    public:
        unsigned int size() const { return mItems.size(); }
        CommandName& operator[](unsigned int index) { return mItems[index]; }
        void push_back(const CommandName& name) { mItems.push_back(name); }
        void clear() { mItems.clear(); }

    private:
        atn::static_vector<CommandName, 18> mItems;  // +0x00
    };

    static NewCampPartsOption* SetTask(NewCampTask* parent);  // 0x80521E20

    explicit NewCampPartsOption(NewCampTask* parent);
    virtual ~NewCampPartsOption();                     // slot 0, 0x805227D0
    virtual void LoopExecute();                        // slot 2, 0x805231F4
    virtual void Draw();                               // slot 3, 0x805233FC
    virtual void VFunc05(MapTask* map);                // slot 5, 0x80522880
    virtual void VFunc06();                            // slot 6, 0x80524824
    virtual void VFunc07();                            // slot 7, 0x80524D54
    virtual void VFunc08();                            // slot 8, 0x80524DA0
    virtual void VFunc09();                            // slot 9, 0x80524E84
    virtual void VFunc10();                            // slot 10, 0x80524E5C
    virtual void VFunc13(int pause);                   // slot 13, 0x80524C00
    virtual void VFunc14(atn::MindowsFolder* folder);  // slot 14, 0x80526138
    virtual void VFunc16();                            // slot 16, 0x8052624C
    virtual int VFunc17();                             // slot 17, 0x80522878

    void fn_8052293C();                         // 0x8052293C: reads the names of the commands
    void fn_80522DDC();                         // 0x80522DDC: exchanges the names of exchanged commands
    void SetCommandNames(int setting);          // inlined in 0x805233FC, the name is descriptive
    void fn_805251D0();                         // 0x805251D0: stores the settings in the SetConfig
    void fn_8052549C();                         // 0x8052549C: reads the settings from the SetConfig
    void SetState(int state, int isLast);       // 0x805256C8, isLast puts the cursor on the last item
    void fn_80525804();                         // 0x80525804: STATE_PAGE
    void fn_80525A0C(int num, int first);       // 0x80525A0C: moves through the items of a page and changes them
    void fn_80525F0C();                         // 0x80525F0C: STATE_COMMAND

private:
    // Inlined; the names are descriptive.
    void ResetCommands() {
        for (int i = 0; i < COMMAND_NUM; i++) {
            mUnk158[i] = 0;
            mUnk160[i] = 1.0f;
            mUnk168[i] = 0.0f;
        }
    }
    // The pages turn around the last four parts; the others are behind them.
    int GetPagePart(int page) const {
        int part = (page + PAGE_NUM - mUnkE8) % PAGE_NUM + PART_PAGE;
        if (part >= PART_NUM) {
            part = PART_BACK;
        }
        return part;
    }
    // Is the cursor on the items of a page.
    int IsItemState() const {
        return mUnkD8 != STATE_PAGE && mUnkD8 != STATE_COMMAND && mUnkD8 != STATE_DEFAULT;
    }
    int IsCurrentPage(int page) const { return IsItemState() && page == mUnkE8; }
    int IsCurrentItem(int page, int item) const { return IsCurrentPage(page) && item == mUnkE4; }

    float mUnkD4;                                 // +0xD4, moves the pages after a change, 0 at the end
    int mUnkD8;                                   // +0xD8, State
    int mUnkDC;                                   // +0xDC, the state before
    int mUnkE0;                                   // +0xE0, cursor of STATE_PAGE (0x80525718)
    int mUnkE4;                                   // +0xE4, current item
    int mUnkE8;                                   // +0xE8, current page
    unsigned char mUnkEC[0x4];                    // +0xEC, unknown
    Page mUnkF0[PAGE_NUM];                        // +0xF0
    atn::D3Anime* mUnk138;                        // +0x138, /data/d2anime/option_controller_cursor.d2a
    atn::D3Anime* mUnk13C[LAYOUT_NUM];            // +0x13C, /data/d2anime/option_controller0.d2a
    atn::D3Anime* mUnk144[LAYOUT_NUM];            // +0x144, /data/d2anime/option_controller0_dive.d2a
    float mUnk14C[LAYOUT_NUM];                    // +0x14C, how visible +0x144 is
    int mUnk154;                                  // +0x154, 1 while the names of two commands are exchanged
    int mUnk158[COMMAND_NUM];                     // +0x158, settings of the command page
    float mUnk160[COMMAND_NUM];                   // +0x160, how visible the names of the commands are
    float mUnk168[COMMAND_NUM];                   // +0x168, change of +0x160 per frame
    int mUnk170;                                  // +0x170, brightness, -5 to 5
    atn::D2A_Task* mUnk174;                       // +0x174, /data/d2anime/brightness_base.d2a
    atn::D2A_Task* mUnk178;                       // +0x178, /data/d2anime/brightness_bar.d2a
    atn::D2A_Task* mUnk17C;                       // +0x17C, /data/d2anime/status_select.d2a
    float mUnk180;                                // +0x180, lights an arrow of +0x17C, 0 at the end
    atn::LH_Binary mUnk184;                       // +0x184, names of the commands
    CommandNameList mUnk18C;                      // +0x18C
    atn::Vector3 mMoveOffset;                     // +0x14B0, debug label "MoveOffset"
    unsigned char mUnk14BC[0x4];                  // +0x14BC, unknown
};

#endif  // NEWCAMPPARTSOPTION_H
