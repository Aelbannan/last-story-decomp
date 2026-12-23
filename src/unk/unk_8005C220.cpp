#include "atn/Unk8087EEA8.h"

// The only function between the members of CsvBase and SinusCurve that belongs to neither of them.
namespace atn {

bool Unk8087EEA8::fn_8005C220(int port, int button) const {
    unsigned int mask = 1 << button;
    return (mButtons[port] & mask) == mask;
}

}  // namespace atn
