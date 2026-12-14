#include "MP/func_enemy_update_loc.h"

namespace MP {

int func_enemy_update_loc::GetPayloadSize() const { return 49; }  // 0x80500A68
int func_enemy_update_loc::GetMessageId() const { return 28; }  // 0x80500A70
int func_enemy_update_loc::GetFlag() const { return 0; }  // 0x80500A78

}  // namespace MP
