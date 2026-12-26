// Second part of atn::ChunkFile: turns the offsets of the larger sections into pointers. The name of the file is not
// known. It is not the file of 0x804716B8: with the inline functions that both use, the compiler would inline 0x804707D4,
// 0x80470C20, 0x80470FA4, 0x80471078 and 0x804711B0 there.
#include "atn/ChunkFile.h"

#include "atn/LocatorFile.h"
#include "atn/Material.h"
#include "atn/ModelChunk.h"
#include "atn/MotionChunk.h"
#include "atn/OccluderChunk.h"
#include "atn/SceneChunk.h"

namespace atn {

// Values that the user gave to a node. The class name is in LastWorld_tools.rso, the names of the members are descriptive.
struct UserDataChunk {
    struct Entry {
        int mUnk00;     // +0x00
        char* mUnk04;   // +0x04
        int mUnk08[2];  // +0x08
        char* mUnk10;   // +0x10
    };

    ChunkHeader mHeader;  // +0x00
    int mCount;           // +0x10
    Entry mEntries[1];    // +0x14: mCount entries
};

void ChunkFile::fn_804707D4(const ChunkHeader* header, MotionNode* node) {
    FixPointer(node->mName);
    node->mCurves = (MotionCurve*)(node + 1);
    int count = 0;
    for (int i = 0; i < 3; i++) {
        if (node->mFlags & (1 << i)) {
            count += 3;
        }
    }
    for (int i = 0; i < count; i++) {
        FixPointer(node->mCurves[i].mValues);
    }
}

void ChunkFile::fn_804708AC(const ChunkHeader* header, SceneChunk* scene) {
    FixPointer(scene->mCameras);
    for (int i = 0; i < scene->mCameraNum; i++) {
        FixPointer(scene->mCameras[i]);
    }
    FixPointer(scene->mAmbientLights);
    for (int i = 0; i < scene->mAmbientLightNum; i++) {
        FixPointer(scene->mAmbientLights[i]);
    }
    FixPointer(scene->mLights);
    for (int i = 0; i < scene->mLightNum; i++) {
        FixPointer(scene->mLights[i]);
    }
}

inline void ChunkFile::FixLocator(Locator* locator) const {
    FixUnaligned(locator->mName);
    FixUnaligned(locator->mParam);
    for (int j = 0; j < locator->mParamNum; j++) {
        FixUnaligned(locator->mParam[j].mText);
    }
}

void ChunkFile::fn_80470A54(const ChunkHeader* header, LocatorFile* file) {
    bool isLocs = header->mType == LocatorFile::KIND_LOCS;
    file->mLocators = (Locator*)(file + 1);
    FixUnaligned(file->mTextureName);
    if (isLocs) {
        for (int i = 0; i < file->mCount; i++) {
            FixLocator(&static_cast<LocatorEx*>(file->mLocators)[i]);
        }
    } else {
        for (int i = 0; i < file->mCount; i++) {
            FixLocator(file->GetLocator(i));
        }
    }
}

void ChunkFile::fn_80470C20(const ChunkHeader* header, OccluderTree* tree) {
    FixPointer(tree->mNodes);
    FixPointer(tree->mIndices);
    FixPointer(tree->mPositions);
}

void ChunkFile::fn_80470CC0(const ChunkHeader* header, ModelChunk* model) {
    FixPointer(model->mVertices);
    for (int i = 0; i < model->mVertexCount; i++) {
        FixPointer(model->mVertices[i]);
    }
    FixPointer(model->mMaterials);
    if (model->mMaterials != 0) {
        for (int i = 0; i < model->mMaterialCount; i++) {
            FixPointer(model->mMaterials[i]);
        }
    }
    for (int i = 0; i < model->mMaterialCount; i++) {
        FixUnaligned(model->mMaterialNames[i]);
    }
    FixPointer(model->mPalette);
    FixPointer(model->mMeshes);
    for (int i = 0; i < model->mMeshNum; i++) {
        FixPointer(model->mMeshes[i]);
    }
    FixPointer(model->mNodes);
    FixPointer(model->mNodeNames);
    for (int i = 0; i < model->mNodeCount; i++) {
        FixPointer(model->mNodes[i]);
    }
}

void ChunkFile::fn_80470FA4(const ChunkHeader* header, MatrixPalette* palette) {
    FixPointer(palette->mRigids);
    FixPointer(palette->mBlend2s);
    FixPointer(palette->mBlend3s);
    FixPointer(palette->mBlend4s);
}

void ChunkFile::fn_80471078(const ChunkHeader* header, MeshChunk* mesh) {
    FixPointer(mesh->mName);
    FixPointer(mesh->mUnk18);
    FixPointer(mesh->mSubMeshes);
    for (int i = 0; i < mesh->mSubMeshNum; i++) {
        FixPointer(mesh->mSubMeshes[i]);
    }
    if (mesh->mType >= 2) {
        FixPointer(mesh->mArrays);
    }
}

void ChunkFile::fn_804711B0(const ChunkHeader* header, UserDataChunk* data) {
    UserDataChunk::Entry* entries = data->mEntries;
    for (int i = 0; i < data->mCount; i++) {
        FixPointer(entries[i].mUnk04);
        FixPointer(entries[i].mUnk10);
    }
}

void ChunkFile::fn_8047123C(const ChunkHeader* header, MaterialChunk* material) {
    FixPointer(material->mName);
    FixPointer(material->mSamplers);
    for (int i = 0; i < material->mTexMapNum; i++) {
        FixPointer(material->mSamplers[i]);
    }
    FixPointer(material->mTexCoordGens);
    for (int i = 0; i < material->mTexCoordNum; i++) {
        FixPointer(material->mTexCoordGens[i]);
    }
    FixPointer(material->mTexMatrices);
    for (int i = 0; i < material->mTexMatrixNum; i++) {
        FixPointer(material->mTexMatrices[i]);
    }
    FixPointer(material->mTextureNames);
    for (int i = 0; i < material->mTextureNameNum; i++) {
        FixPointer(material->mTextureNames[i]);
    }
}

}  // namespace atn
