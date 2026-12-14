#include "MP/func_enemy_update_loc_mot1.h"



namespace MP {

int func_enemy_update_loc_mot1::GetPayloadSize() const { return 58; }  // 0x80500A20
int func_enemy_update_loc_mot1::GetMessageId() const { return 29; }  // 0x80500A28
bool func_enemy_update_loc_mot1::VFunc05(const unsigned char* a, const unsigned char* b) const {
    if (a[0x34] != b[0x30]) {
        return false;
    }
    unsigned int word_a = *(const unsigned int*)&a[0x30];
    unsigned int word_b = *(const unsigned int*)&b[0x2C];
    return word_a == word_b;
}  // 0x80500A30
int func_enemy_update_loc_mot1::GetFlag() const { return 1; }  // 0x80500A60

}  // namespace MP
