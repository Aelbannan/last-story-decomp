#ifndef UNK8043F5C4_H
#define UNK8043F5C4_H

#include "Unk80442B50.h"
#include "atn/ColliData.h"

// Reader of the files of ColliObject, sizeof 0x34 (0x8047239C). It corrects the byte order; the offsets in these files
// are all in the list that Unk80442B50 works through. The names of the members are descriptive.
class Unk8043F5C4 {
public:
    explicit Unk8043F5C4(char* buffer);  // 0x8043F5C4
    ~Unk8043F5C4();                      // 0x8043F63C

    Unk80442B50 mFile;                  // +0x00
    atn::ColliObjectData* mObjectData;  // +0x20
    int mUnk24[4];                      // +0x24, not set by the constructor

private:
    enum ChunkId {
        CHUNK_TRIANGLE = 0x205,
        CHUNK_MESH = 0x206,
        CHUNK_NODE = 0x207,
        CHUNK_OBJECT = 0x208,
        CHUNK_TRANSFORM = 0x209
    };

    void fn_8043F694();                      // 0x8043F694: corrects the byte order of all chunks
    void fn_8043F908(atn::ColliNode* node);  // 0x8043F908: corrects the byte order

    // Inlined, the names are descriptive.
    void SwapTriangles(atn::ColliMeshTriangleData* triangles, unsigned int num);
    void SwapMesh(atn::ColliMesh* mesh);
    void SwapObjectData(atn::ColliObjectData* data);
    void SwapTransforms(atn::ColliTransform* transforms, unsigned int num);
};

#endif  // UNK8043F5C4_H
