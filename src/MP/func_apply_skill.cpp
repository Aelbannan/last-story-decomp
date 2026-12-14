#include "MP/func_apply_skill.h"

namespace MP {

int func_apply_skill::GetPayloadSize() const { return 140; }  // 0x80500F38
int func_apply_skill::GetMessageId() const { return 10; }  // 0x80500F40
int func_apply_skill::GetFlag() const { return 0; }  // 0x80500F48

}  // namespace MP
