#include "MP/func_game_open.h"

namespace MP {

int func_game_open::GetPayloadSize() const { return 0; }  // 0x80500948
int func_game_open::GetMessageId() const { return 38; }  // 0x80500950
int func_game_open::GetFlag() const { return 1; }  // 0x80500958

}  // namespace MP
