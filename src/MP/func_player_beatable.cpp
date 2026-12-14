#include "MP/func_player_beatable.h"

namespace MP {

int func_player_beatable::GetPayloadSize() const { return 2; }  // 0x805008A0
int func_player_beatable::GetMessageId() const { return 46; }  // 0x805008A8
int func_player_beatable::GetFlag() const { return 0; }  // 0x805008B0

}  // namespace MP
