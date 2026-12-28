#ifndef ATN_LH_MODEL_H
#define ATN_LH_MODEL_H

#include "atn/LoadHandle.h"
#include "atn/LoadCore.h"

namespace atn {

class Matrix3x4;
class ModelChunk;
class OccluderChunk;
class OccluderTree;
class VertexDescriptor;
struct VertexArray;

class LH_Model : public LoadHandle {
public:
    virtual void LoadRequest(const char* name);

    ModelChunk* fn_80475DF8() const;  // 0x80475DF8
    // Members of LoadModel, null if there is no file. The names are unknown.
    Matrix3x4* fn_80476130() const;  // 0x80476130: matrices from the model to each node (+0x6C)
    const VertexArray* fn_8047614C(int meshNo) const;       // 0x8047614C: arrays of a mesh (+0x88)
    const VertexDescriptor* fn_80476170(int meshNo) const;  // 0x80476170: vertex format of a mesh, from +0x80
    short* fn_804761CC() const;        // 0x804761CC: the elements of LoadModel::mMeshNodes (+0x74)
    const OccluderChunk* fn_80476194() const;  // 0x80476194: +0x60
    const OccluderTree* fn_804761B0() const;   // 0x804761B0: +0x64
    unsigned int fn_804761E8() const;  // 0x804761E8: their number (+0x70)
    int fn_80476204() const;         // 0x80476204: +0x78
};

} // namespace atn

#endif // ATN_LH_MODEL_H
