#include "MP/Text.h"

#define ATN_JOIN(a, b) a##b

extern "C" void ATN_JOIN(__dt, __Q23atn10LoadHandleFv)(MP::TextPose*, int);
extern "C" void fn_8020C07C(MP::TextSlot*, int);
extern "C" void __destroy_arr(MP::TextSlot*, void (*)(MP::TextSlot*, int), int, int);
extern "C" int IsLoading__Q23atn10LoadHandleCFv(MP::TextPose*);
extern "C" int GetBuffer__Q23atn9LH_BinaryFv(MP::TextPose*);
extern "C" int GetSize__Q23atn9LH_BinaryCFv(MP::TextPose*);
extern "C" void fn_80505FC8(MP::Text*, int, int);

extern unsigned char* lbl_8087F868;  // allocated with new[]; the element type is unknown

namespace MP {

Text::~Text() {
    unsigned char* extra = lbl_8087F868;
    lbl_8087F86C = 0;
    if (extra != 0) {
        delete[] extra;
        lbl_8087F868 = 0;
    }
    if (&mPose != 0) {
        ATN_JOIN(__dt, __Q23atn10LoadHandleFv)(&mPose, 0);
    }
    __destroy_arr(&mSlots[0], fn_8020C07C, 8, 313);
}

bool Text::Query() {
    if (IsLoading__Q23atn10LoadHandleCFv(&mPose) == 0) {
        int a = GetSize__Q23atn9LH_BinaryCFv(&mPose);
        int b = GetBuffer__Q23atn9LH_BinaryFv(&mPose);
        fn_80505FC8(this, b, a);
        return true;
    }
    return false;
}

}  // namespace MP
