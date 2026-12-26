#ifndef ATN_AUDIODEVICE_H
#define ATN_AUDIODEVICE_H

#include "atn/SimpleVector.h"
#include "atn/Sound3dEngine.h"
#include "atn/Sound3dListener.h"
#include "std/basic_string.h"
#include "std/map.h"

#include <nw4r/snd/snd_AxManager.h>
#include <nw4r/snd/snd_BasicSound.h>
#include <nw4r/snd/snd_DvdSoundArchive.h>
#include <nw4r/snd/snd_FxChorusDpl2.h>
#include <nw4r/snd/snd_FxDelayDpl2.h>
#include <nw4r/snd/snd_FxReverbStdDpl2.h>
#include <nw4r/snd/snd_SoundArchivePlayer.h>
#include <nw4r/snd/snd_SoundHeap.h>
#include <nw4r/ut/ut_LinkList.h>
#include <revolution/DVD.h>

namespace db {
struct ReverbPresetParam;
}

namespace nw4r {
namespace snd {

// Manager of the library version in the game, sizeof 0x2C; the header of the library (snd_Sound3DManager.h) describes an
// older one.
class Sound3DManager : public detail::BasicSound::AmbientParamUpdateCallback,
                       public detail::BasicSound::AmbientArgAllocaterCallback {
public:
    Sound3DManager();  // 0x80715D90

    virtual void detail_Update(void*, u32 id, u32 voiceOutCount, SoundAmbientParam* param);
    virtual u32 GetPriority(void*, u32 param);
    virtual u32 GetVoiceOutCount(void*, u32 param);
    virtual void* detail_AllocAmbientArg(u32 size);
    virtual void detail_FreeAmbientArg(void*, const detail::BasicSound* sound);

    u32 GetRequiredMemSize(const SoundArchive* archive);                 // 0x80715DF0
    bool Setup(const SoundArchive* archive, unsigned char* buffer, u32 size);  // 0x80715E50
    void SetEngine(Sound3DEngine* engine);                               // 0x80715E90
    void SetMaxPriorityReduction(int max) { mMaxPriorityReduction = max; }

    // Inlined in 0x800C7DC4 and 0x800C7E70; the names are descriptive.
    void AddListener(Sound3DListener* listener) { mListeners.PushBack(listener); }
    void RemoveListener(Sound3DListener* listener) { mListeners.Erase(listener); }

private:
    int mUnk08;                              // +0x08: pool of the parameters
    Sound3DListenerList mListeners;          // +0x0C
    Sound3DEngine* mEngine;       // +0x18
    int mMaxPriorityReduction;               // +0x1C
    float mUnk20;                            // +0x20
    float mUnk24;                            // +0x24
    int mUnk28;                              // +0x28
};

}  // namespace snd
}  // namespace nw4r

namespace atn {

class SoundCore;

// Sound archive, its player and the effects, sizeof 0x92C. SetSoundHeap__Q23atn11AudioDeviceFUi and
// instance___Q23atn11AudioDevice are listed in LastWorld_tools.rso. Vtable 0x80777520.
class AudioDevice {
public:
    // Group of the sound archive that is loaded into a heap, sizeof 0x54. The names are descriptive.
    struct Group {
        // 0x800465E8
        Group() : mId(0), mRefCount(1), mHeapLevel(0), mState(0), mIsReading(0), mData(0), mWaveData(0) {}

        char mName[0x20];                            // +0x00
        unsigned int mId;                            // +0x20: one more than the number in the archive
        int mRefCount;                               // +0x24
        int mHeapLevel;                              // +0x28: state of the heap behind this group
        int mState;                                  // +0x2C: 0 new, 1 data, 2 wave data, 3 finished, 4 error
        int mIsReading;                              // +0x30
        nw4r::snd::SoundArchive::GroupInfo mInfo;    // +0x34
        unsigned char* mData;                                 // +0x4C
        unsigned char* mWaveData;                             // +0x50
    };

