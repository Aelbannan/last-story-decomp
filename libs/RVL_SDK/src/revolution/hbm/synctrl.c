// High-level C reconstruction of RVL_SDK/src/revolution/hbm/synctrl
#include <types.h>
#include <revolution/ax/AXVPB.h>
#include <revolution/ax/AXAlloc.h>

struct HBMSYNSYNTH;
struct HBMSYNVOICE;

extern u32 __HBMSYNVolumeAttenuation[];
extern struct HBMSYNVOICE* __HBMSYNVoice;

extern "C" void __HBMSYNSetVoiceToRelease(struct HBMSYNVOICE*);
extern "C" s32 HBMAllocIndex(u32);
extern "C" void HBMFreeIndex(s32);
extern "C" void HBMMIXInitChannel(AXVPB*, s32, s32, s32, s32);
extern "C" void HBMMIXReleaseChannel(AXVPB*);
extern "C" void __HBMSYNSetupPitch(struct HBMSYNVOICE*);
extern "C" void __HBMSYNSetupVolume(struct HBMSYNVOICE*);
extern "C" void __HBMSYNSetupPan(struct HBMSYNVOICE*);
extern "C" void __HBMSYNSetupVolumeEnvelope(struct HBMSYNVOICE*);
extern "C" s32 __HBMSYNGetVoiceFader(struct HBMSYNVOICE*);
extern "C" s32 __HBMSYNGetVoiceInput(struct HBMSYNVOICE*);
extern "C" void __HBMSYNSetupSample(struct HBMSYNVOICE*);
extern "C" void __HBMSYNSetupSrc(struct HBMSYNVOICE*);
extern "C" void __HBMSYNClearVoiceReferences(void*);

typedef struct HBMSYNVOICE {
    u32 index;
    AXVPB* axvpb;
    struct HBMSYNSYNTH* synth;
    u8 channel;
    u8 key;
    u8 velocity;
    u8 _pad0F;
    void* instrumentEntry;
    void* region;
    void* keygroup;
    void* sample;
    u8 rest[0x4C - 0x20];
} HBMSYNVOICE;

// Instrument bank entry: 0x18 bytes, keygroup/region indices at 0x10/0x14.
typedef struct HBMSYNINSTRUMENT {
    u8  data[0x10];
    u32 keyGroupIndex;    /* 0x10 - index into regions */
    u32 keyGroupDataIdx;  /* 0x14 - index into keygroups */
} HBMSYNINSTRUMENT;

// Region entry: 0x50 bytes (opaque to this TU).
typedef struct HBMSYNREGION {
    u8 data[0x50];
} HBMSYNREGION;

// Keygroup entry: 0x10 bytes, sample index at 0x0C.
typedef struct HBMSYNKEYGROUP {
    u8  data[0x0C];
    u16 sampleIndex;      /* 0x0C - index into samples */
    u8  _pad[0x10 - 0x0E]; /* 0x0E - stride is 0x10 */
} HBMSYNKEYGROUP;

// Sample entry: 0x2E bytes (opaque to this TU).
typedef struct HBMSYNSAMPLE {
    u8 data[0x2E];
} HBMSYNSAMPLE;

// Region numbers of one program, one for every key
typedef struct HBMSYNPROGRAM {
    u16 regionIndex[128];
} HBMSYNPROGRAM;

typedef struct HBMSYNSYNTH {
    struct HBMSYNSYNTH* next;
    struct HBMSYNSYNTH* prev;
    HBMSYNPROGRAM* programs;
    void* instruments;
    void* regions;
    void* keygroups;
    void* samples;
    u8 _pad1[0x28 - 0x1C];
    HBMSYNPROGRAM* instrPtr[16];
    u8 _pad2[0x6C - 0x68];
    u32 volume[16];
    s32 pan[16];
    u8 ctrl[16];
    u8 inBuf[0x300];
    u32 inBufBase;
    u32 inBufCount;
    u32 activeVoiceCount;
    HBMSYNVOICE* voiceTable[16][128];
} HBMSYNSYNTH;

#define MIDI_CC_VOLUME 7
#define MIDI_CC_PAN 10
#define MIDI_CC_EXPRESSION 11
#define MIDI_CC_REVERB_SEND 91
#define MIDI_CC_TREMOLO_DEPTH 92

// The functions of the MIDI messages. They are inlined everywhere; names and structure follow the published source of
// this library (github.com/robojumper/sdk_2009-12-11, sound/synctrl.cpp).
static void __HBMSYNProgramChange(HBMSYNSYNTH* synth, u8 channel, u8 program)
{
    synth->instrPtr[channel] = &synth->programs[program];
}

void __HBMSYNSetController(HBMSYNSYNTH* synth, u8 channel, u8 function, u8 value)
{
    switch (function) {
    case MIDI_CC_VOLUME:
        synth->volume[channel] = __HBMSYNVolumeAttenuation[value];
        break;
    case MIDI_CC_PAN:
        synth->ctrl[channel] = value;
        break;
    case MIDI_CC_REVERB_SEND:
        synth->pan[channel] = __HBMSYNVolumeAttenuation[value];
        break;
    }
}

static void __HBMSYNResetController(HBMSYNSYNTH* synth, u8 channel)
{
    __HBMSYNSetController(synth, channel, MIDI_CC_VOLUME, 100);
    __HBMSYNSetController(synth, channel, MIDI_CC_PAN, 64);
    __HBMSYNSetController(synth, channel, MIDI_CC_EXPRESSION, 127);
    __HBMSYNSetController(synth, channel, MIDI_CC_REVERB_SEND, 0);
    __HBMSYNSetController(synth, channel, MIDI_CC_TREMOLO_DEPTH, 0);
}

