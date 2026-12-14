#include "MP/func_player_info_protector.h"

namespace MP {

int func_player_info_protector::GetPayloadSize() const { return 80; }  // 0x80500E30
int func_player_info_protector::GetMessageId() const { return 20; }  // 0x80500E38
int func_player_info_protector::GetFlag() const { return 0; }  // 0x80500E40

}  // namespace MP
