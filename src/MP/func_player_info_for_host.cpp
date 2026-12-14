#include "MP/func_player_info_for_host.h"

namespace MP {

int func_player_info_for_host::GetPayloadSize() const { return 91; }  // 0x80500E48
int func_player_info_for_host::GetMessageId() const { return 44; }  // 0x80500E50
int func_player_info_for_host::GetFlag() const { return 1; }  // 0x80500E58

}  // namespace MP
