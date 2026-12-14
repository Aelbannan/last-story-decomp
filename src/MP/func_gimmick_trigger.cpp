#include "MP/func_gimmick_trigger.h"

namespace MP {

int func_gimmick_trigger::GetPayloadSize() const { return 31; }  // 0x80500FB0
int func_gimmick_trigger::GetMessageId() const { return 6; }  // 0x80500FB8
int func_gimmick_trigger::GetFlag() const { return 0; }  // 0x80500FC0

}  // namespace MP
