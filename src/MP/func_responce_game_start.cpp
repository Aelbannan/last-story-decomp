#include "MP/func_responce_game_start.h"

namespace MP {

int func_responce_game_start::GetPayloadSize() const { return 0; }  // 0x80500750
int func_responce_game_start::GetMessageId() const { return 60; }  // 0x80500758
int func_responce_game_start::GetFlag() const { return 0; }  // 0x80500760

}  // namespace MP
