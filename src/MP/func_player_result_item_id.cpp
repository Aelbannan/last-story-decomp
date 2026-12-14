#include "MP/func_player_result_item_id.h"

namespace MP {

int func_player_result_item_id::GetPayloadSize() const { return 8; }  // 0x805007F8
int func_player_result_item_id::GetMessageId() const { return 53; }  // 0x80500800
int func_player_result_item_id::GetFlag() const { return 0; }  // 0x80500808

}  // namespace MP
