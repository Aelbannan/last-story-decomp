#pragma once
#ifndef MP_D2ACOMMONDIALOG_H
#define MP_D2ACOMMONDIALOG_H

#include "atn/D2A_Task.h"

namespace MP {
class D2ACommonDialog;
}

extern MP::D2ACommonDialog* lbl_8087F588;

namespace MP {

// Common notice and yes/no dialog for multiplayer menus. sizeof 0x78 (0x804AC430),
// constructor 0x804AC488, vtable 0x80790888.
class D2ACommonDialog : public atn::Task {
public:
    static D2ACommonDialog* GetInstance() { return lbl_8087F588; }  // 0x804D16E0, weak
    static D2ACommonDialog* fn_804AC430(atn::Task* parent);  // 0x804AC430, creates lbl_8087F588

    explicit D2ACommonDialog(atn::Task* parent);  // 0x804AC488
    virtual ~D2ACommonDialog();                   // 0x804AC588
    virtual bool Query();                         // 0x804AC5E0
    virtual void LoopExecute();                   // 0x804AD8CC
    virtual void Draw();                          // 0x804ADB60

    bool IsAnswered() const;                                      // 0x804AC734, name descriptive, was the dialog answered
    bool fn_804AC79C() const;                                     // 0x804AC79C
    bool fn_804AC7EC() const;                                     // 0x804AC7EC
    void OpenNotice(int loop, float step, int type);              // 0x804AC83C, name descriptive, opens the notice
    void fn_804AC96C(int loop, float step, int cursor, int type);  // 0x804AC96C, opens the yes/no dialog
    void Close();                                                 // 0x804ACAF8, name descriptive
    void fn_804ACD10();                                           // 0x804ACD10
    void fn_804ACDBC();                                           // 0x804ACDBC
    void fn_804ACE68();                                           // 0x804ACE68, clears the texts
    void SetTextLine(const wchar_t* text, int line);              // 0x804AD000, name descriptive, sets one line of its text
    void SetText(const wchar_t* text);                            // 0x804AD1EC, name descriptive
    void fn_804AD738();                                           // 0x804AD738

    bool IsClosed() const { return mUnk4C == 0; }  // 0x804D6000

    int mUnk48;                // +0x48
    int mUnk4C;                // +0x4C, 0 while closed, 4 or 5 once answered
    int mUnk50;                // +0x50, layout in use
    atn::D2A_Task* mUnk54[6];  // +0x54
    int mUnk6C;                // +0x6C
    int mUnk70;                // +0x70
    int mUnk74;                // +0x74
};

}  // namespace MP

#endif  // MP_D2ACOMMONDIALOG_H
