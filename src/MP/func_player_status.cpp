#include "MP/func_player_status.h"

namespace MP {

int func_player_status::GetPayloadSize() const { return 21; }  // 0x80501028
int func_player_status::GetMessageId() const { return 2; }  // 0x80501030
int func_player_status::GetFlag() const { return 1; }  // 0x80501038

}  // namespace MP
