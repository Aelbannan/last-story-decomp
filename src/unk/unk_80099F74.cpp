#include "atn/NodeMatrixParam.h"

#include <revolution/OS.h>

#include "atn/MatrixUtil.h"

// All names but the addresses are descriptive.

namespace atn {

extern "C" {

extern const Quaternion lbl_807C7050;  // no rotation, the original name is unknown

// Sums of two or three weighted matrices, not written yet: both are paired single code that the compiler does not make
// from C++.
void fn_80099F74(const MatrixBlend<2>* blend, const Matrix3x4* matrices, Matrix3x4* palette, int count);
void fn_8009A018(const MatrixBlend<3>* blend, const Matrix3x4* matrices, Matrix3x4* palette, int count);

}

// Reads the blends through two buffers in the locked cache: one is filled while the other is in use.
template <int Num>
class BlendReader {
public:
    enum { BATCH = 32, BUFFER_SIZE = BATCH * sizeof(MatrixBlend<Num>) + 32 };

    BlendReader(const MatrixBlend<Num>* blends, int count) : mSource(blends), mCount(count), mIndex(0) {
        mBuffers[0] = (MatrixBlend<Num>*)(OS_CACHE_BASE + 0x1800);
        mBuffers[1] = (MatrixBlend<Num>*)(OS_CACHE_BASE + 0x1800 + BUFFER_SIZE);
    }

