#include "MP/func_enemy_status.h"

namespace MP {

int func_enemy_status::GetPayloadSize() const { return 21; }  // 0x80500B00
int func_enemy_status::GetMessageId() const { return 25; }  // 0x80500B08
bool func_enemy_status::VFunc05(const unsigned char* a, const unsigned char* b) const {
    unsigned int bit_a = (a[0x16] >> 1) & 1;
    unsigned int bit_b = (b[0x12] >> 1) & 1;
    if (bit_a != bit_b) {
        return false;
    }
    return a[0x18] == b[0x14];
}  // 0x80500B10
int func_enemy_status::GetFlag() const { return 1; }  // 0x80500B48

}  // namespace MP
