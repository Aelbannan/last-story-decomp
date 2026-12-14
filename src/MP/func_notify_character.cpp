#include "MP/func_notify_character.h"

namespace MP {

int func_notify_character::GetPayloadSize() const { return 1; }  // 0x805008B8
int func_notify_character::GetMessageId() const { return 45; }  // 0x805008C0
int func_notify_character::GetFlag() const { return 1; }  // 0x805008C8

}  // namespace MP
