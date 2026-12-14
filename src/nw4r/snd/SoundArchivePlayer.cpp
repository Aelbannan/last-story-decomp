// nw4r::snd::SoundArchivePlayer (retail snd_SoundArchivePlayer.cpp).
// Only the functions below are implemented in this TU slice; the rest
// of the retail TU (Setup/Shutdown, sound preparation, player heap
// creation) is left for a later pass.
#include "nw4r/snd/SoundArchivePlayer.h"

namespace nw4r {
namespace snd {

u32 SoundArchivePlayer::GetRequiredStrmBufferSize(const SoundArchive* arc) {
    if (arc == NULL) {
#line 272
        nw4r::db::Panic("snd_SoundArchivePlayer.cpp", __LINE__,
                        "NW4R:Pointer must not be NULL (arc)");
    }

    SoundArchive::SoundArchivePlayerInfo info;
    u32 strmChannelCount = 0;
    if (arc->ReadSoundArchivePlayerInfo(&info)) {
        strmChannelCount = (u32)info.strmChannelCount;
    }
    return strmChannelCount * 0xA000;
}

const SoundArchive& SoundArchivePlayer::GetSoundArchive() const {
    if (mSoundArchive == NULL) {
#line 691
        nw4r::db::Panic("snd_SoundArchivePlayer.cpp", __LINE__,
                        "Setup is not completed.");
    }
    return *mSoundArchive;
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
