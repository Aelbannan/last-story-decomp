#include "MP/func_bullet_register.h"

namespace MP {

int func_bullet_register::GetPayloadSize() const { return 38; }  // 0x80500FE0
int func_bullet_register::GetMessageId() const { return 5; }  // 0x80500FE8
int func_bullet_register::GetFlag() const { return 0; }  // 0x80500FF0

}  // namespace MP
