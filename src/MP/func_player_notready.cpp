#include "MP/func_player_notready.h"

namespace MP {

int func_player_notready::GetPayloadSize() const { return 0; }  // 0x80500E90
int func_player_notready::GetMessageId() const { return 17; }  // 0x80500E98
int func_player_notready::GetFlag() const { return 1; }  // 0x80500EA0

}  // namespace MP
