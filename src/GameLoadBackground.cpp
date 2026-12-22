#include "GameLoadBackground.h"

#include "atn/NandManager.h"

extern "C" {
char* strcpy(char* dst, const char* src);
void fn_803B8200(GameLoadBackground* background, int flag);
void fn_803B8270(GameLoadBackground* background);
int fn_800A4228(atn::NandManager* manager, int* out);
void fn_800A49C4(atn::NandManager* manager, const char* name, signed char* buffer, unsigned int size, int a, int* out);
}

GameLoadBackground::~GameLoadBackground() {}

void GameLoadBackground::LoopExecute() {
    int value;

    if (!mUnk154) {
        return;
    }

    if (atn::NandManager::instance_ != 0 && fn_800A4228(atn::NandManager::instance_, &value)) {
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
    fn_800A49C4(atn::NandManager::instance_, name, buffer, size, a, &value);
}
