#include "MP/func_sync_dummy.h"

namespace MP {

int func_sync_dummy::GetPayloadSize() const { return 1; }  // 0x805007B0
int func_sync_dummy::GetMessageId() const { return 55; }  // 0x805007B8
int func_sync_dummy::GetFlag() const { return 0; }  // 0x805007C0

}  // namespace MP
