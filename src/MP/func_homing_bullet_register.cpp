#include "MP/func_homing_bullet_register.h"

namespace MP {

int func_homing_bullet_register::GetPayloadSize() const { return 68; }  // 0x80500FC8
int func_homing_bullet_register::GetMessageId() const { return 58; }  // 0x80500FD0
int func_homing_bullet_register::GetFlag() const { return 0; }  // 0x80500FD8

}  // namespace MP
