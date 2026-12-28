#pragma once
#ifndef ATN_DXTCOMPRESS_H
#define ATN_DXTCOMPRESS_H


// Makes DXT1 blocks from pixels in the order red, green, blue, alpha.
void EncodeDxt1(const unsigned char* pixels, int width, int height, unsigned char* blocks);  // 0x8006945C, name descriptive

#endif  // ATN_DXTCOMPRESS_H
