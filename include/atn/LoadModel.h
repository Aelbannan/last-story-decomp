#ifndef ATN_LOADMODEL_H
#define ATN_LOADMODEL_H

#include "atn/LoadCore.h"
#include "atn/SimpleArray.h"

namespace atn {

class ModelChunk;
class OccluderChunk;
class OccluderTree;

class LoadModel : public LoadCore {
public:
    // Element of mUnk68. It has a constructor, which shows in the array header; its size is unknown.
    struct Unk68 {
        Unk68() {}

        int mUnk00;  // +0x00
    };

    explicit LoadModel(const char* name) : LoadCore(name), mUnk5C(0), mUnk60(0), mUnk64(0), mUnk78(0) {}
    virtual ~LoadModel();
    virtual void VFunc01();

    ModelChunk* mUnk5C;                  // +0x5C
    OccluderChunk* mUnk60;               // +0x60: used by LayerOcclusionCPU (0x800B3CC8)
    OccluderTree* mUnk64;                // +0x64
    SimpleArray<Unk68> mUnk68;           // +0x68
    SimpleArray<unsigned char> mUnk70;   // +0x70, element type unknown
    int mUnk78;                          // +0x78
    SimpleArray<int> mUnk7C;             // +0x7C, indexes released in the GraphicsDevice (0x80076F88)
    SimpleArray<unsigned char> mUnk84;   // +0x84, element type unknown
};

} // namespace atn

#endif // ATN_LOADMODEL_H
