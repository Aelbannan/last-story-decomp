#include "MP/func_player_weapon_temp.h"

namespace MP {

int func_player_weapon_temp::GetPayloadSize() const { return 5; }  // 0x805009F0
int func_player_weapon_temp::GetMessageId() const { return 31; }  // 0x805009F8
int func_player_weapon_temp::GetFlag() const { return 1; }  // 0x80500A00

}  // namespace MP
