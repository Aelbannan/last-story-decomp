#include <nw4r/snd/snd_debug.h>
// Retail .sdata string labels for the sound-type names.
extern const char lbl_8087EDFC;
extern const char lbl_8087EE00;
extern const char lbl_8087EE08;
extern const char lbl_8087EE10;

namespace nw4r {
namespace snd {
namespace detail {

DebugWarningFlag Debug_GetDebugWarningFlagFromSoundType(DebugSoundType type) {
    switch (type) {
    case DEBUG_SOUND_TYPE_SEQSOUND:
        return DEBUG_WARNING_NOT_ENOUGH_SEQSOUND;
    case DEBUG_SOUND_TYPE_STRMSOUND:
        return DEBUG_WARNING_NOT_ENOUGH_STRMSOUND;
    case DEBUG_SOUND_TYPE_WAVESOUND:
        return DEBUG_WARNING_NOT_ENOUGH_WAVESOUND;
    default:
        return DEBUG_WARNING_NOT_ENOUGH_SEQSOUND;
    }
}

const char* Debug_GetSoundTypeString(DebugSoundType type) {
    switch (type) {
    case DEBUG_SOUND_TYPE_SEQSOUND:
        return &lbl_8087EDFC;
    case DEBUG_SOUND_TYPE_STRMSOUND:
        return &lbl_8087EE00;
    case DEBUG_SOUND_TYPE_WAVESOUND:
        return &lbl_8087EE08;
    default:
        return &lbl_8087EE10;
    }
}

} // namespace detail

} // namespace snd

} // namespace nw4r
