#include "MP/func_player_score.h"

namespace MP {

int func_player_score::GetPayloadSize() const { return 2; }  // 0x80500810
int func_player_score::GetMessageId() const { return 52; }  // 0x80500818
int func_player_score::GetFlag() const { return 0; }  // 0x80500820

}  // namespace MP
