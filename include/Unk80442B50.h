#ifndef UNK80442B50_H
#define UNK80442B50_H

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
    int mUnk04;              // +0x04
    ChunkEntry mEntries[1];  // +0x08, mNum entries
};

// Start of a chunk file. The offsets are relative to the word they are in.
struct ChunkFileHeader {
    unsigned int mMagic;  // +0x00
    int mUnk04[2];        // +0x04
    unsigned int mUnk0C;  // +0x0C, bit flags (0x8043FA08)
    int mUnk10;           // +0x10
    int mDirectory;       // +0x14, offset of the directory
};

// Chunk file in memory, a member of the readers (0x8043F5C4, 0x8043FA08), sizeof 0x20. The names of the members are
// descriptive. The functions are at 0x80442B50-0x80442F10 and have no source yet.
class Unk80442B50 {
public:
    Unk80442B50(char* buffer, unsigned int magic);  // 0x80442B50
    ~Unk80442B50();                                 // 0x80442E64

    int fn_80442EA4() const;                                           // 0x80442EA4: gives mIsSwapped
    unsigned int fn_80442EAC() const;                                  // 0x80442EAC: number of chunks
    const ChunkEntry* fn_80442ECC(int id, unsigned int index) const;  // 0x80442ECC: null if there is none

    int mIsValid;                // +0x00
    int mIsSwapped;              // +0x04, the file has the other byte order
    unsigned int mMagic;         // +0x08
    ChunkFileHeader* mHeader;    // +0x0C
    ChunkDirectory* mDirectory;  // +0x10
    unsigned int* mUnk14;        // +0x14
    int* mUnk18;                 // +0x18
    char* mUnk1C;                // +0x1C
};

#endif  // UNK80442B50_H
