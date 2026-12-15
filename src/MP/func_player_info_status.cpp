#include "MP/func_player_info_status.h"

extern "C" unsigned char* memcpy(unsigned char* dst, const unsigned char* src, unsigned int size);
extern "C" unsigned char* memset(unsigned char* dst, int value, unsigned int size);

namespace MP {

int func_player_info_status::Deserialize(unsigned char* dst, unsigned char* arg, unsigned char** cursor, unsigned int mode) {
    if (mode == 1 && *cursor != 0) {
        memcpy(&dst[0x00], *cursor, 4);
        *cursor += 4;
        memcpy(&dst[0x04], *cursor, 4);
        *cursor += 4;
        memcpy(&dst[0x08], *cursor, 4);
        *cursor += 4;
        memcpy(&dst[0x0C], *cursor, 4);
        *cursor += 4;
        memcpy(&dst[0x10], *cursor, 4);
        *cursor += 4;
        memcpy(&dst[0x14], *cursor, 4);
        *cursor += 4;
        memcpy(&dst[0x18], *cursor, 4);
        *cursor += 4;
        memcpy(&dst[0x1C], *cursor, 4);
        *cursor += 4;
        memcpy(&dst[0x20], *cursor, 4);
        *cursor += 4;
        memset(&dst[0x24], 0, 0x20);
        memcpy(&dst[0x44], *cursor, 0x10);
        *cursor += 0x10;
        memcpy(&dst[0x54], *cursor, 8);
        *cursor += 8;
        memset(&dst[0x5C], 0, 0x20);
    } else {
        int size = GetPayloadSize();
        *cursor += size;
        return size;
    }
}  // 0x80500B80

int func_player_info_status::GetPayloadSize() const { return 60; }  // 0x80500D14

void func_player_info_status::Serialize(unsigned char* dst, const unsigned char* src) {
    if (src != 0) {
        memcpy(&dst[0x00], &src[0x00], 4);
        memcpy(&dst[0x04], &src[0x04], 4);
        memcpy(&dst[0x08], &src[0x08], 4);
        memcpy(&dst[0x0C], &src[0x0C], 4);
        memcpy(&dst[0x10], &src[0x10], 4);
        memcpy(&dst[0x14], &src[0x14], 4);
        memcpy(&dst[0x18], &src[0x18], 4);
        memcpy(&dst[0x1C], &src[0x1C], 4);
        memcpy(&dst[0x20], &src[0x20], 4);
        memcpy(&dst[0x24], &src[0x44], 0x10);
        memcpy(&dst[0x34], &src[0x54], 8);
    }
}  // 0x80500D1C


int func_player_info_status::GetMessageId() const { return 22; }  // 0x80500E08
int func_player_info_status::GetFlag() const { return 1; }  // 0x80500E10

}  // namespace MP
