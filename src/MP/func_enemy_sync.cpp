#include "MP/func_enemy_sync.h"

namespace MP {

int func_enemy_sync::GetPayloadSize() const { return 10; }  // 0x80500A80
int func_enemy_sync::GetMessageId() const { return 27; }  // 0x80500A88
bool func_enemy_sync::VFunc05(const unsigned char* a, const unsigned char* b) const {
    unsigned int bit_a = (a[0x0C] >> 4) & 1;
    unsigned int bit_b = (b[0x08] >> 4) & 1;
    if (bit_a != bit_b) {
        return false;
    }
    return a[0x0D] == b[0x09];
}  // 0x80500A90
int func_enemy_sync::GetFlag() const { return 1; }  // 0x80500AC8

}  // namespace MP
