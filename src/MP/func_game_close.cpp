#include "MP/func_game_close.h"

namespace MP {

int func_game_close::GetPayloadSize() const { return 0; }  // 0x80500960
int func_game_close::GetMessageId() const { return 37; }  // 0x80500968
int func_game_close::GetFlag() const { return 1; }  // 0x80500970

}  // namespace MP
