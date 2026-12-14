#include "MP/func_player_ready.h"

namespace MP {

int func_player_ready::GetPayloadSize() const { return 0; }  // 0x80500EA8
int func_player_ready::GetMessageId() const { return 16; }  // 0x80500EB0
int func_player_ready::GetFlag() const { return 1; }  // 0x80500EB8

}  // namespace MP
