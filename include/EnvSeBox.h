#pragma once
#ifndef ENVSEBOX_H
#define ENVSEBOX_H

#include "EnvSeBase.h"
#include "atn/Matrix3x4.h"
#include "atn/Vector3.h"

// Sound that comes from the surface of a box, sizeof 0xA8 (0x803626A8). Primary vtable 0x80789D38.
class EnvSeBox : public EnvSeBase {
public:
    EnvSeBox(atn::Task* parent, int index) : EnvSeBase(parent, index, EnvSeParam::ENV_SE_TYPE_BOX) {}
    virtual ~EnvSeBox();                 // slot 0 0x80362774
    virtual bool Query();                // slot 1 0x80362924
    virtual void LoopExecute();          // slot 2 0x80362928
    virtual void Draw();                 // slot 3 0x80362B94
    virtual void vfunc5(atn::Csv* csv);  // slot 5 0x803627F8

    static EnvSeBox* SetTask(atn::Task* parent, int index);  // 0x803626A8, name descriptive

private:
    atn::Vector3 mSize;      // +0x64, half size
    atn::Matrix3x4 mMatrix;  // +0x70, rotation about y and centre
    float mUnkA0;            // +0xA0, length of mSize (0x8036290C)
};

#endif  // ENVSEBOX_H
