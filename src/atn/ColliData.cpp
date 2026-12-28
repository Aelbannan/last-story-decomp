#include "atn/ColliData.h"

#include "atn/ColliUtil.h"
#include "atn/MatrixUtil.h"

// The tests of a sphere, a segment and a capsule against the data of ColliObject (a tree of nodes with meshes) and
// ColliTree (an octree). ColliBase.cpp calls them. The name of the file is descriptive.
namespace atn {

int HitSphereMesh(ColliEntry* entry, int count, const Sphere& query, ColliMesh* mesh, const Matrix3x4& matrix,
                  const Sphere& bound, unsigned int mask, int attribute, float scale) {
    if (mesh->mTriangles == 0) {
        return HitSphereSphere(entry, query, bound) != 0;
    }
    if (!IsOverlap(query, bound)) {
        return 0;
    }
    int hits = 0;
    for (unsigned int i = 0; i < mesh->mTriangleNum; i++) {
        const ColliMeshTriangle* triangle = &mesh->mTriangles[i];
        ColliTransform* transform = triangle->mTransform;
        if (mask & transform->mField04) {
            continue;
        }
        if (attribute >= 0 && attribute != transform->mField00) {
            continue;
        }
        if (HitSphereTriangle(entry, query, *triangle, matrix, scale)) {
            entry->mTransform = transform;
            entry->mTriangle = triangle;
            hits++;
            if (hits >= count) {
                return hits;
            }
            entry++;
        }
    }
    return hits;
}

// Moves the triangle by the matrix, which scales it too. Inlined below, the name is descriptive.
static inline const ColliTriangle& TransformTriangle(const ColliTriangle& triangle, const Matrix3x4& matrix,
                                                     float scale) {
    static ColliTriangle result;
    result.mVertex0 = triangle.mVertex0 * matrix;
    result.mVertex1 = triangle.mVertex1 * matrix;
    result.mVertex2 = triangle.mVertex2 * matrix;
    result.mCenter = triangle.mCenter * matrix;
    Vector3 normal = triangle.mNormal * GetRotationMatrix(matrix);
    normal.Normalize();
    result.mNormal = normal;
    result.mRadius = triangle.mRadius * scale;
    return result;
}

int HitSegmentMesh(ColliEntry* entry, int count, const ColliSegment& query, ColliMesh* mesh, const Matrix3x4& matrix,
                   const Sphere& bound, unsigned int mask, int attribute, float scale) {
    if (mesh->mTriangles == 0) {
        return HitSegmentSphere(entry, query, bound) != 0;
    }
    if (!IsOverlap(query, bound)) {
        return 0;
    }
    int hits = 0;
    for (unsigned int i = 0; i < mesh->mTriangleNum; i++) {
        const ColliTriangle& triangle = TransformTriangle(mesh->mTriangles[i], matrix, scale);
        ColliTransform* transform = mesh->mTriangles[i].mTransform;
        if (mask & transform->mField04) {
            continue;
        }
        if (attribute >= 0 && attribute != transform->mField00) {
            continue;
        }
        if (HitSegmentTriangle(entry, query, triangle)) {
            entry->mTransform = transform;
            hits++;
            if (hits >= count) {
                return hits;
            }
            entry++;
        }
    }
    return hits;
}

int HitCapsuleMesh(ColliEntry* entry, int count, const ColliCapsuleShape& query, ColliMesh* mesh,
                   const Matrix3x4& matrix, const Sphere& bound, unsigned int mask, int attribute, float scale) {
    if (mesh->mTriangles == 0) {
        return HitCapsuleSphere(entry, query, bound) != 0;
    }
    if (!IsOverlap(query, bound)) {
        return 0;
    }
    int hits = 0;
    for (unsigned int i = 0; i < mesh->mTriangleNum; i++) {
        const ColliMeshTriangle* triangle = &mesh->mTriangles[i];
        ColliTransform* transform = triangle->mTransform;
        if (mask & transform->mField04) {
            continue;
        }
        if (attribute >= 0 && attribute != transform->mField00) {
            continue;
        }
        if (HitCapsuleTriangle(entry, query, *triangle, matrix, scale)) {
            entry->mTransform = transform;
            hits++;
            if (hits >= count) {
                return hits;
            }
            entry++;
        }
    }
    return hits;
}

// Moves the sphere of the mesh into the world. Inlined below, the name is descriptive.
static inline int CollideMesh(ColliEntry* entry, int count, const Sphere& query, ColliMesh* mesh, const Matrix3x4& matrix,
                              float scale, unsigned int mask, int attribute) {
    Sphere bound;
    Vector3 center;
    center.x = mesh->mCenter[0];
    center.y = mesh->mCenter[1];
    center.z = mesh->mCenter[2];
    center.Transform(matrix);
    bound.mCenter = center;
    bound.mRadius = mesh->mRadius * scale;
    return HitSphereMesh(entry, count, query, mesh, matrix, bound, mask, attribute, scale);
}

int HitSphereObject(ColliEntry* entry, int count, const Sphere& query, ColliObjectData* data,
                    const Matrix3x4& matrix, unsigned int mask, int attribute) {
    if (data == 0) {
        return 0;
    }
    return HitSphereNodes(entry, count, query, data->mNodes, matrix, Vector3(1.0f, 1.0f, 1.0f), mask, attribute);
}

int HitSphereNodes(ColliEntry* entry, int count, const Sphere& query, const ColliNode* node, const Matrix3x4& matrix,
                   const Vector3& scale, unsigned int mask, int attribute) {
    int hits = 0;
    for (; node != 0; node = node->mNext) {
        if (hits >= count) {
            return hits;
        }
        Vector3 nodeScale = scale;
        Matrix3x4 nodeMatrix = matrix;
        if (node->mFlags & ColliNode::FLAG_TRANSLATE) {
            nodeMatrix.Translate(node->mTranslation[0], node->mTranslation[1], node->mTranslation[2]);
        }
        if (node->mFlags & ColliNode::FLAG_ROTATE) {
            nodeMatrix.fn_801496A8(node->mRotation[0], node->mRotation[1], node->mRotation[2]);
        }
        if (node->mFlags & ColliNode::FLAG_SCALE) {
            nodeMatrix.Scale(node->mScale[0], node->mScale[1], node->mScale[2]);
            nodeScale.x *= node->mScale[0];
            nodeScale.y *= node->mScale[1];
            nodeScale.z *= node->mScale[2];
        }
        if (node->mMesh != 0) {
            // The length of (1, 1, 1) is the square root of 3; the sphere is a little larger than needed.
            float size = 1.01f * (0.57735027f * nodeScale.GetLength());
            int num = CollideMesh(entry, count - hits, query, node->mMesh, nodeMatrix, size, mask, attribute);
            hits += num;
            if (hits >= count) {
                return hits;
            }
            entry += num;
        }
        if (node->mChild != 0) {
            int num = HitSphereNodes(entry, count - hits, query, node->mChild, nodeMatrix, nodeScale, mask, attribute);
            hits += num;
            if (hits >= count) {
                return hits;
            }
            entry += num;
        }
    }
    return hits;
}

static inline int CollideMesh(ColliEntry* entry, int count, const ColliSegment& query, ColliMesh* mesh, const Matrix3x4& matrix,
                              float scale, unsigned int mask, int attribute) {
    Sphere bound;
    Vector3 center;
    center.x = mesh->mCenter[0];
    center.y = mesh->mCenter[1];
    center.z = mesh->mCenter[2];
    center.Transform(matrix);
    bound.mCenter = center;
    bound.mRadius = mesh->mRadius * scale;
    return HitSegmentMesh(entry, count, query, mesh, matrix, bound, mask, attribute, scale);
}

int HitSegmentObject(ColliEntry* entry, int count, const ColliSegment& query, ColliObjectData* data,
                     const Matrix3x4& matrix, unsigned int mask, int attribute) {
    if (data == 0) {
        return 0;
    }
    return HitSegmentNodes(entry, count, query, data->mNodes, matrix, Vector3(1.0f, 1.0f, 1.0f), mask, attribute);
}

int HitSegmentNodes(ColliEntry* entry, int count, const ColliSegment& query, const ColliNode* node,
                    const Matrix3x4& matrix, const Vector3& scale, unsigned int mask, int attribute) {
    int hits = 0;
    for (; node != 0; node = node->mNext) {
        if (hits >= count) {
            return hits;
        }
        Vector3 nodeScale = scale;
        Matrix3x4 nodeMatrix = matrix;
        if (node->mFlags & ColliNode::FLAG_TRANSLATE) {
            nodeMatrix.Translate(node->mTranslation[0], node->mTranslation[1], node->mTranslation[2]);
        }
        if (node->mFlags & ColliNode::FLAG_ROTATE) {
            nodeMatrix.fn_801496A8(node->mRotation[0], node->mRotation[1], node->mRotation[2]);
        }
        if (node->mFlags & ColliNode::FLAG_SCALE) {
            nodeMatrix.Scale(node->mScale[0], node->mScale[1], node->mScale[2]);
            nodeScale.x *= node->mScale[0];
            nodeScale.y *= node->mScale[1];
            nodeScale.z *= node->mScale[2];
        }
        if (node->mMesh != 0) {
            // The length of (1, 1, 1) is the square root of 3; the sphere is a little larger than needed.
            float size = 1.01f * (0.57735027f * nodeScale.GetLength());
            int num = CollideMesh(entry, count - hits, query, node->mMesh, nodeMatrix, size, mask, attribute);
            hits += num;
            if (hits >= count) {
                return hits;
            }
            entry += num;
        }
        if (node->mChild != 0) {
            int num = HitSegmentNodes(entry, count - hits, query, node->mChild, nodeMatrix, nodeScale, mask, attribute);
            hits += num;
            if (hits >= count) {
                return hits;
            }
            entry += num;
        }
    }
    return hits;
}

static inline int CollideMesh(ColliEntry* entry, int count, const ColliCapsuleShape& query, ColliMesh* mesh, const Matrix3x4& matrix,
                              float scale, unsigned int mask, int attribute) {
    Sphere bound;
    Vector3 center;
    center.x = mesh->mCenter[0];
    center.y = mesh->mCenter[1];
    center.z = mesh->mCenter[2];
    center.Transform(matrix);
    bound.mCenter = center;
    bound.mRadius = mesh->mRadius * scale;
    return HitCapsuleMesh(entry, count, query, mesh, matrix, bound, mask, attribute, scale);
}

int HitCapsuleObject(ColliEntry* entry, int count, const ColliCapsuleShape& query, ColliObjectData* data,
                     const Matrix3x4& matrix, unsigned int mask, int attribute) {
    if (data == 0) {
        return 0;
    }
    return HitCapsuleNodes(entry, count, query, data->mNodes, matrix, Vector3(1.0f, 1.0f, 1.0f), mask, attribute);
}

int HitCapsuleNodes(ColliEntry* entry, int count, const ColliCapsuleShape& query, const ColliNode* node, const Matrix3x4& matrix,
                    const Vector3& scale, unsigned int mask, int attribute) {
    int hits = 0;
    for (; node != 0; node = node->mNext) {
        if (hits >= count) {
            return hits;
        }
        Vector3 nodeScale = scale;
        Matrix3x4 nodeMatrix = matrix;
        if (node->mFlags & ColliNode::FLAG_TRANSLATE) {
            nodeMatrix.Translate(node->mTranslation[0], node->mTranslation[1], node->mTranslation[2]);
        }
        if (node->mFlags & ColliNode::FLAG_ROTATE) {
            nodeMatrix.fn_801496A8(node->mRotation[0], node->mRotation[1], node->mRotation[2]);
        }
        if (node->mFlags & ColliNode::FLAG_SCALE) {
            nodeMatrix.Scale(node->mScale[0], node->mScale[1], node->mScale[2]);
            nodeScale.x *= node->mScale[0];
            nodeScale.y *= node->mScale[1];
            nodeScale.z *= node->mScale[2];
        }
        if (node->mMesh != 0) {
            // The length of (1, 1, 1) is the square root of 3; the sphere is a little larger than needed.
            float size = 1.01f * (0.57735027f * nodeScale.GetLength());
            int num = CollideMesh(entry, count - hits, query, node->mMesh, nodeMatrix, size, mask, attribute);
            hits += num;
            if (hits >= count) {
                return hits;
            }
            entry += num;
        }
        if (node->mChild != 0) {
            int num = HitCapsuleNodes(entry, count - hits, query, node->mChild, nodeMatrix, nodeScale, mask, attribute);
            hits += num;
            if (hits >= count) {
                return hits;
            }
            entry += num;
        }
    }
    return hits;
}

// Does the box of the node touch the shape, or the range between two heights. Inlined below, names descriptive.
static inline bool IsInBox(const ColliTreeNode* node, const Sphere& query) {
    if (node->mBox.mMin.x > query.mCenter.x + query.mRadius) {
        return false;
    }
    if (node->mBox.mMin.y > query.mCenter.y + query.mRadius) {
        return false;
    }
    if (node->mBox.mMin.z > query.mCenter.z + query.mRadius) {
        return false;
    }
    if (node->mBox.mMax.x < query.mCenter.x - query.mRadius) {
        return false;
    }
    if (node->mBox.mMax.y < query.mCenter.y - query.mRadius) {
        return false;
    }
    if (node->mBox.mMax.z < query.mCenter.z - query.mRadius) {
        return false;
    }
    return true;
}

static inline bool IsInRangeZ(float min, float max, const Vector3& center, float radius) {
    float z = center.z;
    if (min > z + radius) {
        return false;
    }
    if (max < z - radius) {
        return false;
    }
    return true;
}

int HitSphereTree(ColliEntry* entry, int count, const Sphere& query, const ColliTreeData* data,
                  unsigned int mask, int attribute) {
    return HitSphereTreeNode(entry, count, query, data->mRoot, mask, attribute);
}

int HitSphereTreeNode(ColliEntry* entry, int count, const Sphere& query, const ColliTreeNode* node, unsigned int mask,
                      int attribute) {
    int hits = 0;
    if (IsInBox(node, query)) {
        ColliTreeItem** items = node->mItems;
        for (int i = 0; i < node->mItemNum; i++) {
            ColliTreeItem* item = items[i];
            if (hits >= count) {
                return hits;
            }
            ColliTransform* transform = item->mTransform;
            if (mask & transform->mField04) {
                continue;
            }
            if (attribute >= 0 && attribute != transform->mField00) {
                continue;
            }
            if (HitSphereTriangle(entry, query, item->mTriangle)) {
                entry->mTransform = transform;
                entry->mTriangle = &item->mTriangle;
                hits++;
                if (hits >= count) {
                    return hits;
                }
                entry++;
            }
        }
        float middle = 0.5f * (node->mBox.mMin.z + node->mBox.mMax.z);
        int i = 0;
        if (!IsInRangeZ(node->mBox.mMin.z, middle, query.mCenter, query.mRadius)) {
            i = 4;
        }
        for (; i < 8; i++) {
            if (node->mChildren[i] != 0) {
                int num = HitSphereTreeNode(entry, count - hits, query, node->mChildren[i], mask, attribute);
                hits += num;
                if (hits >= count) {
                    return hits;
                }
                entry += num;
            }
            if (i == 3 && !IsInRangeZ(middle, node->mBox.mMax.z, query.mCenter, query.mRadius)) {
                break;
            }
        }
    }
    return hits;
}

static inline bool IsInBox(const ColliTreeNode* node, const ColliSegment& query) {
    if (node->mBox.mMin.x > query.mStart.x && node->mBox.mMin.x > query.mEnd.x) {
        return false;
    }
    if (node->mBox.mMin.y > query.mStart.y && node->mBox.mMin.y > query.mEnd.y) {
        return false;
    }
    if (node->mBox.mMin.z > query.mStart.z && node->mBox.mMin.z > query.mEnd.z) {
        return false;
    }
    if (node->mBox.mMax.x < query.mStart.x && node->mBox.mMax.x < query.mEnd.x) {
        return false;
    }
    if (node->mBox.mMax.y < query.mStart.y && node->mBox.mMax.y < query.mEnd.y) {
        return false;
    }
    if (node->mBox.mMax.z < query.mStart.z && node->mBox.mMax.z < query.mEnd.z) {
        return false;
    }
    return true;
}

static inline bool IsInRangeZ(float min, float max, const ColliSegment& query) {
    float end = query.mEnd.z;
    float start = query.mStart.z;
    if (min > start && min > end) {
        return false;
    }
    if (max < start && max < end) {
        return false;
    }
    return true;
}

int HitSegmentTree(ColliEntry* entry, int count, const ColliSegment& query, const ColliTreeData* data,
                   unsigned int mask, int attribute) {
    return HitSegmentTreeNode(entry, count, query, data->mRoot, mask, attribute);
}

int HitSegmentTreeNode(ColliEntry* entry, int count, const ColliSegment& query, const ColliTreeNode* node,
                       unsigned int mask, int attribute) {
    int hits = 0;
    if (IsInBox(node, query)) {
        ColliTreeItem** items = node->mItems;
        for (int i = 0; i < node->mItemNum; i++) {
            ColliTreeItem* item = items[i];
            if (hits >= count) {
                return hits;
            }
            ColliTransform* transform = item->mTransform;
            if (mask & transform->mField04) {
                continue;
            }
            if (attribute >= 0 && attribute != transform->mField00) {
                continue;
            }
            if (HitSegmentTriangle(entry, query, item->mTriangle)) {
                entry->mTransform = transform;
                entry->mTriangle = &item->mTriangle;
                hits++;
                if (hits >= count) {
                    return hits;
                }
                entry++;
            }
        }
        float middle = 0.5f * (node->mBox.mMin.z + node->mBox.mMax.z);
        int i = 0;
        if (!IsInRangeZ(node->mBox.mMin.z, middle, query)) {
            i = 4;
        }
        for (; i < 8; i++) {
            if (node->mChildren[i] != 0) {
                int num = HitSegmentTreeNode(entry, count - hits, query, node->mChildren[i], mask, attribute);
                hits += num;
                if (hits >= count) {
                    return hits;
                }
                entry += num;
            }
            if (i == 3 && !IsInRangeZ(middle, node->mBox.mMax.z, query)) {
                break;
            }
        }
    }
    return hits;
}

static inline bool IsInBox(const ColliTreeNode* node, const ColliCapsuleShape& query) {
    if (node->mBox.mMin.x > query.mStart.x + query.mRadius && node->mBox.mMin.x > query.mEnd.x + query.mRadius) {
        return false;
    }
    if (node->mBox.mMin.y > query.mStart.y + query.mRadius && node->mBox.mMin.y > query.mEnd.y + query.mRadius) {
        return false;
    }
    if (node->mBox.mMin.z > query.mStart.z + query.mRadius && node->mBox.mMin.z > query.mEnd.z + query.mRadius) {
        return false;
    }
    if (node->mBox.mMax.x < query.mStart.x - query.mRadius && node->mBox.mMax.x < query.mEnd.x - query.mRadius) {
        return false;
    }
    if (node->mBox.mMax.y < query.mStart.y - query.mRadius && node->mBox.mMax.y < query.mEnd.y - query.mRadius) {
        return false;
    }
    if (node->mBox.mMax.z < query.mStart.z - query.mRadius && node->mBox.mMax.z < query.mEnd.z - query.mRadius) {
        return false;
    }
    return true;
}

static inline bool IsInRangeZ(float min, float max, const ColliCapsuleShape& query) {
    if (min > query.mStart.z + query.mRadius && min > query.mEnd.z + query.mRadius) {
        return false;
    }
    if (max < query.mStart.z - query.mRadius && max < query.mEnd.z - query.mRadius) {
        return false;
    }
    return true;
}

int HitCapsuleTree(ColliEntry* entry, int count, const ColliCapsuleShape& query, const ColliTreeData* data,
                   unsigned int mask, int attribute) {
    return HitCapsuleTreeNode(entry, count, query, data->mRoot, mask, attribute);
}

int HitCapsuleTreeNode(ColliEntry* entry, int count, const ColliCapsuleShape& query, const ColliTreeNode* node, unsigned int mask,
                       int attribute) {
    int hits = 0;
    if (IsInBox(node, query)) {
        ColliTreeItem** items = node->mItems;
        for (int i = 0; i < node->mItemNum; i++) {
            ColliTreeItem* item = items[i];
            if (hits >= count) {
                return hits;
            }
            ColliTransform* transform = item->mTransform;
            if (mask & transform->mField04) {
                continue;
            }
            if (attribute >= 0 && attribute != transform->mField00) {
                continue;
            }
            if (HitCapsuleTriangle(entry, query, item->mTriangle)) {
                entry->mTransform = transform;
                entry->mTriangle = &item->mTriangle;
                hits++;
                if (hits >= count) {
                    return hits;
                }
                entry++;
            }
        }
        float middle = 0.5f * (node->mBox.mMin.z + node->mBox.mMax.z);
        int i = 0;
        if (!IsInRangeZ(node->mBox.mMin.z, middle, query)) {
            i = 4;
        }
        for (; i < 8; i++) {
            if (node->mChildren[i] != 0) {
                int num = HitCapsuleTreeNode(entry, count - hits, query, node->mChildren[i], mask, attribute);
                hits += num;
                if (hits >= count) {
                    return hits;
                }
                entry += num;
            }
            if (i == 3 && !IsInRangeZ(middle, node->mBox.mMax.z, query)) {
                break;
            }
        }
    }
    return hits;
}

}  // namespace atn
