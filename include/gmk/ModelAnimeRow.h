#pragma once
#ifndef GMK_MODELANIMEROW_H
#define GMK_MODELANIMEROW_H

namespace atn {
class CsvTab;
class Material;
class Model;
}  // namespace atn

// Rows of a gimmick's CSV file that change a part of its model at a frame of the motion. The names of the
// types are descriptive, after the words in the file. Used by gmk::FragileObject, gmk::LemonBucket and
// gmk::MotionObject.
namespace gmk {

// "MATALPHA" row: fades a material. sizeof 0x1C.
struct MaterialAlphaRow {
    // 0x803F3334, weak: its 1.0f is in the constant pool of gmk::SparkCube after Query.
    MaterialAlphaRow() : mMaterial(0), mStart(0), mDuration(0), mUnk0C(1.0f), mUnk10(1.0f), mUnk14(-1), mUnk18(0) {}

    void ReadRow(atn::CsvTab* csv, atn::Model* model);  // 0x803EBC44, name descriptive: reads the row
    void SetMaterial(atn::Model* model, const char* name, int start, int duration, float alpha);  // 0x803EBD6C, name descriptive
    void Update(atn::Model* model);  // 0x803EBE74, name descriptive: changes the material for the current frame

    atn::Material* mMaterial;  // +0x00, null if the model does not have it
    int mStart;                // +0x04, frame
    int mDuration;             // +0x08, frames
    float mUnk0C;              // +0x0C, 1; alpha of the material before the change
    float mUnk10;              // +0x10, 1; alpha after the change
    int mUnk14;                // +0x14, -1
    int mUnk18;                // +0x18
};

// "NODEVIS" row: shows a node up to a frame. sizeof 0x08.
struct NodeVisibleRow {
    NodeVisibleRow() : mNodeCrc(0), mStart(-1) {}  // 0x803F3360, weak

    void ReadRow(atn::CsvTab* csv, atn::Model* model);  // 0x803EC0A4, name descriptive: reads the row
    void Update(atn::Model* model);  // 0x803EC0F8, name descriptive: changes the node for the current frame

    unsigned int mNodeCrc;  // +0x00, CRC of the name, 0 for no node
    int mStart;             // +0x04, frame, -1
};

// "MATGLOW" row: makes a material glow when a player is near. sizeof 0x1C.
struct MaterialGlowRow {
    // 0x803F3374, weak
    MaterialGlowRow() : mMaterial(0), mUnk04(1.0f), mUnk08(0.0f), mUnk0C(0.0f), mUnk10(-1), mUnk14(-1), mUnk18(-1) {}

    void Load(atn::CsvTab* csv, atn::Model* model);  // reads the row, inlined in 0x803F33A4; the name is descriptive
    void Update(atn::Model* model);                  // 0x803F42C8, name descriptive: changes the material for the nearest character

    atn::Material* mMaterial;  // +0x00
    float mUnk04;              // +0x04, 1, alpha of the material when the character is far away
    float mUnk08;              // +0x08, alpha when the character is at the model
    float mUnk0C;              // +0x0C, distance from which the character has an effect
    int mUnk10;                // +0x10, -1, compared with 0x80179AB4 of the character
    int mUnk14;                // +0x14, -1, compared with 0x80179A34 of the character
    int mUnk18;                // +0x18, -1, pixel engine mode of the material
};

}  // namespace gmk

#endif  // GMK_MODELANIMEROW_H
