#pragma once
#ifndef DB_MAPLINK_H
#define DB_MAPLINK_H

namespace db {

// The places of the map screen: where they lead to, how they are shown and their names. All names are descriptive.

// Cell of /boot/maplink_jump.csv, like "wd000_00:1", sizeof 8. Constructor 0x80216488.
struct MapLinkJump {
    MapLinkJump() : mMapType(0), mMapNo(0), mSubNo(0), mPoint(0) {}
    bool operator==(const MapLinkJump& other) const {
        return mMapType == other.mMapType && mMapNo == other.mMapNo && mSubNo == other.mSubNo && mPoint == other.mPoint;
    }

    unsigned char mMapType;  // +0x00
    unsigned char mMapNo;    // +0x01
    unsigned char mSubNo;    // +0x02
    int mPoint;              // +0x04
};

// Cell of /boot/maplink_disp.csv, sizeof 2. Constructor 0x802164E8.
struct MapLinkDisp {
    MapLinkDisp() : mState(0), mIsBold(0) {}
    bool operator==(const MapLinkDisp& other) const { return mState == other.mState && mIsBold == other.mIsBold; }

    char mState;                // +0x00
    unsigned char mIsBold : 1;  // +0x01, the cell contains "bold"
};

}  // namespace db

extern "C" {
void fn_802150F0();                                                        // reads the three files
const db::MapLinkJump* fn_80216544(int id, int sceneNo, int flag);         // where a place leads to
const db::MapLinkDisp* fn_80216700(int id, int sceneNo, int flag);         // state of a place
const wchar_t* fn_802168BC(int id);                                        // name of a place
int fn_80216908(int id);                                                   // last column of maplink_name_xx.u16
int fn_80216954(int index);                                                // number of a place
int fn_80216988();                                                         // number of places
}

#endif  // DB_MAPLINK_H
