#ifndef NW4R_SND_STRM_SOUND_H
#define NW4R_SND_STRM_SOUND_H
#include <nw4r/types_nw4r.h>

#include <nw4r/snd/snd_BasicSound.h>
#include <nw4r/snd/snd_StrmPlayer.h>
#include <nw4r/snd/snd_debug.h>

#include <nw4r/ut.h>

extern "C" const char lbl_80796E88[];
extern "C" const char lbl_80796E4C[];
extern "C" const char lbl_80797068[];
extern "C" const char lbl_80797044[];
extern "C" const char lbl_80796FD8[];
extern "C" const char lbl_80796FB4[];
extern "C" const char lbl_80797038[];
extern "C" const char lbl_80797014[];
extern "C" const char lbl_80797008[];
extern "C" const char lbl_80796FE4[];

namespace nw4r {
namespace snd {

// Forward declarations
class StrmSoundHandle;

namespace detail {
template <typename T> class SoundInstanceManager;
class StrmBufferPool;
} // namespace detail

namespace detail {

class StrmSound : public BasicSound {
    friend class nw4r::snd::StrmSoundHandle;

public:
    virtual const ut::detail::RuntimeTypeInfo* GetRuntimeTypeInfo() const {
        return &typeInfo;
    }

    static ut::detail::RuntimeTypeInfo typeInfo;

public:
    StrmSound(SoundInstanceManager<StrmSound>* pManager, int priority,
              int ambientPriority);

    virtual void Shutdown(); // at 0x28
    virtual bool IsPrepared() const {
        return mStrmPlayer.IsPrepared();
    } // at 0x2C

    virtual bool IsAttachedTempSpecialHandle();   // at 0x5C
    virtual void DetachTempSpecialHandle();       // at 0x60

    virtual BasicPlayer& GetBasicPlayer() {
        return mStrmPlayer;
    } // at 0x68
    virtual const BasicPlayer& GetBasicPlayer() const {
        return mStrmPlayer;
    } // at 0x6C

    int Setup(StrmBufferPool* pPool, int channels, u16 trackMask);
    bool Prepare(StrmPlayer::StartOffsetType offsetType, s32 offset,
                 ut::FileStream* pStream);
    void SetTrackVolume(u32 trackFlags, f32 volume, int frames);

    virtual void InitParam();
    virtual void UpdateMoveValue();
    virtual void OnUpdatePlayerPriority();
    virtual void UpdateParam();

    char* GetFileStreamBuffer() {
        return mFileStreamBuffer;
    }
    s32 GetFileStreamBufferSize() {
        return sizeof(mFileStreamBuffer);
    }

    static DebugSoundType GetSoundType() {
        return DEBUG_SOUND_TYPE_STRMSOUND;
    }
    static const char* WarnFile() { return lbl_80796E88; }
    static const char* WarnMsg() { return lbl_80796E4C; }
    static const char* AssertEmptyFile() { return lbl_80797068; }
    static const char* AssertEmptyMsg() { return lbl_80797044; }
    static const char* AssertElemFile() { return lbl_80796FD8; }
    static const char* AssertElemMsg() { return lbl_80796FB4; }
    static const char* AssertPtrFile() { return lbl_80797038; }
    static const char* AssertPtrMsg() { return lbl_80797014; }
    static const char* AssertNodeFile() { return lbl_80797008; }
    static const char* AssertNodeMsg() { return lbl_80796FE4; }

private:
    static const int FILE_STREAM_BUFFER_SIZE = 512;

private:
    StrmPlayer mStrmPlayer;                    // at 0x110
    StrmSoundHandle* mTempSpecialHandle;       // at 0xE28
    SoundInstanceManager<StrmSound>* mManager; // at 0xE2C
    MoveValue<f32, int> mTrackVolume[StrmPlayer::STRM_TRACK_MAX]; // at 0xE30
    ut::FileStream* mFileStream;               // at 0xEB0
    char mFileStreamBuffer[FILE_STREAM_BUFFER_SIZE]; // at 0xEB4
};

} // namespace detail
} // namespace snd
} // namespace nw4r

#endif
