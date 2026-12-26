#include "atn/LH_Model.h"

#include "atn/ChunkFile.h"
#include "atn/GraphicsDevice.h"
#include "atn/LoadModel.h"
#include "atn/Loader.h"
#include "atn/NodeChunk.h"
#include "atn/NodeMatrixParam.h"

#include <revolution/MTX.h>
#include <string.h>

namespace atn {

// Callback of the file: keeps the sections that the game uses.
static void OnChunk(void* arg, const ChunkHeader* header, void* data) {
    LoadModel* core = (LoadModel*)arg;
    if (header->mType == 'modl') {
        core->mUnk5C = (ModelChunk*)data;
    }
    if (header->mType == 'omdl') {
        core->mUnk60 = (OccluderChunk*)data;
    } else if (header->mType == 'occt') {
        core->mUnk64 = (OccluderTree*)data;
    }
}

LoadModel::~LoadModel() {
    for (unsigned int i = 0; i < mDescriptorNos.size(); i++) {
        GraphicsDevice::instance_->fn_80076F88(mDescriptorNos[i]);
    }
}

void LoadModel::VFunc01() {
    if (mState == 2) {
        SetState(3);
        char* buffer = mBuffer;
        ChunkFile file;
        file.fn_804714B0(buffer, mBufferSize, OnChunk, this);

        ModelChunk* chunk = mUnk5C;
        if (chunk != 0) {
            mInverseBind.Create(chunk->mNodeCount, MEMORY_TAG_6);
            NodeMatrixParam param(chunk, mInverseBind.GetData(), 0, ModelBase::NodeCallback(), 0, 0);
            Matrix3x4 matrix;
            matrix.SetIdentity();
            fn_8009A584(&param, &matrix);
            for (unsigned int i = 0; i < mInverseBind.size(); i++) {
                PSMTXInverse(mInverseBind[i].m, mInverseBind[i].m);
            }

            int count = 0;
            for (int i = 0; i < mUnk5C->mNodeCount; i++) {
                if (mUnk5C->mNodes[i]->mUnk70 > 0) {
                    count++;
                }
            }
            if (count > 0) {
                mUnk70.Create(count, MEMORY_TAG_6);
                int num = 0;
                for (int i = 0; i < mUnk5C->mNodeCount; i++) {
                    if (mUnk5C->mNodes[i]->mUnk70 > 0) {
                        mUnk70[num] = i;
                        num++;
                    }
                }
            }
            fn_80474F0C(chunk);
            for (int i = 0; i < mUnk5C->mMeshNum; i++) {
                const MeshChunk* mesh = mUnk5C->mMeshes[i];
                if (mesh->mUnk24 != -1 || mesh->mUnk28 != -1) {
                    mUnk78 = 1;
                    break;
                }
            }
        }
    }
}

ModelChunk* LH_Model::fn_80475DF8() const {
    return mCore != 0 ? ((LoadModel*)mCore)->mUnk5C : 0;
}

void LH_Model::VFunc01(const char* name) {
    char nameBuffer[264];
    const char* targetName = name;
    const char* dot = strstr(name, ".");
    if (dot == 0) {
        unsigned int length = strlen(name);
        memcpy(nameBuffer, name, length);
        nameBuffer[length] = 0;
        strcat(nameBuffer, ".model");
        targetName = nameBuffer;
    } else if (strcmp(dot, ".model") != 0 && strcmp(dot, ".shader") != 0) {
        unsigned int length = dot - name;
        memcpy(nameBuffer, name, length);
        nameBuffer[length] = 0;
        strcat(nameBuffer, ".model");
        targetName = nameBuffer;
    }
    Release();
    mCore = Loader::sInstance->Request<LoadModel>(targetName, 1);
}

Matrix3x4* LH_Model::fn_80476130() const {
    return mCore != 0 ? ((LoadModel*)mCore)->mInverseBind.GetData() : 0;
}

const VertexArray* LH_Model::fn_8047614C(int meshNo) const {
    return mCore != 0 ? ((LoadModel*)mCore)->mVertexArrays[meshNo].mArrays : 0;
}

const VertexDescriptor* LH_Model::fn_80476170(int meshNo) const {
    return GraphicsDevice::instance_->mDescriptors[((LoadModel*)mCore)->mDescriptorNos[meshNo]].mDescriptor;
}

const OccluderChunk* LH_Model::fn_80476194() const {
    return mCore != 0 ? ((LoadModel*)mCore)->mUnk60 : 0;
}

const OccluderTree* LH_Model::fn_804761B0() const {
    return mCore != 0 ? ((LoadModel*)mCore)->mUnk64 : 0;
}

short* LH_Model::fn_804761CC() const {
    return mCore != 0 ? ((LoadModel*)mCore)->mUnk70.GetData() : 0;
}

unsigned int LH_Model::fn_804761E8() const {
    return mCore != 0 ? ((LoadModel*)mCore)->mUnk70.size() : 0;
}

int LH_Model::fn_80476204() const {
    return mCore != 0 ? ((LoadModel*)mCore)->mUnk78 : 0;
}

} // namespace atn
