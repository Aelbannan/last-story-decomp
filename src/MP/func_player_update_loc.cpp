#include "MP/func_player_update_loc.h"

namespace MP {

int func_player_update_loc::GetPayloadSize() const { return 44; }  // 0x80501040
int func_player_update_loc::GetMessageId() const { return 1; }  // 0x80501048
int func_player_update_loc::GetFlag() const { return 1; }  // 0x80501050

}  // namespace MP
