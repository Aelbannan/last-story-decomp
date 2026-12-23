#include "Em303KrakenFootMp.h"

void Em303KrakenFootMp::Draw() {
    if (mActionMode != 12) {
        DrawRegister();
    }
}
