#include "MP/func_player_team.h"

namespace MP {

int func_player_team::GetPayloadSize() const { return 4; }  // 0x80500E78
int func_player_team::GetMessageId() const { return 18; }  // 0x80500E80
int func_player_team::GetFlag() const { return 1; }  // 0x80500E88

}  // namespace MP
