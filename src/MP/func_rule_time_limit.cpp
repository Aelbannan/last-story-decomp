#include "MP/func_rule_time_limit.h"

namespace MP {

int func_rule_time_limit::GetPayloadSize() const { return 4; }  // 0x80500EF0
int func_rule_time_limit::GetMessageId() const { return 13; }  // 0x80500EF8
int func_rule_time_limit::GetFlag() const { return 1; }  // 0x80500F00

}  // namespace MP
