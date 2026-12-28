#pragma once
#ifndef MENUCOMMONTASK_H
#define MENUCOMMONTASK_H

#include <string.h>

#include "atn/D2ARect.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Task.h"
#include "atn/Vector2.h"
#include "atn/Vector3.h"
#include "atn/static_vector.h"


namespace atn {
class Color;
class D2A_Common;
class D2A_Task;
class D3AnimeInstance;
class Matrix3x4;
template <int VAR_MAX, int TEXT_MAX>
class D2A_TaskInstanceBase;
}  // namespace atn
namespace db {
struct CharaIdTable;
}

// Warnings, dialogs, cursors, the help line and the button hints that all menus share. sizeof 0x200 (0x804A29C4),
// constructor 0x804A2A34, vtable 0x807907DC.
// The names of the members are descriptive, except those with the word of a layout, csv file or debug label behind them.
class MenuCommonTask : public atn::Task {
public:
    typedef atn::D2A_TaskInstanceBase<32, 8> Layout;

    enum { CURSOR_MAX = 4, BUTTON_MAX = 2, HELP_LINE_MAX = 3, DIALOG_MAX = 11 };

    // Text of a layout that a cursor stands on, sizeof 0x48. It is drawn in the colors of GameUI.
    struct Target {
        Target() : mTask(0), mInstance(0) { memset(mName, 0, sizeof(mName)); }

        atn::D2A_Task* mTask;  // +0x00, only one of the two is set
        Layout* mInstance;     // +0x04
        char mName[0x40];      // +0x08, name of the part, empty for all parts with bit 1 of their flags
    };

    static MenuCommonTask* CreateInstance(atn::Task* parent);  // 0x804A29C4, name descriptive: creates the instance when needed

    static MenuCommonTask* GetInstance();  // the instance is loaded before the arguments of a call (0x8051B774)

    // Is one of its windows open. Inlined in 0x8052BD00; the name is descriptive.
    bool IsOpen() const { return mIsInfoOpen != 0 || mIsInfo6Open != 0 || mIsQuestionOpen != 0; }

    explicit MenuCommonTask(atn::Task* parent);  // 0x804A2A34
    virtual ~MenuCommonTask();                   // slot 0, 0x804A2C98
    virtual bool Query();                        // slot 1, 0x804A2D2C
    virtual void Execute();                      // slot 2, 0x804A3228
    virtual void Draw();                         // slot 3, 0x804A3438

    void Show();         // 0x804A2F98, name descriptive: shows the task without a message
    void Hide();         // 0x804A2FBC, name descriptive: hides everything
    void HideWithoutCursor();  // 0x804A313C, name descriptive: the same without the cursors

    // Help line.
    void SetHelp(const wchar_t* text, int keepOpen);      // 0x804A3C24, name descriptive: breaks the text into lines
    float GetInfoBarOffset();                             // 0x804A4264, name descriptive: how far the line is below its place
    float GetOpenRate();                                  // 0x804A4280, name descriptive: how far it has opened, 0 to 1
    void SetHelpOffset(float offset);                     // 0x804A5CD8, name descriptive
    void SetHelpLines(int id, const wchar_t* line0, const wchar_t* line1, const wchar_t* line2);  // 0x804A5D34, name descriptive

    // Messages, closed by a button.
    void OpenMessage(const wchar_t* text);  // 0x804A4294, name descriptive: camp_info.d2a
    void SetWarningMessage(const wchar_t* text);  // 0x804A4300, name descriptive: camp_info6.d2a
    void ShowFrameInfo(const wchar_t* text);  // 0x804A65A0, name descriptive: camp_info.d2a, shown for one frame
    void SetCheckMessage(int no, int isYes);  // 0x804A62C8, name descriptive: question; isYes: the cursor starts on yes

    // Show a cursor for this frame and mark a text of the layout. isDecided stops the animation of the cursor.
    void SetCursor3D(atn::D2A_Task* task, const char* name, const atn::Matrix3x4& matrix, float x, float y, float width,
                     float height, float z, int isDecided);  // 0x804A4EEC, name descriptive, in the 3D camp menu
    void SetCursor3D(Layout* task, const char* name, const atn::Matrix3x4& matrix, float x, float y, float width,
                     float height, float z, int isDecided);  // 0x804A5160, name descriptive
    void SetCursor(atn::D2A_Task* task, const char* name, const atn::D2ARect* rect, int isDecided);    // 0x804A53D4, name descriptive
    void SetLayoutCursor(Layout* task, const char* name, const atn::D2ARect* rect, int isDecided);     // 0x804A55FC, name descriptive
    void SetTextCursor(atn::D2A_Task* task, const char* name, int isDecided);  // 0x804A5824, name descriptive: as wide as the text
    void MarkText(atn::D2A_Task* task, const char* name);                    // 0x804A5B9C, name descriptive: only marks the text
    void MarkText(Layout* task, const char* name) {                          // inlined in 0x804A5160 and 0x804A55FC
        if (task == 0 || mTargets.full()) {
            return;
        }
        Target target;
        target.mInstance = task;
        if (name != 0) {
            strcpy(target.mName, name);
        }
        mTargets.push_back(target);
    }

    void AddButtonHint(int no, atn::Vector3 offset, int isPressed);  // 0x804A5E40, name descriptive: button hint for this frame

