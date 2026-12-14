#include "MP/func_rule_player_number.h"

namespace MP {

int func_rule_player_number::GetPayloadSize() const { return 1; }  // 0x80500930
int func_rule_player_number::GetMessageId() const { return 39; }  // 0x80500938
int func_rule_player_number::GetFlag() const { return 1; }  // 0x80500940

}  // namespace MP
