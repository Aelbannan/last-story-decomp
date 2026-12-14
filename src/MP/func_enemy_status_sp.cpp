#include "MP/func_enemy_status_sp.h"

namespace MP {

int func_enemy_status_sp::GetPayloadSize() const { return 37; }  // 0x80500AD0
int func_enemy_status_sp::GetMessageId() const { return 26; }  // 0x80500AD8
bool func_enemy_status_sp::VFunc05(const unsigned char* a, const unsigned char* b) const { return a[0x18] == b[0x14]; }  // 0x80500AE0
int func_enemy_status_sp::GetFlag() const { return 1; }  // 0x80500AF8

}  // namespace MP
