#include "Unk8043F5C4.h"

// All names but the addresses are descriptive.

static const char sMagic[] = "@HCB";

// 0x8043F5C4
Unk8043F5C4::Unk8043F5C4(char* buffer) : mFile(buffer, *(const unsigned int*)sMagic), mObjectData(0) {
    if (mFile.fn_80442EA4() != 0) {
        fn_8043F694();
    }
    const ChunkEntry* entry = mFile.fn_80442ECC(CHUNK_OBJECT, 0);
    if (entry != 0) {
        mObjectData = (atn::ColliObjectData*)entry->mData;
    }
}

// 0x8043F63C
Unk8043F5C4::~Unk8043F5C4() {}

inline void Unk8043F5C4::SwapTriangles(atn::ColliMeshTriangleData* triangles, unsigned int num) {
    for (unsigned int i = 0; i < num; i++, triangles++) {
        for (int j = 0; j < 3; j++) {
            WriteSwapped(triangles->mVertex0[j], &triangles->mVertex0[j]);
            WriteSwapped(triangles->mVertex1[j], &triangles->mVertex1[j]);
            WriteSwapped(triangles->mVertex2[j], &triangles->mVertex2[j]);
            WriteSwapped(triangles->mNormal[j], &triangles->mNormal[j]);
            WriteSwapped(triangles->mCenter[j], &triangles->mCenter[j]);
        }
        WriteSwapped(triangles->mRadius, &triangles->mRadius);
    }
}

inline void Unk8043F5C4::SwapMesh(atn::ColliMesh* mesh) {
    WriteSwapped(mesh->mUnk00, &mesh->mUnk00);
    WriteSwapped(mesh->mTriangleNum, &mesh->mTriangleNum);
    WriteSwapped(mesh->mRadius, &mesh->mRadius);
    for (int i = 0; i < 3; i++) {
        WriteSwapped(mesh->mCenter[i], &mesh->mCenter[i]);
    }
}

inline void Unk8043F5C4::SwapObjectData(atn::ColliObjectData* data) {
    WriteSwapped(data->mUnk00[0], &data->mUnk00[0]);
    WriteSwapped(data->mUnk00[1], &data->mUnk00[1]);
    WriteSwapped(data->mUnk00[2], &data->mUnk00[2]);
}

inline void Unk8043F5C4::SwapTransforms(atn::ColliTransform* transforms, unsigned int num) {
    for (unsigned int i = 0; i < num; i++, transforms++) {
        WriteSwapped(transforms->mField00, &transforms->mField00);
        WriteSwapped(transforms->mField04, &transforms->mField04);
        WriteSwapped(transforms->mField08, &transforms->mField08);
        for (int j = 0; j < 5; j++) {
            WriteSwapped(transforms->mField0C[j], &transforms->mField0C[j]);
        }
    }
}

// 0x8043F694
void Unk8043F5C4::fn_8043F694() {
    ChunkEntry* entry = mFile.mDirectory->mEntries;
    unsigned int num = mFile.fn_80442EAC();
    for (unsigned int i = 0; i < num; i++, entry++) {
        switch (entry->mId) {
            case CHUNK_TRIANGLE:
                SwapTriangles((atn::ColliMeshTriangleData*)entry->mData,
                              entry->mSize / sizeof(atn::ColliMeshTriangleData));
                break;
            case CHUNK_MESH:
                SwapMesh((atn::ColliMesh*)entry->mData);
                break;
            case CHUNK_NODE:
                fn_8043F908((atn::ColliNode*)entry->mData);
                break;
            case CHUNK_OBJECT:
                SwapObjectData((atn::ColliObjectData*)entry->mData);
                break;
            case CHUNK_TRANSFORM:
                SwapTransforms((atn::ColliTransform*)entry->mData, entry->mSize / sizeof(atn::ColliTransform));
                break;
        }
    }
}

// 0x8043F908
void Unk8043F5C4::fn_8043F908(atn::ColliNode* node) {
    WriteSwapped(node->mUnk00[0], &node->mUnk00[0]);
    WriteSwapped(node->mUnk00[1], &node->mUnk00[1]);
    WriteSwapped(node->mFlags, &node->mFlags);
    for (int i = 0; i < 3; i++) {
        WriteSwapped(node->mTranslation[i], &node->mTranslation[i]);
        WriteSwapped(node->mScale[i], &node->mScale[i]);
        WriteSwapped(node->mBoxMin[i], &node->mBoxMin[i]);
        WriteSwapped(node->mBoxMax[i], &node->mBoxMax[i]);
    }
    for (int i = 0; i < 4; i++) {
        WriteSwapped(node->mRotation[i], &node->mRotation[i]);
    }
}
