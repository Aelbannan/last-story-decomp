#pragma once
#ifndef ATN_MODELNODEVARIATION_H
#define ATN_MODELNODEVARIATION_H

#include "atn/Csv.h"
#include "atn/SimpleVector.h"
#include "atn/Vector3.h"

namespace atn {

// Per-node override, sizeof 0x2C (element stride in ModelBase). RSO: Set(const char*, const Vector3&,
// const Vector3&, const Vector3&, unsigned int); the vectors are used as translation, rotation and scale (0x8009A5CC).
// Member names without a source in their comment are descriptive.
class ModelNodeVariation {
public:
    ModelNodeVariation() {}  // 0x8000FAE4
    ModelNodeVariation(const char* name, const Vector3& translation, const Vector3& rotation, const Vector3& scale, unsigned int flags) {
        Set(name, translation, rotation, scale, flags);
    }

    void Set(const char* name, const Vector3& translation, const Vector3& rotation, const Vector3& scale, unsigned int flags);  // 0x80089D70

    void fn_80089EE4(CsvTab& csv);                                             // 0x80089EE4: reads the values of a line

    unsigned int mNameCrc;  // +0x00
    unsigned int mFlags;    // +0x04
    Vector3 mTranslation;   // +0x08
    Vector3 mRotation;      // +0x14
    Vector3 mScale;         // +0x20
};

// The variations of a text file. The name is descriptive: the destructor inlined in 0x80204230 shows that the vector is the
// member of another class there.
class ModelNodeVariationList {
public:
    void fn_8008A00C(const char* text, unsigned int size);  // 0x8008A00C: reads the lines NODE_EDIT

    const SimpleVector<ModelNodeVariation>& GetVariations() const { return mVariations; }

private:
    SimpleVector<ModelNodeVariation> mVariations;  // +0x00
};

}  // namespace atn

#endif  // ATN_MODELNODEVARIATION_H
