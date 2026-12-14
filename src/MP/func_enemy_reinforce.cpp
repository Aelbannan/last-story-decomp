#include "MP/func_enemy_reinforce.h"

namespace MP {

int func_enemy_reinforce::GetPayloadSize() const { return 4; }  // 0x80500828
int func_enemy_reinforce::GetMessageId() const { return 51; }  // 0x80500830
int func_enemy_reinforce::GetFlag() const { return 0; }  // 0x80500838

}  // namespace MP
