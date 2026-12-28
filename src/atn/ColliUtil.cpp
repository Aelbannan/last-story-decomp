#include "atn/ColliUtil.h"

#include <float.h>
#include <math.h>

#include "atn/AABB.h"
#include "atn/Frustum.h"
#include "atn/MatrixUtil.h"

// Distances and tests between the collision shapes, 0x80050900-0x80056DB8. The file name is descriptive. It has
// its own constant pool, and ColliObject calls the small tests here instead of inlining them.
// Functions that are not written yet are left out.
namespace atn {

int fn_80051684(ColliSegment& nearest, const ColliSegment& a, const ColliRay& rayA, const ColliSegment& b,
                const ColliRay& rayB, float radius);
bool fn_80052760(ColliEntry* entry, const Vector3& center, const Vector3& vertex0, const Vector3& vertex1,
                 const Vector3& vertex2, const Vector3& normal, float radius, float distance);
int fn_80055C40(ColliEntry* entry, const Vector3& start, const Vector3& end, const Vector3& move,
                const Vector3& direction, const Vector3& vertex0, const Vector3& vertex1, const Vector3& vertex2,
                const Vector3& normal, const Vector3& center, float radius);

float fn_80050900(const Vector3& point, const ColliRay& ray, Vector3* nearest) {
    Vector3 diff = point - ray.mOrigin;
    diff -= ray.mDirection * ray.mDirection.fn_801A03E8(diff);
    float distance = diff.GetSquareLength();
    if (nearest != 0) {
        *nearest = point - diff;
    }
    return distance;
}

float fn_80050A1C(const Vector3& point, const ColliSegment& segment, Vector3* nearest) {
    Vector3 direction = segment.mEnd - segment.mStart;
    Vector3 fromStart = point - segment.mStart;
    if (direction.fn_801A03E8(fromStart) < 0.0f) {
        float distance = fromStart.GetSquareLength();
        if (nearest != 0) {
            *nearest = segment.mStart;
        }
        return distance;
    }
    Vector3 back = segment.mStart - segment.mEnd;
    Vector3 fromEnd = point - segment.mEnd;
    back.fn_800F7FF0();
    float length = back.fn_801A03E8(fromEnd);
    if (length < 0.0f) {
        float distance = fromEnd.GetSquareLength();
        if (nearest != 0) {
            *nearest = segment.mEnd;
        }
        return distance;
    }
    Vector3 diff = fromEnd - back * length;
    float distance = diff.GetSquareLength();
    if (nearest != 0) {
        *nearest = point - diff;
    }
    return distance;
}

float fn_80050C38(const ColliRay& a, const ColliRay& b, ColliSegment* nearest) {
    Vector3 diff = b.mOrigin - a.mOrigin;
    float cosine = a.mDirection.fn_801A03E8(b.mDirection);
    float dotA = diff.fn_801A03E8(a.mDirection);
    float dotB = diff.fn_801A03E8(b.mDirection);
    float lengthA;
    float lengthB;
    if (1.0f == cosine || -1.0f == cosine) {
        lengthA = 0.0f;
        lengthB = 0.0f;
    } else {
        float scale = 1.0f / (1.0f - cosine * cosine);
        lengthA = scale * (dotA - cosine * dotB);
        lengthB = scale * (cosine * dotA - dotB);
    }
    Vector3 pointA = a.mOrigin + a.mDirection * lengthA;
    Vector3 pointB = b.mOrigin + b.mDirection * lengthB;
    float distance = (pointA - pointB).GetSquareLength();
    if (nearest != 0) {
        nearest->mStart = pointA;
        nearest->mEnd = pointB;
    }
    return distance;
}

float fn_80050E18(const ColliSegment& a, const ColliSegment& b, ColliSegment* nearest, ColliSegment* lineNearest) {
    Vector3 directionA = a.mEnd - a.mStart;
    Vector3 directionB = b.mEnd - b.mStart;
    float sizeA = directionA.fn_8000D3A4();
    float sizeB = directionB.fn_8000D3A4();
    directionA.fn_800F7FF0();
    directionB.fn_800F7FF0();
    Vector3 between = b.mStart - a.mStart;
    float cosine = directionA.fn_801A03E8(directionB);
    float dotA = between.fn_801A03E8(directionA);
    float dotB = between.fn_801A03E8(directionB);
    float lengthA;
    float lengthB;
    int outside = 0;  // 1: the nearest point of line a is not on the segment, 2: that of line b
    if (1.0f == cosine) {
        lengthA = 0.0f;
        lengthB = 0.0f;
        outside = 3;
    } else if (-1.0f == cosine) {
        lengthA = 0.0f;
        lengthB = sizeB;
        outside = 3;
    } else {
        float scale = 1.0f / (1.0f - cosine * cosine);
        lengthA = scale * (dotA - cosine * dotB);
        lengthB = scale * (cosine * dotA - dotB);
    }
    Vector3 pointA = a.mStart + directionA * lengthA;
    Vector3 pointB = b.mStart + directionB * lengthB;
    if (lineNearest != 0) {
        lineNearest->mStart = pointA;
        lineNearest->mEnd = pointB;
    }
    if (lengthA < 0.0f) {
        pointA = a.mStart;
        outside += 1;
    } else if (lengthA > sizeA) {
        pointA = a.mEnd;
        outside += 1;
    }
    if (lengthB < 0.0f) {
        pointB = b.mStart;
        outside += 2;
    } else if (lengthB > sizeB) {
        pointB = b.mEnd;
        outside += 2;
    }
    float distance;
    Vector3 diff;
    if (outside == 0) {
        diff = pointA - pointB;
        distance = diff.GetSquareLength();
    } else if (outside == 1) {
        diff = pointA - b.mStart;
        diff -= directionB * directionB.fn_801A03E8(diff);
        pointB = pointA - diff;
        distance = diff.GetSquareLength();
    } else if (outside == 2) {
        diff = pointB - a.mStart;
        diff -= directionA * directionA.fn_801A03E8(diff);
        pointA = pointB - diff;
        distance = diff.GetSquareLength();
    } else {
        Vector3 ends = pointA - pointB;
        float distanceEnds = ends.GetSquareLength();

        Vector3 toB = pointA - b.mStart;
        toB -= directionB * directionB.fn_801A03E8(toB);
        float distanceB = toB.GetSquareLength();
        Vector3 onB = pointA - toB;
        if ((onB - b.mStart).fn_801A03E8(onB - b.mEnd) > 0.0f) {
            distanceB = 1e16f;
        }

        Vector3 toA = pointB - a.mStart;
        toA -= directionA * directionA.fn_801A03E8(toA);
        float distanceA = toA.GetSquareLength();
        Vector3 onA = pointB - toA;
        if ((onA - a.mStart).fn_801A03E8(onA - a.mEnd) > 0.0f) {
            distanceA = 1e16f;
        }

        if (distanceEnds <= distanceB && distanceEnds <= distanceA) {
            distance = distanceEnds;
        } else if (distanceB <= distanceA) {
            distance = distanceB;
            pointB = onB;
        } else {
            distance = distanceA;
            pointA = onA;
        }
    }
    if (nearest != 0) {
        nearest->mStart = pointA;
        nearest->mEnd = pointB;
    }
    return distance;
}

// Inlined in 0x80054038 and 0x80055C40, the function itself was removed by the linker. It stands here and not in the class
// because FLT_EPSILON (0x80880950) comes behind the constants of 0x80050E18 and before the 1e-5f of 0x80051684.
Vector3 Plane2::GetIntersection(const Vector3& start, const Vector3& end) const {
    Vector3 normal(mNormal.x, mNormal.y, mNormal.z);
    float startSide = normal.fn_801A03E8(start);
    float endSide = normal.fn_801A03E8(end);
    float distance = startSide - endSide;
    if (fabsf(distance) < FLT_EPSILON) {
        unsigned int infinity = 0x7F800000;
        return Vector3(*(float*)&infinity, *(float*)&infinity, *(float*)&infinity);
    }
    float scale = 1.0f / distance;
    float side = GetSide(start);
    float rate = side * scale;
    Vector3 move = end - start;
    return move * rate + start;
}

// Moves the nearest point of a back until the distance is the radius. -1: parallel or never that near, otherwise bits
// that tell on which side of the two segments the points are.
int fn_80051684(ColliSegment& nearest, const ColliSegment& a, const ColliRay& rayA, const ColliSegment& b,
                const ColliRay& rayB, float radius) {
    Vector3 directionA = rayA.mDirection;
    Vector3 directionB = rayB.mDirection;
    float cosine = directionA.fn_801A03E8(directionB);
    if (cosine < 0.0f) {
        directionB = -directionB;
        cosine = -cosine;
    }
    if ((cosine > 0.0f && fabsf(cosine - 1.0f) < 1e-5f) || (cosine < 0.0f && fabsf(1.0f + cosine) < 1e-5f)) {
        return -1;
    }
    Vector3 originA = rayA.mOrigin;
    Vector3 originB = rayB.mOrigin;
    float distance = fn_80050E18(a, b, &nearest, 0);
    float square = radius * radius;
    if (distance > square) {
        return -1;
    }
    float length = (float)sqrt(square - distance);
    Vector3& start = nearest.mStart;
    Vector3 back = rayA.mDirection * length;
    start -= back;
    int result = 0;

    Vector3 pointA;
    Vector3 pointB;
    Vector3 startA;
    Vector3 endA;
    Vector3 startB;
    Vector3 endB;
    pointA = start;
    pointB = nearest.mEnd;
    startA = a.mStart;
    endA = a.mEnd;
    startB = b.mStart;
    endB = b.mEnd;
    Vector3 startToA = pointA - startA;
    Vector3 endToA = pointA - endA;
    Vector3 moveA = endA - startA;
    Vector3 startToB = pointB - startA;
    Vector3 endToB = pointB - endA;
    Vector3 moveB = endB - startB;
    float dotA = moveA.fn_801A03E8(startToA);
    float dotB = moveB.fn_801A03E8(startToB);
    moveA.fn_801A03E8(endToA);
    moveB.fn_801A03E8(endToB);
    if (dotA * dotA > 0.0f) {
        if (dotA > 0.0f) {
            result |= 1;
        } else {
            result |= 2;
        }
    }
    if (dotB * dotB > 0.0f) {
        if (dotB > 0.0f) {
            result |= 4;
        } else {
            result |= 8;
        }
    }
    return result;
}

bool fn_80051A88(const Sphere& a, const Sphere& b) {
    float distance = (a.mCenter - b.mCenter).GetSquareLength();
    float radius = a.mRadius + b.mRadius;
    return distance <= radius * radius;
}

bool fn_80051B14(const Sphere& sphere, const ColliCapsuleShape& capsule) {
    float distance = fn_80050A1C(sphere.mCenter, capsule, 0);
    float radius = sphere.mRadius + capsule.mRadius;
    return distance <= radius * radius;
}

bool fn_80051B70(const ColliSegment& segment, const Sphere& sphere) {
    float distance = fn_80050A1C(sphere.mCenter, segment, 0);
    return distance <= sphere.mRadius * sphere.mRadius;
}

bool fn_80051BC4(const ColliSegment& segment, const ColliCapsuleShape& capsule) {
    float distance = fn_80050E18(segment, capsule, 0, 0);
    return distance <= capsule.mRadius * capsule.mRadius;
}

bool fn_80051C10(const ColliCapsuleShape& capsule, const Sphere& sphere) {
    float distance = fn_80050A1C(sphere.mCenter, capsule, 0);
    float radius = capsule.mRadius + sphere.mRadius;
    return !(distance > radius * radius);
}

bool fn_80051C78(const ColliCapsuleShape& a, const ColliCapsuleShape& b) {
    float distance = fn_80050E18(a, b, 0, 0);
    float radius = a.mRadius + b.mRadius;
    return distance <= radius * radius;
}

bool fn_80051CD8(const Sphere& sphere, const ColliBoxBound& box) {
    Sphere local;
    local.mRadius = sphere.mRadius;
    local.mCenter = GetInverse(box.mMatrix) * sphere.mCenter;
    AABB bounds;
    bounds.mMin = -box.mHalfSize;
    bounds.mMax = box.mHalfSize;
    if (bounds.mMin.x > local.mCenter.x + local.mRadius) {
        return false;
    }
    if (bounds.mMin.y > local.mCenter.y + local.mRadius) {
        return false;
    }
    if (bounds.mMin.z > local.mCenter.z + local.mRadius) {
        return false;
    }
    if (bounds.mMax.x < local.mCenter.x - local.mRadius) {
        return false;
    }
    if (bounds.mMax.y < local.mCenter.y - local.mRadius) {
        return false;
    }
    if (bounds.mMax.z < local.mCenter.z - local.mRadius) {
        return false;
    }
    return true;
}

bool fn_80051E90(const ColliSegment& segment, const ColliBoxBound& box) {
    ColliSegment local;
    local.mStart = GetInverse(box.mMatrix) * segment.mStart;
    local.mEnd = GetInverse(box.mMatrix) * segment.mEnd;
    AABB bounds;
    bounds.mMin = -box.mHalfSize;
    bounds.mMax = box.mHalfSize;
    if (bounds.mMin.x > local.mStart.x && bounds.mMin.x > local.mEnd.x) {
        return false;
    }
    if (bounds.mMin.y > local.mStart.y && bounds.mMin.y > local.mEnd.y) {
        return false;
    }
    if (bounds.mMin.z > local.mStart.z && bounds.mMin.z > local.mEnd.z) {
        return false;
    }
    if (bounds.mMax.x < local.mStart.x && bounds.mMax.x < local.mEnd.x) {
        return false;
    }
    if (bounds.mMax.y < local.mStart.y && bounds.mMax.y < local.mEnd.y) {
        return false;
    }
    if (bounds.mMax.z < local.mStart.z && bounds.mMax.z < local.mEnd.z) {
        return false;
    }
    return true;
}

bool fn_800520F0(const ColliCapsuleShape& capsule, const ColliBoxBound& box) {
    ColliCapsuleShape local;
    local.mRadius = capsule.mRadius;
    local.mStart = GetInverse(box.mMatrix) * capsule.mStart;
    local.mEnd = GetInverse(box.mMatrix) * capsule.mEnd;
    AABB bounds;
    bounds.mMin = -box.mHalfSize;
    bounds.mMax = box.mHalfSize;
    if (bounds.mMin.x > local.mStart.x + local.mRadius && bounds.mMin.x > local.mEnd.x + local.mRadius) {
        return false;
    }
    if (bounds.mMin.y > local.mStart.y + local.mRadius && bounds.mMin.y > local.mEnd.y + local.mRadius) {
        return false;
    }
    if (bounds.mMin.z > local.mStart.z + local.mRadius && bounds.mMin.z > local.mEnd.z + local.mRadius) {
        return false;
    }
    if (bounds.mMax.x < local.mStart.x - local.mRadius && bounds.mMax.x < local.mEnd.x - local.mRadius) {
        return false;
    }
    if (bounds.mMax.y < local.mStart.y - local.mRadius && bounds.mMax.y < local.mEnd.y - local.mRadius) {
        return false;
    }
    if (bounds.mMax.z < local.mStart.z - local.mRadius && bounds.mMax.z < local.mEnd.z - local.mRadius) {
        return false;
    }
    return true;
}

bool fn_800523A0(ColliEntry* entry, const Sphere& sphere, const Sphere& other) {
    if (entry != 0) {
        entry->mUnk00 = 0;
    }
    Vector3 diff = sphere.mCenter - other.mCenter;
    float distance = diff.GetSquareLength();
    float sphereRadius = sphere.mRadius;
    float otherRadius = other.mRadius;
    float radius = sphereRadius + otherRadius;
    if (distance > radius * radius) {
        return false;
    }
    if (entry != 0) {
        entry->mUnk00 = 1;
        if (fabsf(distance) < FLT_EPSILON) {
            diff.y = 0.1f;
        }
        Vector3 normal = diff.GetNormalize();
        Vector3 contact = normal * otherRadius + other.mCenter;
        Vector3 position = normal * sphereRadius + contact;
        entry->mUnk04 = contact;
        entry->mPosition = position;
        entry->mUnk1C = normal;
    }
    return true;
}

bool fn_8005256C(ColliEntry* entry, const Sphere& sphere, const ColliCapsuleShape& capsule) {
    if (entry != 0) {
        entry->mUnk00 = 0;
    }
    Vector3 nearest;
    float distance = fn_80050A1C(sphere.mCenter, capsule, &nearest);
    float radius = sphere.mRadius + capsule.mRadius;
    if (distance > radius * radius) {
        return false;
    }
    if (entry != 0) {
        entry->mUnk00 = 1;
        Vector3 diff = sphere.mCenter - nearest;
        if (!(fabsf(diff.GetSquareLength()) < FLT_EPSILON)) {
            diff.fn_800F7FF0();
        } else {
            diff.Set(0.0f, 0.0f, 1.0f);
        }
        Vector3 normal;
        normal = diff;
        Vector3 contact = nearest + normal * capsule.mRadius;
        entry->mUnk04 = contact;
        entry->mPosition = nearest + normal * radius;
        entry->mUnk1C = normal;
        entry->mUnk28 = normal;
    }
    return true;
}

bool fn_80052760(ColliEntry* entry, const Vector3& center, const Vector3& vertex0, const Vector3& vertex1,
                 const Vector3& vertex2, const Vector3& normal, float radius, float distance) {
    Vector3 foot = center - normal * distance;
    Vector3 edge01 = vertex1 - vertex0;
    Vector3 edge02 = vertex2 - vertex0;
    Vector3 edge12 = vertex2 - vertex1;
    Vector3 edge10 = vertex0 - vertex1;
    Vector3 edge20 = vertex0 - vertex2;
    Vector3 edge21 = vertex1 - vertex2;
    Vector3 foot0 = foot - vertex0;
    Vector3 foot1 = foot - vertex1;
    Vector3 foot2 = foot - vertex2;
    int side = -1;  // edge that the foot is outside of
    Vector3 cross01;
    Vector3 cross12;
    Vector3 cross20;
    PSVECCrossProduct((const Vec*)&foot0, (const Vec*)&foot1, (Vec*)&cross01);
    PSVECCrossProduct((const Vec*)&foot1, (const Vec*)&foot2, (Vec*)&cross12);
    PSVECCrossProduct((const Vec*)&foot2, (const Vec*)&foot0, (Vec*)&cross20);
    if (normal.fn_801A03E8(cross01) < 0.0f) {
        side = 0;
    }
    if (normal.fn_801A03E8(cross12) < 0.0f) {
        side = 1;
    }
    if (normal.fn_801A03E8(cross20) < 0.0f) {
        side = 2;
    }
    if (side < 0) {
        if (entry != 0) {
            entry->mUnk00 = 1;
            entry->mUnk04 = foot;
            entry->mPosition = foot + normal * radius;
            entry->mUnk1C = normal;
        }
        return true;
    }

    float squareRadius = radius * radius;
    Vector3 from0 = center - vertex0;
    Vector3 from1 = center - vertex1;
    Vector3 from2 = center - vertex2;
    switch (side) {
    case 0: {
        Vector3 direction = edge01.GetNormalize();
        float length = direction.fn_801A03E8(from0);
        Vector3 diff = from0 - direction * length;
        if (diff.GetSquareLength() > squareRadius) {
            return false;
        }
        if (length >= 0.0f && edge10.fn_801A03E8(from1) >= 0.0f) {
            if (entry != 0) {
                entry->mUnk00 = 2;
                Vector3 edgeNormal = diff.GetNormalize();
                Vector3 contact = center - diff;
                Vector3 position = contact + edgeNormal * radius;
                entry->mUnk04 = contact;
                entry->mPosition = position;
                entry->mUnk1C = edgeNormal;
            }
            return true;
        }
        break;
    }
    case 1: {
        Vector3 direction = edge12.GetNormalize();
        float length = direction.fn_801A03E8(from1);
        Vector3 diff = from1 - direction * length;
        if (diff.GetSquareLength() > squareRadius) {
            return false;
        }
        if (length >= 0.0f && edge21.fn_801A03E8(from2) >= 0.0f) {
            if (entry != 0) {
                entry->mUnk00 = 2;
                Vector3 edgeNormal = diff.GetNormalize();
                Vector3 contact = center - diff;
                Vector3 position = contact + edgeNormal * radius;
                entry->mUnk04 = contact;
                entry->mPosition = position;
                entry->mUnk1C = edgeNormal;
            }
            return true;
        }
        break;
    }
    case 2: {
        Vector3 direction = edge20.GetNormalize();
        float length = direction.fn_801A03E8(from2);
        Vector3 diff = from2 - direction * length;
        if (diff.GetSquareLength() > squareRadius) {
            return false;
        }
        if (length >= 0.0f && edge02.fn_801A03E8(from0) >= 0.0f) {
            if (entry != 0) {
                entry->mUnk00 = 2;
                Vector3 edgeNormal = diff.GetNormalize();
                Vector3 contact = center - diff;
                Vector3 position = contact + edgeNormal * radius;
                entry->mUnk04 = contact;
                entry->mPosition = position;
                entry->mUnk1C = edgeNormal;
            }
            return true;
        }
        break;
    }
    }

    int corner = 0;
    Vector3 vertex;
    Vector3 diff;
    if (side != 1 && from0.GetSquareLength() <= squareRadius) {
        vertex = vertex0;
        diff = from0;
        corner = 1;
    }
    if (side != 2 && from1.GetSquareLength() <= squareRadius) {
        vertex = vertex1;
        diff = from1;
        corner = 2;
    }
    if (side != 0 && from2.GetSquareLength() <= squareRadius) {
        vertex = vertex2;
        diff = from2;
        corner = 3;
    }
    if (corner == 0) {
        return false;
    }
    if (entry != 0) {
        entry->mUnk00 = 3;
        Vector3 cornerNormal = diff.GetNormalize();
        Vector3 position = vertex + cornerNormal * radius;
        entry->mUnk04 = vertex;
        entry->mPosition = position;
        entry->mUnk1C = cornerNormal;
    }
    return true;
}

bool fn_80053254(ColliEntry* entry, const Sphere& sphere, const ColliTriangle& triangle) {
    if (entry != 0) {
        entry->mUnk00 = 0;
    }
    float sphereRadius = sphere.mRadius;
    float triangleRadius = triangle.mRadius;
    Vector3 diff = triangle.mCenter - sphere.mCenter;
    float square = diff.GetSquareLength();
    float radius = sphereRadius + triangleRadius;
    if (square > radius * radius) {
        return false;
    }
    const Vector3& normal = triangle.mNormal;
    float distance = -normal.fn_801A03E8(diff);
    if (distance * distance > sphereRadius * sphereRadius) {
        return false;
    }
    if (fn_80052760(entry, sphere.mCenter, triangle.mVertex0, triangle.mVertex1, triangle.mVertex2, normal,
                    sphereRadius, distance)) {
        if (entry != 0) {
            entry->mUnk28 = triangle.mNormal;
        }
        return true;
    }
    return false;
}

// The triangle is moved by the matrix, which scales it too.
bool fn_8005339C(ColliEntry* entry, const Sphere& sphere, const ColliTriangle& triangle, const Matrix3x4& matrix,
                 float scale) {
    if (entry != 0) {
        entry->mUnk00 = 0;
    }
    float sphereRadius = sphere.mRadius;
    // Not used, but the game aligns the stack frame to 64 here. Only a local with this alignment and with Vector3 members
    // does that, so it is the transformed triangle; its name and type are not proven.
    ColliTriangle world __attribute__((aligned(64)));
    Vector3 center = matrix * triangle.mCenter;
    float triangleRadius = triangle.mRadius * scale;
    Vector3 diff = center - sphere.mCenter;
    float square = diff.GetSquareLength();
    float radius = sphereRadius + triangleRadius;
    if (square > radius * radius) {
        return false;
    }
    Matrix3x4 rotation = matrix;
    rotation.m[0][3] = 0.0f;
    rotation.m[1][3] = 0.0f;
    rotation.m[2][3] = 0.0f;
    Vector3 normal = rotation * triangle.mNormal;
    normal.fn_800F7FF0();
    float distance = normal.fn_801A03E8(sphere.mCenter - center);
    if (distance * distance > sphereRadius * sphereRadius) {
        return false;
    }
    Vector3 vertex0 = triangle.mVertex0;
    Vector3 vertex1 = triangle.mVertex1;
    Vector3 vertex2 = triangle.mVertex2;
    PSMTXMultVec(matrix.m, (const Vec*)&vertex0, (Vec*)&vertex0);
    PSMTXMultVec(matrix.m, (const Vec*)&vertex1, (Vec*)&vertex1);
    PSMTXMultVec(matrix.m, (const Vec*)&vertex2, (Vec*)&vertex2);
    if (fn_80052760(entry, sphere.mCenter, vertex0, vertex1, vertex2, normal, sphereRadius, distance)) {
        if (entry != 0) {
            entry->mUnk28 = normal;
        }
        return true;
    }
    return false;
}

// Point where the line leaves the sphere. foot is the point of the line next to the center.
inline Vector3 GetSphereSurface(const Vector3& foot, const Vector3& direction, const Vector3& center, float radius) {
    float rest = radius * radius - (foot - center).GetSquareLength();
    if (rest <= 0.0f) {
        return foot;
    }
    return foot + direction * (float)sqrt(rest);
}

int fn_8005361C(ColliEntry* entry, const ColliSegment& segment, const Sphere& sphere) {
    if (entry != 0) {
        entry->mUnk00 = 0;
    }
    float radius = sphere.mRadius;
    if ((sphere.mCenter - segment.mStart).GetSquareLength() <= radius * radius) {
        if (entry != 0) {
            entry->mUnk00 = 1;
            Vector3 start = segment.mStart;
            if (segment.mStart == sphere.mCenter) {
                start = segment.mStart + (segment.mStart - segment.mEnd);
            }
            entry->mUnk1C = (start - sphere.mCenter).GetNormalize();
            entry->mPosition = entry->mUnk04 = sphere.mCenter + entry->mUnk1C * radius;
        }
        return 1;
    }
    Vector3 move = segment.mEnd - segment.mStart;
    Vector3 fromStart = sphere.mCenter - segment.mStart;
    if (move.fn_801A03E8(fromStart) < 0.0f) {
        return 0;
    }
    Vector3 back = (segment.mStart - segment.mEnd).GetNormalize();
    Vector3 fromEnd = sphere.mCenter - segment.mEnd;
    float length = back.fn_801A03E8(fromEnd);
    Vector3 diff;
    if (length < 0.0f) {
        if (fromEnd.GetSquareLength() > radius * radius) {
            return 0;
        }
        diff = fromEnd - back * length;
        diff.GetSquareLength();
    } else {
        diff = fromEnd - back * length;
        if (diff.GetSquareLength() > radius * radius) {
            return 0;
        }
    }
    if (entry != 0) {
        entry->mUnk00 = 1;
        Vector3 foot = sphere.mCenter - diff;
        Vector3 hit = GetSphereSurface(foot, back, sphere.mCenter, radius);
        entry->mUnk1C = (hit - sphere.mCenter).GetNormalize();
        entry->mUnk04 = hit;
        entry->mPosition = hit;
    }
    return 1;
}

int fn_80053BD0(ColliEntry* entry, const ColliSegment& segment, const ColliCapsuleShape& capsule) {
    if ((capsule.mStart - capsule.mEnd).IsZero()) {
        // The end point and the radius of the capsule have the layout of a sphere.
        return fn_8005361C(entry, segment, *(const Sphere*)&capsule.mEnd);
    }
    if (entry != 0) {
        entry->mUnk00 = 0;
    }
    float radius = capsule.mRadius;
    Vector3 nearest;
    float distance = fn_80050A1C(segment.mStart, capsule, &nearest);
    if (distance < radius * radius) {
        if (entry != 0) {
            entry->mUnk00 = 1;
            if (distance < 1e-7f) {
                entry->mUnk1C.Set(0.0f, 0.0f, 1.0f);
            } else {
                entry->mUnk1C = (segment.mStart - nearest).GetNormalize();
            }
            entry->mPosition = entry->mUnk04 = segment.mStart;
        }
        return 1;
    }
    ColliSegment lineNearest;
    ColliSegment segmentNearest;
    if (fn_80050E18(segment, capsule, &segmentNearest, &lineNearest) > radius * radius) {
        return 0;
    }
    if (entry != 0) {
        entry->mUnk00 = 1;
        ColliRay ray;
        ColliRay capsuleRay;
        ray.mDirection = (segment.mEnd - segment.mStart).GetNormalize();
        capsuleRay.mDirection = (capsule.mEnd - capsule.mStart).GetNormalize();
        ray.mOrigin = segment.mStart;
        capsuleRay.mOrigin = capsule.mStart;
        if (fn_80051684(segmentNearest, segment, ray, capsule, capsuleRay, radius) != -1) {
            entry->mUnk04 = segmentNearest.mStart;
            entry->mPosition = segmentNearest.mStart;
            entry->mUnk1C = (segmentNearest.mStart - segmentNearest.mEnd).GetNormalize();
            return 1;
        }
        Sphere end;
        if (ray.mDirection.fn_801A03E8(capsuleRay.mDirection) > 0.0f) {
            end.mRadius = capsule.mRadius;
            end.mCenter = capsule.mStart;
            if (fn_8005361C(entry, segment, end)) {
                return 1;
            }
            end.mCenter = capsule.mEnd;
            if (fn_8005361C(entry, segment, end)) {
                return 1;
            }
        } else {
            end.mRadius = capsule.mRadius;
            end.mCenter = capsule.mEnd;
            if (fn_8005361C(entry, segment, end)) {
                return 1;
            }
            end.mCenter = capsule.mStart;
            if (fn_8005361C(entry, segment, end)) {
                return 1;
            }
        }
        return 0;
    }
    return 1;
}

bool fn_80054038(ColliEntry* entry, const ColliSegment& segment, const ColliTriangle& triangle) {
    if (entry != 0) {
        entry->mUnk00 = 0;
    }
    const Vector3& normal = triangle.mNormal;
    const Vector3& end = segment.mEnd;
    float startSide = normal.fn_801A03E8(segment.mStart - triangle.mCenter);
    float endSide = normal.fn_801A03E8(end - triangle.mCenter);
    if (startSide * endSide > 0.0f) {
        return false;
    }
    Vector3 move = end - segment.mStart;
    Vector3 direction = move.GetNormalize();
    float radius = triangle.mRadius;
    Vector3 toCenter = triangle.mCenter - segment.mStart;
    Vector3 diff = toCenter - direction * direction.fn_801A03E8(toCenter);
    if (diff.GetSquareLength() > radius * radius) {
        return false;
    }
    if (move.fn_801A03E8(normal) > 0.0f) {
        return false;
    }
    Plane2 plane(normal, triangle.mCenter);
    Vector3 hit = plane.GetIntersection(segment.mStart, end);
    if (hit.IsInfinite()) {
        return false;
    }
    Vector3 from0 = hit - triangle.mVertex0;
    Vector3 from1 = hit - triangle.mVertex1;
    Vector3 from2 = hit - triangle.mVertex2;
    Vector3 cross01;
    Vector3 cross12;
    Vector3 cross20;
    int side = -1;  // edge that the point is outside of
    PSVECCrossProduct((const Vec*)&from0, (const Vec*)&from1, (Vec*)&cross01);
    PSVECCrossProduct((const Vec*)&from1, (const Vec*)&from2, (Vec*)&cross12);
    PSVECCrossProduct((const Vec*)&from2, (const Vec*)&from0, (Vec*)&cross20);
    if (normal.fn_801A03E8(cross01) < 0.0f) {
        side = 0;
    }
    if (normal.fn_801A03E8(cross12) < 0.0f) {
        side = 1;
    }
    if (normal.fn_801A03E8(cross20) < 0.0f) {
        side = 2;
    }
    if (side >= 0) {
        return false;
    }
    if (entry != 0) {
        entry->mUnk00 = 1;
        entry->mPosition = entry->mUnk04 = hit;
        entry->mUnk1C = normal;
        entry->mUnk28 = triangle.mNormal;
    }
    return true;
}

// Both functions are inlined in 0x8005454C, the names are descriptive.
inline bool IsSegmentInAABB(const ColliSegment& segment, const AABB& bounds) {
    if (bounds.mMin.x > segment.mStart.x && bounds.mMin.x > segment.mEnd.x) {
        return false;
    }
    if (bounds.mMin.y > segment.mStart.y && bounds.mMin.y > segment.mEnd.y) {
        return false;
    }
    if (bounds.mMin.z > segment.mStart.z && bounds.mMin.z > segment.mEnd.z) {
        return false;
    }
    if (bounds.mMax.x < segment.mStart.x && bounds.mMax.x < segment.mEnd.x) {
        return false;
    }
    if (bounds.mMax.y < segment.mStart.y && bounds.mMax.y < segment.mEnd.y) {
        return false;
    }
    if (bounds.mMax.z < segment.mStart.z && bounds.mMax.z < segment.mEnd.z) {
        return false;
    }
    return true;
}

inline float IntersectAxisPlane(const ColliRay& ray, int axis, float pos, float sign, Vector3* hit) {
    Vector3 normal(axis == 0 ? sign : 0.0f, axis == 1 ? sign : 0.0f, axis == 2 ? sign : 0.0f);
    float dot = -ray.mDirection.fn_801A03E8(normal);
    if (dot <= 0.0f) {
        return -1.0f;
    }
    float dist = fabsf(ray.mOrigin[axis] - pos);
    if (hit != 0) {
        *hit = ray.mDirection * (dist / dot) + ray.mOrigin;
    }
    return dist;
}

bool fn_8005454C(ColliEntry* entry, const ColliSegment& segment, const ColliBoxBound& box) {
    if (entry != 0) {
        entry->mUnk00 = 0;
    }
    Matrix3x4 inv = GetInverse(box.mMatrix);
    ColliSegment local;
    local.mStart = inv * segment.mStart;
    local.mEnd = inv * segment.mEnd;
    AABB bounds;
    bounds.mMin = -box.mHalfSize;
    bounds.mMax = box.mHalfSize;
    if (!IsSegmentInAABB(local, bounds)) {
        return false;
    }
    Vector3 direction = local.mEnd - local.mStart;
    direction.fn_800F7FF0();
    ColliRay ray;
    ray.mOrigin = local.mStart;
    ray.mDirection = direction;
    Vector3 hit;
    if (direction.x > 0.0f && local.mStart.x < bounds.mMin.x && local.mEnd.x > bounds.mMin.x) {
        IntersectAxisPlane(ray, 0, bounds.mMin.x, -1.0f, &hit);
        if (hit.y > bounds.mMin.y && hit.y < bounds.mMax.y && hit.z > bounds.mMin.z && hit.z < bounds.mMax.z) {
            if (entry != 0) {
                hit.fn_80011410(box.mMatrix);
                Vector3 normal = box.mMatrix * Vector3(-1.0f, 0.0f, 0.0f);
                entry->mUnk00 = 1;
                entry->mUnk1C = normal;
                entry->mUnk04 = hit;
                entry->mPosition = hit;
            }
            return true;
        }
    }
    if (direction.x < 0.0f && local.mStart.x > bounds.mMax.x && local.mEnd.x < bounds.mMax.x) {
        IntersectAxisPlane(ray, 0, bounds.mMax.x, 1.0f, &hit);
        if (hit.y > bounds.mMin.y && hit.y < bounds.mMax.y && hit.z > bounds.mMin.z && hit.z < bounds.mMax.z) {
            if (entry != 0) {
                hit.fn_80011410(box.mMatrix);
                Vector3 normal = box.mMatrix * Vector3(1.0f, 0.0f, 0.0f);
                entry->mUnk00 = 1;
                entry->mUnk1C = normal;
                entry->mUnk04 = hit;
                entry->mPosition = hit;
            }
            return true;
        }
    }
    if (direction.y > 0.0f && local.mStart.y < bounds.mMin.y && local.mEnd.y > bounds.mMin.y) {
        IntersectAxisPlane(ray, 1, bounds.mMin.y, -1.0f, &hit);
        if (hit.x > bounds.mMin.x && hit.x < bounds.mMax.x && hit.z > bounds.mMin.z && hit.z < bounds.mMax.z) {
            if (entry != 0) {
                hit.fn_80011410(box.mMatrix);
                Vector3 normal = box.mMatrix * Vector3(0.0f, -1.0f, 0.0f);
                entry->mUnk00 = 1;
                entry->mUnk1C = normal;
                entry->mUnk04 = hit;
                entry->mPosition = hit;
            }
            return true;
        }
    }
    if (direction.y < 0.0f && local.mStart.y > bounds.mMax.y && local.mEnd.y < bounds.mMax.y) {
        IntersectAxisPlane(ray, 1, bounds.mMax.y, 1.0f, &hit);
        if (hit.x > bounds.mMin.x && hit.x < bounds.mMax.x && hit.z > bounds.mMin.z && hit.z < bounds.mMax.z) {
            if (entry != 0) {
                hit.fn_80011410(box.mMatrix);
                Vector3 normal = box.mMatrix * Vector3(0.0f, 1.0f, 0.0f);
                entry->mUnk00 = 1;
                entry->mUnk1C = normal;
                entry->mUnk04 = hit;
                entry->mPosition = hit;
            }
            return true;
        }
    }
    if (direction.z > 0.0f && local.mStart.z < bounds.mMin.z && local.mEnd.z > bounds.mMin.z) {
        IntersectAxisPlane(ray, 2, bounds.mMin.z, -1.0f, &hit);
        if (hit.y > bounds.mMin.y && hit.y < bounds.mMax.y && hit.x > bounds.mMin.x && hit.x < bounds.mMax.x) {
            if (entry != 0) {
                hit.fn_80011410(box.mMatrix);
                Vector3 normal = box.mMatrix * Vector3(0.0f, 0.0f, -1.0f);
                entry->mUnk00 = 1;
                entry->mUnk1C = normal;
                entry->mUnk04 = hit;
                entry->mPosition = hit;
            }
            return true;
        }
    }
    if (direction.z < 0.0f && local.mStart.z > bounds.mMax.z && local.mEnd.z < bounds.mMax.z) {
        IntersectAxisPlane(ray, 2, bounds.mMax.z, 1.0f, &hit);
        if (hit.y > bounds.mMin.y && hit.y < bounds.mMax.y && hit.x > bounds.mMin.x && hit.x < bounds.mMax.x) {
            if (entry != 0) {
                hit.fn_80011410(box.mMatrix);
                Vector3 normal = box.mMatrix * Vector3(0.0f, 0.0f, 1.0f);
                entry->mUnk00 = 1;
                entry->mUnk1C = normal;
                entry->mUnk04 = hit;
                entry->mPosition = hit;
            }
            return true;
        }
    }
    return false;
}

int fn_800551BC(ColliEntry* entry, const ColliCapsuleShape& capsule, const Sphere& sphere) {
    if (entry != 0) {
        entry->mUnk00 = 0;
    }
    float sphereRadius = sphere.mRadius;
    float capsuleRadius = capsule.mRadius;
    float radius = sphereRadius + capsuleRadius;
    Vector3 start = capsule.mStart;
    if ((sphere.mCenter - start).GetSquareLength() <= radius * radius) {
        if (entry != 0) {
            entry->mUnk00 = 1;
            if (start == sphere.mCenter) {
                start += start - capsule.mEnd;
            }
            entry->mUnk1C = (start - sphere.mCenter).GetNormalize();
            entry->mUnk04 = sphere.mCenter + entry->mUnk1C * sphereRadius;
            entry->mPosition = sphere.mCenter + entry->mUnk1C * radius;
        }
        return 1;
    }
    Vector3 move = capsule.mEnd - start;
    Vector3 toCenter = sphere.mCenter - start;
    if (move.fn_801A03E8(toCenter) < 0.0f) {
        return 0;
    }
    Vector3 back = (start - capsule.mEnd).GetNormalize();
    Vector3 fromEnd = sphere.mCenter - capsule.mEnd;
    float length = back.fn_801A03E8(fromEnd);
    Vector3 diff;
    if (length < 0.0f) {
        if (fromEnd.GetSquareLength() > radius * radius) {
            return 0;
        }
        diff = fromEnd - back * length;
        diff.GetSquareLength();
    } else {
        diff = fromEnd - back * length;
        if (diff.GetSquareLength() > radius * radius) {
            return 0;
        }
    }
    if (entry != 0) {
        entry->mUnk00 = 1;
        Vector3 foot = sphere.mCenter - diff;
        Vector3 hit = GetSphereSurface(foot, back, sphere.mCenter, radius);
        Vector3 normal = (hit - sphere.mCenter).GetNormalize();
        Vector3 contact = hit - normal * -capsuleRadius;
        entry->mUnk04 = contact;
        entry->mPosition = hit;
        entry->mUnk1C = normal;
    }
    return 1;
}

bool fn_80055810(ColliEntry* entry, const ColliCapsuleShape& a, const ColliCapsuleShape& b) {
    if (entry != 0) {
        entry->mUnk00 = 0;
    }
    float radius = a.mRadius + b.mRadius;
    ColliSegment lineNearest;
    if (fn_80050E18(a, b, 0, &lineNearest) > radius * radius) {
        return false;
    }
    if (entry != 0) {
        entry->mUnk00 = 1;
        Vector3 nearest;
        if (fn_80050A1C(a.mStart, b, &nearest) <= radius * radius) {
            entry->mUnk00 = 1;
            entry->mUnk1C = (a.mStart - nearest).GetNormalize();
            entry->mUnk04 = nearest + entry->mUnk1C * b.mRadius;
            entry->mPosition = nearest + entry->mUnk1C * radius;
            return true;
        }
        ColliRay rayA;
        ColliRay rayB;
        rayA.mDirection = (a.mStart - a.mEnd).GetNormalize();
        rayB.mDirection = (b.mStart - b.mEnd).GetNormalize();
        rayA.mOrigin = lineNearest.mStart;
        rayB.mOrigin = lineNearest.mEnd;
        ColliSegment hit;
        if (fn_80051684(hit, a, rayA, b, rayB, radius) != -1) {
            entry->mUnk00 = 1;
            entry->mPosition = hit.mStart;
            entry->mUnk1C = (hit.mStart - hit.mEnd).GetNormalize();
            entry->mUnk04 = hit.mEnd + entry->mUnk1C * b.mRadius;
            return true;
        }
        Sphere end;
        end.mRadius = b.mRadius;
        end.mCenter = b.mStart;
        if (fn_800551BC(entry, a, end)) {
            return true;
        }
        end.mCenter = b.mEnd;
        return fn_800551BC(entry, a, end);
    }
    return true;
}

int fn_80055C40(ColliEntry* entry, const Vector3& start, const Vector3& end, const Vector3& move,
                const Vector3& direction, const Vector3& vertex0, const Vector3& vertex1, const Vector3& vertex2,
                const Vector3& normal, const Vector3& center, float radius) {
    float dist = normal.fn_801A03E8(start - center);
    if (dist * dist <= radius * radius) {
        if (fn_80052760(entry, start, vertex0, vertex1, vertex2, normal, radius, dist)) {
            return 1;
        }
    }
    float startSide = normal.fn_801A03E8(start - center);
    float endSide = normal.fn_801A03E8(end - center);
    if (startSide * endSide > 0.0f) {
        if (startSide > radius && endSide > radius) {
            return 0;
        }
        if (startSide < -radius && endSide < -radius) {
            return 0;
        }
    }
    if (startSide != endSide) {
        Plane2 plane(normal, center);
        Vector3 hit = plane.GetIntersection(start, end);
        if (!hit.IsInfinite()) {
            Vector3 pos = hit + direction * (radius / normal.fn_801A03E8(direction));
            Vector3 fromStart = pos - start;
            Vector3 fromEnd = pos - end;
            if (fromStart.fn_801A03E8(fromEnd) > 0.0f) {
                return 0;
            }
            Vector3 foot = pos - normal * radius;
            Vector3 foot0 = foot - vertex0;
            Vector3 foot1 = foot - vertex1;
            Vector3 foot2 = foot - vertex2;
            Vector3 cross01;
            Vector3 cross12;
            Vector3 cross20;
            int side = -1;
            PSVECCrossProduct((const Vec*)&foot0, (const Vec*)&foot1, (Vec*)&cross01);
            PSVECCrossProduct((const Vec*)&foot1, (const Vec*)&foot2, (Vec*)&cross12);
            PSVECCrossProduct((const Vec*)&foot2, (const Vec*)&foot0, (Vec*)&cross20);
            if (normal.fn_801A03E8(cross01) < 0.0f) {
                side = 0;
            }
            if (normal.fn_801A03E8(cross12) < 0.0f) {
                side = 1;
            }
            if (normal.fn_801A03E8(cross20) < 0.0f) {
                side = 2;
            }
            if (side < 0) {
                if (entry != 0) {
                    entry->mUnk00 = 1;
                    entry->mUnk04 = pos - normal * radius;
                    entry->mPosition = pos;
                    entry->mUnk1C = normal;
                }
                return 1;
            }
        }
    }

    ColliSegment hits[3];
    ColliSegment edges[3];
    edges[0].mStart = vertex0;
    edges[0].mEnd = vertex1;
    edges[1].mStart = vertex1;
    edges[1].mEnd = vertex2;
    edges[2].mStart = vertex2;
    edges[2].mEnd = vertex0;
    Vector3 cornerNearest[3][2];
    ColliSegment capsuleSeg;
    capsuleSeg.mStart = start;
    capsuleSeg.mEnd = end;
    ColliSegment lineNearest;
    ColliRay rayA;
    ColliRay rayB;
    ColliSegment bestHit;
    float cornerDist[3][2];
    int edgeResult[3] = { -1, -1, -1 };
    Vector3 edgeVec0 = vertex1 - vertex0;
    Vector3 edgeVec1 = vertex2 - vertex1;
    Vector3 edgeVec2 = vertex0 - vertex2;
    Vector3 backDir = direction * -1.0f;
    Vector3 edgeDir;
    int hitAny = 0;
    for (int i = 0; i < 3; i++) {
        switch (i) {
        case 0:
            edgeDir = edgeVec0;
            break;
        case 1:
            edgeDir = edgeVec1;
            break;
        case 2:
            edgeDir = edgeVec2;
            break;
        }
        if (fn_80050E18(capsuleSeg, edges[i], 0, &lineNearest) <= radius) {
            hitAny = 1;
            rayA.mOrigin = lineNearest.mStart;
            rayB.mOrigin = lineNearest.mEnd;
            rayA.mDirection = backDir;
            rayB.mDirection = edgeDir.GetNormalize();
            edgeResult[i] = fn_80051684(hits[i], capsuleSeg, rayA, edges[i], rayB, radius);
        }
    }
    if (!hitAny) {
        return 0;
    }

    float bestDist = 1e16f;
    int bestIndex = -1;
    for (int i = 0; i < 3; i++) {
        if (edgeResult[i] == 0) {
            float d = (hits[i].mStart - start).GetSquareLength();
            if (bestDist > d) {
                bestDist = d;
                bestIndex = i;
                bestHit = hits[i];
            }
        }
    }
    if (bestIndex >= 0) {
        if (entry != 0) {
            entry->mPosition = bestHit.mStart;
            entry->mUnk04 = bestHit.mEnd;
            entry->mUnk00 = 2;
            entry->mUnk1C = (entry->mPosition - entry->mUnk04).GetNormalize();
        }
        return 1;
    }

    for (int i = 0; i < 3; i++) {
        cornerDist[i][0] = fn_80050A1C(edges[i].mStart, capsuleSeg, &cornerNearest[i][0]);
        cornerDist[i][1] = fn_80050A1C(edges[i].mEnd, capsuleSeg, &cornerNearest[i][1]);
    }
    float minDist = 1e16f;
    int minI = -1;
    int minJ = -1;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 2; j++) {
            if (minDist > cornerDist[i][j]) {
                minDist = cornerDist[i][j];
                minI = i;
                minJ = j;
            }
        }
    }
    if (minDist < radius) {
        Vector3 vertex;
        switch ((minI + minJ) % 3) {
        case 0:
            vertex = vertex0;
            break;
        case 1:
            vertex = vertex1;
            break;
        case 2:
            vertex = vertex2;
            break;
        }
        if (entry != 0) {
            entry->mUnk00 = 3;
            Vector3 hit = GetSphereSurface(cornerNearest[minI][minJ], backDir, vertex, radius);
            entry->mUnk1C = (hit - vertex).GetNormalize();
            entry->mUnk04 = vertex;
            entry->mPosition = hit;
        }
        return 1;
    }
    return 0;
}

