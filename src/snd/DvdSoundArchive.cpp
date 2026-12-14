// nw4r::snd::DvdSoundArchive implementation (retail snd_DvdSoundArchive.cpp).
#include "snd/DvdSoundArchive.h"

inline nw4r::ut::SndBuffer operator new(unsigned long size,
                                       nw4r::ut::SndBuffer ptr) {
    return ptr;
}

extern "C" {
unsigned long strlen(const char* str);
char* strncpy(char* dst, const char* src, unsigned long num);

s32 DVDConvertPathToEntrynum(const char* path);
int DVDFastOpen(s32 entrynum, DVDFileInfo* fileInfo);
void DVDClose(DVDFileInfo* fileInfo);
s32 DVDReadAsyncPrio(DVDFileInfo* fileInfo, nw4r::ut::SndBuffer addr, s32 length,
                     u32 offset, DVDCBCallback callback, s32 prio);
s32 DVDReadPrio(DVDFileInfo* fileInfo, nw4r::ut::SndBuffer addr, s32 length,
                u32 offset, s32 prio);

void fn_80046228();
void fn_80046398(s32 result, DVDFileInfo* fileInfo);

extern s32 lbl_8087EE80;
extern s32 lbl_8087EE84;
}

namespace nw4r {
namespace snd {

bool DvdSoundArchive::Open(const char* pPath) {
    s32 entryNum = DVDConvertPathToEntrynum(pPath);
    if (entryNum < 0) {
#line 107
        nw4r::db::Warning("snd_DvdSoundArchive.cpp", __LINE__,
                          "Cannot find file %s\n", pPath);
        return false;
    }

    if (!DVDFastOpen(entryNum, &mFileInfo)) {
#line 78
        nw4r::db::Warning("snd_DvdSoundArchive.cpp", __LINE__,
                          "Cannot open file %d\n", entryNum);
        return false;
    }

    mOpen = true;

    if (!LoadFileHeader()) {
#line 86
        nw4r::db::Warning("snd_DvdSoundArchive.cpp", __LINE__,
                          "Cannot load header\n");
        return false;
    }

    int length = (int)strlen(pPath);
    int i;
    for (i = length - 1; i >= 0; --i) {
        if (pPath[i] == '/' || pPath[i] == '\\') {
            break;
        }
    }

    if (i < 0) {
        return true;
    }

    if (i >= FILE_PATH_MAX) {
#line 123
        nw4r::db::Panic("snd_DvdSoundArchive.cpp", __LINE__,
                        "NW4R:Failed assertion i < FILE_PATH_MAX");
    }

    if (i >= FILE_PATH_MAX) {
        return false;
    }

    char path[FILE_PATH_MAX];
    strncpy(path, pPath, (unsigned long)i);
    path[i] = '\0';
    SetExternalFileRoot(path);
    return true;
}

void DvdSoundArchive::Close() {
    if (mOpen) {
        DVDClose(&mFileInfo);
        mOpen = false;
    }
    Shutdown();
}

ut::FileStream* DvdSoundArchive::OpenStream(ut::SndBuffer pBuffer, int size,
                                            u32 offset, u32 length) const {
    if (!mOpen) {
        return NULL;
    }

    if ((unsigned long)size < sizeof(DvdFileStream)) {
        return NULL;
    }

    if (pBuffer != NULL) {
        DvdFileStream* stream = new (pBuffer) DvdFileStream(&mFileInfo, false);
        stream->mOffset = offset;
        stream->mSize = length;
        if (length > stream->ut::DvdLockedFileStream::GetSize()) {
#line 374
            nw4r::db::Panic("snd_DvdSoundArchive.cpp", __LINE__, "NW4R:Failed assertion mSize <= ut::DvdLockedFileStream::GetSize()");
        }
        stream->ut::DvdLockedFileStream::Seek((s32)stream->mOffset,
                                              ut::FileStream::SEEK_ORIGIN_BEG);
    }
    return static_cast<ut::FileStream*>(pBuffer);
}

ut::FileStream* DvdSoundArchive::OpenExtStream(ut::SndBuffer pBuffer,
                                               int size,
                                               const char* pExtPath,
                                               u32 offset,
                                               u32 length) const {
    if (!mOpen) {
        return NULL;
    }

    if ((unsigned long)size < sizeof(DvdFileStream)) {
        return NULL;
    }

    s32 entryNum = DVDConvertPathToEntrynum(pExtPath);
    if (entryNum < 0) {
#line 174
        nw4r::db::Warning("snd_DvdSoundArchive.cpp", __LINE__,
                          "OpenExtStream: Cannot open file \"%s\"", pExtPath);
        return NULL;
    }

    if (pBuffer != NULL) {
        DvdFileStream* stream = new (pBuffer) DvdFileStream(entryNum);
        stream->mOffset = offset;
        stream->mSize = length;
        if (length > stream->ut::DvdLockedFileStream::GetSize()) {
#line 364
            nw4r::db::Panic("snd_DvdSoundArchive.cpp", __LINE__, "NW4R:Failed assertion mSize <= ut::DvdLockedFileStream::GetSize()");
        }
        stream->ut::DvdLockedFileStream::Seek((s32)stream->mOffset,
                                              ut::FileStream::SEEK_ORIGIN_BEG);
    }
    return static_cast<ut::FileStream*>(pBuffer);
}


int DvdSoundArchive::detail_GetRequiredStreamBufferSize() const {
    return (int)sizeof(DvdFileStream);
}

bool DvdSoundArchive::LoadFileHeader() {
    if (!mOpen) {
#line 198
        nw4r::db::Panic("snd_DvdSoundArchive.cpp", __LINE__,
                        "NW4R:Failed assertion mOpen");
    }

    char buffer[64 + 32];
    ut::SndBuffer alignedBuffer = ut::RoundUp(buffer, 32);
    DVDReadAsyncPrio(&mFileInfo, alignedBuffer, 64, 0, fn_80046398, 2);

    lbl_8087EE80 = 0;
    while (lbl_8087EE80 == 0) {
        fn_80046228();
    }

    if (lbl_8087EE84 != 64) {
#line 232
        nw4r::db::Warning("snd_DvdSoundArchive.cpp", __LINE__,
                          "DvdSoundArchive::LoadFileHeader cannot read file.\n");
        return false;
    }

    mFileReader.Init(alignedBuffer);
    Setup(&mFileReader);
    return true;
}

bool DvdSoundArchive::LoadHeader(ut::SndBuffer pBuffer, u32 size) {
    if (!mOpen) {
#line 254
        nw4r::db::Panic("snd_DvdSoundArchive.cpp", __LINE__,
                        "NW4R:Failed assertion mOpen");
    }

    u32 infoSize = mFileReader.GetInfoChunkSize();
    if (size < infoSize) {
#line 264
        nw4r::db::Warning("snd_DvdSoundArchive.cpp", __LINE__, "DvdSoundArchive::LoadHeader buffer size is too small.\n");
        return false;
    }

    DVDReadAsyncPrio(&mFileInfo, pBuffer, (s32)infoSize,
                     mFileReader.GetInfoChunkOffset(), fn_80046398, 2);

    lbl_8087EE80 = 0;
    while (lbl_8087EE80 == 0) {
        fn_80046228();
    }

    if (lbl_8087EE84 != (s32)infoSize) {
#line 293
        nw4r::db::Warning("snd_DvdSoundArchive.cpp", __LINE__,
                          "DvdSoundArchive::LoadHeader cannot read file.\n");
        return false;
    }

    mFileReader.SetInfoChunk(pBuffer, infoSize);
    return true;
}

bool DvdSoundArchive::LoadLabelStringData(ut::SndBuffer pBuffer, u32 size) {
    if (!mOpen) {
#line 314
        nw4r::db::Panic("snd_DvdSoundArchive.cpp", __LINE__,
                        "NW4R:Failed assertion mOpen");
    }

    u32 symbolSize = mFileReader.GetLabelStringChunkSize();
    if (size < symbolSize) {
#line 324
        nw4r::db::Warning("snd_DvdSoundArchive.cpp", __LINE__, "DvdSoundArchive::LoadLabelStringData buffer size is too small.");
        return false;
    }

    s32 readSize = DVDReadPrio(&mFileInfo, pBuffer, (s32)symbolSize,
                               mFileReader.GetLabelStringChunkOffset(), 2);
    if (readSize != (s32)symbolSize) {
#line 339
        nw4r::db::Warning("snd_DvdSoundArchive.cpp", __LINE__, "DvdSoundArchive::LoadLabelStringData cannot read file.\n");
        return false;
    }

    mFileReader.SetStringChunk(pBuffer, symbolSize);
    return true;
}

s32 DvdSoundArchive::DvdFileStream::Read(ut::SndBuffer pDst, u32 size) {
    if (((unsigned long)pDst & 31UL) != 0) {
#line 381
        nw4r::db::Panic("snd_DvdSoundArchive.cpp", __LINE__,
                        "NW4R:Alignment Error(0x%x)\n"
                        "buf must be aligned to 32 bytes boundary.",
                        (unsigned long)pDst);
    }

    if ((size & 31UL) != 0) {
#line 382
        nw4r::db::Panic("snd_DvdSoundArchive.cpp", __LINE__,
                        "NW4R:Alignment Error(0x%x)\n"
                        "length must be aligned to 32 bytes boundary.",
                        size);
    }

    u32 length = size;
    u32 position = mFilePosition.Tell();
    u32 limit = mOffset + mSize;
    if (position + length > limit) {
        length = (limit - position + 31UL) & ~31UL;
    }

    return ut::DvdLockedFileStream::Read(pDst, length);
}

void DvdSoundArchive::DvdFileStream::Seek(s32 offset, u32 origin) {
    s32 position;
    switch (origin) {
    case ut::FileStream::SEEK_ORIGIN_BEG:
        position = offset + (s32)mOffset;
        break;
    case ut::FileStream::SEEK_ORIGIN_CUR:
        position = offset + (s32)mFilePosition.Tell();
        break;
    case ut::FileStream::SEEK_ORIGIN_END:
        position = (s32)(mOffset + mSize) - offset;
        break;
    default:
#line 407
        nw4r::db::Panic("snd_DvdSoundArchive.cpp", __LINE__,
                        "Unsupported Seek origin");
        return;
    }

    if (position < (s32)mOffset) {
        position = (s32)mOffset;
    } else if (position > (s32)(mOffset + mSize)) {
        position = (s32)(mOffset + mSize);
    }

    ut::DvdLockedFileStream::Seek(position, ut::FileStream::SEEK_ORIGIN_BEG);
}

}  // namespace snd
}  // namespace nw4r