    // Row of the table with the sounds, "rsid.csv", with the crc32 of the name as key. The names are descriptive.
    struct SoundRow {
        unsigned int mId;  // +0x00: number of the sound or group in the archive
        int mUnk04;        // +0x04: last column
    };

    AudioDevice();           // 0x800463FC
    virtual ~AudioDevice();  // 0x800467E4

    static void Create();  // 0x800463A8, the name is descriptive

    // The names of these functions are unknown.
    int fn_80046EE0(const char* path);  // 0x80046EE0: opens the archive
    void fn_80047628();                 // 0x80047628: closes it
    void SetSoundHeap(unsigned int size);  // 0x80047B54
    void fn_80047C74();                 // 0x80047C74: starts the reverb and the speaker of the remote control
    void fn_80047D20();                 // 0x80047D20: stops them
    void fn_80047DCC();                 // 0x80047DCC: update

    // Groups that stay loaded.
    int fn_8004829C(const char** names, unsigned int num);  // 0x8004829C
    void fn_8004895C();                                     // 0x8004895C

    // Groups in the heap of SetSoundHeap.
    int fn_800489F4(const char* name);   // 0x800489F4: loads one
    int fn_80048F8C(const char* name);   // 0x80048F8C: 1 while the group is loading, without a name any group
    int fn_80049268(const char* name);   // 0x80049268: 1 if the group is in the list
    void fn_8004937C(const char* name);  // 0x8004937C: releases one
    void fn_80049654();                  // 0x80049654: releases all

    // The single extra group.
    int fn_800496C0(const char* name);  // 0x800496C0: loads it
    int fn_800498A4();                  // 0x800498A4: 1 while it is loading
    void fn_800498D4();                 // 0x800498D4: releases it

    unsigned int fn_800499D0();                           // 0x800499D0: output mode
    void fn_800499F4(nw4r::snd::OutputMode mode);         // 0x800499F4
    float fn_80049A28();                                  // 0x80049A28: main volume
    void fn_80049AAC(float volume);                       // 0x80049AAC

    // 0x80049AE4
    int fn_80049AE4(nw4r::snd::SoundHandle* handle, unsigned int sound,
                    const nw4r::snd::SoundStartable::StartInfo* info);
    // 0x80049B08: only prepares the sound
    int fn_80049B08(nw4r::snd::SoundHandle* handle, unsigned int sound,
                    const nw4r::snd::SoundStartable::StartInfo* info);
    bool fn_80049B2C(unsigned int sound);  // 0x80049B2C: whether the sound is a stream

    // One more than the number of a sound, or 0 if there is none with this name. The name is unknown.
    unsigned int fn_80049B74(const char* name);
    int fn_80049C3C(const char* name);              // 0x80049C3C: last column of the table
    const char* fn_80049CDC(unsigned int sound);    // 0x80049CDC: name of a sound
    unsigned int fn_80049D74(const char* name);     // 0x80049D74: like 0x80049B74 for a group
    int fn_80049E3C(unsigned int sound);            // 0x80049E3C: always 1
    float fn_80049E44(SoundCore* core);             // 0x80049E44

    void fn_80049E54(const db::ReverbPresetParam* info);  // 0x80049E54: adds settings of the reverb
    void fn_8004A03C();                             // 0x8004A03C: removes them
    void fn_8004A1D4(int id);                       // 0x8004A1D4: uses the settings with this number, 0 for none
    void fn_8004A2CC(int isOff, int mask, int frame);  // 0x8004A2CC: switches the reverb off and on, frame in 1/60 s
    void fn_8004A388(int isOn);                     // 0x8004A388: compressor
    void fn_8004A3FC(const char* path);             // 0x8004A3FC: reads the table of the sounds
    void fn_8004A660();                             // 0x8004A660: empty

    // Inlined in 0x80488E00; the names are descriptive.
    int GetSoundId(const char* name) { return fn_80049B74(name) - 1; }
    bool HasSound(const char* name) { return GetSoundId(name) != -1; }

