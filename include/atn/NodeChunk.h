#pragma once
#ifndef ATN_NODECHUNK_H
#define ATN_NODECHUNK_H

#include "atn/Vector3.h"

namespace atn {

struct UserDataChunk;

// One node of a model file; ModelBase::NodeCallback gets it as well. Only the members used so far are listed.
class NodeChunk {
public:
    // Mesh that belongs to the node, sizeof 0xC. The names are descriptive.
    struct Mesh {
        int mMaterialNo;  // +0x00
        int mMeshNo;      // +0x04: index of ModelChunk::mMeshes
        int mUnk08;       // +0x08
    };

    // Copies like those of ModelChunk, inlined in 0x8008EEDC and 0x80099010; the names are descriptive.
    Vector3 GetMin() const { return mMin; }
    Vector3 GetMax() const { return mMax; }
    Vector3 GetTranslation() const { return mTranslation; }
    Vector3 GetRotation() const { return mRotation; }
    Vector3 GetScale() const { return mScale; }
    Vector3 GetCenter() const { return (GetMin() + GetMax()) * 0.5f; }
    bool HasBox() const {  // the name is descriptive
        bool result = mUnk2C != 0;
        if (mUnk70 == 0) {
            result = false;
        }
        return result;
    }
    float GetRadius() const { return 0.5f * (GetMin() - GetMax()).fn_8000D3A4(); }

    unsigned char mUnk00[0x10];  // +0x00
    const char* mName;           // +0x10, compared with "head" at 0x802CFEAC (0x8010D854)
    unsigned int mNameCrc;       // +0x14 CRC of the name (0x800928B0, 0x805660A4)
    int mNodeNo;                 // +0x18: number in LOD 0, index into the node matrices
    int mParentNo;               // +0x1C: -1 if none (0x8008CD60)
    int mChildNo;                // +0x20: first child, -1 if none (0x8009385C)
    int mNextNo;                 // +0x24: next node with the same parent, -1 if none
    unsigned char mUnk28[4];     // +0x28
    int mUnk2C;                  // +0x2C: 0 if there is nothing to draw (0x8008EEDC)
    int mUnk30;                  // +0x30: 0 if the parent scales the whole node, not just its place (0x8009A5CC)
    Vector3 mScale;              // +0x34 (0x80099010)
    Vector3 mRotation;           // +0x40, around x, y and z (0x80148CC4)
    Vector3 mTranslation;        // +0x4C
    Vector3 mMin;                // +0x58: bounding box (0x8008EEDC)
    Vector3 mMax;                // +0x64
    int mUnk70;                  // +0x70: number of meshes, 0 if there is nothing to draw (0x8008EEDC)
    Mesh* mMeshes;               // +0x74 (0x8009E448)
    UserDataChunk* mUserData;    // +0x78 (0x80471A68); the type is not proven
};

}  // namespace atn

#endif  // ATN_NODECHUNK_H
