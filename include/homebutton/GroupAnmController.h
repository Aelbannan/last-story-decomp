#pragma once
#ifndef HOMEBUTTON_GROUPANMCONTROLLER_H
#define HOMEBUTTON_GROUPANMCONTROLLER_H

#include "homebutton/FrameController.h"

namespace homebutton {
class GroupAnmController : public homebutton::FrameController {
public:
    GroupAnmController();
    virtual ~GroupAnmController();

private:
    int mChildA;
    int mChildB;
};
}  // namespace homebutton

#endif  // HOMEBUTTON_GROUPANMCONTROLLER_H
