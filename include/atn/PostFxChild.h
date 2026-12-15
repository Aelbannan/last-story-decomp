#pragma once
#ifndef ATN_POSTFXCHILD_H
#define ATN_POSTFXCHILD_H

#include "atn/FadeCapture.h"

namespace atn {

// Sub-object owned by PostFx classes; stride 0x30 confirmed by Gamma's
// __destroy_arr call and destroyed via ~FadeCaptureMember() in Destroy().
typedef FadeCaptureMember PostFxChild;

}  // namespace atn

#endif  // ATN_POSTFXCHILD_H
