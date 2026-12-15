#ifndef NW4R_SND_SOUND_ARCHIVE_PLAYER_H
#define NW4R_SND_SOUND_ARCHIVE_PLAYER_H
#include <nw4r/types_nw4r.h>

#include <nw4r/db/db_assert.h>
#include <nw4r/snd/snd_DisposeCallback.h>
#include <nw4r/snd/snd_MmlParser.h>
#include <nw4r/snd/snd_MmlSeqTrackAllocator.h>
#include <nw4r/snd/snd_NoteOnCallback.h>
#include <nw4r/snd/snd_SeqSound.h>
#include <nw4r/snd/snd_SoundArchive.h>
#include <nw4r/snd/snd_SoundInstanceManager.h>
#include <nw4r/snd/snd_SoundPlayer.h>
#include <nw4r/snd/snd_SoundStartable.h>
#include <nw4r/snd/snd_StrmChannel.h>
#include <nw4r/snd/snd_StrmSound.h>
#include <nw4r/snd/snd_Util.h>
#include <nw4r/snd/snd_WaveSound.h>
#include <nw4r/snd/snd_WsdPlayer.h>

extern "C" const char lbl_80762810[];

enum SapMsgOffset {
    MSG_FILE = 0x0,
    MSG_SOUND_SYSTEM_INIT = 0x1b,
    MSG_ARC = 0x59,
    MSG_BUFFER = 0x7d,
    MSG_STRM_BUFFER = 0xa4,
    MSG_STRM_BUFFER_SIZE = 0xcf,
    MSG_ALIGN_BUFFER = 0x118,
    MSG_MEM_SIZE = 0x15f,
    MSG_CREATE_NUM_SOUNDS = 0x197,
    MSG_CREATE_NUM_TRACKS = 0x1c4,
    MSG_MEM_SIZE_CHECK = 0x1f1,
    MSG_CREATE_PLAYER_HEAP = 0x259,
    MSG_PLAYER_ID_RANGE = 0x28a,
    MSG_SETUP_NOT_COMPLETED = 0x2cb,
    MSG_M_SOUND_ARCHIVE = 0x2e3,
    MSG_FILE_TABLE_NOT_ALLOCATED = 0x311,
    MSG_GROUP_TABLE_NOT_ALLOCATED = 0x364,
    MSG_FILE_TABLE_NOT_ALLOCATED_WAVE = 0x3b9,
    MSG_GROUP_TABLE_NOT_ALLOCATED_WAVE = 0x414,
    MSG_SET_GROUP_NOT_ALLOCATED = 0x471,
    MSG_GROUP_ID_RANGE = 0x4c6,
    MSG_SET_GROUP_WAVE_NOT_ALLOCATED = 0x505,
    MSG_SET_FILE_NOT_ALLOCATED = 0x562,
    MSG_FILE_ID_RANGE = 0x5b5,
    MSG_SET_FILE_WAVE_NOT_ALLOCATED = 0x5f2,
    MSG_HANDLE = 0x64d,
    MSG_ACTOR_PLAYER_ID_RANGE = 0x674,
    MSG_MANAGER = 0x69e,
    MSG_NOT_ENOUGH_SEQ_SOUND = 0x6c6,
    MSG_NOT_ENOUGH_STRM_SOUND = 0x706,
    MSG_NOT_ENOUGH_WAVE_SOUND = 0x747,
    MSG_SEQ_SOUND = 0x788,
    MSG_STRM_SOUND = 0x7b1,
    MSG_WAVE_SOUND = 0x7db,
    MSG_ASSERT_FALSE = 0x805,
    MSG_INFO = 0x821,
    MSG_FILE_STREAM_BUFFER = 0x846,
    MSG_NOT_ENOUGH_SEQ_TRACK = 0x877,
    MSG_STOP_NOT_ENOUGH_SEQ_TRACK = 0x8b7,
    MSG_SOUND = 0x8f2,
    MSG_COMMON_INFO = 0x918,
    MSG_NOT_ENOUGH_STRM_CHANNEL = 0x943,
    MSG_STOP_NOT_ENOUGH_STRM_CHANNEL = 0x986,
    MSG_ALIGN_LOAD_BLOCK = 0x9c4
};

