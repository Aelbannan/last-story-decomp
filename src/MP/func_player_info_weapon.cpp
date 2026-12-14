#include "MP/func_player_info_weapon.h"

namespace MP {

int func_player_info_weapon::GetPayloadSize() const { return 8; }  // 0x80500E18
int func_player_info_weapon::GetMessageId() const { return 21; }  // 0x80500E20
int func_player_info_weapon::GetFlag() const { return 0; }  // 0x80500E28

}  // namespace MP
