#include "MP/func_rule_stage.h"

namespace MP {

int func_rule_stage::GetPayloadSize() const { return 4; }  // 0x80500F08
int func_rule_stage::GetMessageId() const { return 12; }  // 0x80500F10
int func_rule_stage::GetFlag() const { return 1; }  // 0x80500F18

}  // namespace MP