    // Starts the next transfer and returns the number of its blocks.
    unsigned int Load() {
        int count = mCount < BATCH ? mCount : BATCH;
        if (count != 0) {
            mOffsets[mIndex] = (unsigned int)mSource & 31;
            const char* source = (const char*)mSource;
            unsigned int blocks =
                LCLoadData(mBuffers[mIndex], source - mOffsets[mIndex], count * sizeof(MatrixBlend<Num>));
            mSource += count;
            mCount -= count;
            return blocks;
        }
        return 0;
    }
    // The buffer that was filled last; the other one is the next to be filled.
    // The offset is in bytes but counts as elements here (mulli at 0x8009A1F8), so it is only right if it is 0.
    const MatrixBlend<Num>* Swap() {
        const MatrixBlend<Num>* blends = mBuffers[mIndex] + mOffsets[mIndex];
        mIndex = (mIndex + 1) % 2;
        return blends;
    }

private:
    const MatrixBlend<Num>* mSource;
    int mCount;
    int mIndex;
    MatrixBlend<Num>* mBuffers[2];
    int mOffsets[2];
};

extern "C" {

// 0x8009A0F8
void fn_8009A0F8(Matrix3x4* palette, const Matrix3x4* matrices, const MatrixBlend<2>* blends, int count) {
    if (count == 0) {
        return;
    }
    BlendReader<2> reader(blends, count);
    reader.Load();
    unsigned int blocks = 0;
    do {
        int num = count > BlendReader<2>::BATCH ? BlendReader<2>::BATCH : count;
        const MatrixBlend<2>* batch = reader.Swap();
        blocks += reader.Load();
        LCQueueWait(blocks);
        blocks = 0;
        fn_80099F74(batch, matrices, palette, num);
        palette += num;
        count -= num;
    } while (count > 0);
}

// 0x8009A2C0
void fn_8009A2C0(Matrix3x4** palette, const Matrix3x4* matrices, const MatrixBlend<3>* blends, int count) {
    if (count == 0) {
        return;
    }
    BlendReader<3> reader(blends, count);
    reader.Load();
    unsigned int blocks = 0;
    do {
        int num = count > BlendReader<3>::BATCH ? BlendReader<3>::BATCH : count;
        const MatrixBlend<3>* batch = reader.Swap();
        blocks += reader.Load();
        LCQueueWait(blocks);
        blocks = 0;
        fn_8009A018(batch, matrices, *palette, num);
        *palette += num;
        count -= num;
    } while (count > 0);
}

// 0x8009A490
void fn_8009A490(Matrix3x4* palette, const Matrix3x4* inverseBind, const Matrix3x4* nodeMtx, int count,
                 const Matrix3x4* view) {
    const Matrix3x4* bind = inverseBind;
    const Matrix3x4* node = nodeMtx;
    while (count != 0) {
        PSMTXConcat(node->m, bind->m, palette->m);
        PSMTXConcat(view->m, palette->m, palette->m);
        palette++;
        count--;
        bind++;
        node++;
    }
}

// 0x8009A504
void fn_8009A504(Matrix3x4* palette, const Matrix3x4* inverseBind, const Matrix3x4* nodeMtx, const int* remap, int count,
                 const Matrix3x4* view) {
    const int* nodeNo = remap;
    const Matrix3x4* bind = inverseBind;
    while (count != 0) {
        PSMTXConcat(nodeMtx[*nodeNo].m, bind->m, palette->m);
        PSMTXConcat(view->m, palette->m, palette->m);
        palette++;
        bind++;
        nodeNo++;
        count--;
    }
}

// 0x8009A584
void fn_8009A584(NodeMatrixParam* param, const Matrix3x4* matrix) {
    if (param->mChunk->mNodeCount > 0) {
        fn_8009A5CC(param, 0, matrix, 0);
    }
}

// 0x8009A5A8
void fn_8009A5A8(NodeMatrixParam* param, const Matrix3x4* matrix, MotionBuffer* buffer) {
    if (param->mChunk->mNodeCount > 0) {
        fn_8009ADA4(param, 0, buffer, matrix, 0);
    }
}

}

// ModelNodeVariation::mUnk04
enum VariationFlag {
    VARIATION_TRANSLATION = 1,
    VARIATION_ROTATION = 2,
    VARIATION_SCALE = 4,
    VARIATION_NO_MOTION = 8  // the values of the model file instead of those of the motion
};

// MotionBuffer::mUnk00: the values that the motion has
enum MotionFlag {
    MOTION_TRANSLATION = 1,
    MOTION_ROTATION = 2,
    MOTION_SCALE = 4
};

static inline bool HasFlag(unsigned int flags, unsigned int flag) {
    return (flags & flag) == flag;
}

static inline Matrix3x4 MakeMatrix(const Quaternion& rotation, const Vector3& translation) {
    Matrix3x4 matrix;
    PSMTXQuat(matrix.m, (const ::Quaternion*)&rotation);
    matrix.SetTranslation(translation);
    return matrix;
}

extern "C" {

// 0x8009A5CC
void fn_8009A5CC(NodeMatrixParam* param, int nodeNo, const Matrix3x4* parent, const Matrix3x4* parentScale) {
    while (nodeNo >= 0) {
        Matrix3x4 scaleMtx;
        const NodeChunk* node = param->mChunk->mNodes[nodeNo];
        int no = param->GetMatrixNo(node);
        Matrix3x4 parentMtx(*parent);
        const ModelNodeVariation* variation = param->GetVariation(no);

        Vector3 translation = node->GetTranslation();
        if (variation != 0 && HasFlag(variation->mUnk04, VARIATION_TRANSLATION)) {
            translation += variation->mUnk08;
        }
        if (node->mUnk30 == 0) {
            if (parentScale != 0) {
                parentMtx = parentMtx * *parentScale;
            }
        } else if (parentScale != 0) {
            translation.fn_80011410(*parentScale);
        }

        Vector3 angles = node->GetRotation();
        Quaternion rotation;
        if (angles.IsZero()) {
            rotation = lbl_807C7050;
        } else {
            rotation = fn_801498F0(angles);
        }
        if (variation != 0 && HasFlag(variation->mUnk04, VARIATION_ROTATION)) {
            rotation *= fn_801498F0(variation->mUnk14);
        }

        Matrix3x4 matrix = parentMtx * MakeMatrix(rotation, translation);

        Vector3 scale = node->GetScale();
        if (variation != 0 && HasFlag(variation->mUnk04, VARIATION_SCALE)) {
            scale *= variation->mUnk20;
        }

        // The nodes are in the same order in the list.
        if (param->mNodeCallback) {
            for (unsigned int i = param->mUnk48; i < param->mNodeNum; i++) {
                if (no == param->mNodes[i]) {
                    ModelNodeCallbackContext context;
                    context.mParentMtx = &parentMtx;
                    context.mRotation = &rotation;
                    param->mNodeCallback(&matrix, *node, context);
                    param->mUnk48 = i + 1;
                    break;
                }
            }
        }

        const Matrix3x4* childScale = 0;
        if (1.0f != scale.x || 1.0f != scale.y || 1.0f != scale.z) {
            scaleMtx = ScaleMatrix(scale);
            childScale = &scaleMtx;
            param->mNodeMtx[no] = matrix * scaleMtx;
        } else {
            param->mNodeMtx[no] = matrix;
        }

        if (node->mChildNo >= 0) {
            fn_8009A5CC(param, node->mChildNo, &matrix, childScale);
        }
        nodeNo = node->mNextNo;
    }
}

// 0x8009ADA4
void fn_8009ADA4(NodeMatrixParam* param, int nodeNo, const MotionBuffer* buffer, const Matrix3x4* parent,
                 const Matrix3x4* parentScale) {
    while (nodeNo >= 0) {
        const NodeChunk* node = param->mChunk->mNodes[nodeNo];
        int no = param->GetMatrixNo(node);
        const MotionBuffer* pose = &buffer[no];
        Matrix3x4 parentMtx(*parent);
        const ModelNodeVariation* variation = param->GetVariation(no);

        Vector3 translation = HasFlag(pose->mUnk00, MOTION_TRANSLATION) ? pose->mTranslation : node->GetTranslation();
        if (variation != 0) {
            unsigned int flags = variation->mUnk04;
            if (HasFlag(flags, VARIATION_NO_MOTION)) {
                translation = node->GetTranslation();
            } else if (HasFlag(flags, VARIATION_TRANSLATION)) {
                translation += variation->mUnk08;
            }
        }
        if (node->mUnk30 == 0) {
            if (parentScale != 0) {
                parentMtx = parentMtx * *parentScale;
            }
        } else if (parentScale != 0) {
            translation.fn_80011410(*parentScale);
        }

        Quaternion rotation;
        if (variation != 0) {
            if (HasFlag(pose->mUnk00, MOTION_ROTATION) && !HasFlag(variation->mUnk04, VARIATION_NO_MOTION)) {
                rotation = pose->mRotation;
            } else {
                Vector3 angles = node->GetRotation();
                if (angles.IsZero()) {
                    rotation = lbl_807C7050;
                } else {
                    rotation = fn_801498F0(angles);
                }
            }
            if (HasFlag(variation->mUnk04, VARIATION_ROTATION)) {
                rotation *= fn_801498F0(variation->mUnk14);
            }
        } else if (HasFlag(pose->mUnk00, MOTION_ROTATION)) {
            rotation = pose->mRotation;
        } else {
            Vector3 angles = node->GetRotation();
            if (angles.IsZero()) {
                rotation = lbl_807C7050;
            } else {
                rotation = fn_801498F0(angles);
            }
        }

        Matrix3x4 matrix = parentMtx * MakeMatrix(rotation, translation);

        Vector3 scale = HasFlag(pose->mUnk00, MOTION_SCALE) ? pose->mScale : node->GetScale();
        if (variation != 0) {
            if (HasFlag(variation->mUnk04, VARIATION_NO_MOTION)) {
                scale = node->GetScale();
            }
            if (HasFlag(variation->mUnk04, VARIATION_SCALE)) {
                scale *= variation->mUnk20;
            }
        }

        // The nodes are in the same order in the list.
        if (param->mNodeCallback) {
            for (unsigned int i = param->mUnk48; i < param->mNodeNum; i++) {
                if (no == param->mNodes[i]) {
                    ModelNodeCallbackContext context;
                    context.mParentMtx = &parentMtx;
                    context.mRotation = &rotation;
                    param->mNodeCallback(&matrix, *node, context);
                    param->mUnk48 = i + 1;
                    break;
                }
            }
        }

        const Matrix3x4* childScale = 0;
        Matrix3x4 scaleMtx;
        if (1.0f != scale.x || 1.0f != scale.y || 1.0f != scale.z) {
            scaleMtx = ScaleMatrix(scale);
            childScale = &scaleMtx;
            param->mNodeMtx[no] = matrix * scaleMtx;
        } else {
            param->mNodeMtx[no] = matrix;
        }

        if (param->mUnk2C) {
            ModelNodeCallbackContext context;
            context.mParentMtx = &parentMtx;
            context.mRotation = &rotation;
            param->mUnk2C(&param->mNodeMtx[no], *node, context);
        }

        if (node->mChildNo >= 0) {
            fn_8009ADA4(param, node->mChildNo, buffer, &matrix, childScale);
        }
        nodeNo = node->mNextNo;
    }
}

}

}  // namespace atn
