#include "BootTask.h"

struct BootOwner {
    unsigned char mUnknown[80];
    unsigned int mField;
};

struct BootTaskStorage {
    unsigned char mUnknown[10768];
    unsigned int mField;
};

struct BootCallback;

extern "C" {
char lbl_80736614[];
extern char* lbl_8087F0A8;
extern atn::Task* lbl_8087F518;
extern BootOwner* lbl_8087EE90;
extern BootOwner* lbl_8087EFC0;
extern BootTaskStorage* lbl_8087EFE8;
extern BootCallback* lbl_8087F9C0;

void fn_800D2338();
void fn_8046EC7C();
void fn_80046EE0(BootOwner* owner, const char* name);
unsigned int fn_800499D0(BootOwner* owner);
void fn_8057F0FC(BootCallback* callback);
int fn_802144A8();
int fn_803CE148(int value);
void fn_80047B54(BootOwner* owner, int value);
int fn_8046ECC8(atn::Task* task);
unsigned int fn_800C37FC(BootOwner* owner, char* data);
}

BootTask::~BootTask() {}

bool BootTask::Query() {
    switch (mState) {
    case 0:
        if ((lbl_8087F518->GetFlags() & 2) != 2) {
            break;
        }
        fn_8046EC7C();
        fn_80046EE0(lbl_8087EE90, lbl_80736614 + 1);
        lbl_8087EFE8->mField = fn_800499D0(lbl_8087EE90);
        if (lbl_8087F9C0 != 0) {
            fn_8057F0FC(lbl_8087F9C0);
        }
        fn_80047B54(lbl_8087EE90, fn_803CE148(fn_802144A8()));
        mState = 1;
        /* fallthrough */
    case 1:
        if (fn_8046ECC8(lbl_8087F518) == 0) {
            mState = 3;
        }
        break;
    }

    return mState == 3;
}

void BootTask::LoopExecute() {
    fn_800D2338();
    unsigned int value = fn_800C37FC(lbl_8087EFC0, lbl_8087F0A8 + 436);
    lbl_8087EFC0->mField = value;
}
