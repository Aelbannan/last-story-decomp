#include "MP/func_rule_score_limit.h"

namespace MP {

int func_rule_score_limit::GetPayloadSize() const { return 4; }  // 0x80500ED8
int func_rule_score_limit::GetMessageId() const { return 14; }  // 0x80500EE0
int func_rule_score_limit::GetFlag() const { return 1; }  // 0x80500EE8

}  // namespace MP