    // Color of the marked texts, called by ColorMarkedText while a layout is drawn.
    void ColorTaskText(atn::Task* task, atn::D2A_Common* part, atn::Color* color, atn::Color* optColor);  // 0x804A660C, name descriptive
    void ColorInstanceText(atn::Task* task, atn::D2A_Common* part, atn::Color* color, atn::Color* optColor);  // 0x804A71F0, name descriptive

    void DrawItemName(int itemId);  // 0x804A7DD4, name descriptive: draws the name of an item with the text around it

    int mIsDecided;                                       // +0x048, 1 when a button closes the message
    int mIsInfoOpen;                                      // +0x04C, not 0 while mCampInfo is shown
    atn::D2A_Task* mCampInfo;                             // +0x050, camp_info.d2a
    int mIsInfo6Open;                                     // +0x054, not 0 while mCampInfo6 is shown
    atn::D2A_Task* mCampInfo6;                            // +0x058, camp_info6.d2a
    int mIsFrameInfoShown;                                // +0x05C, 1 if mFrameInfo is shown in this frame
    atn::D2A_Task* mFrameInfo;                            // +0x060, camp_info.d2a
    int mIsQuestionOpen;                                  // +0x064, not 0 while the question mCampInfo2 is shown
    int mQuestionCursor;                                  // +0x068, 0 once the dialog is answered with yes (0x8051F7D4)
    atn::D2A_Task* mCampInfo2;                            // +0x06C, camp_info2.d2a
    atn::D2A_Task* mQuestionCursorLayout;                 // +0x070, camp_cursor.d2a, the cursor of the question
    int mCursor3DIndex;                                   // +0x074, last cursor of mCursors3D in this frame, -1 for none
    atn::D3AnimeInstance* mCursors3D[CURSOR_MAX];         // +0x078, camp_cursor.d2a
    int mCursorIndex;                                     // +0x088, last cursor of mCursors in this frame, -1 for none
    Layout* mCursors[CURSOR_MAX];                         // +0x08C, camp_cursor.d2a
    atn::static_vector<Target, 4> mTargets;               // +0x09C, the marked texts of this frame
    int mHelpId;                                          // +0x1C0, help line of this frame, -1 for none
    int mKeepHelpOpen;                                    // +0x1C4, 1: the help line stops at frame 9
    atn::D2A_Task* mCampInfoBar;                          // +0x1C8, camp_info_bar.d2a, the help line
    int mButtonHintNum;                                   // +0x1CC, number of button hints in this frame
    int mIsButtonPressed[BUTTON_MAX];                     // +0x1D0, the button of the hint is pressed
    atn::D2A_Task* mReactionOpcl[BUTTON_MAX];             // +0x1D8, ui_abtn_reaction_opcl.d2a
    atn::D2A_Task* mReactionLoop[BUTTON_MAX];             // +0x1E0, ui_abtn_reaction_loop.d2a
    atn::MindowsScopePtr mMindowsFolder;                  // +0x1E8, debug menu "MenuCommon"
    atn::Vector2 mEquipFaceOfs;                           // +0x1EC, debug label "EquipFace Ofs"
    atn::Vector2 mEquipFaceScl;                           // +0x1F4, debug label "EquipFace Scl"
    float mDescOfs;                                       // +0x1FC, debug label "4:3 Desc Ofs"
};

extern MenuCommonTask* gMenuCommonTask;  // the instance, the name is descriptive

// Helpers of the menus. Whether they are static members is unknown.
// Start a layout; the second argument is not used. The first two also color the marked texts.
void StartTextLayout(atn::D2A_Task* task, float timer, int unused, float step, int loop);  // 0x804A39EC, name descriptive
void PlayLayout(MenuCommonTask::Layout* task, float timer, int unused, float step, int loop);  // 0x804A3A68, name descriptive
void StartLayout(atn::D2A_Task* task, float timer, int unused, float step, int loop);  // 0x804A3AF0, name descriptive
void StartInstanceLayout(MenuCommonTask::Layout* task, float timer, int unused, float step, int loop);  // 0x804A3B60, name descriptive
void ColorMarkedText(atn::D2A_Common* part, atn::Color* color, atn::Color* optColor);  // 0x804A3BD4, name descriptive

// Move a cursor with the cross and the stick; the sound is played when it moves. The third argument of the first and
// the fifth of the second are not used.
void MoveListCursor(int* cursor, int num, int rowNum, int isLoop, int sound);  // 0x804A436C, name descriptive
void MoveListCursor(int* cursor, int* scroll, int num, int rowNum, int isLoop, int sound);  // 0x804A4494, name descriptive

// Place the scroll bar.
void SetScrollBar(atn::D2A_Task* task, int index, int num, int rowNum);  // 0x804A4738, name descriptive
void SetScrollBarMain(atn::D2A_Task* task, int index, int num, int rowNum);  // 0x804A473C, name descriptive
void SetScrollBar(MenuCommonTask::Layout* task, int index, int num, int rowNum);  // 0x804A4930, name descriptive
void SetScrollBarMain(MenuCommonTask::Layout* task, int index, int num, int rowNum);  // 0x804A4934, name descriptive

// Choose the face of a character from a texture with so many columns and rows.
void SetFaceTexture(atn::D2A_Task* task, const db::CharaIdTable* chara, int columnNum, int rowNum);  // 0x804A4AEC, name descriptive
void SetFaceTexture(MenuCommonTask::Layout* task, int playerType, int columnNum, int rowNum);  // 0x804A4CE4, name descriptive

inline MenuCommonTask* MenuCommonTask::GetInstance() {
    return gMenuCommonTask;
}

#endif  // MENUCOMMONTASK_H
