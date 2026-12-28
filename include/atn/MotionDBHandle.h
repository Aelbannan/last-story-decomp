#pragma once
#ifndef ATN_MOTIONDBHANDLE_H
#define ATN_MOTIONDBHANDLE_H

namespace atn {

class Model;
class Motion;

// sizeof 0x10 (element stride in 0x800977F0). The name is from the RSO.
class MotionDBHandle {
public:
    MotionDBHandle() : mUnk00(0), mUnk08(0) {}  // 0x80097BF4
    ~MotionDBHandle() { Release(); }            // 0x80097180

    void Load(Model* model, Motion& motion);         // 0x800A0A68, name descriptive: fills it for the motion
    void Release();                                  // 0x800A1060, name descriptive: releases it

    unsigned long long mUnk00;  // +0x00
    short* mUnk08;              // +0x08: number of the curve for each node, negative if there is none
};

}  // namespace atn

#endif  // ATN_MOTIONDBHANDLE_H
