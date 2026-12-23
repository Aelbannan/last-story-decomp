#pragma once
#ifndef ATN_ERRORMESSAGE_H
#define ATN_ERRORMESSAGE_H

#include "atn/static_vector.h"

namespace atn {

// Messages drawn on the screen in debug builds, sizeof 0x2204.
class ErrorMessage {
public:
    // sizeof 0x88. The type name is in LastWorld_tools.rso.
    struct MessageInfo {
        unsigned char mUnk00[0x88];  // +0x00
    };

    // Red, for 300 frames. The RSO also has AddMessage, which is not in the game; all users of 0x800697D8 report errors.
    void AddError(const char* text);      // 0x800697D8
    void AddLoadError(const char* name);  // 0x800698DC, called by LoadCore::SetState(4) with the name of the file
    void fn_80069D48(const char* text);   // adds a message in another color

    static ErrorMessage* instance_;  // 0x8087EEB8

    static_vector<MessageInfo, 64> mMessages;  // +0x00
};

}  // namespace atn

#endif  // ATN_ERRORMESSAGE_H
