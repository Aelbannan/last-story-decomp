#ifndef NW4R_SND_WAVE_SOUND_H
#define NW4R_SND_WAVE_SOUND_H
#include <nw4r/types_nw4r.h>

#include <nw4r/snd/snd_BasicSound.h>
#include <nw4r/snd/snd_WsdPlayer.h>
#include <nw4r/snd/snd_debug.h>

#include <nw4r/ut.h>

extern "C" const char lbl_80796EDC[];
extern "C" const char lbl_80796EA0[];
extern "C" const char lbl_80796FA8[];
extern "C" const char lbl_80796F84[];
extern "C" const char lbl_80796F18[];
extern "C" const char lbl_80796EF4[];
extern "C" const char lbl_80796F78[];
extern "C" const char lbl_80796F54[];
extern "C" const char lbl_80796F48[];
extern "C" const char lbl_80796F24[];

namespace nw4r {
namespace snd {

// Forward declarations
class WaveSoundHandle;

namespace detail {
template <typename T> class SoundInstanceManager;
} // namespace detail

namespace detail {

class WaveSound : public BasicSound {
    friend class nw4r::snd::WaveSoundHandle;

public:
    NW4R_UT_RTTI_DECL(WaveSound);

public:
    WaveSound(SoundInstanceManager<WaveSound>* pManager, int priority, int arg);

    virtual void Shutdown(); // at 0x10
    virtual bool IsPrepared() const {
        return mPreparedFlag;
    } // at 0x14

    virtual void OnUpdatePlayerPriority();      // at 0x2C
    virtual bool IsAttachedTempSpecialHandle();   // at 0x18
    virtual void DetachTempSpecialHandle();       // at 0x1C

    virtual BasicPlayer& GetBasicPlayer() {
        return mWsdPlayer;
    } // at 0x24
    virtual const BasicPlayer& GetBasicPlayer() const {
        return mWsdPlayer;
    } // at 0x28

    bool Prepare(const void* pWsdData, s32 wsdOffset,
                 WsdPlayer::StartOffsetType startType, s32 startOffset,
                 const WsdPlayer::WsdCallback* pCallback, u32 callbackArg);

    void SetChannelPriority(int priority);
    void SetReleasePriorityFix(bool flag);

    bool ReadWaveDataInfo(WaveDataInfo* pDataInfo) const {
        return mWsdPlayer.ReadWaveDataInfo(pDataInfo);
    }

    u32 GetPlaySamplePosition() const {
        return mWsdPlayer.GetPlaySamplePosition();
    }

    static DebugSoundType GetSoundType() {
        return DEBUG_SOUND_TYPE_WAVESOUND;
    }
    static const char* WarnFile() { return lbl_80796EDC; }
    static const char* WarnMsg() { return lbl_80796EA0; }
    static const char* AssertEmptyFile() { return lbl_80796FA8; }
    static const char* AssertEmptyMsg() { return lbl_80796F84; }
    static const char* AssertElemFile() { return lbl_80796F18; }
    static const char* AssertElemMsg() { return lbl_80796EF4; }
    static const char* AssertPtrFile() { return lbl_80796F78; }
    static const char* AssertPtrMsg() { return lbl_80796F54; }
    static const char* AssertNodeFile() { return lbl_80796F48; }
    static const char* AssertNodeMsg() { return lbl_80796F24; }

private:
    WsdPlayer mWsdPlayer;                      // at 0x110
    WaveSoundHandle* mTempSpecialHandle;       // at 0x228
    SoundInstanceManager<WaveSound>* mManager; // at 0x22C
    bool mPreparedFlag;                        // at 0x230
};

} // namespace detail
} // namespace snd
} // namespace nw4r

#endif
