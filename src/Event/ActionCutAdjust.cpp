#include "Event/ActionCutAdjust.h"

namespace Event {

struct CutAdjustParam {
    unsigned char mPad0[0x10];
    int mStart;
    int mEnd;
};

struct CutAdjustElem {
    unsigned char mPad0[0xC];
    int mKey;
};

struct CutAdjustEntry {
    CutAdjustElem* mElem;
    int mPad;
};

struct CutAdjustTarget {
    unsigned char mPad0[0xB8];
    CutAdjustEntry* mElems;
    int mElemCount;
    unsigned char mPad1[0x198 - 0xC0];
    float mValue;
};

}  // namespace Event

extern "C" void fn_805381A4(Event::CutAdjustParam* param);
extern "C" Event::CutAdjustTarget* fn_805381CC(Event::CutAdjustParam* param);
extern "C" Event::CutAdjustElem* fn_80541214(Event::CutAdjustTarget* target);
extern "C" int fn_8053B02C(Event::CutAdjustElem* elem);
extern "C" int fn_8054119C(Event::CutAdjustTarget* target, Event::CutAdjustElem* elem);
extern "C" void fn_80541524(Event::CutAdjustTarget* target, int index, int value);

namespace Event {

bool ActionCutAdjust::vfunc0() { return false; }

bool ActionCutAdjust::vfunc1(CutAdjustParam* param, int mode) {
    if (mode == 0) {
        fn_805381A4(param);
        CutAdjustTarget* target = fn_805381CC(param);

        int diff = param->mEnd - param->mStart;
        if (diff == 0) {
            CutAdjustElem* current = fn_80541214(target);
            int key = fn_8053B02C(current);

            CutAdjustElem* found;
            for (int i = 0; i < target->mElemCount; i++) {
                CutAdjustElem* elem = target->mElems[i].mElem;
                if (key == elem->mKey) {
                    found = elem;
                    goto matched;
                }
            }
            found = 0;

        matched:
            int index = fn_8054119C(target, found);
            fn_80541524(target, index, 0);
            return true;
        }

        target->mValue = (float)(param->mStart + diff);
    }
    return false;
}

}  // namespace Event
