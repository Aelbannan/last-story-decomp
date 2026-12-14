#include "MP/func_sync_complete.h"

namespace MP {

int func_sync_complete::GetPayloadSize() const { return 0; }  // 0x80500798
int func_sync_complete::GetMessageId() const { return 56; }  // 0x805007A0
int func_sync_complete::GetFlag() const { return 0; }  // 0x805007A8

}  // namespace MP
