#include "MP/func_hit_force.h"

namespace MP {

int func_hit_force::GetPayloadSize() const { return 38; }  // 0x80500F98
int func_hit_force::GetMessageId() const { return 7; }  // 0x80500FA0
int func_hit_force::GetFlag() const { return 1; }  // 0x80500FA8

}  // namespace MP