namespace nw4r {
namespace ut {
typedef void* SndBuffer;
typedef const void* SndConstBuffer;
} // namespace ut
namespace snd {

// Forward declarations
class SoundArchivePlayer;
class SoundMemoryAllocatable;
class SoundPlayer;
class SoundActor;

extern "C" bool fn_805A1C04(SoundArchivePlayer* pPlayer, u32 id,
                            ut::SndConstBuffer pGroup,
                            ut::SndConstBuffer pWaveData);

namespace detail {
class SeqTrackAllocator;
} // namespace detail

/******************************************************************************
 *
 * SoundArchivePlayer_FileManager
 *
 ******************************************************************************/
class SoundArchivePlayer_FileManager {
public:
    virtual const void* GetFileAddress(u32 id) = 0;         // at 0x8
    virtual const void* GetFileWaveDataAddress(u32 id) = 0; // at 0x8
};

/******************************************************************************
 *
 * SoundArchivePlayer
 *
 ******************************************************************************/
class SoundArchivePlayer : public detail::DisposeCallback,
                           public SoundStartable {
public:
    SoundArchivePlayer();
    virtual ~SoundArchivePlayer(); // at 0x8

    virtual void InvalidateData(ut::SndConstBuffer pStart,
                                ut::SndConstBuffer pEnd); // at 0xC

    virtual void InvalidateWaveData(ut::SndConstBuffer pStart,
                                    ut::SndConstBuffer pEnd); // at 0x10

    virtual StartResult
    detail_SetupSound(SoundHandle* pHandle, u32 id, bool hold,
                      const StartInfo* pStartInfo); // at 0x28

    StartResult
    detail_SetupSoundImpl(SoundHandle* pHandle, u32 id,
                          detail::BasicSound::AmbientInfo* pArgInfo,
                          SoundActor* pActor, bool hold,
                          const StartInfo* pStartInfo);

    void UpdateCommonSoundParam(detail::BasicSound* pSound,
                                const SoundArchive::SoundInfo* pCommonInfo);

    virtual u32
    detail_ConvertLabelStringToSoundId(const char* pLabel); // at 0x2C

    bool IsAvailable() const {
        if (mSoundArchive == NULL) {
            return false;
        }
        return mSoundArchive->IsAvailable();
    }

    bool Setup(const SoundArchive* pArchive, ut::SndBuffer pMramBuffer,
               u32 mramBufferSize, ut::SndBuffer pStrmBuffer,
               u32 strmBufferSize);

    void Shutdown();

    u32 GetRequiredMemSize(const SoundArchive* pArchive);
    u32 GetRequiredStrmBufferSize(const SoundArchive* pArchive);

    void Update();

    const SoundArchive& GetSoundArchive() const;

    SoundPlayer& GetSoundPlayer(u32 idx) {
        if (idx >= mSoundPlayerCount) {
            nw4r::db::Panic(lbl_80762810, 697,
                            lbl_80762810 + MSG_PLAYER_ID_RANGE, idx, 0,
                            mSoundPlayerCount);
        }
        return mSoundPlayers[idx];
    }
    SoundPlayer& GetSoundPlayer(int idx) {
        return GetSoundPlayer(static_cast<u32>(idx));
    }

    ut::SndConstBuffer detail_GetFileAddress(u32 id) const;
    ut::SndConstBuffer detail_GetFileWaveDataAddress(u32 id) const;

    ut::SndConstBuffer GetGroupAddress(u32 id) const;
    void SetGroupAddress(u32 id, ut::SndConstBuffer pAddr);

    ut::SndConstBuffer GetGroupWaveDataAddress(u32 id) const;
    void SetGroupWaveDataAddress(u32 id, ut::SndConstBuffer pAddr);

    ut::SndConstBuffer GetFileAddress(u32 id) const;
    ut::SndConstBuffer GetFileWaveDataAddress(u32 id) const;

    bool LoadGroup(u32 id, SoundMemoryAllocatable* pAllocatable, u32 blockSize);
    bool LoadGroup(const char* pLabel, SoundMemoryAllocatable* pAllocatable,
                   u32 blockSize);

    bool LoadGroup(int id, SoundMemoryAllocatable* pAllocatable,
                   u32 blockSize) {
        return LoadGroup(static_cast<u32>(id), pAllocatable, blockSize);
    }
#if defined(__MWERKS__)
    // MWCC: u32 == unsigned long, distinct overloads. clang: u32 ==
    // unsigned int, would redeclare the u32 version above.
    bool LoadGroup(unsigned int id, SoundMemoryAllocatable* pAllocatable,
                   u32 blockSize) {
        return LoadGroup(static_cast<u32>(id), pAllocatable, blockSize);
    }
#endif

    u32 GetSoundPlayerCount() const {
        return mSoundPlayerCount;
    }

    u32 GetFreeSeqSoundCount() const {
        return mSeqSoundInstanceManager.GetFreeCount();
    }
    u32 GetFreeStrmSoundCount() const {
        return mStrmSoundInstanceManager.GetFreeCount();
    }
    u32 GetFreeWaveSoundCount() const {
        return mWaveSoundInstanceManager.GetFreeCount();
    }

private:
    struct Group {
        ut::SndConstBuffer address;         // at 0x0
        ut::SndConstBuffer waveDataAddress; // at 0x4
    };

    typedef detail::Util::Table<Group> GroupTable;

    struct File {
        ut::SndConstBuffer address;         // at 0x0
        ut::SndConstBuffer waveDataAddress; // at 0x4
    };

    typedef detail::Util::Table<File> FileTable;

    /******************************************************************************
     * SeqNoteOnCallback
     ******************************************************************************/
    class SeqNoteOnCallback : public detail::NoteOnCallback {
    public:
        explicit SeqNoteOnCallback(const SoundArchivePlayer& rPlayer)
            : mSoundArchivePlayer(rPlayer) {}

        virtual detail::Channel*
        NoteOn(detail::SeqPlayer* pPlayer, int bankNo,
               const detail::NoteOnInfo& rInfo); // at 0xC

    private:
        const SoundArchivePlayer& mSoundArchivePlayer; // at 0x0
    };

    /******************************************************************************
     * WsdCallback
     ******************************************************************************/
    class WsdCallback : public detail::WsdPlayer::WsdCallback {
    public:
        explicit WsdCallback(const SoundArchivePlayer& rPlayer)
            : mSoundArchivePlayer(rPlayer) {}

        virtual bool GetWaveSoundData(detail::WaveSoundInfo* pSoundInfo,
                                      detail::WaveSoundNoteInfo* pNoteInfo,
                                      detail::WaveInfo* pWaveInfo,
                                      ut::SndConstBuffer pWsdData, int index,
                                      int noteIndex,
                                      u32 callbackArg) const; // at 0xC

    private:
        const SoundArchivePlayer& mSoundArchivePlayer; // at 0x0
    };

private:
    bool SetupMram(const SoundArchive* pArchive, ut::SndBuffer pBuffer,
                   u32 bufferSize);

    template <typename TSound>
    TSound* AllocSound(detail::SoundInstanceManager<TSound>* pManager, u32 id,
                       int priority, int ambientPriority,
                       detail::BasicSound::AmbientInfo* pArgInfo) {
        if (pManager == NULL) {
            nw4r::db::Panic(lbl_80762810, 1050,
                            lbl_80762810 + MSG_MANAGER);
        }
        TSound* pSound = pManager->Alloc(priority, ambientPriority);
        if (pSound == NULL) {
            return NULL;
        }

        pSound->SetId(id);

        if (pArgInfo != NULL) {
            pSound->SetAmbientInfo(*pArgInfo);
        }

        return pSound;
    }

    detail::PlayerHeap* CreatePlayerHeap(ut::SndBuffer* ppBuffer,
                                         ut::SndBuffer pEnd, u32 bufferSize);

    bool SetupSoundPlayer(const SoundArchive* pArchive,
                          ut::SndBuffer* ppBuffer, ut::SndBuffer pEnd);

    bool CreateGroupAddressTable(const SoundArchive* pArchive,
                                 ut::SndBuffer* ppBuffer, ut::SndBuffer pEnd);

    bool CreateFileAddressTable(const SoundArchive* pArchive,
                                ut::SndBuffer* ppBuffer, ut::SndBuffer pEnd);

    bool SetupSeqSound(const SoundArchive* pArchive, int sounds,
                       ut::SndBuffer* ppBuffer, ut::SndBuffer pEnd);
    bool SetupWaveSound(const SoundArchive* pArchive, int sounds,
                        ut::SndBuffer* ppBuffer, ut::SndBuffer pEnd);
    bool SetupStrmSound(const SoundArchive* pArchive, int sounds,
                       ut::SndBuffer* ppBuffer, ut::SndBuffer pEnd);
    bool SetupSeqTrack(const SoundArchive* pArchive, int tracks,
                       ut::SndBuffer* ppBuffer, ut::SndBuffer pEnd);
    bool SetupStrmBuffer(const SoundArchive* pArchive, ut::SndBuffer pBuffer,
                         u32 bufferSize);

    StartResult
    PrepareSeqImpl(detail::SeqSound* pSound,
                   const SoundArchive::SoundInfo* pSndInfo,
                   const SoundArchive::SeqSoundInfo* pSeqInfo,
                   SoundStartable::StartInfo::StartOffsetType startType,
                   int startOffset, ut::SndConstBuffer pSeqBin,
                   const char* pLabelStr);

    StartResult
    PrepareStrmImpl(detail::StrmSound* pSound,
                    const SoundArchive::SoundInfo* pSndInfo,
                    const SoundArchive::StrmSoundInfo* pStrmInfo,
                    SoundStartable::StartInfo::StartOffsetType startType,
                    int startOffset);

    StartResult
    PrepareWaveSoundImpl(detail::WaveSound* pSound,
                         const SoundArchive::SoundInfo* pSndInfo,
                         const SoundArchive::WaveSoundInfo* pWsdInfo,
                         SoundStartable::StartInfo::StartOffsetType startType,
                         int startOffset);

private:
    friend bool fn_805A1C04(SoundArchivePlayer* pPlayer, u32 id,
                            ut::SndConstBuffer pGroup,
                            ut::SndConstBuffer pWaveData);

    const SoundArchive* mSoundArchive;            // at 0x10
    GroupTable* mGroupTable;                      // at 0x14
    FileTable* mFileTable;                        // at 0x18
    SoundArchivePlayer_FileManager* mFileManager; // at 0x1C

    SeqNoteOnCallback mSeqCallback; // at 0x20
    WsdCallback mWsdCallback;       // at 0x28

    detail::SeqTrackAllocator* mSeqTrackAllocator; // at 0x30
    SeqUserprocCallback mSeqUserprocCallback;      // at 0x34
    ut::SndBuffer mSeqUserprocCallbackArg;         // at 0x38

    u32 mSoundPlayerCount;      // at 0x3C
    SoundPlayer* mSoundPlayers; // at 0x40

    detail::SoundInstanceManager<detail::SeqSound>
        mSeqSoundInstanceManager; // at 0x44

    detail::SoundInstanceManager<detail::StrmSound>
        mStrmSoundInstanceManager; // at 0x6C

    detail::SoundInstanceManager<detail::WaveSound>
        mWaveSoundInstanceManager; // at 0x94

    detail::MmlSeqTrackAllocator mMmlSeqTrackAllocator; // at 0xBC
    detail::StrmBufferPool mStrmBufferPool;             // at 0xC8
    detail::MmlParser mMmlParser;                       // at 0xE0

    ut::SndBuffer mSetupBufferAddress; // at 0xE4
    u32 mSetupBufferSize;      // at 0xE8
};

} // namespace snd
} // namespace nw4r

#endif
