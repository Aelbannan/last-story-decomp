#include "MP/func_request_game_start.h"

namespace MP {

int func_request_game_start::GetPayloadSize() const { return 0; }  // 0x80500768
int func_request_game_start::GetMessageId() const { return 59; }  // 0x80500770
int func_request_game_start::GetFlag() const { return 0; }  // 0x80500778

}  // namespace MP
