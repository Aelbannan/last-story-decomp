#pragma once
#ifndef ATN_ERRORMESSAGE_H
#define ATN_ERRORMESSAGE_H

#include "atn/static_string.h"
#include "atn/static_vector.h"

namespace atn {

// Messages drawn on the screen in debug builds, sizeof 0x2204.
class ErrorMessage {
public:
    // sizeof 0x88. The type name is in LastWorld_tools.rso.
    struct MessageInfo {
        static_string<128, char> mText;  // +0x00
        int mTime;                       // +0x80, frames until it goes away
        unsigned int mColor;             // +0x84, ARGB
    };

    static void fn_800696C8();  // 0x800696C8: creates the instance

    // Red, for 300 frames. The RSO also has AddMessage, which is not in the game; all users of 0x800697D8 report errors.
    void AddError(const char* text);      // 0x800697D8
    void AddLoadError(const char* name);  // 0x800698DC, called by LoadCore::SetState(4) with the name of the file
    void fn_80069D48(const char* text);   // 0x80069D48: the same in cyan
    void fn_80069E50(int isDraw);         // 0x80069E50, called every frame: draws the messages and removes the old ones

    static ErrorMessage* GetInstance() { return instance_; }
    static ErrorMessage* instance_;  // 0x8087EEB8

    static_vector<MessageInfo, 64> mMessages;  // +0x00
};

}  // namespace atn

#endif  // ATN_ERRORMESSAGE_H
