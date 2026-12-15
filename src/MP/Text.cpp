#include "MP/Text.h"

#define ATN_JOIN(a, b) a##b

extern "C" void ATN_JOIN(__dt, __Q23atn10LoadHandleFv)(MP::TextPose*, int);
extern "C" void fn_8020C07C(MP::TextSlot*, int);
extern "C" void __destroy_arr(MP::TextSlot*, void (*)(MP::TextSlot*, int), int, int);
extern "C" int fn_80473F50(MP::TextPose*);
extern "C" int fn_80470580(MP::TextPose*);
extern "C" int fn_8047059C(MP::TextPose*);
extern "C" void fn_80505FC8(MP::Text*, int, int);

extern Event::PoseExtraOwner* lbl_8087F868;
extern MP::Text* lbl_8087F86C;

namespace MP {

Text::~Text() {
    Event::PoseExtraOwner* extra = lbl_8087F868;
    lbl_8087F86C = 0;
    if (extra != 0) {
        extra->ReleaseExtra();
        lbl_8087F868 = 0;
    }
    if (&mPose != 0) {
        ATN_JOIN(__dt, __Q23atn10LoadHandleFv)(&mPose, 0);
    }
    __destroy_arr(&mSlots[0], fn_8020C07C, 8, 313);
}

bool Text::Query() {
    if (fn_80473F50(&mPose) == 0) {
        int a = fn_8047059C(&mPose);
        int b = fn_80470580(&mPose);
        fn_80505FC8(this, b, a);
        return true;
    }
    return false;
}

}  // namespace MP
