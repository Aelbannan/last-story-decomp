#pragma once
#ifndef ATN_DRAWHELPER_DRAWCOMMAND_H
#define ATN_DRAWHELPER_DRAWCOMMAND_H

#include "atn/DrawHelper.h"
#include "atn/IRender.h"

namespace atn {

// Base of the queued commands, sizeof 0x08. The class name is in the RTTI at 0x80777B00.
class DrawHelper::DrawCommand : public IRender {
public:
    int mIs2D;  // +0x04: screen coordinates, otherwise the view matrix is used. The name is descriptive.
};

}  // namespace atn

#endif  // ATN_DRAWHELPER_DRAWCOMMAND_H
