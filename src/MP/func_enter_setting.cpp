#include "MP/func_enter_setting.h"

extern "C" char* memcpy(char* dest, const char* src, unsigned int size);

namespace MP {

int func_enter_setting::getMessageType() {
    return 0x3E;
}

int func_enter_setting::getDataSize() {
    return 0;
}

void func_enter_setting::copyData(char* dest, const char* src) {
    if (src != 0) {
        memcpy(dest, src, getDataSize());
    }
}

void func_enter_setting::packData(char* dest, char* buffer, char** cursor, unsigned int mode) {
    if (mode == 1 && *cursor != 0) {
        memcpy(dest, *cursor, getDataSize());
    }
    *cursor += getDataSize();
}

int func_enter_setting::getSubType() {
    return 0;
}

int func_enter_setting::getEnabledFlag() {
    return 1;
}

}  // namespace MP
