#pragma once
#ifndef UNK80068DB0_H
#define UNK80068DB0_H


// Makes DXT1 blocks from pixels in the order red, green, blue, alpha.
extern "C" void fn_8006945C(const unsigned char* pixels, int width, int height, unsigned char* blocks);

#endif  // UNK80068DB0_H
