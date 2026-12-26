#ifndef ATN_LOADMODEL_H
#define ATN_LOADMODEL_H

#include "atn/LoadCore.h"
#include "atn/Matrix3x4.h"
#include "atn/ModelChunk.h"
#include "atn/SimpleArray.h"

namespace atn {

class OccluderChunk;
class OccluderTree;

class LoadModel : public LoadCore {
public:
    // Arrays of one mesh, sizeof 0x144 (0x8047614C): one for each attribute and the end. The name is descriptive.
    struct MeshArrays {
        VertexArray mArrays[27];
    };

    explicit LoadModel(const char* name) : LoadCore(name), mUnk5C(0), mUnk60(0), mUnk64(0), mUnk78(0) {}
    virtual ~LoadModel();
    virtual void VFunc01();
    void fn_80474F0C(ModelChunk* chunk);  // 0x80474F0C: prepares the meshes

    ModelChunk* mUnk5C;                  // +0x5C
    OccluderChunk* mUnk60;               // +0x60: used by LayerOcclusionCPU (0x800B3CC8)
    OccluderTree* mUnk64;                // +0x64
    SimpleArray<Matrix3x4> mInverseBind;  // +0x68: from the model to each node
    SimpleArray<short> mUnk70;            // +0x70: numbers of the nodes with a mesh
    int mUnk78;                          // +0x78
    SimpleArray<int> mDescriptorNos;      // +0x7C: for each mesh, released in the GraphicsDevice (0x80076F88)
    SimpleArray<MeshArrays> mVertexArrays;  // +0x84: for each mesh
};

} // namespace atn

#endif // ATN_LOADMODEL_H