bool fn_8005691C(ColliEntry* entry, const ColliCapsuleShape& capsule, const ColliTriangle& triangle) {
    if (entry != 0) {
        entry->mUnk00 = 0;
    }
    float capsuleRadius = capsule.mRadius;
    float triangleRadius = triangle.mRadius;
    const Vector3& end = capsule.mEnd;
    const Vector3& center = triangle.mCenter;
    Vector3 move = end - capsule.mStart;
    Vector3 direction = move.GetNormalize();
    Vector3 toCenter = center - capsule.mStart;
    Vector3 diff = toCenter - direction * direction.fn_801A03E8(toCenter);
    float square = diff.GetSquareLength();
    float radius = capsuleRadius + triangleRadius;
    if (square > radius * radius) {
        return false;
    }
    if (fn_80055C40(entry, capsule.mStart, end, move, direction, triangle.mVertex0, triangle.mVertex1,
                    triangle.mVertex2, triangle.mNormal, center, capsuleRadius)) {
        if (entry != 0) {
            entry->mUnk28 = triangle.mNormal;
        }
        return true;
    }
    return false;
}

// The triangle is moved by the matrix, which scales it too.
bool fn_80056AE8(ColliEntry* entry, const ColliCapsuleShape& capsule, const ColliTriangle& triangle,
                 const Matrix3x4& matrix, float scale) {
    if (entry != 0) {
        entry->mUnk00 = 0;
    }
    float capsuleRadius = capsule.mRadius;
    const Vector3& end = capsule.mEnd;
    Vector3 center = matrix * triangle.mCenter;
    float triangleRadius = triangle.mRadius * scale;
    Vector3 move = end - capsule.mStart;
    Vector3 direction = move.GetNormalize();
    Vector3 toCenter = center - capsule.mStart;
    Vector3 diff = toCenter - direction * direction.fn_801A03E8(toCenter);
    float square = diff.GetSquareLength();
    float radius = capsuleRadius + triangleRadius;
    if (square > radius * radius) {
        return false;
    }
    Matrix3x4 rotation = matrix;
    rotation.m[0][3] = 0.0f;
    rotation.m[1][3] = 0.0f;
    rotation.m[2][3] = 0.0f;
    Vector3 normal = rotation * triangle.mNormal;
    normal.fn_800F7FF0();
    Vector3 vertex0 = matrix * triangle.mVertex0;
    Vector3 vertex1 = matrix * triangle.mVertex1;
    Vector3 vertex2 = matrix * triangle.mVertex2;
    if (fn_80055C40(entry, capsule.mStart, end, move, direction, vertex0, vertex1, vertex2, normal, center,
                    capsuleRadius)) {
        if (entry != 0) {
            entry->mUnk28 = normal;
        }
        return true;
    }
    return false;
}

} // namespace atn