extern "C" {

//==============================================================================
// __HBMSYNResetAllControllers
//==============================================================================
void __HBMSYNResetAllControllers(HBMSYNSYNTH* synth)
{
    u8 channel;

    for (channel = 0; channel < 16; channel++) {
        __HBMSYNProgramChange(synth, channel, 0);
        __HBMSYNResetController(synth, channel);
    }
}

} // extern "C"

static void __HBMSYNNoteOff(HBMSYNSYNTH* synth, u8 channel, u8 key)
{
    HBMSYNVOICE* voice = synth->voiceTable[channel][key];

    if (voice != NULL) {
        __HBMSYNSetVoiceToRelease(voice);
        synth->voiceTable[channel][key] = NULL;
    }
}

//==============================================================================
// __HBMSYNNoteOn__FP11HBMSYNSYNTHUcUcUc
//==============================================================================
void __HBMSYNNoteOn(HBMSYNSYNTH* synth, u8 channel, u8 key, u8 velocity)
{
    if (velocity != 0) {
        AXVPB* axVoice;
        s32 vIdx;
        HBMSYNVOICE* sv;
        u16 iid;
        u8* ie;
        u32 ok;

        if (synth->voiceTable[channel][key] != NULL) {
            __HBMSYNSetVoiceToRelease(synth->voiceTable[channel][key]);
            synth->voiceTable[channel][key] = NULL;
        }

        axVoice = AXAcquireVoice(31, (AXVoiceCallback)__HBMSYNClearVoiceReferences,
                                 (u32)synth);
        if (axVoice == NULL) {
            return;
        }

        vIdx = HBMAllocIndex(axVoice->index);
        if (vIdx >= 0) {
            sv = &__HBMSYNVoice[vIdx];
            sv->axvpb = axVoice;
            sv->synth = synth;
            sv->channel = channel;
            sv->key = key;
            sv->velocity = velocity;

            iid = synth->instrPtr[channel]->regionIndex[key];
            if (iid == 0xFFFF) {
                ok = 0;
            } else {
                u32 kgi;
                u32 kgdi;
                u16 si;

                ok = 1;
                ie = (u8*)((HBMSYNINSTRUMENT*)synth->instruments + iid);
                sv->instrumentEntry = (void*)ie;

                kgi = ((HBMSYNINSTRUMENT*)ie)->keyGroupIndex;
                sv->region = (void*)((HBMSYNREGION*)synth->regions + kgi);

                kgdi = ((HBMSYNINSTRUMENT*)ie)->keyGroupDataIdx;
                sv->keygroup = (void*)((HBMSYNKEYGROUP*)synth->keygroups + kgdi);

                si = ((HBMSYNKEYGROUP*)sv->keygroup)->sampleIndex;
                sv->sample = (void*)((HBMSYNSAMPLE*)synth->samples + si);
            }

            if (ok) {
                synth->voiceTable[channel][key] = sv;
                synth->activeVoiceCount = synth->activeVoiceCount + 1;

                __HBMSYNSetupPitch(sv);
                __HBMSYNSetupVolume(sv);
                __HBMSYNSetupPan(sv);
                __HBMSYNSetupVolumeEnvelope(sv);

                {
                    s32 fader = __HBMSYNGetVoiceFader(sv);
                    u32 vi = __HBMSYNGetVoiceInput(sv);
                    HBMMIXInitChannel(
                        axVoice, vi,
                        *(s32*)((u8*)synth + 0xAC + ((u32)channel << 2)) >> 16,
                        *(u8*)((u8*)synth + 0xEC + channel), fader);
                }

                __HBMSYNSetupSample(sv);
                __HBMSYNSetupSrc(sv);

                axVoice->pb.state = 1;
                axVoice->sync |= 4;
            } else {
                sv->synth = NULL;
                HBMMIXReleaseChannel(axVoice);
                HBMFreeIndex(vIdx);
                AXFreeVoice(axVoice);
            }
        } else {
            AXFreeVoice(axVoice);
            return;
        }
    } else {
        __HBMSYNNoteOff(synth, channel, key);
    }
}

//==============================================================================
// __HBMSYNMidiIn__FP11HBMSYNSYNTHPUc
//==============================================================================
void __HBMSYNMidiIn(HBMSYNSYNTH* synth, u8* msg)
{
    u8* p;
    u8 cmd;
    u8 chan;
    u8 d1;
    u8 d2;

    p = msg;
    cmd = *p >> 4;
    chan = *p & 0xF;
    p++;
    d1 = *p;
    p++;

    switch (cmd) {
    case 8:
        __HBMSYNNoteOff(synth, chan, d1);
        break;
    case 9:
        d2 = *p;
        __HBMSYNNoteOn(synth, chan, d1, d2);
        break;
    case 11:
        d2 = *p;
        __HBMSYNSetController(synth, chan, d1, d2);
        break;
    case 12:
        __HBMSYNProgramChange(synth, chan, d1);
        break;
    }
}

extern "C" {

//==============================================================================
// __HBMSYNRunInputBufferEvents
//==============================================================================
void __HBMSYNRunInputBufferEvents(HBMSYNSYNTH* synth)
{
    u8* p;
    p = synth->inBuf;
    while (synth->inBufCount > 0) {
        __HBMSYNMidiIn(synth, p);
        p += 3;
        synth->inBufCount--;
    }
    synth->inBufBase = (u32)(synth->inBuf);
}

} // extern "C"
