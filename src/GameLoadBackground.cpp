#include "GameLoadBackground.h"

struct LoadBackgroundOwner;

extern "C" {
char* strcpy(char* dst, const char* src);
void fn_803B8200(GameLoadBackground* background, int flag);
void fn_803B8270(GameLoadBackground* background);
int fn_800A4228(LoadBackgroundOwner* owner, int* out);
void fn_800A49C4(LoadBackgroundOwner* owner, const char* name, signed char* buffer, unsigned int size, int a, int* out);
extern LoadBackgroundOwner* lbl_8087EF68;
}

GameLoadBackground::~GameLoadBackground() {}

void GameLoadBackground::LoopExecute() {
    int value;

    if (!mUnk154) {
        return;
    }

    if (lbl_8087EF68 != 0 && fn_800A4228(lbl_8087EF68, &value)) {
        return;
    }

    fn_803B8270(this);
}

void GameLoadBackground::Start(const char* name, signed char* buffer, unsigned int size, int a) {
    int value;

    mBuffer = buffer;
    mSize = size;
    strcpy(mName, name);
    fn_803B8200(this, 0);
    fn_800A49C4(lbl_8087EF68, name, buffer, size, a, &value);
}
