#include "MP/func_rule_match_type.h"

namespace MP {

int func_rule_match_type::GetPayloadSize() const { return 1; }  // 0x80500870
int func_rule_match_type::GetMessageId() const { return 48; }  // 0x80500878
int func_rule_match_type::GetFlag() const { return 1; }  // 0x80500880

}  // namespace MP
