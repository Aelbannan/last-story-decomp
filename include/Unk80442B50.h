#ifndef UNK80442B50_H
#define UNK80442B50_H

#include "atn/XSFFile.h"

// Entry in the directory of a chunk file, sizeof 0x10. The names are descriptive.
struct ChunkEntry {
    int mId;             // +0x00
    int mUnk04;          // +0x04
    char* mData;         // +0x08, in the file an offset (0x80442B50)
    unsigned int mSize;  // +0x0C
};

// The directory of a chunk file. The names are descriptive.
struct ChunkDirectory {
    unsigned int mNum;       // +0x00
    unsigned int mRelocation;  // +0x04, offset of the list of the pointers
    ChunkEntry mEntries[1];  // +0x08, mNum entries
};

// List of the pointers in a chunk file. The names are descriptive.
struct ChunkRelocation {
    unsigned int mNum;         // +0x00
    unsigned int mUnk04;       // +0x04, offset of the word that Unk80442B50::mUnk18 points to
    unsigned int mOffsets[1];  // +0x08, mNum offsets of words that hold an offset
};

// Start of a chunk file. The offsets are relative to the word they are in.
struct ChunkFileHeader {
    unsigned int mMagic;     // +0x00
    unsigned int mUnk04[2];  // +0x04
    unsigned int mUnk0C;     // +0x0C, bit flags (0x8043FA08)
    unsigned int mUnk10;     // +0x10
    int mDirectory;          // +0x14, offset of the directory
    int mUnk18;              // +0x18
    unsigned int mUnk1C;     // +0x1C
};

// Chunk file in memory, a member of the readers (0x8043F5C4, 0x8043FA08), sizeof 0x20. The names of the members are
// descriptive.
class Unk80442B50 {
public:
    Unk80442B50(char* buffer, unsigned int magic);  // 0x80442B50
    ~Unk80442B50();                                 // 0x80442E64

    int fn_80442EA4() const;                                           // 0x80442EA4: gives mIsSwapped
    unsigned int fn_80442EAC() const;                                  // 0x80442EAC: number of chunks
    const ChunkEntry* fn_80442ECC(int id, unsigned int index) const;  // 0x80442ECC: null if there is none

    void RelocateSwapped();  // inlined in 0x80442B50, the name is descriptive

    int mIsValid;                // +0x00
    int mIsSwapped;              // +0x04, the file has the other byte order
    unsigned int mMagic;         // +0x08
    ChunkFileHeader* mHeader;    // +0x0C
    ChunkDirectory* mDirectory;  // +0x10
    ChunkRelocation* mRelocation;  // +0x14
    unsigned int* mUnk18;        // +0x18
    char* mUnk1C;                // +0x1C
};

// Turn the byte order of a word. The game has two forms in the readers: unsigned numbers use atn::SwapEndian(), all other
// types this one. The name is descriptive.
inline unsigned int ReverseBytes(unsigned int value) {
    value = __rlwinm(value, 8, 24, 31) | __rlwinm(value, 24, 0, 7) | __rlwinm(value, 24, 16, 23) |
            __rlwinm(value, 8, 8, 15);
    return value;
}

// Write a number with the other byte order; inlined in the readers of all chunk files. The names are descriptive.
inline void WriteSwapped(unsigned int value, unsigned int* result) {
    *result = atn::SwapEndian(value);
}

template <class T>
inline void WriteSwapped(T value, T* result) {
    *(unsigned int*)result = ReverseBytes(*(unsigned int*)&value);
}

#endif  // UNK80442B50_H
