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

    static ErrorMessage* instance_;  // 0x8087EEB8

    static_vector<MessageInfo, 64> mMessages;  // +0x00
};

}  // namespace atn

#endif  // ATN_ERRORMESSAGE_H
