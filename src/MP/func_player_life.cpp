#include "MP/func_player_life.h"

namespace MP {

int func_player_life::GetPayloadSize() const { return 3; }  // 0x80500888
int func_player_life::GetMessageId() const { return 47; }  // 0x80500890
int func_player_life::GetFlag() const { return 0; }  // 0x80500898

}  // namespace MP
