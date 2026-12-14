#include "MP/func_explode_fx_reliable.h"

namespace MP {

int func_explode_fx_reliable::GetPayloadSize() const { return 31; }  // 0x80500F68
int func_explode_fx_reliable::GetMessageId() const { return 64; }  // 0x80500F70
int func_explode_fx_reliable::GetFlag() const { return 0; }  // 0x80500F78

}  // namespace MP
