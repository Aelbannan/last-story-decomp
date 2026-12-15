// nw4r::snd::SoundArchivePlayer (retail snd_SoundArchivePlayer.cpp).
// Only the functions below are implemented in this TU slice; the rest
// of the retail TU (Setup/Shutdown, sound preparation, player heap
// creation) is left for a later pass.
#include "nw4r/snd/snd_SoundArchivePlayer.h"

#include <new>

#include <nw4r/snd/snd_Bank.h>
#include <nw4r/snd/snd_BasicSound.h>
#include <nw4r/snd/snd_DisposeCallbackManager.h>
#include <nw4r/snd/snd_ExternalSoundPlayer.h>
#include <nw4r/snd/snd_MmlParser.h>
#include <nw4r/snd/snd_MmlSeqTrack.h>
#include <nw4r/snd/snd_PlayerHeap.h>
#include <nw4r/snd/snd_SeqFile.h>
#include <nw4r/snd/snd_SeqPlayer.h>
#include <nw4r/snd/snd_SoundArchiveLoader.h>
#include <nw4r/snd/snd_SoundActor.h>
#include <nw4r/snd/snd_SoundHandle.h>
#include <nw4r/snd/snd_SoundPlayer.h>
#include <nw4r/snd/snd_SoundSystem.h>
#include <nw4r/snd/snd_SoundThread.h>
#include <nw4r/snd/snd_StrmPlayer.h>
#include <nw4r/snd/snd_WaveFile.h>
#include <nw4r/snd/snd_WsdFile.h>
#include <nw4r/snd/snd_debug.h>
#include <nw4r/ut/ut_FileStream.h>
#include <nw4r/ut/ut_algorithm.h>
#include <revolution/OS.h>

extern "C" const char lbl_80762810[];
extern "C" const char lbl_807971F4[];
extern "C" const char lbl_807971DC[];
extern "C" const char lbl_807971B4[];
extern "C" const char lbl_8079719C[];
extern "C" const char lbl_80797174[];
extern "C" const char lbl_8079715C[];
extern "C" const char lbl_80797134[];
extern "C" const char lbl_8079729C[];
extern "C" const char lbl_80797274[];
extern "C" const char lbl_8079725C[];
extern "C" const char lbl_80797234[];
extern "C" const char lbl_8079721C[];

#define SAP_PANIC(line, off) \
    nw4r::db::Panic(lbl_80762810, (line), lbl_80762810 + (off))
#define SAP_PANIC1(line, off, a) \
    nw4r::db::Panic(lbl_80762810, (line), lbl_80762810 + (off), (a))
#define SAP_PANIC2(line, off, a, b) \
    nw4r::db::Panic(lbl_80762810, (line), lbl_80762810 + (off), (a), (b))
#define SAP_PANIC3(line, off, a, b, c) \
    nw4r::db::Panic(lbl_80762810, (line), lbl_80762810 + (off), (a), (b), (c))
#define SAP_WARN(line, off) \
    nw4r::db::Warning(lbl_80762810, (line), lbl_80762810 + (off))
#define SAP_WARN1(line, off, a) \
    nw4r::db::Warning(lbl_80762810, (line), lbl_80762810 + (off), (a))
#define SAP_WARN2(line, off, a, b) \
    nw4r::db::Warning(lbl_80762810, (line), lbl_80762810 + (off), (a), (b))

