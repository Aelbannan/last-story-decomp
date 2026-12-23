#include "atn/AudioDevice.h"

#include "db/ReverbPresetParam.h"

#include "MemoryTag.h"
#include "atn/Crc.h"
#include "atn/Csv.h"
#include "atn/ErrorMessage.h"
#include "atn/File.h"
#include "atn/Loader.h"
#include "atn/MemoryManager.h"
#include "atn/StringUtil.h"
#include "boost/function.h"

#include <nw4r/snd/snd_RemoteSpeakerManager.h>
#include <nw4r/snd/snd_SoundSystem.h>
#include <revolution/AI.h>
#include <revolution/AX.h>
#include <revolution/OS.h>
#include <revolution/SC.h>
#include <stdio.h>
#include <string.h>

// The sound library reads these; their names are unknown.
extern "C" {
void AXSetCompressor(int isOn);     // 0x806095E0: missing in the SDK header

int lbl_8087EE80;                  // 0x8087EE80: a read of nw4r::snd::DvdSoundArchive has ended
int lbl_8087EE84;                  // 0x8087EE84: its result
unsigned int* lbl_8087EE88;        // 0x8087EE88: one bit for each sound that has the third column of the table
char* lbl_8087EE8C;                // 0x8087EE8C: "stream"

// 0x8087EE94: functions that are called while the game waits, made at 0x8047A5C8. The name is unknown.
extern atn::SimpleVector<boost::function<void()> >* lbl_8087EE94;
}

