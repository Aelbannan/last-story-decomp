#pragma once
#ifndef ATN_NODECHUNK_H
#define ATN_NODECHUNK_H

namespace atn {

// Node of a model file, given to the node callbacks. Only the member used so far is listed.
class NodeChunk {
public:
    unsigned char mUnk00[0x10];  // +0x00
    const char* mName;           // +0x10, compared with "head" at 0x802CFEAC
};

}  // namespace atn

#endif  // ATN_NODECHUNK_H
