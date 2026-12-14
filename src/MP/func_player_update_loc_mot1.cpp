#include "MP/func_player_update_loc_mot1.h"

namespace MP {

int func_player_update_loc_mot1::GetPayloadSize() const { return 53; }  // 0x80500FF8
int func_player_update_loc_mot1::GetMessageId() const { return 4; }  // 0x80501000
int func_player_update_loc_mot1::GetFlag() const { return 1; }  // 0x80501008

}  // namespace MP
