#include "MP/func_game_end.h"

namespace MP {

int func_game_end::GetPayloadSize() const { return 0; }  // 0x80500990
int func_game_end::GetMessageId() const { return 35; }  // 0x80500998
int func_game_end::GetFlag() const { return 1; }  // 0x805009A0

}  // namespace MP
