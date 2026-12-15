#include "atn/LH_Model.h"

extern "C" char* strstr(const char* text, const char* needle);
extern "C" int strlen(const char* text);
extern "C" char* memcpy(char* dest, const char* src, unsigned int count);
extern "C" char* strcat(char* dest, const char* src);
extern "C" int strcmp(const char* left, const char* right);

namespace atn {
class Loader;
} // namespace atn

extern "C" atn::LoadCore* fn_80475F20(atn::Loader* loader, const char* name, int flag);
extern "C" atn::Loader* lbl_8087F518;
extern "C" char lbl_80755F30[];

namespace atn {

void LH_Model::VFunc01(const char* name) {
    char nameBuffer[264];
    const char* targetName = name;
    const char* dot = strstr(name, lbl_80755F30);
    if (dot == 0) {
        unsigned int length = strlen(name);
        memcpy(nameBuffer, name, length);
        nameBuffer[length] = 0;
        strcat(nameBuffer, lbl_80755F30 + 2);
        targetName = nameBuffer;
    } else if (strcmp(dot, lbl_80755F30 + 2) != 0 && strcmp(dot, lbl_80755F30 + 9) != 0) {
        unsigned int length = dot - name;
        memcpy(nameBuffer, name, length);
        nameBuffer[length] = 0;
        strcat(nameBuffer, lbl_80755F30 + 2);
        targetName = nameBuffer;
    }
    Release();
    mCore = fn_80475F20(lbl_8087F518, targetName, 1);
}

} // namespace atn
