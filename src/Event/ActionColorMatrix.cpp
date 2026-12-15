// Auto-generated scaffold for Event::ActionColorMatrix
// vtable: 0x80795160
#include "Event/ActionColorMatrix.h"

extern "C" int strcmp(const char* lhs, const char* rhs);

namespace Event {

struct ColorMatrixID {
    const char* mName;
    int mPad;
};

struct ColorMatrixPair {
    ColorMatrixID* mFirst;
    int mSecond;
};

struct ColorMatrixNode {
    ColorMatrixPair mPair;
    int mField8;
    int mFieldC;
};

}  // namespace Event

extern Event::ColorMatrixID lbl_80794F90;

struct ColorMatrixBinder {
    void (Event::ColorMatrixNode::*mFunc)();
    Event::ColorMatrixNode* mTarget;
    void operator()();
};

void ColorMatrixBinder::operator()() {
    (mTarget->*mFunc)();
}

extern "C" void fn_805623D4(Event::ColorMatrixNode* source, Event::ColorMatrixNode* node, int mode) {
    if (mode == 3) {
        node->mPair.mFirst = &lbl_80794F90;
    } else if (mode == 0) {
        if (node != 0) {
            *node = *source;
        }
    } else if (mode != 1) {
        bool same = strcmp(node->mPair.mFirst->mName, lbl_80794F90.mName) == 0;
        if (same) {
            node->mPair.mFirst = (Event::ColorMatrixID*)source;
        } else {
            node->mPair.mFirst = 0;
        }
    }
}

namespace Event {
// Auto-generated scaffold for Event::ActionColorMatrix
// slot 0 0x80561BD4
void ActionColorMatrix::vfunc0() { /* TODO */ }

// slot 1 0x8056248C
void ActionColorMatrix::vfunc1() { /* TODO */ }
}  // namespace Event
