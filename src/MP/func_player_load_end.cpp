#include "MP/func_player_load_end.h"

namespace MP {

int func_player_load_end::GetPayloadSize() const { return 0; }  // 0x80500B68
int func_player_load_end::GetMessageId() const { return 23; }  // 0x80500B70
int func_player_load_end::GetFlag() const { return 1; }  // 0x80500B78

}  // namespace MP