namespace atn {

AudioDevice* AudioDevice::instance_;

// 0x80046220
static void OnSpeakerSetup(s32, s32) {}

// 0x80046224
static void OnSpeakerShutdown(s32, s32) {}

// Descriptive name.
static inline void CallAll(atn::SimpleVector<boost::function<void()> >& functions) {
    for (unsigned int i = 0; i < functions.size(); i++) {
        functions[i]();
    }
}

// 0x80046228: called by nw4r::snd::DvdSoundArchive while it waits for a read
extern "C" void fn_80046228() {
    if (lbl_8087EE94 != 0) {
        CallAll(*lbl_8087EE94);
    }
    OSSleepTicks(OS_MSEC_TO_TICKS(1));
}

// 0x80046398
extern "C" void fn_80046398(s32 result, DVDFileInfo*) {
    lbl_8087EE80 = 1;
    lbl_8087EE84 = result;
}

// 0x800463A8
void AudioDevice::Create() {
    if (instance_ == 0) {
        instance_ = new (MEMORY_TAG_10, "", "", 0) AudioDevice;
    }
}

// 0x800463FC
AudioDevice::AudioDevice()
    : mIsOpen(0), mHeader(0), mLabelData(0), mPlayerBuffer(0), mStreamBuffer(0), mCommonHeapBuffer(0),
      mCommonHeapSize(0), mHeapBuffer(0), mExtraHeapBuffer(0), mExtraHeapSize(0x1E000), m3dManagerBuffer(0), mIsLoadingExtra(0), mUnk408(0),
      mUnk40C(0), mReverbId(0), mLastReverbId(0), mReverbBuffer(0), mReverbBufferSize(0), mIsCompressorOn(1),
      mHasSoundRows(0), mUnk8E4(0) {
    lbl_8087EE88 = new (MEMORY_TAG_10, "", "", 0) unsigned int[0x200];
    memset(lbl_8087EE88, 0, 0x800);
    lbl_8087EE8C = new (MEMORY_TAG_10, "", "", 0) char[0x100];
    memset(lbl_8087EE8C, 0, 0x100);
    sprintf(lbl_8087EE8C, "stream");
}

// 0x800467E4
AudioDevice::~AudioDevice() {
    fn_80047628();
    delete[] lbl_8087EE88;
    lbl_8087EE88 = 0;
    delete[] lbl_8087EE8C;
    lbl_8087EE8C = 0;
}

// 0x80046EE0
int AudioDevice::fn_80046EE0(const char* name) {
    if (mIsOpen != 0) {
        fn_80047628();
    }
    mSource.mLang = fn_8006BA6C();
    mSource.mPath = name;
    AIInit(0);
    AXInit();
    nw4r::snd::SoundSystem::InitSoundSystem(4, 3);

    std::string path(name);
    ConvertPathChar(path);
    path = fn_8006B53C(path);
    if (fn_8006BA6C() == 0) {
        path = fn_8006B594(path);
    }
    if (!FileExist(path.c_str())) {
        path = fn_8006B594(path);
        if (!FileExist(path.c_str())) {
            return 0;
        }
    }
    std::string tablePath(path);
    FileChangeExtension(tablePath, "rsid.csv");
    if (FileExist(tablePath.c_str())) {
        fn_8004A3FC(tablePath.c_str());
    }

    mArchive.Open(path.c_str());
    unsigned int headerSize = mArchive.GetHeaderSize();
    mHeader = MemoryManager::Instance()->AllocFromMem2(headerSize, 0x20, MEMORY_TAG_10, "", "", 0, 0);
    mArchive.LoadHeader(mHeader, headerSize);
    // The original also copies the DVDFileInfo of the archive (+0x14C) to mFileInfo here; the library header has no
    // access to it.
    if (mHasSoundRows == 0) {
        unsigned int labelSize = mArchive.GetLabelStringDataSize();
        mLabelData = MemoryManager::Instance()->AllocFromMem2(labelSize, 0x20, MEMORY_TAG_10, "", "", 0, 0);
        mArchive.LoadLabelStringData(mLabelData, labelSize);
    }

    unsigned int playerSize = mPlayer.GetRequiredMemSize(&mArchive);
    unsigned int streamSize = mPlayer.GetRequiredStrmBufferSize(&mArchive) * 2;
    mPlayerBuffer = MemoryManager::Instance()->AllocFromMem2(playerSize, 0x20, MEMORY_TAG_10, "", "", 0, 0);
    mStreamBuffer = MemoryManager::Instance()->AllocFromMem2(streamSize, 0x20, MEMORY_TAG_10, "", "", 0, 0);
    memset(mPlayerBuffer, 0, playerSize);
    memset(mStreamBuffer, 0, streamSize);
    mPlayer.Setup(&mArchive, mPlayerBuffer, playerSize, mStreamBuffer, streamSize);

    unsigned int managerSize = m3dManager.GetRequiredMemSize(&mArchive);
    m3dManagerBuffer = MemoryManager::Instance()->AllocFromMem2(managerSize, 0x20, MEMORY_TAG_10, "", "", 0, 0);
    m3dManager.Setup(&mArchive, m3dManagerBuffer, managerSize);
    m3dManager.SetMaxPriorityReduction(32);
    m3dManager.SetEngine(&mEngine);
    SetSoundHeap(0x2D5000);

    u8 mode = SCGetSoundMode();
    if (mode == 0) {
        nw4r::snd::detail::AxManager::GetInstance().SetOutputMode(nw4r::snd::OUTPUT_MODE_MONO);
    } else if (mode == 2) {
        nw4r::snd::detail::AxManager::GetInstance().SetOutputMode(nw4r::snd::OUTPUT_MODE_DPL2);
    } else {
        nw4r::snd::detail::AxManager::GetInstance().SetOutputMode(nw4r::snd::OUTPUT_MODE_STEREO);
    }
    mIsOpen = 1;
    return 1;
}

// Gives memory back that is not used any more. The name is descriptive.
static inline void FreeBuffer(unsigned char*& buffer) {
    if (buffer != 0) {
        MemoryManager::Instance()->Free(buffer);
        buffer = 0;
    }
}

// 0x80047628
void AudioDevice::fn_80047628() {
    fn_80049654();
    SetSoundHeap(0);
    mPlayer.Shutdown();
    mArchive.Close();
    FreeBuffer(mHeader);
    FreeBuffer(mLabelData);
    FreeBuffer(mPlayerBuffer);
    FreeBuffer(mStreamBuffer);
    FreeBuffer(m3dManagerBuffer);
    mSoundRows.clear();
    mHasSoundRows = 0;
    mSoundNames.clear();
    mUnk8F4.clear();
    if (mUnk8E4 != 0) {
        delete[] mUnk8E4;
        mUnk8E4 = 0;
    }
    nw4r::snd::SoundSystem::ShutdownSoundSystem();
    mIsOpen = 0;
}

// 0x80047B54
void AudioDevice::SetSoundHeap(unsigned int size) {
    if (mIsOpen == 0) {
        return;
    }
    if (mHeap.IsValid()) {
        if (size == mHeap.GetFreeSize()) {
            return;
        }
        mHeap.Clear();
        mHeap.Destroy();
        MemoryManager::Instance()->Free(mHeapBuffer);
        mHeapBuffer = 0;
        mGroups.clear();
    }
    if (size == 0) {
        return;
    }
    mHeapBuffer = MemoryManager::Instance()->AllocFromMem2(size, 0x20, MEMORY_TAG_10, "", "", 0, 0);
    memset(mHeapBuffer, 0, size);
    mHeap.Create(mHeapBuffer, size);
}

// 0x80047C74
void AudioDevice::fn_80047C74() {
    if (mIsOpen == 0) {
        return;
    }
    if (mUnk408 != 0) {
        mReverbBuffer = MemoryManager::Instance()->AllocFromMem2(mReverbBufferSize, 0x20, MEMORY_TAG_10, "", "", 0, 0);
        memset(mReverbBuffer, 0, mReverbBufferSize);
        mReverb.AssignWorkBuffer(mReverbBuffer, mReverbBufferSize);
    }
    nw4r::snd::detail::RemoteSpeakerManager::GetInstance().GetRemoteSpeaker(0).Setup(OnSpeakerSetup);
}

// 0x80047D20
void AudioDevice::fn_80047D20() {
    if (mIsOpen == 0) {
        return;
    }
    if (mUnk408 != 0) {
        fn_8004A1D4(0);
        mReverb.ReleaseWorkBuffer();
    }
    FreeBuffer(mReverbBuffer);
    nw4r::snd::detail::RemoteSpeakerManager::GetInstance().GetRemoteSpeaker(0).Shutdown(OnSpeakerShutdown);
}

// 0x80047DBC
static void OnGroupRead(s32, DVDFileInfo* info) {
    ((AudioDevice::Group*)info->block.userData)->mIsReading = 0;
}

// 0x80047DCC
void AudioDevice::fn_80047DCC() {
    if (mIsOpen == 0) {
        return;
    }
    mPlayer.Update();
    if (mIsLoadingCommon != 0) {
        for (Group* group = mCommonGroups.begin(); group != mCommonGroups.end(); ++group) {
            if (group->mIsReading != 0) {
                break;
            }
            if (group->mState == 0) {
                group->mState = 1;
                group->mIsReading = 1;
                mFileInfo.block.userData = group;
                if (group->mData == 0 || !DVDReadAsyncPrio(&mFileInfo, group->mData, group->mInfo.size,
                                                           group->mInfo.offset, OnGroupRead, 2)) {
                    group->mState = 4;
                    group->mIsReading = 0;
                }
                break;
            } else if (group->mState == 1) {
                group->mState = 2;
                group->mIsReading = 1;
                mFileInfo.block.userData = group;
                if (group->mWaveData == 0 || !DVDReadAsyncPrio(&mFileInfo, group->mWaveData, group->mInfo.waveDataSize,
                                                               group->mInfo.waveDataOffset, OnGroupRead, 2)) {
                    group->mState = 4;
                    group->mIsReading = 0;
                }
                break;
            } else if (group->mState == 2) {
                group->mState = 3;
                if (!nw4r::snd::fn_805A1C04(&mPlayer, group->mId - 1, group->mData, group->mWaveData)) {
                    group->mState = 4;
                }
            } else if (group->mState == 4) {
                char text[0x100];
                sprintf(text, "SoundError: LoadError Bank[%s]\0", group->mName);
                if (ErrorMessage::instance_ != 0) {
                    ErrorMessage::instance_->AddError(text);
                }
                group->mState = 3;
            }
        }
        mIsLoadingCommon = 0;
        for (Group* group = mCommonGroups.begin(); group != mCommonGroups.end(); ++group) {
            if (group->mState != 3 && group->mState != 4) {
                mIsLoadingCommon = 1;
                return;
            }
        }
    } else if (mIsLoadingExtra != 0) {
        Group* group = &mExtraGroup;
        if (group->mIsReading != 0) {
            return;
        }
        if (group->mState == 0) {
            group->mState = 1;
            group->mIsReading = 1;
            mFileInfo.block.userData = group;
            if (group->mData == 0 ||
                !DVDReadAsyncPrio(&mFileInfo, group->mData, group->mInfo.size, group->mInfo.offset, OnGroupRead, 2)) {
                group->mState = 4;
                group->mIsReading = 0;
            }
        } else if (group->mState == 1) {
            group->mState = 2;
            group->mIsReading = 1;
            mFileInfo.block.userData = group;
            if (group->mWaveData == 0 || !DVDReadAsyncPrio(&mFileInfo, group->mWaveData, group->mInfo.waveDataSize,
                                                           group->mInfo.waveDataOffset, OnGroupRead, 2)) {
                group->mState = 4;
                group->mIsReading = 0;
            }
        } else if (group->mState == 2) {
            group->mState = 3;
            if (!nw4r::snd::fn_805A1C04(&mPlayer, group->mId - 1, group->mData, group->mWaveData)) {
                group->mState = 4;
            }
            mIsLoadingExtra = 0;
        } else if (group->mState == 4) {
            char text[0x100];
            sprintf(text, "SoundError: LoadError Extra Bank[%s]\0", group->mName);
            if (ErrorMessage::instance_ != 0) {
                ErrorMessage::instance_->AddError(text);
            }
            group->mState = 3;
            mIsLoadingExtra = 0;
        }
    } else {
        for (Group* group = mGroups.begin(); group != mGroups.end(); ++group) {
            if (group->mIsReading != 0) {
                return;
            }
            if (group->mState == 0) {
                group->mState = 1;
                group->mIsReading = 1;
                mFileInfo.block.userData = group;
                if (group->mData == 0 || !DVDReadAsyncPrio(&mFileInfo, group->mData, group->mInfo.size,
                                                           group->mInfo.offset, OnGroupRead, 2)) {
                    group->mState = 4;
                    group->mIsReading = 0;
                }
                return;
            } else if (group->mState == 1) {
                group->mState = 2;
                group->mIsReading = 1;
                mFileInfo.block.userData = group;
                if (group->mWaveData == 0 || !DVDReadAsyncPrio(&mFileInfo, group->mWaveData, group->mInfo.waveDataSize,
                                                               group->mInfo.waveDataOffset, OnGroupRead, 2)) {
                    group->mState = 4;
                    group->mIsReading = 0;
                }
                return;
            } else if (group->mState == 2) {
                group->mState = 3;
                if (!nw4r::snd::fn_805A1C04(&mPlayer, group->mId - 1, group->mData, group->mWaveData)) {
                    group->mState = 4;
                }
            } else if (group->mState == 4) {
                char text[0x100];
                sprintf(text, "SoundError: LoadError Bank[%s]\0", group->mName);
                if (ErrorMessage::instance_ != 0) {
                    ErrorMessage::instance_->AddError(text);
                }
                group->mState = 3;
            }
        }
    }
}

// 0x8004829C
int AudioDevice::fn_8004829C(const char** names, unsigned int num) {
    if (mCommonHeapBuffer == 0) {
        mCommonHeapSize = 0;
        for (unsigned int i = 0; i < num; i++) {
            if (names[i] != 0 && strlen(names[i]) != 0) {
                unsigned int id = fn_80049D74(names[i]);
                nw4r::snd::SoundArchive::GroupInfo info;
                mArchive.detail_ReadGroupInfo(id - 1, &info);
                mCommonHeapSize += info.size;
                mCommonHeapSize = mCommonHeapSize + info.waveDataSize + 0x100;
            }
        }
        mCommonHeapBuffer =
            MemoryManager::Instance()->AllocFromMem2(mCommonHeapSize, 0x20, MEMORY_TAG_10, "", "", 0, 0);
        memset(mCommonHeapBuffer, 0, mCommonHeapSize);
    }
    if (!mCommonHeap.IsValid()) {
        mCommonHeap.Create(mCommonHeapBuffer, mCommonHeapSize);
    }
    for (unsigned int i = 0; i < num; i++) {
        if (names[i] != 0 && strlen(names[i]) != 0) {
            unsigned int id = fn_80049D74(names[i]);
            Group group;
            sprintf(group.mName, "%s\0", names[i]);
            group.mId = id;
            mArchive.detail_ReadGroupInfo(id - 1, &group.mInfo);
            group.mData = (unsigned char*)mCommonHeap.Alloc(group.mInfo.size);
            group.mWaveData = (unsigned char*)mCommonHeap.Alloc(group.mInfo.waveDataSize);
            mCommonHeap.SaveState();
            group.mHeapLevel = mCommonHeap.GetCurrentLevel();
            mCommonGroups.push_back(group);
            mIsLoadingCommon = 1;
        }
    }
    return 1;
}

// 0x8004895C
void AudioDevice::fn_8004895C() {
    if (mIsOpen == 0) {
        return;
    }
    if (mCommonHeap.IsValid()) {
        mCommonHeap.Clear();
        mCommonHeap.Destroy();
        MemoryManager::Instance()->Free(mCommonHeapBuffer);
        mCommonHeapBuffer = 0;
    }
    mCommonGroups.clear();
    mIsLoadingCommon = 0;
}

// 0x800489F4
int AudioDevice::fn_800489F4(const char* name) {
    if (mIsOpen == 0) {
        return 1;
    }
    if (name == 0 || strlen(name) == 0) {
        return 0;
    }
    unsigned int id = fn_80049D74(name);
    for (Group* it = mGroups.begin(); it != mGroups.end(); ++it) {
        if (id == it->mId) {
            it->mRefCount++;
            return 1;
        }
    }
    Group group;
    sprintf(group.mName, "%s\0", name);
    group.mId = id;
    mArchive.detail_ReadGroupInfo(id - 1, &group.mInfo);
    group.mData = (unsigned char*)mHeap.Alloc(group.mInfo.size);
    group.mWaveData = (unsigned char*)mHeap.Alloc(group.mInfo.waveDataSize);
    mHeap.SaveState();
    group.mHeapLevel = mHeap.GetCurrentLevel();
    mGroups.push_back(group);
    return 1;
}

// 0x80048F8C
int AudioDevice::fn_80048F8C(const char* name) {
    if (mIsOpen == 0) {
        return 0;
    }
    if (name == 0) {
        for (Group* group = mGroups.begin(); group != mGroups.end(); ++group) {
            if (group->mState != 3 && group->mState != 4) {
                return 1;
            }
        }
        if (mIsLoadingCommon != 0 && IsLoadingCommon()) {
            return 1;
        }
        if (IsLoadingExtra() && fn_800498A4()) {
            return 1;
        }
    } else {
        if (instance_->fn_80049D74(name) - 1 != nw4r::snd::SoundArchive::INVALID_ID) {
            unsigned int id = fn_80049D74(name);
            for (Group* group = mGroups.begin(); group != mGroups.end(); ++group) {
                if (id == group->mId && group->mState != 3 && group->mState != 4) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

// 0x80049268
int AudioDevice::fn_80049268(const char* name) {
    if (mIsOpen == 0) {
        return 1;
    }
    unsigned int id = fn_80049D74(name);
    for (Group* group = mGroups.begin(); group != mGroups.end(); ++group) {
        if (id == group->mId) {
            return 1;
        }
    }
    return 0;
}

// 0x8004937C
void AudioDevice::fn_8004937C(const char* name) {
    if (mIsOpen == 0 || !mHeap.IsValid()) {
        return;
    }
    if (name == 0 || strlen(name) == 0) {
        return;
    }
    unsigned int id = fn_80049D74(name);
    for (Group* group = mGroups.begin(); group != mGroups.end();) {
        if (id == group->mId) {
            group->mRefCount--;
            if (group->mRefCount <= 0) {
                mGroups.erase(group);
            } else {
                ++group;
            }
        } else {
            ++group;
        }
    }
    int level = 0;
    for (Group* group = mGroups.begin(); group != mGroups.end(); ++group) {
        if (level < group->mHeapLevel) {
            level = group->mHeapLevel;
        }
    }
    if (level < mHeap.GetCurrentLevel()) {
        mHeap.LoadState(level);
    }
}

// 0x80049654
void AudioDevice::fn_80049654() {
    if (mIsOpen != 0) {
        mGroups.clear();
        mHeap.LoadState(0);
    }
}

// 0x800496C0
int AudioDevice::fn_800496C0(const char* name) {
    if (name == 0 || strlen(name) == 0) {
        return 0;
    }
    unsigned int id = fn_80049D74(name);
    if (mExtraGroup.mId == id) {
        return 1;
    }
    mExtraHeapBuffer = MemoryManager::Instance()->AllocFromMem2(mExtraHeapSize, 0x20, MEMORY_TAG_10, "", "", 0, 0);
    memset(mExtraHeapBuffer, 0, mExtraHeapSize);
    mExtraHeap.Create(mExtraHeapBuffer, mExtraHeapSize);
    Group& group = mExtraGroup;
    sprintf(group.mName, "%s\0", name);
    group.mId = id;
    mArchive.detail_ReadGroupInfo(id - 1, &group.mInfo);
    group.mData = (unsigned char*)mExtraHeap.Alloc(group.mInfo.size);
    group.mWaveData = (unsigned char*)mExtraHeap.Alloc(group.mInfo.waveDataSize);
    group.mHeapLevel = mHeap.GetCurrentLevel();
    mIsLoadingExtra = 1;
    return 1;
}

// 0x800498A4
int AudioDevice::fn_800498A4() {
    if (mIsLoadingExtra != 0 && mExtraGroup.mState != 3 && mExtraGroup.mState != 4) {
        return 1;
    }
    return 0;
}

// 0x800498D4
void AudioDevice::fn_800498D4() {
    if (mIsOpen == 0) {
        return;
    }
    if (mExtraHeap.IsValid()) {
        mExtraHeap.Clear();
        mExtraHeap.Destroy();
        MemoryManager::Instance()->Free(mExtraHeapBuffer);
        mExtraHeapBuffer = 0;
    }
    mExtraGroup = Group();
    mIsLoadingExtra = 0;
}

// 0x800499D0
unsigned int AudioDevice::fn_800499D0() {
    return nw4r::snd::detail::AxManager::GetInstance().GetOutputMode();
}

// 0x800499F4
void AudioDevice::fn_800499F4(nw4r::snd::OutputMode mode) {
    nw4r::snd::detail::AxManager::GetInstance().SetOutputMode(mode);
}

// 0x80049A28
float AudioDevice::fn_80049A28() {
    return nw4r::snd::detail::AxManager::GetInstance().GetMasterVolume();
}

// 0x80049AAC
void AudioDevice::fn_80049AAC(float volume) {
    nw4r::snd::detail::AxManager::GetInstance().SetMasterVolume(volume, 0);
}

// 0x80049AE4
int AudioDevice::fn_80049AE4(nw4r::snd::SoundHandle* handle, unsigned int sound,
                             const nw4r::snd::SoundStartable::StartInfo* info) {
    if (mIsOpen == 0) {
        return 0;
    }
    return mPlayer.detail_StartSound(handle, sound - 1, info);
}

// 0x80049B08 fn_80049B08 is the same with SoundStartable::detail_PrepareSound, which is private in the library header.

// 0x80049B2C
bool AudioDevice::fn_80049B2C(unsigned int sound) {
    if (mIsOpen != 0) {
        return mArchive.GetSoundType(sound - 1) == nw4r::snd::SOUND_TYPE_STRM;
    }
    return false;
}

// 0x80049B74
unsigned int AudioDevice::fn_80049B74(const char* name) {
    if (mHasSoundRows != 0) {
        SoundRowMap::iterator it = mSoundRows.find(crc32(name));
        if (it != mSoundRows.end()) {
            return it->second.mId + 1;
        }
        return 0;
    }
    if (mIsOpen != 0) {
        return mArchive.ConvertLabelStringToSoundId(name) + 1;
    }
    return 0;
}

// 0x80049C3C
int AudioDevice::fn_80049C3C(const char* name) {
    if (mHasSoundRows != 0) {
        SoundRowMap::iterator it = mSoundRows.find(crc32(name));
        if (it != mSoundRows.end()) {
            return it->second.mUnk04;
        }
    }
    return 0;
}

// 0x80049CDC
const char* AudioDevice::fn_80049CDC(unsigned int sound) {
    if (mHasSoundRows != 0) {
        NameMap::iterator it = mSoundNames.find(sound - 1);
        if (it != mSoundNames.end()) {
            return it->second;
        }
        return 0;
    }
    if (mIsOpen != 0) {
        return mArchive.GetSoundLabelString(sound - 1);
    }
    return 0;
}

// 0x80049D74
unsigned int AudioDevice::fn_80049D74(const char* name) {
    if (mHasSoundRows != 0) {
        SoundRowMap::iterator it = mSoundRows.find(crc32(name));
        if (it != mSoundRows.end()) {
            return it->second.mId + 1;
        }
        return 0;
    }
    if (IsOpen()) {
        return mArchive.ConvertLabelStringToGroupId(name) + 1;
    }
    return 0;
}

// 0x80049E3C
int AudioDevice::fn_80049E3C(unsigned int sound) {
    return 1;
}

// 0x80049E44
float AudioDevice::fn_80049E44(SoundCore* core) {
    return mEngine.fn_800CB1F4(this, core);
}

// 0x80049E54
void AudioDevice::fn_80049E54(const db::ReverbPresetParam* info) {
    nw4r::snd::detail::FxReverbStdParam param;
    param.fusedMode = info->mFusedMode;
    param.fusedTime = info->mFusedTime;
    int filter = (int)info->mFilter > 5 ? (int)info->mFilter : 5;
    param.iirType = (filter < 40 ? ((int)info->mFilter > 5 ? (int)info->mFilter : 5) : 40) / 5 - 1;
    param.damping = info->mDamping;
    param.preDelayTimeMax = 0.05f;
    param.preDelayTime = info->mPreDelayTime < 0.05f ? info->mPreDelayTime : 0.05f;
    param.coloration = info->mColoration;
    param.earlyGain = info->mEarlyGain;
    param.fusedGain = info->mFusedGain;
    param.outGain = 0.5f;
    mReverbParams.insert(ReverbMap::value_type(info->mId, param));
    mReverb.SetParam(param);
    unsigned int size = mReverb.GetRequiredMemSize();
    if (mReverbBufferSize < size) {
        mReverbBufferSize = size;
    }
}

// 0x8004A03C
void AudioDevice::fn_8004A03C() {
    fn_8004A1D4(0);
    mReverbParams.clear();
    mReverbBufferSize = 0;
    mReverbId = 0;
    mLastReverbId = 0;
}

// 0x8004A1D4
void AudioDevice::fn_8004A1D4(int id) {
    if (mUnk408 == 0) {
        return;
    }
    if (id == mReverbId) {
        return;
    }
    mLastReverbId = mReverbId;
    if (id <= 0) {
        nw4r::snd::detail::AxManager::GetInstance().ClearEffect(nw4r::snd::AUX_A, 0);
        mReverbId = 0;
        return;
    }
    ReverbMap::iterator it = mReverbParams.find(id);
    if (it != mReverbParams.end()) {
        mReverb.SetParam(it->second);
        if (mReverbId <= 0) {
            nw4r::snd::detail::AxManager::GetInstance().AppendEffect(nw4r::snd::AUX_A, &mReverb);
        }
    }
    mReverbId = id;
}

// 0x8004A2CC
void AudioDevice::fn_8004A2CC(int isOff, int mask, int frame) {
    if (isOff != 0) {
        if (mUnk40C == 0) {
            nw4r::snd::detail::AxManager::GetInstance().ClearEffect(nw4r::snd::AUX_A, frame * 1000 / 30);
        }
        mUnk40C |= mask;
    } else {
        mUnk40C &= ~mask;
        if (mUnk40C == 0 && mReverbId > 0) {
            nw4r::snd::detail::AxManager::GetInstance().AppendEffect(nw4r::snd::AUX_A, &mReverb);
        }
    }
}

// 0x8004A388
void AudioDevice::fn_8004A388(int isOn) {
    if (isOn != 0 && mIsCompressorOn == 0) {
        AXSetCompressor(1);
        mIsCompressorOn = 1;
    } else if (isOn == 0 && mIsCompressorOn != 0) {
        AXSetCompressor(0);
        mIsCompressorOn = 0;
    }
}

// 0x8004A3FC
void AudioDevice::fn_8004A3FC(const char* path) {
    if (mHasSoundRows != 0) {
        return;
    }
    int size = 0;
    char* buffer = Loader::sInstance->ReadFile(path, &size, 0x20);
    Csv csv;
    csv.SetData(buffer, size);
    do {
        char name[0x100];
        sprintf(name, "%s\0", csv.GetNextCell());
        unsigned int id = atoi(csv.GetNextCell());
        int number = atoi(csv.GetNextCell());
        if (atoi(csv.GetNextCell()) > 0) {
            lbl_8087EE88[number / 32] |= 1 << (number % 32);
        }
        int last = atoi(csv.GetNextCell());
        SoundRow& row = mSoundRows[crc32(name)];
        row.mId = id;
        row.mUnk04 = last;
    } while (csv.NextLine());
    Loader::sInstance->FreeFile(buffer);
    mHasSoundRows = 1;
}

// 0x8004A660
void AudioDevice::fn_8004A660() {}

}  // namespace atn