namespace nw4r {
namespace snd {

SoundArchivePlayer::~SoundArchivePlayer() {
    detail::DisposeCallbackManager::GetInstance().UnregisterDisposeCallback(this);
}

u32 SoundArchivePlayer::GetRequiredStrmBufferSize(const SoundArchive* arc) {
    if (arc == NULL) {
#line 272
        nw4r::db::Panic(lbl_80762810, __LINE__, lbl_80762810 + 0x59);
    }

    SoundArchive::SoundArchivePlayerInfo info;
    u32 strmChannelCount = 0;
    if (arc->ReadSoundArchivePlayerInfo(&info)) {
        strmChannelCount = (u32)info.strmChannelCount;
    }
    return strmChannelCount * 0xA000;
}

const SoundArchive& SoundArchivePlayer::GetSoundArchive() const {
    (void)(mSoundArchive != NULL ||
           (SAP_PANIC(691, MSG_SETUP_NOT_COMPLETED), 0));
    return *mSoundArchive;
}

void SoundArchivePlayer::Update() {
    for (u32 playerId = 0; playerId < mSoundPlayerCount; playerId++) {
        GetSoundPlayer(playerId).Update();
    }

    mSeqSoundInstanceManager.SortPriorityList();
    mStrmSoundInstanceManager.SortPriorityList();
    mWaveSoundInstanceManager.SortPriorityList();
}


bool SoundArchivePlayer::Setup(const SoundArchive* arc, ut::SndBuffer buffer,
                               u32 size, ut::SndBuffer strmBuffer,
                               u32 strmBufferSize) {
    if (!SoundSystem::IsInitializedSoundSystem()) {
        SAP_PANIC(131, MSG_SOUND_SYSTEM_INIT);
    }
    if (!SoundSystem::IsInitializedSoundSystem()) {
        return false;
    }

    if (arc == NULL) {
        SAP_PANIC(137, MSG_ARC);
    }
    if (buffer == NULL) {
        SAP_PANIC(138, MSG_BUFFER);
    }
    if (strmBufferSize) {
        if (strmBuffer == NULL) {
            SAP_PANIC(140, MSG_STRM_BUFFER);
        }
    }

    if (strmBufferSize < GetRequiredStrmBufferSize(arc)) {
        SAP_PANIC(142, MSG_STRM_BUFFER_SIZE);
    }

    if (!SetupMram(arc, buffer, size)) {
        return false;
    }

    if (!SetupStrmBuffer(arc, strmBuffer, strmBufferSize)) {
        return false;
    }

    mSeqTrackAllocator = &mMmlSeqTrackAllocator;

    return true;
}

void SoundArchivePlayer::Shutdown() {
    mSoundArchive = NULL;
    mGroupTable = NULL;
    mFileTable = NULL;
    mFileManager = NULL;
    mSeqTrackAllocator = NULL;

    for (u32 playerId = 0; playerId < mSoundPlayerCount; playerId++) {
        mSoundPlayers[playerId].~SoundPlayer();
    }

    mSoundPlayerCount = 0;
    mSoundPlayers = NULL;

    mStrmBufferPool.Shutdown();

    if (mSetupBufferAddress != NULL) {
        {
            ut::SndBuffer pBuf = mSetupBufferAddress;
            u32 pSize = mSetupBufferSize;
            if (pBuf == NULL) {
                nw4r::db::Panic(lbl_8079729C, 86, lbl_80797274);
            }
            mSeqSoundInstanceManager.Destroy(pBuf, pSize);
        }
        {
            ut::SndBuffer pBuf = mSetupBufferAddress;
            u32 pSize = mSetupBufferSize;
            if (pBuf == NULL) {
                nw4r::db::Panic(lbl_8079725C, 86, lbl_80797234);
            }
            mStrmSoundInstanceManager.Destroy(pBuf, pSize);
        }
        {
            ut::SndBuffer pBuf = mSetupBufferAddress;
            u32 pSize = mSetupBufferSize;
            if (pBuf == NULL) {
                nw4r::db::Panic(lbl_8079721C, 86, lbl_807971F4);
            }
            mWaveSoundInstanceManager.Destroy(pBuf, pSize);
        }
        mMmlSeqTrackAllocator.Destroy(mSetupBufferAddress, mSetupBufferSize);

        mSetupBufferAddress = NULL;
        mSetupBufferSize = 0;
    }
}

u32 SoundArchivePlayer::GetRequiredMemSize(const SoundArchive* arc) {
    if (arc == NULL) {
        SAP_PANIC(210, MSG_ARC);
    }

    u32 size = 0;

    u32 playerCount = arc->GetPlayerCount();
    size += ut::RoundUp(sizeof(SoundPlayer) * playerCount, 4);

    for (u32 playerId = 0; playerId < playerCount; playerId++) {
        SoundArchive::PlayerInfo playerInfo;
        if (!arc->ReadPlayerInfo(playerId, &playerInfo)) {
            continue;
        }

        for (int i = 0; i < playerInfo.playableSoundCount; i++) {
            if (playerInfo.heapSize == 0) {
                continue;
            }

            size += ut::RoundUp(sizeof(detail::PlayerHeap), 4);
            size = ut::RoundUp(size, 32);
            size += ut::RoundUp(playerInfo.heapSize, 4);
        }
    }

    size += ut::RoundUp(sizeof(u32) + arc->GetGroupCount() * 8, 4);

    SoundArchive::SoundArchivePlayerInfo info;
    if (arc->ReadSoundArchivePlayerInfo(&info)) {
        size += ut::RoundUp(info.seqSoundCount * sizeof(detail::SeqSound), 4);
        size += ut::RoundUp(info.strmSoundCount * sizeof(detail::StrmSound), 4);
        size += ut::RoundUp(info.waveSoundCount * sizeof(detail::WaveSound), 4);
        size += ut::RoundUp(info.seqTrackCount * sizeof(detail::MmlSeqTrack), 4);
    }

    size += ut::RoundUp(sizeof(u32) + arc->detail_GetFileCount() * 8, 4);

    return size;
}

detail::PlayerHeap* SoundArchivePlayer::CreatePlayerHeap(
    ut::SndBuffer* buffer, ut::SndBuffer endp, u32 heapSize) {
    ut::SndBuffer ep = ut::RoundUp(ut::AddOffsetToPtr(*buffer, 32), 4);
    if (ut::ComparePtr(ep, endp) > 0) {
        return NULL;
    }

    ut::SndBuffer buf = *buffer;
    *buffer = ep;

    detail::PlayerHeap* playerHeap = new (buf) detail::PlayerHeap;
    *buffer = ut::RoundUp(*buffer, 32);

    ep = ut::RoundUp(ut::AddOffsetToPtr(*buffer, heapSize), 4);
    if (ut::ComparePtr(ep, endp) > 0) {
        return NULL;
    }

    buf = *buffer;
    *buffer = ep;

    bool result = playerHeap->Create(buf, heapSize);
    if (!result) {
        return NULL;
    }

    return playerHeap;
}

bool SoundArchivePlayer::SetupSoundPlayer(const SoundArchive* arc,
                                          ut::SndBuffer* buffer,
                                          ut::SndBuffer endp) {
    u32 playerCount = arc->GetPlayerCount();
    u32 requireSize = sizeof(SoundPlayer) * playerCount;

    ut::SndBuffer ep = ut::RoundUp(ut::AddOffsetToPtr(*buffer, requireSize), 4);

    if (ut::ComparePtr(ep, endp) > 0) {
        return false;
    }

    ut::SndBuffer buf = *buffer;
    *buffer = ep;

    mSoundPlayers = static_cast<SoundPlayer*>(buf);
    mSoundPlayerCount = playerCount;

    u8* ptr = static_cast<u8*>(buf);

    for (u32 playerId = 0; playerId < playerCount;
         playerId++, ptr += sizeof(SoundPlayer)) {
        SoundPlayer* player = new (ptr) SoundPlayer;

        SoundArchive::PlayerInfo playerInfo;
        if (!arc->ReadPlayerInfo(playerId, &playerInfo)) {
            continue;
        }

        player->SetPlayableSoundCount(playerInfo.playableSoundCount);

        if (!playerInfo.heapSize) {
            continue;
        }

        for (int i = 0; i < playerInfo.playableSoundCount; i++) {
            detail::PlayerHeap* playerHeap =
                CreatePlayerHeap(buffer, endp, playerInfo.heapSize);

            if (playerHeap == NULL) {
                SAP_WARN1(442, MSG_CREATE_PLAYER_HEAP, playerId);
            }
            if (!playerHeap) {
                return false;
            }

            player->detail_AppendPlayerHeap(playerHeap);
        }

        player->detail_SetPlayableSoundLimit(playerInfo.playableSoundCount);
    }

    return true;
}

SoundStartable::StartResult SoundArchivePlayer::detail_SetupSound(
    SoundHandle* pHandle, u32 id, bool hold, const StartInfo* pStartInfo) {
    return detail_SetupSoundImpl(pHandle, id, NULL, NULL, hold, pStartInfo);
}


bool SoundArchivePlayer::SetupMram(const SoundArchive* arc, ut::SndBuffer buffer,
                                   u32 size) {
    if (arc == NULL) {
        SAP_PANIC(304, MSG_ARC);
    }
    if (buffer == NULL) {
        SAP_PANIC(305, MSG_BUFFER);
    }
    if ((static_cast<u32>(ut::GetIntPtr(buffer)) & 3) != 0) {
        SAP_PANIC1(306, MSG_ALIGN_BUFFER, ut::GetIntPtr(buffer));
    }
    if (size < GetRequiredMemSize(arc)) {
        SAP_PANIC(307, MSG_MEM_SIZE);
    }

    u8* endp = static_cast<u8*>(buffer) + size;
    ut::SndBuffer buf = buffer;

    if (!SetupSoundPlayer(arc, &buf, endp)) {
        return false;
    }
    if (!CreateGroupAddressTable(arc, &buf, endp)) {
        return false;
    }
    if (!CreateFileAddressTable(arc, &buf, endp)) {
        return false;
    }

    SoundArchive::SoundArchivePlayerInfo info;
    if (arc->ReadSoundArchivePlayerInfo(&info)) {
        if (!SetupSeqSound(arc, info.seqSoundCount, &buf, endp)) {
            return false;
        }
        if (!SetupStrmSound(arc, info.strmSoundCount, &buf, endp)) {
            return false;
        }
        if (!SetupWaveSound(arc, info.waveSoundCount, &buf, endp)) {
            return false;
        }
        if (!SetupSeqTrack(arc, info.seqTrackCount, &buf, endp)) {
            return false;
        }
    }

    if (static_cast<u8*>(buf) - static_cast<u8*>(buffer) !=
        GetRequiredMemSize(arc)) {
        SAP_PANIC(351, MSG_MEM_SIZE_CHECK);
    }

    mSoundArchive = arc;
    mSetupBufferAddress = buffer;
    mSetupBufferSize = size;

    return true;
}

bool SoundArchivePlayer::CreateGroupAddressTable(const SoundArchive* arc,
                                                 ut::SndBuffer* buffer,
                                                 ut::SndBuffer endp) {
    u32 requireSize = sizeof(u32) + sizeof(Group) * arc->GetGroupCount();

    ut::SndBuffer ep = ut::RoundUp(ut::AddOffsetToPtr(*buffer, requireSize), 4);

    if (ut::ComparePtr(ep, endp) > 0) {
        return false;
    }

    mGroupTable = static_cast<GroupTable*>(*buffer);
    *buffer = ep;

    mGroupTable->count = arc->GetGroupCount();

    for (int i = 0; i < mGroupTable->count; i++) {
        mGroupTable->items[i].address = NULL;
        mGroupTable->items[i].waveDataAddress = NULL;
    }

    return true;
}

bool SoundArchivePlayer::CreateFileAddressTable(const SoundArchive* arc,
                                                ut::SndBuffer* buffer,
                                                ut::SndBuffer endp) {
    u32 requireSize = sizeof(u32) + sizeof(File) * arc->detail_GetFileCount();

    ut::SndBuffer ep = ut::RoundUp(ut::AddOffsetToPtr(*buffer, requireSize), 4);

    if (ut::ComparePtr(ep, endp) > 0) {
        return false;
    }

    mFileTable = static_cast<FileTable*>(*buffer);
    *buffer = ep;

    mFileTable->count = arc->detail_GetFileCount();

    for (int i = 0; i < mFileTable->count; i++) {
        mFileTable->items[i].address = NULL;
        mFileTable->items[i].waveDataAddress = NULL;
    }

    return true;
}

bool SoundArchivePlayer::SetupSeqSound(const SoundArchive* arc, int numSounds,
                                       ut::SndBuffer* buffer,
                                       ut::SndBuffer endp) {
    u32 requireSize = sizeof(detail::SeqSound) * numSounds;

    ut::SndBuffer ep = ut::RoundUp(ut::AddOffsetToPtr(*buffer, requireSize), 4);

    if (ut::ComparePtr(ep, endp) > 0) {
        return false;
    }

    ut::SndBuffer pBuf = *buffer;
    if (pBuf == NULL) {
        nw4r::db::Panic(lbl_807971DC, 67, lbl_807971B4);
    }
    u32 createNum = mSeqSoundInstanceManager.Create(pBuf, requireSize);
    if (createNum != static_cast<u32>(numSounds)) {
        SAP_PANIC(536, MSG_CREATE_NUM_SOUNDS);
    }

    *buffer = ep;

    return true;
}

bool SoundArchivePlayer::SetupWaveSound(const SoundArchive* arc, int numSounds,
                                        ut::SndBuffer* buffer,
                                        ut::SndBuffer endp) {
    u32 requireSize = sizeof(detail::WaveSound) * numSounds;

    ut::SndBuffer ep = ut::RoundUp(ut::AddOffsetToPtr(*buffer, requireSize), 4);

    if (ut::ComparePtr(ep, endp) > 0) {
        return false;
    }

    ut::SndBuffer pBuf = *buffer;
    if (pBuf == NULL) {
        nw4r::db::Panic(lbl_8079719C, 67, lbl_80797174);
    }
    u32 createNum = mWaveSoundInstanceManager.Create(pBuf, requireSize);
    if (createNum != static_cast<u32>(numSounds)) {
        SAP_PANIC(568, MSG_CREATE_NUM_SOUNDS);
    }

    *buffer = ep;

    return true;
}

bool SoundArchivePlayer::SetupStrmSound(const SoundArchive* arc, int numSounds,
                                        ut::SndBuffer* buffer,
                                        ut::SndBuffer endp) {
    u32 requireSize = sizeof(detail::StrmSound) * numSounds;

    ut::SndBuffer ep = ut::RoundUp(ut::AddOffsetToPtr(*buffer, requireSize), 4);

    if (ut::ComparePtr(ep, endp) > 0) {
        return false;
    }

    ut::SndBuffer pBuf = *buffer;
    if (pBuf == NULL) {
        nw4r::db::Panic(lbl_8079715C, 67, lbl_80797134);
    }
    u32 createNum = mStrmSoundInstanceManager.Create(pBuf, requireSize);
    if (createNum != static_cast<u32>(numSounds)) {
        SAP_PANIC(600, MSG_CREATE_NUM_SOUNDS);
    }

    *buffer = ep;

    return true;
}

bool SoundArchivePlayer::SetupSeqTrack(const SoundArchive* arc, int numTracks,
                                       ut::SndBuffer* buffer,
                                       ut::SndBuffer endp) {
    u32 requireSize = sizeof(detail::MmlSeqTrack) * numTracks;

    ut::SndBuffer ep = ut::RoundUp(ut::AddOffsetToPtr(*buffer, requireSize), 4);

    if (ut::ComparePtr(ep, endp) > 0) {
        return false;
    }

    u32 createNum = mMmlSeqTrackAllocator.Create(*buffer, requireSize);
    if (createNum != static_cast<u32>(numTracks)) {
        SAP_PANIC(632, MSG_CREATE_NUM_TRACKS);
    }

    *buffer = ep;

    return true;
}

bool SoundArchivePlayer::SetupStrmBuffer(const SoundArchive* arc,
                                         ut::SndBuffer buffer, u32 size) {
    if (size < GetRequiredStrmBufferSize(arc)) {
        return false;
    }

    int strmChannelCount = 0;

    SoundArchive::SoundArchivePlayerInfo info;
    if (arc->ReadSoundArchivePlayerInfo(&info)) {
        strmChannelCount = info.strmChannelCount;
    }

    mStrmBufferPool.Setup(buffer, size, strmChannelCount);

    return true;
}

ut::SndConstBuffer SoundArchivePlayer::GetGroupAddress(u32 groupId) const {
    if (!mGroupTable) {
        (void)(mGroupTable || (SAP_WARN(840, MSG_GROUP_TABLE_NOT_ALLOCATED), 0));
        return NULL;
    }

    if (groupId >= mGroupTable->count) {
        return NULL;
    }

    return mGroupTable->items[groupId].address;
}

ut::SndConstBuffer SoundArchivePlayer::GetGroupWaveDataAddress(
    u32 groupId) const {
    if (!mGroupTable) {
        (void)(mGroupTable || (SAP_WARN(891, MSG_GROUP_TABLE_NOT_ALLOCATED_WAVE), 0));
        return NULL;
    }

    if (groupId >= mGroupTable->count) {
        return NULL;
    }

    return mGroupTable->items[groupId].waveDataAddress;
}

void SoundArchivePlayer::SetGroupAddress(u32 id, ut::SndConstBuffer pAddr) {
    if (mGroupTable == NULL) {
        (void)(mGroupTable || (SAP_WARN(866, MSG_SET_GROUP_NOT_ALLOCATED), 0));
        return;
    }

    if (id >= mGroupTable->count) {
        SAP_PANIC3(870, MSG_GROUP_ID_RANGE, id, 0, mGroupTable->count);
    }

    mGroupTable->items[id].address = pAddr;
}

void SoundArchivePlayer::SetGroupWaveDataAddress(u32 id,
                                                 ut::SndConstBuffer pAddr) {
    if (mGroupTable == NULL) {
        (void)(mGroupTable ||
               (SAP_WARN(917, MSG_SET_GROUP_WAVE_NOT_ALLOCATED), 0));
        return;
    }

    if (id >= mGroupTable->count) {
        SAP_PANIC3(921, MSG_GROUP_ID_RANGE, id, 0, mGroupTable->count);
    }

    mGroupTable->items[id].waveDataAddress = pAddr;
}

ut::SndConstBuffer SoundArchivePlayer::GetFileAddress(u32 fileId) const {
    if (!mFileTable) {
        (void)(mFileTable || (SAP_WARN(942, MSG_FILE_TABLE_NOT_ALLOCATED), 0));
        return NULL;
    }

    if (fileId >= mFileTable->count) {
        return NULL;
    }

    return mFileTable->items[fileId].address;
}

ut::SndConstBuffer SoundArchivePlayer::GetFileWaveDataAddress(u32 fileId) const {
    if (!mFileTable) {
        (void)(mFileTable || (SAP_WARN(993, MSG_FILE_TABLE_NOT_ALLOCATED_WAVE), 0));
        return NULL;
    }

    if (fileId >= mFileTable->count) {
        return NULL;
    }

    return mFileTable->items[fileId].waveDataAddress;
}

ut::SndConstBuffer SoundArchivePlayer::detail_GetFileAddress(
    u32 fileId) const {
    if (mFileManager != NULL) {
        ut::SndConstBuffer addr = mFileManager->GetFileAddress(fileId);
        if (addr != NULL) {
            return addr;
        }
    }

    ut::SndConstBuffer addr = mSoundArchive->detail_GetFileAddress(fileId);
    if (addr != NULL) {
        return addr;
    }

    addr = GetFileAddress(fileId);
    if (addr != NULL) {
        return addr;
    }

    SoundArchive::FileInfo fileInfo;
    if (!mSoundArchive->detail_ReadFileInfo(fileId, &fileInfo)) {
        return NULL;
    }

    for (unsigned int i = 0; i < fileInfo.filePosCount; i++) {
        SoundArchive::FilePos filePos;
        if (!mSoundArchive->detail_ReadFilePos(fileId, i, &filePos)) {
            continue;
        }

        ut::SndConstBuffer groupData = GetGroupAddress(filePos.groupId);
        if (groupData == NULL) {
            continue;
        }

        SoundArchive::GroupItemInfo itemInfo;
        if (mSoundArchive->detail_ReadGroupItemInfo(
                filePos.groupId, filePos.index, &itemInfo)) {
            return static_cast<const u8*>(groupData) + itemInfo.offset;
        }
    }

    return NULL;
}

ut::SndConstBuffer SoundArchivePlayer::detail_GetFileWaveDataAddress(
    u32 fileId) const {
    if (mFileManager != NULL) {
        ut::SndConstBuffer addr =
            mFileManager->GetFileWaveDataAddress(fileId);
        if (addr != NULL) {
            return addr;
        }
    }

    ut::SndConstBuffer addr =
        mSoundArchive->detail_GetWaveDataFileAddress(fileId);
    if (addr != NULL) {
        return addr;
    }

    addr = GetFileWaveDataAddress(fileId);
    if (addr != NULL) {
        return addr;
    }

    SoundArchive::FileInfo fileInfo;
    if (!mSoundArchive->detail_ReadFileInfo(fileId, &fileInfo)) {
        return NULL;
    }

    for (unsigned int i = 0; i < fileInfo.filePosCount; i++) {
        SoundArchive::FilePos filePos;
        if (!mSoundArchive->detail_ReadFilePos(fileId, i, &filePos)) {
            continue;
        }

        ut::SndConstBuffer groupData = GetGroupWaveDataAddress(filePos.groupId);
        if (groupData == NULL) {
            continue;
        }

        SoundArchive::GroupItemInfo itemInfo;
        if (mSoundArchive->detail_ReadGroupItemInfo(
                filePos.groupId, filePos.index, &itemInfo)) {
            return static_cast<const u8*>(groupData) + itemInfo.waveDataOffset;
        }
    }

    return NULL;
}


SoundStartable::StartResult SoundArchivePlayer::detail_SetupSoundImpl(
    SoundHandle* pHandle, u32 id, detail::BasicSound::AmbientInfo* pArgInfo,
    SoundActor* pActor, bool hold, const StartInfo* pStartInfo) {
    if (pHandle == NULL) {
        SAP_PANIC(1108, MSG_HANDLE);
    }

    if (!IsAvailable()) {
        return START_ERR_NOT_AVAILABLE;
    }

    if (pHandle->IsAttachedSound()) {
        pHandle->DetachSound();
    }

    SoundArchive::SoundInfo soundInfo;
    if (!mSoundArchive->ReadSoundInfo(id, &soundInfo)) {
        return START_ERR_INVALID_SOUNDID;
    }

    SoundStartable::StartInfo::StartOffsetType startOffsetType =
        SoundStartable::StartInfo::START_OFFSET_TYPE_MILLISEC;
    int startOffset = 0;
    int playerPriority = soundInfo.playerPriority;
    u32 playerId = soundInfo.playerId;
    int actorPlayerId = soundInfo.actorPlayerId;
    ut::SndConstBuffer externalSeqDataAddress = NULL;
    const char* externalSeqStartLabel = NULL;

    if (pStartInfo != NULL) {
        if (pStartInfo->enableFlag &
            SoundStartable::StartInfo::ENABLE_START_OFFSET) {
            startOffsetType = pStartInfo->startOffsetType;
            startOffset = pStartInfo->startOffset;
        }

        if (pStartInfo->enableFlag &
            SoundStartable::StartInfo::ENABLE_PLAYER_PRIORITY) {
            playerPriority = pStartInfo->playerPriority;
        }

        if (pStartInfo->enableFlag &
            SoundStartable::StartInfo::ENABLE_PLAYER_ID) {
            playerId = pStartInfo->playerId;
        }

        if (pStartInfo->enableFlag &
            SoundStartable::StartInfo::ENABLE_ACTOR_PLAYER_ID) {
            actorPlayerId = pStartInfo->actorPlayerId;
        }

        if (pStartInfo->enableFlag &
            SoundStartable::StartInfo::ENABLE_SEQ_SOUND_INFO) {
            externalSeqDataAddress = pStartInfo->seqSoundInfo.seqDataAddress;
            externalSeqStartLabel = pStartInfo->seqSoundInfo.startLocationLabel;
        }
    }

    int priority = playerPriority;
    if (hold) {
        priority--;
    }

    int ambientPriority = 0;
    if (pArgInfo != NULL) {
        ambientPriority = detail::BasicSound::GetAmbientPriority(*pArgInfo, id);
    }

    int allocPriority = priority + ambientPriority;
    allocPriority = ut::Clamp(allocPriority, 0, detail::BasicSound::PRIORITY_MAX);

    detail::ExternalSoundPlayer* extPlayer = NULL;
    if (pActor != NULL) {
        extPlayer = pActor->detail_GetActorSoundPlayer(actorPlayerId);
        if (extPlayer == NULL) {
            SAP_WARN2(1181, MSG_ACTOR_PLAYER_ID_RANGE, actorPlayerId, 3);
            return START_ERR_INVALID_PARAMETER;
        }
    }

    detail::SoundThread::AutoLock lock;

    SoundPlayer& player = GetSoundPlayer(playerId);
    if (!player.detail_CanPlaySound(allocPriority)) {
        return START_ERR_LOW_PRIORITY;
    }

    if (extPlayer != NULL) {
        if (!extPlayer->detail_CanPlaySound(allocPriority)) {
            return START_ERR_LOW_PRIORITY;
        }
    }

    detail::BasicSound* sound = NULL;
    detail::SeqSound* seqSound = NULL;
    detail::StrmSound* strmSound = NULL;
    detail::WaveSound* waveSound = NULL;

    switch (mSoundArchive->GetSoundType(id)) {
    case SOUND_TYPE_SEQ:
        seqSound = AllocSound(&mSeqSoundInstanceManager, id, priority,
                              ambientPriority, pArgInfo);
        if (seqSound == NULL) {
            if (detail::Debug_GetWarningFlag(
                    DEBUG_WARNING_NOT_ENOUGH_SEQSOUND)) {
                SAP_WARN1(1220, MSG_NOT_ENOUGH_SEQ_SOUND, id);
            }
            return START_ERR_NOT_ENOUGH_INSTANCE;
        }
        sound = seqSound;
        break;

    case SOUND_TYPE_STRM:
        strmSound = AllocSound(&mStrmSoundInstanceManager, id, priority,
                               ambientPriority, pArgInfo);
        if (strmSound == NULL) {
            if (detail::Debug_GetWarningFlag(
                    DEBUG_WARNING_NOT_ENOUGH_STRMSOUND)) {
                SAP_WARN1(1240, MSG_NOT_ENOUGH_STRM_SOUND, id);
            }
            return START_ERR_NOT_ENOUGH_INSTANCE;
        }
        sound = strmSound;
        break;

    case SOUND_TYPE_WAVE:
        waveSound = AllocSound(&mWaveSoundInstanceManager, id, priority,
                               ambientPriority, pArgInfo);
        if (waveSound == NULL) {
            if (detail::Debug_GetWarningFlag(
                    DEBUG_WARNING_NOT_ENOUGH_WAVESOUND)) {
                SAP_WARN1(1260, MSG_NOT_ENOUGH_WAVE_SOUND, id);
            }
            return START_ERR_NOT_ENOUGH_INSTANCE;
        }
        sound = waveSound;
        break;

    default:
        return START_ERR_INVALID_SOUNDID;
    }

    if (!player.detail_AppendSound(sound)) {
        sound->Shutdown();
        return START_ERR_UNKNOWN;
    }

    switch (mSoundArchive->GetSoundType(id)) {
    case SOUND_TYPE_SEQ: {
        if (seqSound == NULL) {
            SAP_PANIC(1282, MSG_SEQ_SOUND);
        }

        player.detail_AllocPlayerHeap(seqSound);

        SoundArchive::SeqSoundInfo info;
        if (!mSoundArchive->ReadSeqSoundInfo(id, &info)) {
            seqSound->Shutdown();
            return START_ERR_INVALID_SOUNDID;
        }

        SoundStartable::StartResult result = PrepareSeqImpl(
            seqSound, &soundInfo, &info, startOffsetType, startOffset,
            externalSeqDataAddress, externalSeqStartLabel);
        if (result == SoundStartable::START_SUCCESS) {
            break;
        }

        seqSound->Shutdown();
        return result;
    }

    case SOUND_TYPE_STRM: {
        if (strmSound == NULL) {
            SAP_PANIC(1314, MSG_STRM_SOUND);
        }

        SoundArchive::StrmSoundInfo info;
        if (!mSoundArchive->detail_ReadStrmSoundInfo(id, &info)) {
            strmSound->Shutdown();
            return START_ERR_INVALID_SOUNDID;
        }

        SoundStartable::StartResult result = PrepareStrmImpl(
            strmSound, &soundInfo, &info, startOffsetType, startOffset);
        if (result == SoundStartable::START_SUCCESS) {
            break;
        }

        strmSound->Shutdown();
        return result;
    }

    case SOUND_TYPE_WAVE: {
        if (waveSound == NULL) {
            SAP_PANIC(1341, MSG_WAVE_SOUND);
        }

        SoundArchive::WaveSoundInfo info;
        if (!mSoundArchive->detail_ReadWaveSoundInfo(id, &info)) {
            waveSound->Shutdown();
            return START_ERR_INVALID_SOUNDID;
        }

        SoundStartable::StartResult result = PrepareWaveSoundImpl(
            waveSound, &soundInfo, &info, startOffsetType, startOffset);
        if (result == SoundStartable::START_SUCCESS) {
            break;
        }

        waveSound->Shutdown();
        return result;
    }

    default:
        SAP_PANIC(1367, MSG_ASSERT_FALSE);
        sound->Shutdown();
        return START_ERR_INVALID_SOUNDID;
    }

    if (extPlayer != NULL) {
        if (!extPlayer->AppendSound(sound)) {
            sound->Shutdown();
            return START_ERR_UNKNOWN;
        }
    }

    if (pActor != NULL) {
        sound->AttachSoundActor(pActor);
    }

    if (hold) {
        sound->SetPlayerPriority(playerPriority);
    }

    pHandle->detail_AttachSound(sound);
    return SoundStartable::START_SUCCESS;
}

SoundStartable::StartResult SoundArchivePlayer::PrepareSeqImpl(
    detail::SeqSound* sound, const SoundArchive::SoundInfo* commonInfo,
    const SoundArchive::SeqSoundInfo* info,
    SoundStartable::StartInfo::StartOffsetType startOffsetType, int startOffset,
    ut::SndConstBuffer externalSeqDataAddress, const char* externalSeqStartLabel) {
    if (info == NULL) {
        SAP_PANIC(1422, MSG_INFO);
    }

    ut::SndConstBuffer seqFile = NULL;
    ut::FileStream* fileStream = NULL;
    u32 seqOffset = 0;
    u32 allocTrack = info->allocTrack;

    if (externalSeqDataAddress != NULL) {
        seqFile = externalSeqDataAddress;
        seqOffset = 0;

        detail::SeqFileReader seqFileReader(seqFile);
        if (externalSeqStartLabel != NULL) {
            bool result = seqFileReader.ReadOffsetByLabel(
                externalSeqStartLabel, &seqOffset);
            if (!result) {
                return START_ERR_INVALID_SEQ_START_LOCATION_LABEL;
            }
        }

        seqOffset = detail::MmlParser::ParseAllocTrack(
            seqFileReader.GetBaseAddress(), seqOffset, &allocTrack);
    }

    if (!seqFile) {
        seqFile = detail_GetFileAddress(commonInfo->fileId);
        seqOffset = info->dataOffset;

        if (externalSeqStartLabel != NULL) {
            detail::SeqFileReader seqFileReader(seqFile);
            bool result = seqFileReader.ReadOffsetByLabel(
                externalSeqStartLabel, &seqOffset);
            if (!result) {
                return START_ERR_INVALID_SEQ_START_LOCATION_LABEL;
            }
        }
    }

    if (!seqFile) {
        detail::PlayerHeap* heap = sound->GetPlayerHeap();
        if (!heap) {
            return START_ERR_NOT_DATA_LOADED;
        }

        char* fileStreamBuffer = sound->GetFileStreamBuffer();
        s32 fileStreamBufferSize = sound->GetFileStreamBufferSize();
        if (fileStreamBuffer == NULL) {
            SAP_PANIC(1477, MSG_FILE_STREAM_BUFFER);
        }

        fileStream = mSoundArchive->detail_OpenFileStream(
            commonInfo->fileId, fileStreamBuffer, fileStreamBufferSize);
        if (!fileStream) {
            return START_ERR_CANNOT_OPEN_FILE;
        }

        if (heap->GetFreeSize() < fileStream->GetSize()) {
            fileStream->Close();
            return SoundStartable::START_ERR_NOT_ENOUGH_PLAYER_HEAP;
        }
    }

    detail::SeqPlayer::SetupResult result =
        sound->Setup(mSeqTrackAllocator, allocTrack, &mSeqCallback);

    while (result != detail::SeqPlayer::SETUP_SUCCESS) {
        if (result == detail::SeqPlayer::SETUP_ERR_CANNOT_ALLOCATE_TRACK) {
            if (mSeqSoundInstanceManager.GetActiveCount() == 1) {
                if (fileStream) {
                    fileStream->Close();
                }

                if (detail::Debug_GetWarningFlag(
                        DEBUG_WARNING_NOT_ENOUGH_SEQTRACK)) {
                    SAP_WARN1(1520, MSG_NOT_ENOUGH_SEQ_TRACK, sound->GetId());
                }
                return START_ERR_NOT_ENOUGH_INSTANCE;
            }

            detail::SeqSound* lowest =
                mSeqSoundInstanceManager.GetLowestPrioritySound();

            if (sound == lowest) {
                if (fileStream) {
                    fileStream->Close();
                }

                if (detail::Debug_GetWarningFlag(
                        DEBUG_WARNING_NOT_ENOUGH_SEQTRACK)) {
                    SAP_WARN1(1536, MSG_NOT_ENOUGH_SEQ_TRACK, sound->GetId());
                }
                return START_ERR_NOT_ENOUGH_INSTANCE;
            }

            if (detail::Debug_GetWarningFlag(
                    DEBUG_WARNING_NOT_ENOUGH_SEQTRACK)) {
                SAP_WARN1(1545, MSG_STOP_NOT_ENOUGH_SEQ_TRACK, lowest->GetId());
            }

            lowest->Stop(0);
            result = sound->Setup(mSeqTrackAllocator, allocTrack, &mSeqCallback);
        } else {
            return START_ERR_UNKNOWN;
        }
    }

    UpdateCommonSoundParam(sound, commonInfo);

    sound->SetChannelPriority(info->channelPriority);
    sound->SetReleasePriorityFix(info->releasePriorityFixFlag);
    sound->SetSeqUserprocCallback(mSeqUserprocCallback,
                                  mSeqUserprocCallbackArg);

    detail::SeqPlayer::OffsetType seqOffsetType;
    switch (startOffsetType) {
    case SoundStartable::StartInfo::START_OFFSET_TYPE_MILLISEC:
        seqOffsetType = detail::SeqPlayer::OFFSET_TYPE_MILLISEC;
        break;

    case SoundStartable::StartInfo::START_OFFSET_TYPE_TICK:
        seqOffsetType = detail::SeqPlayer::OFFSET_TYPE_TICK;
        break;

    case SoundStartable::StartInfo::START_OFFSET_TYPE_SAMPLE:
        seqOffsetType = detail::SeqPlayer::OFFSET_TYPE_TICK;
        startOffset = 0;
        break;

    default:
        seqOffsetType = detail::SeqPlayer::OFFSET_TYPE_TICK;
        startOffset = 0;
        break;
    }

    if (seqFile) {
        detail::SeqFileReader seqFileReader(seqFile);
        sound->Prepare(seqFileReader.GetBaseAddress(), seqOffset, seqOffsetType,
                       startOffset);
    } else {
        sound->Prepare(fileStream, seqOffset, seqOffsetType, startOffset);
    }

    return START_SUCCESS;
}

SoundStartable::StartResult SoundArchivePlayer::PrepareStrmImpl(
    detail::StrmSound* sound, const SoundArchive::SoundInfo* commonInfo,
    const SoundArchive::StrmSoundInfo* info,
    SoundStartable::StartInfo::StartOffsetType startOffsetType, int startOffset) {
    int setupResult = sound->Setup(&mStrmBufferPool, info->allocChannelCount,
                                   info->allocTrackFlag);

    while (setupResult != 0) {
        if (setupResult == 1) {
            if (mStrmSoundInstanceManager.GetActiveCount() == 1) {
                if (detail::Debug_GetWarningFlag(
                        DEBUG_WARNING_NOT_ENOUGH_SEQTRACK)) {
                    SAP_WARN1(1648, MSG_NOT_ENOUGH_STRM_CHANNEL,
                              sound->GetId());
                }
                return START_ERR_NOT_ENOUGH_INSTANCE;
            }

            detail::StrmSound* lowest =
                mStrmSoundInstanceManager.GetLowestPrioritySound();
            if (sound == lowest) {
                if (detail::Debug_GetWarningFlag(
                        DEBUG_WARNING_NOT_ENOUGH_SEQTRACK)) {
                    SAP_WARN1(1660, MSG_NOT_ENOUGH_STRM_CHANNEL,
                              sound->GetId());
                }
                return START_ERR_NOT_ENOUGH_INSTANCE;
            }

            if (detail::Debug_GetWarningFlag(
                    DEBUG_WARNING_NOT_ENOUGH_STRMCHANNEL)) {
                SAP_WARN1(1669, MSG_STOP_NOT_ENOUGH_STRM_CHANNEL,
                          lowest->GetId());
            }

            lowest->Stop(0);
            setupResult = sound->Setup(&mStrmBufferPool,
                                       info->allocChannelCount,
                                       info->allocTrackFlag);
        } else {
            return START_ERR_UNKNOWN;
        }
    }

    detail::StrmPlayer::StartOffsetType strmStartOffsetType;
    switch (startOffsetType) {
    case SoundStartable::StartInfo::START_OFFSET_TYPE_MILLISEC:
        strmStartOffsetType = detail::StrmPlayer::START_OFFSET_TYPE_MILLISEC;
        break;

    case SoundStartable::StartInfo::START_OFFSET_TYPE_TICK:
        strmStartOffsetType = detail::StrmPlayer::START_OFFSET_TYPE_SAMPLE;
        startOffset = 0;
        break;

    case SoundStartable::StartInfo::START_OFFSET_TYPE_SAMPLE:
        strmStartOffsetType = detail::StrmPlayer::START_OFFSET_TYPE_SAMPLE;
        break;

    default:
        strmStartOffsetType = detail::StrmPlayer::START_OFFSET_TYPE_SAMPLE;
        startOffset = 0;
        break;
    }

    char* fileStreamBuffer = sound->GetFileStreamBuffer();
    s32 fileStreamBufferSize = sound->GetFileStreamBufferSize();
    if (fileStreamBuffer == NULL) {
        SAP_PANIC(1704, MSG_FILE_STREAM_BUFFER);
    }

    ut::FileStream* fileStream = mSoundArchive->detail_OpenFileStream(
        commonInfo->fileId, fileStreamBuffer, fileStreamBufferSize);
    if (!fileStream) {
        return START_ERR_CANNOT_OPEN_FILE;
    }

    bool result = sound->Prepare(strmStartOffsetType, startOffset, fileStream);
    if (!result) {
        return START_ERR_UNKNOWN;
    }

    UpdateCommonSoundParam(sound, commonInfo);

    return START_SUCCESS;
}

SoundStartable::StartResult SoundArchivePlayer::PrepareWaveSoundImpl(
    detail::WaveSound* sound, const SoundArchive::SoundInfo* commonInfo,
    const SoundArchive::WaveSoundInfo* info,
    SoundStartable::StartInfo::StartOffsetType startOffsetType,
    int startOffset) {
    if (info == NULL) {
        SAP_PANIC(1751, MSG_INFO);
    }

    ut::SndConstBuffer wsdData = detail_GetFileAddress(commonInfo->fileId);
    if (!wsdData) {
        return START_ERR_NOT_DATA_LOADED;
    }

    detail::WsdPlayer::StartOffsetType wsdStartOffsetType;
    switch (startOffsetType) {
    case SoundStartable::StartInfo::START_OFFSET_TYPE_MILLISEC:
        wsdStartOffsetType = detail::WsdPlayer::START_OFFSET_TYPE_MILLISEC;
        break;

    case SoundStartable::StartInfo::START_OFFSET_TYPE_TICK:
        wsdStartOffsetType = detail::WsdPlayer::START_OFFSET_TYPE_SAMPLE;
        startOffset = 0;
        break;

    case SoundStartable::StartInfo::START_OFFSET_TYPE_SAMPLE:
        wsdStartOffsetType = detail::WsdPlayer::START_OFFSET_TYPE_SAMPLE;
        break;

    default:
        wsdStartOffsetType = detail::WsdPlayer::START_OFFSET_TYPE_SAMPLE;
        startOffset = 0;
        break;
    }

    bool result = sound->Prepare(wsdData, info->subNo, wsdStartOffsetType,
                                 startOffset, &mWsdCallback,
                                 commonInfo->fileId);
    if (!result) {
        return START_ERR_UNKNOWN;
    }

    UpdateCommonSoundParam(sound, commonInfo);

    sound->SetChannelPriority(info->channelPriority);
    sound->SetReleasePriorityFix(info->releasePriorityFixFlag);

    return SoundStartable::START_SUCCESS;
}

void SoundArchivePlayer::UpdateCommonSoundParam(
    detail::BasicSound* sound, const SoundArchive::SoundInfo* commonInfo) {
    if (sound == NULL) {
        SAP_PANIC(1814, MSG_SOUND);
    }
    if (commonInfo == NULL) {
        SAP_PANIC(1815, MSG_COMMON_INFO);
    }

    sound->SetInitialVolume(commonInfo->volume / 127.0f);
    sound->SetRemoteFilter(commonInfo->remoteFilter);
    sound->SetPanMode(commonInfo->panMode);
    sound->SetPanCurve(commonInfo->panCurve);
}

extern "C" bool fn_805A1C04(SoundArchivePlayer* pPlayer, u32 id,
                            ut::SndConstBuffer pGroup,
                            ut::SndConstBuffer pWaveData) {
    if (pPlayer->mSoundArchive == NULL) {
        SAP_PANIC(1909, MSG_M_SOUND_ARCHIVE);
    }

    if (!pPlayer->IsAvailable()) {
        return false;
    }

    if (id >= pPlayer->mSoundArchive->GetGroupCount()) {
        return false;
    }

    if (pPlayer->GetGroupAddress(id) != NULL) {
        return true;
    }

    pPlayer->SetGroupAddress(id, pGroup);
    pPlayer->SetGroupWaveDataAddress(id, pWaveData);

    return true;
}

void SoundArchivePlayer::InvalidateData(ut::SndConstBuffer pStart,
                                        ut::SndConstBuffer pEnd) {
    if (mFileTable != NULL) {
        for (u32 i = 0; i < mFileTable->count; ++i) {
            ut::SndConstBuffer address = mFileTable->items[i].address;
            if ((unsigned long)pStart <= (unsigned long)address &&
                (unsigned long)address <= (unsigned long)pEnd) {
                mFileTable->items[i].address = NULL;
            }
        }
    }

    if (mGroupTable != NULL) {
        for (u32 i = 0; i < mGroupTable->count; ++i) {
            ut::SndConstBuffer address = mGroupTable->items[i].address;
            if ((unsigned long)pStart <= (unsigned long)address &&
                (unsigned long)address <= (unsigned long)pEnd) {
                mGroupTable->items[i].address = NULL;
            }
        }
    }
}

void SoundArchivePlayer::InvalidateWaveData(ut::SndConstBuffer pStart,
                                            ut::SndConstBuffer pEnd) {
    if (mFileTable != NULL) {
        for (u32 i = 0; i < mFileTable->count; ++i) {
            ut::SndConstBuffer address = mFileTable->items[i].waveDataAddress;
            if ((unsigned long)pStart <= (unsigned long)address &&
                (unsigned long)address <= (unsigned long)pEnd) {
                mFileTable->items[i].waveDataAddress = NULL;
            }
        }
    }

    if (mGroupTable != NULL) {
        for (u32 i = 0; i < mGroupTable->count; ++i) {
            ut::SndConstBuffer address = mGroupTable->items[i].waveDataAddress;
            if ((unsigned long)pStart <= (unsigned long)address &&
                (unsigned long)address <= (unsigned long)pEnd) {
                mGroupTable->items[i].waveDataAddress = NULL;
            }
        }
    }
}

}  // namespace snd
}  // namespace nw4r
