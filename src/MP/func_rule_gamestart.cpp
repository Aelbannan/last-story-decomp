#include "MP/func_rule_gamestart.h"

namespace MP {

int func_rule_gamestart::GetPayloadSize() const { return 60; }  // 0x80500EC0
int func_rule_gamestart::GetMessageId() const { return 15; }  // 0x80500EC8
int func_rule_gamestart::GetFlag() const { return 1; }  // 0x80500ED0

}  // namespace MP
