#include "MP/func_player_play_end.h"

namespace MP {

int func_player_play_end::GetPayloadSize() const { return 0; }  // 0x80500B50
int func_player_play_end::GetMessageId() const { return 24; }  // 0x80500B58
int func_player_play_end::GetFlag() const { return 1; }  // 0x80500B60

}  // namespace MP
