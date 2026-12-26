#include "Unk80442B50.h"

#include <stddef.h>

// Byte order of the processor, the names are unknown.
extern "C" int fn_8006969C();  // 0x8006969C: is it big endian
extern "C" int fn_800696B4();  // 0x800696B4: is it little endian

// All names but the addresses are descriptive.

enum ByteOrder {
    ORDER_LITTLE = 0,
    ORDER_BIG = 1,
    ORDER_UNKNOWN = 2
};

static inline ByteOrder GetByteOrder(unsigned int fileMagic, unsigned int magic) {
    if (fileMagic == magic) {
        return ORDER_LITTLE;
    }
    if (fileMagic == atn::SwapEndian(magic)) {
        return ORDER_BIG;
    }
    return ORDER_UNKNOWN;
}

// Address that an offset in the file stands for. It is relative to the place of the offset itself, which is a member of
// the structure at base or the word at base.
static inline char* GetTarget(char* base, int offset, size_t position = 0) {
    return base + offset + position;
}

// 0x80442B50
Unk80442B50::Unk80442B50(char* buffer, unsigned int magic)
    : mIsValid(0),
      mIsSwapped(0),
      mMagic(magic),
      mHeader((ChunkFileHeader*)buffer),
      mDirectory(0),
      mRelocation(0),
      mUnk18(0),
      mUnk1C(0) {
    ByteOrder order = GetByteOrder(mHeader->mMagic, mMagic);
    if ((fn_800696B4() && order == ORDER_LITTLE) || (fn_8006969C() && order == ORDER_BIG)) {
        mDirectory = (ChunkDirectory*)GetTarget((char*)mHeader, mHeader->mDirectory,
                                                offsetof(ChunkFileHeader, mDirectory));
        mRelocation =
            (ChunkRelocation*)GetTarget((char*)mDirectory, mDirectory->mRelocation,
                                        offsetof(ChunkDirectory, mRelocation));
        mUnk18 = (int*)GetTarget((char*)mRelocation, mRelocation->mUnk04, offsetof(ChunkRelocation, mUnk04));
        mUnk1C = GetTarget((char*)mUnk18, *mUnk18);
        int* offset = mRelocation->mOffsets;
        unsigned int num = mRelocation->mNum;
        for (unsigned int i = 0; i < num; i++, offset++) {
            int* pointer = (int*)GetTarget((char*)offset, *offset);
            if (*pointer != 0) {
                *pointer = (int)GetTarget((char*)pointer, *pointer);
            }
        }
        mIsValid = 1;
    } else {
        mIsSwapped = 1;
        mDirectory = (ChunkDirectory*)GetTarget((char*)mHeader, atn::SwapEndian(mHeader->mDirectory),
                                                offsetof(ChunkFileHeader, mDirectory));
        mRelocation = (ChunkRelocation*)GetTarget((char*)mDirectory, atn::SwapEndian(mDirectory->mRelocation),
                                                  offsetof(ChunkDirectory, mRelocation));
        mUnk18 = (int*)GetTarget((char*)mRelocation, atn::SwapEndian(mRelocation->mUnk04),
                                 offsetof(ChunkRelocation, mUnk04));
        mUnk1C = GetTarget((char*)mUnk18, atn::SwapEndian(*mUnk18));
        int* offset = mRelocation->mOffsets;
        unsigned int num = atn::SwapEndian(mRelocation->mNum);
        for (unsigned int i = 0; i < num; i++, offset++) {
            WriteSwapped(*offset, offset);
            int* pointer = (int*)GetTarget((char*)offset, *offset);
            if (*pointer != 0) {
                *pointer = (int)GetTarget((char*)pointer, atn::SwapEndian(*pointer));
            }
        }
        WriteSwapped(mHeader->mMagic, &mHeader->mMagic);
        WriteSwapped(mHeader->mUnk04[0], &mHeader->mUnk04[0]);
        WriteSwapped(mHeader->mUnk04[1], &mHeader->mUnk04[1]);
        WriteSwapped(mHeader->mUnk0C, &mHeader->mUnk0C);
        WriteSwapped(mHeader->mUnk10, &mHeader->mUnk10);
        WriteSwapped(mHeader->mDirectory, &mHeader->mDirectory);
        WriteSwapped(mHeader->mUnk18[0], &mHeader->mUnk18[0]);
        WriteSwapped(mHeader->mUnk18[1], &mHeader->mUnk18[1]);
        WriteSwapped(mDirectory->mNum, &mDirectory->mNum);
        WriteSwapped(mDirectory->mRelocation, &mDirectory->mRelocation);
        ChunkEntry* entry = mDirectory->mEntries;
        for (unsigned int i = 0; i < mDirectory->mNum; i++, entry++) {
            WriteSwapped(entry->mId, &entry->mId);
            WriteSwapped(entry->mSize, &entry->mSize);
        }
        WriteSwapped(*mUnk18, mUnk18);
        mIsValid = 1;
    }
}

// 0x80442E64
Unk80442B50::~Unk80442B50() {}

// 0x80442EA4
int Unk80442B50::fn_80442EA4() const {
    return mIsSwapped;
}

// 0x80442EAC
unsigned int Unk80442B50::fn_80442EAC() const {
    return mIsValid ? mDirectory->mNum : 0;
}

// 0x80442ECC
const ChunkEntry* Unk80442B50::fn_80442ECC(int id, unsigned int index) const {
    const ChunkEntry* entry = mDirectory->mEntries;
    unsigned int count = 0;
    for (unsigned int i = 0; i < mDirectory->mNum; i++, entry++) {
        if (entry->mId == id) {
            if (count == index) {
                return entry;
            }
            count++;
        }
    }
    return 0;
}
