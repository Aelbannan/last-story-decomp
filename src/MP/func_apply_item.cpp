#include "MP/func_apply_item.h"

namespace MP {

int func_apply_item::GetPayloadSize() const { return 140; }  // 0x80500F20
int func_apply_item::GetMessageId() const { return 11; }  // 0x80500F28
int func_apply_item::GetFlag() const { return 1; }  // 0x80500F30

}  // namespace MP
