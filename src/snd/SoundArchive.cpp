// nw4r::snd::SoundArchive implementation (retail snd_SoundArchive.cpp).
#include "snd/SoundArchive.h"

extern "C" {
unsigned long strlen(const char* str);
char* strncpy(char* dst, const char* src, unsigned long num);
char* strncat(char* dst, const char* src, unsigned long num);
int sprintf(char* dst, const char* fmt, ...);
const char* strrchr(const char* str, int ch);
extern unsigned long* lbl_8087EE88;
extern char* lbl_8087EE8C;
}

namespace nw4r {
namespace snd {

void SoundArchive::Setup(detail::SoundArchiveFileReader* pReader) {
    if (pReader == NULL) {
#line 75
        nw4r::db::Panic("snd_SoundArchive.cpp", __LINE__,
                        "NW4R:Pointer must not be NULL (fileReader)");
    }
    mFileReader = pReader;
}

void SoundArchive::Shutdown() {
    mFileReader = NULL;
    mExtFileRoot[0] = '/';
    mExtFileRoot[1] = '\0';
}

u32 SoundArchive::GetPlayerCount() const {
    return mFileReader->GetPlayerCount();
}

u32 SoundArchive::GetGroupCount() const {
    return mFileReader->GetGroupCount();
}

const char* SoundArchive::GetSoundLabelString(u32 id) const {
    return mFileReader->GetSoundLabelString(id);
}

u32 SoundArchive::ConvertLabelStringToSoundId(const char* pLabel) const {
    return mFileReader->ConvertLabelStringToSoundId(pLabel);
}

u32 SoundArchive::ConvertLabelStringToGroupId(const char* pLabel) const {
    return mFileReader->ConvertLabelStringToGroupId(pLabel);
}

u32 SoundArchive::GetSoundUserParam(u32 id) const {
    return mFileReader->GetSoundUserParam(id);
}

SoundType SoundArchive::GetSoundType(u32 id) const {
    return mFileReader->GetSoundType(id);
}

bool SoundArchive::ReadSoundInfo(u32 id, SoundInfo* pInfo) const {
    return mFileReader->ReadSoundInfo(id, pInfo);
}

bool SoundArchive::ReadSeqSoundInfo(u32 id, SeqSoundInfo* pInfo) const {
    return mFileReader->ReadSeqSoundInfo(id, pInfo);
}

bool SoundArchive::detail_ReadStrmSoundInfo(u32 id,
                                            StrmSoundInfo* pInfo) const {
    return mFileReader->ReadStrmSoundInfo(id, pInfo);
}

bool SoundArchive::detail_ReadWaveSoundInfo(u32 id,
                                            WaveSoundInfo* pInfo) const {
    return mFileReader->ReadWaveSoundInfo(id, pInfo);
}

bool SoundArchive::ReadPlayerInfo(u32 id, PlayerInfo* pInfo) const {
    return mFileReader->ReadPlayerInfo(id, pInfo);
}

bool SoundArchive::ReadSoundArchivePlayerInfo(
    SoundArchivePlayerInfo* pInfo) const {
    return mFileReader->ReadSoundArchivePlayerInfo(pInfo);
}

bool SoundArchive::detail_ReadSound3DParam(u32 id,
                                           Sound3DParam* pParam) const {
    return mFileReader->ReadSound3DParam(id, pParam);
}

bool SoundArchive::ReadBankInfo(u32 id, BankInfo* pInfo) const {
    return mFileReader->ReadBankInfo(id, pInfo);
}

bool SoundArchive::detail_ReadGroupInfo(u32 id, GroupInfo* pInfo) const {
    return mFileReader->ReadGroupInfo(id, pInfo);
}

bool SoundArchive::detail_ReadGroupItemInfo(u32 groupId, u32 itemId,
                                            GroupItemInfo* pInfo) const {
    return mFileReader->ReadGroupItemInfo(groupId, itemId, pInfo);
}

u32 SoundArchive::detail_GetFileCount() const {
    return mFileReader->GetFileCount();
}

bool SoundArchive::detail_ReadFileInfo(u32 id, FileInfo* pInfo) const {
    return mFileReader->ReadFileInfo(id, pInfo);
}

bool SoundArchive::detail_ReadFilePos(u32 fileId, u32 posId,
                                     FilePos* pPos) const {
    return mFileReader->ReadFilePos(fileId, posId, pPos);
}

ut::FileStream* SoundArchive::detail_OpenFileStream(u32 id,
                                                    ut::SndBuffer pBuffer,
                                                    int bufferSize) const {
    FileInfo fileInfo;
    if (!mFileReader->ReadFileInfo(id, &fileInfo)) {
        return NULL;
    }

    const char* extFilePath = fileInfo.extFilePath;
    u32 fileSize = fileInfo.fileSize;
    if (extFilePath != NULL) {
        if ((lbl_8087EE88[id >> 5] & (1UL << (id & 31))) != 0) {
            char path[FILE_PATH_MAX];
            const char* slashPos = strrchr(extFilePath, '/');
            if (slashPos != NULL) {
                sprintf(path, "%s%s", lbl_8087EE8C, slashPos);
            } else {
                sprintf(path, "%s/%s", lbl_8087EE8C, extFilePath);
            }

            if (path[0] == '/') {
                return OpenExtStream(pBuffer, bufferSize, path, 0,
                                     fileSize);
            }

            unsigned long pathLen = strlen(path);
            unsigned long rootLen = strlen(mExtFileRoot);
            if (pathLen + rootLen >= FILE_PATH_MAX) {
#line 366
                nw4r::db::Warning("snd_SoundArchive.cpp", __LINE__,
                                  "Too long file path \"%s/%s\"", mExtFileRoot,
                                  path);
                return NULL;
            }

            char extPath[FILE_PATH_MAX];
            strncpy(extPath, mExtFileRoot, rootLen + 1);
            strncat(extPath, path, pathLen + 1);
            return OpenExtStream(pBuffer, bufferSize, extPath, 0,
                                 fileSize);
        }

        if (extFilePath[0] == '/') {
            return OpenExtStream(pBuffer, bufferSize, extFilePath, 0,
                                 fileSize);
        }

        unsigned long pathLen = strlen(extFilePath);
        unsigned long rootLen = strlen(mExtFileRoot);
        if (pathLen + rootLen >= FILE_PATH_MAX) {
#line 366
            nw4r::db::Warning("snd_SoundArchive.cpp", __LINE__,
                              "Too long file path \"%s/%s\"", mExtFileRoot,
                              extFilePath);
            return NULL;
        }

        char path[FILE_PATH_MAX];
        strncpy(path, mExtFileRoot, rootLen + 1);
        strncat(path, extFilePath, pathLen + 1);
        return OpenExtStream(pBuffer, bufferSize, path, 0, fileSize);
    }

    FilePos filePos;
    if (!mFileReader->ReadFilePos(id, 0, &filePos)) {
        return NULL;
    }

    GroupInfo groupInfo;
    if (!mFileReader->ReadGroupInfo(filePos.groupId, &groupInfo)) {
        return NULL;
    }

    GroupItemInfo itemInfo;
    if (!mFileReader->ReadGroupItemInfo(filePos.groupId, filePos.index,
                                        &itemInfo)) {
        return NULL;
    }

    u32 offset = groupInfo.offset + itemInfo.offset;
    u32 size = itemInfo.size;
    const char* groupExtPath = groupInfo.extFilePath;

    if (groupExtPath == NULL) {
        return OpenStream(pBuffer, bufferSize, offset, size);
    }

    if (groupExtPath[0] == '/') {
        return OpenExtStream(pBuffer, bufferSize, groupExtPath, offset, size);
    }

    unsigned long pathLen = strlen(groupExtPath);
    unsigned long rootLen = strlen(mExtFileRoot);
    if (pathLen + rootLen >= FILE_PATH_MAX) {
#line 366
        nw4r::db::Warning("snd_SoundArchive.cpp", __LINE__,
                          "Too long file path \"%s/%s\"", mExtFileRoot,
                          groupExtPath);
        return NULL;
    }

    char path[FILE_PATH_MAX];
    strncpy(path, mExtFileRoot, rootLen + 1);
    strncat(path, groupExtPath, pathLen + 1);
    return OpenExtStream(pBuffer, bufferSize, path, offset, size);
}

void SoundArchive::SetExternalFileRoot(const char* pExtFileRoot) {
    unsigned long length = strlen(pExtFileRoot);
    unsigned long nullPos = length;

    if (pExtFileRoot[length - 1] != '/') {
        mExtFileRoot[length] = '/';
        nullPos = length + 1;
    }

    if (nullPos >= FILE_PATH_MAX) {
#line 388
        nw4r::db::Panic("snd_SoundArchive.cpp", __LINE__,
                        "NW4R:Failed assertion nullPos < FILE_PATH_MAX");
    }

    mExtFileRoot[nullPos] = '\0';
    strncpy(mExtFileRoot, pExtFileRoot, length);
}

}  // namespace snd
}  // namespace nw4r
