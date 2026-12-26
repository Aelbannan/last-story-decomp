#ifndef ATN_NODEMATRIXPARAM_H
#define ATN_NODEMATRIXPARAM_H

#include "atn/Matrix3x4.h"
#include "atn/ModelBase.h"
#include "boost/function.h"

namespace atn {

// Arguments of the functions that calculate the node matrices, sizeof 0x4C. The class name is unknown.
struct NodeMatrixParam {
    NodeMatrixParam(const ModelChunk* chunk, Matrix3x4* nodeMtx, const int* remap, ModelBase::NodeCallback callback,
                    const unsigned int* nodes, unsigned int nodeNum);
    void SetVariations(const ModelNodeVariation* variations, unsigned int num, const short* variationNo) {
        mVariations = variations;
        mVariationNum = num;
        mVariationNo = variationNo;
    }
    void fn_80090584(boost::function<void(MotionBuffer*, int)> callback) { mBufferCallback = callback; }

    const ModelChunk* mChunk;                                 // +0x00
    Matrix3x4* mNodeMtx;                                      // +0x04
    const int* mRemap;                                        // +0x08
    const short* mVariationNo;                                // +0x0C
    const ModelNodeVariation* mVariations;                    // +0x10
    unsigned int mVariationNum;                               // +0x14
    ModelBase::NodeCallback mNodeCallback;                    // +0x18
    boost::function<void(MotionBuffer*, int)> mBufferCallback;  // +0x2C
    const unsigned int* mNodes;                               // +0x40
    unsigned int mNodeNum;                                    // +0x44
    int mUnk48;                                               // +0x48
};

// Both calculate the node matrices from the matrix of the model, the second one with a motion.
extern "C" {
void fn_8009A584(NodeMatrixParam* param, const Matrix3x4* matrix);
void fn_8009A5A8(NodeMatrixParam* param, const Matrix3x4* matrix, MotionBuffer* buffer);
void fn_8009ADA4(NodeMatrixParam* param, int nodeNo, MotionBuffer* buffer, const Matrix3x4* matrix, int arg4);
}

} // namespace atn

#endif // ATN_NODEMATRIXPARAM_H
