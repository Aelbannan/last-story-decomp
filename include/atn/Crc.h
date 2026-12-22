#pragma once
#ifndef ATN_CRC_H
#define ATN_CRC_H

namespace atn {

// 0x800DC6B4, name from LastWorld_tools.rso. Names inside many game files are stored as this value.
unsigned int crc32(const char* text);

}  // namespace atn

#endif  // ATN_CRC_H
