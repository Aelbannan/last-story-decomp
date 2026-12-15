#pragma once
#ifndef ATN_POSTFXCHILD_H
#define ATN_POSTFXCHILD_H

namespace atn {

// Sub-object owned by PostFx classes, destroyed via fn_800D5808(this, -1)
// in Destroy(); stride 0x30 confirmed by Gamma's __destroy_arr call.
struct PostFxChild {
    char mPad[0x30];
};

}  // namespace atn

#endif  // ATN_POSTFXCHILD_H
