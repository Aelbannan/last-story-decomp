#include "MP/func_explode_fx.h"

namespace MP {

int func_explode_fx::GetPayloadSize() const { return 31; }  // 0x80500F80
int func_explode_fx::GetMessageId() const { return 8; }  // 0x80500F88
int func_explode_fx::GetFlag() const { return 0; }  // 0x80500F90

}  // namespace MP
