#pragma once
#ifndef ATN_SOFTKEYBOARDU_H
#define ATN_SOFTKEYBOARDU_H

#include "atn/SoftKeyboardBase.h"

namespace atn {

// Constructor 0x80503A1C, primary vtable 0x80792D70. sizeof 0x24B4.
class SoftKeyboardU : public SoftKeyboardBase<wchar_t, 0> {
public:
    SoftKeyboardU();
    virtual ~SoftKeyboardU();  // slot 0, 0x80503A58
};

}  // namespace atn

#endif  // ATN_SOFTKEYBOARDU_H
