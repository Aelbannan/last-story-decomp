#ifndef ATN_CHUNKFILE_H
#define ATN_CHUNKFILE_H

#include "boost/function.h"

namespace atn {

// Start of each section of a binary file. The class name is in the RTTI of the callback of LoadModel (0x80755D80).
struct ChunkHeader {
    unsigned int mType;     // +0x00: four letters, 'modl'; 'fixd' once the offsets of the file are pointers
    unsigned int mUnk04[3];  // +0x04
};

// Turns the offsets in a loaded file into pointers, sizeof 4. The class name is descriptive.
class ChunkFile {
public:
    // Gets the user argument, the header of a section and its data.
    typedef boost::function<void(void*, const ChunkHeader*, void*)> Callback;

    ChunkFile();                                                                    // 0x804714A4
    void fn_804714B0(char* buffer, unsigned int size, Callback callback, void* arg);  // 0x804714B0

private:
    char* mBuffer;  // +0x00
};

// The first section of a loaded file; it follows the header of the file. The name is descriptive.
template <class T>
inline T* GetFirstChunk(char* buffer) {
    return (T*)((ChunkHeader*)buffer + 1);
}

} // namespace atn

#endif // ATN_CHUNKFILE_H
