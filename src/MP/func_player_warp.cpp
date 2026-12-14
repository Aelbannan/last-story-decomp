#include "MP/func_player_warp.h"

namespace MP {

int func_player_warp::GetPayloadSize() const { return 1; }  // 0x80500858
int func_player_warp::GetMessageId() const { return 49; }  // 0x80500860
int func_player_warp::GetFlag() const { return 0; }  // 0x80500868

}  // namespace MP
