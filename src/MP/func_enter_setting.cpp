#include "MP/func_enter_setting.h"

extern "C" unsigned char* memcpy(unsigned char* dst, const unsigned char* src, unsigned int size);

namespace atn {
namespace net {

bool FuncMessage::VFunc05(const unsigned char* a, const unsigned char* b) const {
    return true;
}  // 0x80500628

int FuncMessage::Deserialize(unsigned char* dst, unsigned char* arg, unsigned char** cursor, unsigned int mode) {
    if (mode == 1 && *cursor != 0) {
        memcpy(dst, *cursor, GetPayloadSize());
    }
    int size = GetPayloadSize();
    *cursor += size;
    return size;
}  // 0x80500630

void FuncMessage::Serialize(unsigned char* dst, const unsigned char* src) {
    if (src != 0) {
        memcpy(dst, src, GetPayloadSize());
    }
}  // 0x805006C4

}  // namespace net
}  // namespace atn

namespace MP {

int func_enter_setting::GetPayloadSize() const { return 0; }  // 0x80500720
int func_enter_setting::GetMessageId() const { return 62; }  // 0x80500728
int func_enter_setting::GetFlag() const { return 0; }  // 0x80500730

}  // namespace MP