    // The same for a group, inlined in 0x800C3094, 0x800C3124 and 0x800C3184; the name is descriptive.
    bool HasGroup(const char* name) { return fn_80049D74(name) - 1 != -1; }

    // Inlined in 0x8004AE84; the name is descriptive.
    bool IsOpen() const { return mIsOpen != 0; }

    static AudioDevice* GetInstance() { return instance_; }

    // SoundManager and GameTask use some of the members below.
    typedef std::map<unsigned int, SoundRow> SoundRowMap;
    typedef std::map<unsigned int, const char*> NameMap;
    typedef std::map<int, nw4r::snd::detail::FxReverbStdParam> ReverbMap;

    // Inlined in 0x80048F8C; the name is descriptive.
    int IsLoadingCommon() const {
        for (const Group* group = mCommonGroups.begin(); group != mCommonGroups.end(); ++group) {
            if (group->mState != 3 && group->mState != 4) {
                return 1;
            }
        }
        return 0;
    }

    // Descriptive name.
    bool IsLoadingExtra() const { return mIsLoadingExtra != 0; }

    // Path and language of the open archive. The name is descriptive.
    struct Source {
        Source() : mLang(-1) {}

        int mLang;          // +0x00
        std::string mPath;  // +0x04
    };

    int mIsOpen;                           // +0x04: set once the sound archive is open (0x80049C08)
    nw4r::snd::DvdSoundArchive mArchive;          // +0x08
    unsigned char* mHeader;                       // +0x194
    unsigned char* mLabelData;                    // +0x198
    DVDFileInfo mFileInfo;                        // +0x19C: copy of that of the archive
    nw4r::snd::SoundArchivePlayer mPlayer;        // +0x1D8
    unsigned char* mPlayerBuffer;                 // +0x2C4
    unsigned char* mStreamBuffer;                 // +0x2C8
    nw4r::snd::SoundHeap mCommonHeap;             // +0x2CC
    unsigned char* mCommonHeapBuffer;             // +0x2F8
    unsigned int mCommonHeapSize;                 // +0x2FC
    nw4r::snd::SoundHeap mHeap;                   // +0x300
    unsigned char* mHeapBuffer;                   // +0x32C
    nw4r::snd::SoundHeap mExtraHeap;              // +0x330
    unsigned char* mExtraHeapBuffer;              // +0x35C
    unsigned int mExtraHeapSize;                  // +0x360
    nw4r::snd::Sound3DManager m3dManager;         // +0x364
    unsigned char* m3dManagerBuffer;              // +0x390
    SimpleVector<Group> mGroups;                  // +0x394
    SimpleVector<Group> mCommonGroups;            // +0x3A0
    Group mExtraGroup;                            // +0x3AC
    int mIsLoadingCommon;                         // +0x400
    int mIsLoadingExtra;                          // +0x404
    int mUnk408;                                  // +0x408: the reverb is used
    int mUnk40C;                                  // +0x40C: reasons for switching the reverb off
    nw4r::snd::FxReverbStdDpl2 mReverb;           // +0x410
    nw4r::snd::FxChorusDpl2 mChorus;              // +0x640
    nw4r::snd::FxDelayDpl2 mDelay;                // +0x7C4
    ReverbMap mReverbParams;                      // +0x8AC
    int mReverbId;                                // +0x8BC: settings in use
    int mLastReverbId;                            // +0x8C0: settings before the last change
    unsigned char* mReverbBuffer;                 // +0x8C4
    unsigned int mReverbBufferSize;               // +0x8C8
    int mIsCompressorOn;                          // +0x8CC
    SoundRowMap mSoundRows;                       // +0x8D0
    int mHasSoundRows;                            // +0x8E0
    char* mUnk8E4;                                // +0x8E4
    NameMap mSoundNames;                          // +0x8E8: name of a sound
    NameMap mUnk8F4;                              // +0x8F4
    Sound3dEngine mEngine;                        // +0x900
    Source mSource;                               // +0x91C

    static AudioDevice* instance_;  // 0x8087EE90
};

} // namespace atn

#endif // ATN_AUDIODEVICE_H
