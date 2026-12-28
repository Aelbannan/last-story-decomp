#pragma once
#ifndef MP_PROFILEDATA_H
#define MP_PROFILEDATA_H

#include <string.h>

#include "atn/Crc.h"
#include "atn/net/Manager.h"

namespace MP {

// Every file that uses the data has its own copy (0x804FF47C, D2AMpMenu, D2AMpMenuLobby, D2AMpMenuSetMessage). D2AMpMenuMessageList and
// D2AMpMenuResult have the constant as well, without a use.
static const int sCustomDataCrc = atn::crc32("CustomData");

// The start of atn::net::UserSetting as this program writes it, sizeof 0xC0. Descriptive names.
struct ProfileData {
    struct Item {
        Item() : mType(-1), mValue(0) {}

        short mType;   // +0x00
        short mValue;  // +0x02
    };

    ProfileData() : mId(sCustomDataCrc), mVersion(5), mUnk08(0), mUnk0C(0) { memset(mUnk10, 0, sizeof(mUnk10)); }

    // The entries of a new player. Descriptive names; inlined in 0x804ED76C. The order of the two
    // functions follows from that of their tables (0x807596F0, 0x80759718).
    void SetDefaultItems1() {
        const int items[10] = {24, 25, 26, 27, 28, 30, 41, 42, 16, 23};
        for (int i = 0; i < 10; i++) {
            mItems[i + 10].mType = 20;
            mItems[i + 10].mValue = items[i];
        }
    }

    void SetDefaultItems0() {
        const int items[10] = {0, 14, 15, 12, 17, 24, 29, 27, 16, 23};
        for (int i = 0; i < 10; i++) {
            mItems[i].mType = 20;
            mItems[i].mValue = items[i];
        }
    }

    int mId;                  // +0x00
    int mVersion;             // +0x04
    int mUnk08;               // +0x08, only set by the constructor
    int mUnk0C;               // +0x0C, only set by the constructor
    unsigned char mUnk10[8];  // +0x10, never read
    Item mItems[40];          // +0x18
    unsigned char mUnkB8[8];  // +0xB8, never read
};

inline int IsValid(const atn::net::UserSetting* data) {
    if (data == 0) {
        return 0;
    }
    if (data->mId != sCustomDataCrc || data->mVersion != 5) {
        return 0;
    }
    return 1;
}

}  // namespace MP

#endif  // MP_PROFILEDATA_H
