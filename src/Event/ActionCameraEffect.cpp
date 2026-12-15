// Auto-generated scaffold for Event::ActionCameraEffect
// vtable: 0x80794EE8
#include "Event/ActionCameraEffect.h"

extern "C" int strcmp(const char* lhs, const char* rhs);

namespace Event {

struct CameraEffectID {
    const char* mName;
    int mPad;
};

struct CameraEffectPair {
    CameraEffectID* mFirst;
    int mSecond;
};

struct CameraEffectNode {
    CameraEffectPair mPair;
    int mField8;
    int mFieldC;
};

}  // namespace Event

extern Event::CameraEffectID lbl_80794DB8;
extern Event::CameraEffectID lbl_80794DC0;

struct CameraEffectBinderA {
    void (Event::CameraEffectNode::*mFunc)();
    Event::CameraEffectNode* mTarget;
    void operator()();
};

void CameraEffectBinderA::operator()() {
    (mTarget->*mFunc)();
}

struct CameraEffectBinderB {
    void (Event::CameraEffectNode::*mFunc)();
    Event::CameraEffectNode* mTarget;
    void operator()();
};

void CameraEffectBinderB::operator()() {
    (mTarget->*mFunc)();
}

extern "C" void fn_8055CF20(Event::CameraEffectNode* source, Event::CameraEffectNode* node, int mode) {
    if (mode == 3) {
        node->mPair.mFirst = &lbl_80794DB8;
    } else if (mode == 0) {
        if (node != 0) {
            *node = *source;
        }
    } else if (mode != 1) {
        bool same = strcmp(node->mPair.mFirst->mName, lbl_80794DB8.mName) == 0;
        if (same) {
            node->mPair.mFirst = (Event::CameraEffectID*)source;
        } else {
            node->mPair.mFirst = 0;
        }
    }
}

extern "C" void fn_8055D004(Event::CameraEffectNode* source, Event::CameraEffectNode* node, int mode) {
    if (mode == 3) {
        node->mPair.mFirst = &lbl_80794DC0;
    } else if (mode == 0) {
        if (node != 0) {
            *node = *source;
        }
    } else if (mode != 1) {
        bool same = strcmp(node->mPair.mFirst->mName, lbl_80794DC0.mName) == 0;
        if (same) {
            node->mPair.mFirst = (Event::CameraEffectID*)source;
        } else {
            node->mPair.mFirst = 0;
        }
    }
}

namespace Event {
// Auto-generated scaffold for Event::ActionCameraEffect
// slot 0 0x8055D0BC
void ActionCameraEffect::vfunc0() { /* TODO */ }

// slot 1 0x8055BCAC
void ActionCameraEffect::vfunc1() { /* TODO */ }
}  // namespace Event
