#include "MP/func_damaged_enemy_sp.h"

namespace MP {

int func_damaged_enemy_sp::GetPayloadSize() const { return 15; }  // 0x80500A08
int func_damaged_enemy_sp::GetMessageId() const { return 30; }  // 0x80500A10
int func_damaged_enemy_sp::GetFlag() const { return 0; }  // 0x80500A18

}  // namespace MP
