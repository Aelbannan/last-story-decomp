#include "MP/func_player_sync.h"

namespace MP {

int func_player_sync::GetPayloadSize() const { return 10; }  // 0x80501010
int func_player_sync::GetMessageId() const { return 3; }  // 0x80501018
int func_player_sync::GetFlag() const { return 1; }  // 0x80501020

}  // namespace MP
