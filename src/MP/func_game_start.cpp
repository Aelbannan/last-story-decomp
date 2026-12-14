#include "MP/func_game_start.h"

namespace MP {

int func_game_start::GetPayloadSize() const { return 0; }  // 0x805009A8
int func_game_start::GetMessageId() const { return 34; }  // 0x805009B0
int func_game_start::GetFlag() const { return 1; }  // 0x805009B8

}  // namespace MP
