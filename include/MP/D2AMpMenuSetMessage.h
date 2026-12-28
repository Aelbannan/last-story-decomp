#pragma once
#ifndef MP_D2AMPMENUSETMESSAGE_H
#define MP_D2AMPMENUSETMESSAGE_H

#include "MP/Manager2.h"
#include "atn/D2A_Task.h"
#include "atn/SoundHandle.h"
#include "atn/TaskGroup.h"

namespace MP {

// Menu that puts the voice messages on the buttons: slot, category, group and message are selected one after the
// other. sizeof 0x218 (0x804C8778). The class name is from RTTI; member names are descriptive, method names are
// descriptive or keep their address.
// The names of the members without another source are descriptive.
class D2AMpMenuSetMessage : public atn::Task {
public:
    static D2AMpMenuSetMessage* fn_804C8778(atn::Task* parent);

    explicit D2AMpMenuSetMessage(atn::Task* parent);  // 0x804C87E0
    virtual ~D2AMpMenuSetMessage();                   // slot 0, 0x804C8C30
    virtual bool Query();                             // slot 1, 0x804C8CF4
    virtual void LoopExecute();                       // slot 2, 0x804C972C
    virtual void Draw();                              // slot 3, 0x804CAF88
    virtual void Slot5();                             // slot 5, 0x804C9358
    virtual void Slot6();                             // slot 6, 0x804C935C

    void SetState(int state);                // 0x804C8D80, name descriptive: next state
    void fn_804C9360();                      // 0x804C9360: ends the previous state
    int fn_804C9C88(int columns, int rows);  // 0x804C9C88: moves the cursor, 1 for the A button, 2 for B
    void fn_804C9EF8();                      // 0x804C9EF8: input of the slots
    void fn_804CA250();                      // 0x804CA250: input of the messages
    void fn_804CAAE8();                      // 0x804CAAE8: places the lists of categories and groups
    void fn_804CAD90();                      // 0x804CAD90: places the list of messages
    void fn_804CB0B8();                      // 0x804CB0B8: draws the cursor
    void fn_804CB2F0();                      // 0x804CB2F0: draws the texts of the slots
    void fn_804CB74C();                      // 0x804CB74C: draws the categories
    void fn_804CBA1C();                      // 0x804CBA1C: draws the groups
    void fn_804CBBD8();                      // 0x804CBBD8: draws the messages
    void fn_804CBCD0();                      // 0x804CBCD0: draws the texts of the messages
    void fn_804CC618();                      // 0x804CC618: texts of the categories
    bool HasMessage(int category, int group);  // inlined in 0x804CC7A4; the name is descriptive
    void fn_804CC7A4();                      // 0x804CC7A4: texts of the groups
    void fn_804CCB54();                      // 0x804CCB54: finds the messages of the group
    void fn_804CD2F8(int delta);             // 0x804CD2F8: scrolls the messages

    int GetState() const { return mState; }  // inlined in 0x804B0F58 and 0x804B2C20, the name is descriptive

private:
    enum {
        COLUMN_COUNT = 3,
        LIST_COUNT = 24,
        GROUP_COUNT = 20,
        ROW_COUNT = 8
    };

    void PlaySelect();
    void PlayMessageVoice(const PlayMessage* message);

    atn::D2A_Task* mLogo;                              // +0x48, online_message_logo.d2a
    atn::D2A_Task* mBase;                              // +0x4C, online_message_base.d2a
    atn::D2A_Task* mSelectBase;                        // +0x50, online_message_select_base.d2a
    atn::D2A_Task* mMessageWindow;                     // +0x54, online_message_select3.d2a
    atn::D2A_Task* mColumns[COLUMN_COUNT];             // +0x58, online_message_select1.d2a
    atn::D2A_Task* mSelected[2];                       // +0x64, online_message_select2.d2a
    atn::D2A_Task* mSelectedText[2];                   // +0x6C, online_message_list.d2a
    atn::D2A_Task* mList[LIST_COUNT];                  // +0x74, online_message_list.d2a
    atn::D2A_Task* mScrollBar;                         // +0xD4, scroll_bar.d2a
    int mState;                                        // +0xD8
    int mPrevState;                                    // +0xDC
    int mSkipExecute;                                  // +0xE0, skips one LoopExecute
    int mCursor;                                       // +0xE4
    int mCount;                                        // +0xE8, number of messages in the group
    int mTop;                                          // +0xEC, number of messages above the window
    int mRows[ROW_COUNT];                              // +0xF0, messages in the window, -1 for none
    int mGroupEnabled[GROUP_COUNT];                    // +0x110, 1 if the category has messages of the group
    int mSlot;                                         // +0x160
    int mCategory;                                     // +0x164
    int mGroup;                                        // +0x168
    int mMessageCursor;                                // +0x16C
    float mScrollTimer;                                // +0x170, moves a text that is too long
    atn::SoundHandle mVoice;                           // +0x174
    atn::D2A_TaskGroup<atn::D2A_Task*, 37> mLayouts;   // +0x178
    int mChanged;                                      // +0x210, the slots have to be saved
};

}  // namespace MP

extern MP::D2AMpMenuSetMessage* lbl_8087F5EC;

#endif  // MP_D2AMPMENUSETMESSAGE_H
