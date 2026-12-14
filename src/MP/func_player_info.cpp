#include "MP/func_player_info.h"

namespace MP {

int func_player_info::GetPayloadSize() const { return 32; }  // 0x80500E60
int func_player_info::GetMessageId() const { return 19; }  // 0x80500E68
int func_player_info::GetFlag() const { return 1; }  // 0x80500E70

}  // namespace MP
