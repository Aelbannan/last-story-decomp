#pragma once
#ifndef ATN_MOTIONSETREFHOLDER_H
#define ATN_MOTIONSETREFHOLDER_H

namespace atn {

class PackFile;

// Counted reference to an archive that is loaded as a whole. The class name is descriptive; it is used for all .pk files.
struct MotionSetRefHolder {
    PackFile* mPtr;  // +0x00

    MotionSetRefHolder() : mPtr(0) {}
    ~MotionSetRefHolder() { Release(); }

    // Shares the archive if it is loaded already. If not and if temporary is set, reads it; the archive is then deleted
    // when nobody uses it. inPlace: the files in it are used without a copy. The second function waits for the archive.
    void Load(const char* name, int inPlace, int temporary, int wait);         // 0x80470364, name descriptive
    void fn_8047043C(const char* name, int inPlace, int temporary);            // 0x8047043C
    void Release();      // 0x80470528, name descriptive: releases the archive
    int fn_8047054C();   // 0x8047054C: is it still loading
};

}  // namespace atn

#endif  // ATN_MOTIONSETREFHOLDER_H
