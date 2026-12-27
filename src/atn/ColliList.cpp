#include "atn/ColliBase.h"

#include <algorithm>
#include <float.h>
#include <math.h>
#include <types.h>

#include "MemoryTag.h"
#include "atn/AABB.h"
#include "atn/ColliTree.h"
#include "atn/ColliUtil.h"
#include "atn/Frustum.h"
#include "atn/MatrixUtil.h"

// The list of all collision objects and the view volume. The file name is descriptive. It has its own constant pool
// (0x808808D0-0x80880940), which is shared by the first function (0x8004C9B4) and the last one (0x80050420).
namespace atn {

void ColliList::fn_8004C9B4() {
    if (lbl_8087EE98 == 0) {
        lbl_8087EE98 = new (MEMORY_TAG_3, "", "", 0) ColliList();
    }
}

bool ColliList::Add(ColliBase* colli) {
    if (mItems.full()) {
        return false;
    }
    mItems.push_back(colli);
    return true;
}

void ColliList::Remove(ColliBase* colli) {
    ColliBase** item = std::find(mItems.begin(), mItems.end(), colli);
    if (item != mItems.end()) {
        mItems.erase(item);
    }
    ColliBase** active = std::find(mActives.begin(), mActives.end(), colli);
    if (active != mActives.end()) {
        mActives.erase(active);
    }
}

int ColliList::fn_8004CCA0(ColliEntry* entry, int count, Sphere* query, unsigned int mask, const ColliBase* ignore,
                           int arg5) {
    ColliGridPos position;
    float width = mGrid.mW;
    float scale = 1.0f / width;
    Vector3 place = query->mCenter - mGrid.mOrigin;
    place *= scale;
    position.mX = (int)place.x;
    position.mY = (int)place.z;
    position.mSize = (int)(query->mRadius / width) + 1;
    return fn_8004CD5C(entry, count, query, mask, ignore, arg5, position);
}

int ColliList::fn_8004CD5C(ColliEntry* entry, int count, Sphere* query, unsigned int mask, const ColliBase* ignore,
                           int arg5, const ColliGridPos& position) {
    unsigned int attributes = mask & 0xFFFFFF;
    if ((mask & 0x04000000) != 0x04000000) {
        arg5 = -1;
    }
    int total = 0;
    for (unsigned int i = 0; i < mActives.size(); i++) {
        ColliBase* colli = mActives[i];
        if (colli == ignore) {
            continue;
        }
        if ((mask & 0x80000000) == 0x80000000 && (colli->GetFlags() & 2) == 2 &&
            (colli->GetFlags() & 0x40000000) != 0x40000000) {
            continue;
        }
        if ((mask & 0x80000000) == 0x80000000 && (colli->GetFlags() & 0x10) == 0x10) {
            continue;
        }
        if ((mask & 0x40000000) == 0x40000000 && (colli->GetFlags() & 2) != 2) {
            continue;
        }
        if ((mask & 0x20000000) == 0x20000000 && (colli->GetFlags() & 4) != 4) {
            continue;
        }
        if ((mask & 0x10000000) == 0x10000000 && (colli->GetFlags() & 0x10) != 0x10) {
            continue;
        }
        if ((mask & 0x08000000) == 0x08000000 && (colli->GetFlags() & 0x20) != 0x20) {
            continue;
        }
        if ((mask & 0x08000000) != 0x08000000 && (colli->GetFlags() & 0x20) == 0x20) {
            continue;
        }
        if ((attributes & colli->GetAttribute()) != 0) {
            continue;
        }
        if (!colli->fn_80056EB0(position)) {
            continue;
        }
        int num = colli->Collide1(entry, count - total, query, attributes, arg5);
        total += num;
        if (total >= count) {
            return total;
        }
        entry += num;
    }
    return total;
}

int ColliBase::Collide1(ColliEntry*, int, Sphere*, unsigned int, unsigned int) {
    return 0;
}

int ColliList::fn_8004CF3C(ColliEntry* entry, int count, ColliSegment* query, unsigned int mask,
                           const ColliBase* ignore, int arg5, const ColliGridPos& position) {
    unsigned int attributes = mask & 0xFFFFFF;
    if ((mask & 0x04000000) != 0x04000000) {
        arg5 = -1;
    }
    int total = 0;
    for (unsigned int i = 0; i < mActives.size(); i++) {
        ColliBase* colli = mActives[i];
        if (colli == ignore) {
            continue;
        }
        if ((mask & 0x80000000) == 0x80000000 && (colli->GetFlags() & 2) == 2 &&
            (colli->GetFlags() & 0x40000000) != 0x40000000) {
            continue;
        }
        if ((mask & 0x80000000) == 0x80000000 && (colli->GetFlags() & 0x10) == 0x10) {
            continue;
        }
        if ((mask & 0x40000000) == 0x40000000 && (colli->GetFlags() & 2) != 2) {
            continue;
        }
        if ((mask & 0x20000000) == 0x20000000 && (colli->GetFlags() & 4) != 4) {
            continue;
        }
        if ((mask & 0x10000000) == 0x10000000 && (colli->GetFlags() & 0x10) != 0x10) {
            continue;
        }
        if ((mask & 0x08000000) == 0x08000000 && (colli->GetFlags() & 0x20) != 0x20) {
            continue;
        }
        if ((mask & 0x08000000) != 0x08000000 && (colli->GetFlags() & 0x20) == 0x20) {
            continue;
        }
        if ((attributes & colli->GetAttribute()) != 0) {
            continue;
        }
        if (!colli->fn_80056EB0(position)) {
            continue;
        }
        int num = colli->Collide2(entry, count - total, query, attributes, arg5);
        total += num;
        if (total >= count) {
            return total;
        }
        entry += num;
    }
    return total;
}

// Like 0x8004CCA0, but for a line. Inlined in 0x8004ED34, the name is descriptive.
inline int ColliList::FindHits(ColliEntry* entry, int count, ColliSegment* query, unsigned int mask,
                               const ColliBase* ignore, int arg5) {
    ColliGridPos position;
    Vector3 start = query->mStart - mGrid.mOrigin;
    Vector3 end = query->mEnd - mGrid.mOrigin;
    Vector3 place = (end + start) * 0.5f;
    float length = 0.5f * (query->mStart - query->mEnd).fn_8000D3A4();
    float width = mGrid.mW;
    float scale = 1.0f / width;
    place *= scale;
    position.mX = (int)place.x;
    position.mY = (int)place.z;
    position.mSize = (int)(length / width) + 1;
    return fn_8004CF3C(entry, count, query, mask, ignore, arg5, position);
}

int ColliBase::Collide2(ColliEntry*, int, ColliSegment*, unsigned int, unsigned int) {
    return 0;
}

int ColliBase::Collide3(ColliEntry*, int, ColliCapsuleShape*, unsigned int, unsigned int) {
    return 0;
}

void ColliList::fn_8004D124() {
    mGrid.mIsEnabled = 0;
    for (unsigned int i = 0; i < mItems.size(); i++) {
        ColliBase* colli = mItems[i];
        if ((colli->GetFlags() & 1) == 1 && (colli->GetFlags() & 4) == 4) {
            static_cast<ColliTree*>(colli)->fn_80058EE4(&mGrid);
        }
    }
    mActives.clear();
    for (unsigned int i = 0; i < mItems.size(); i++) {
        ColliBase* colli = mItems[i];
        if ((colli->GetFlags() & 1) == 1) {
            mActives.push_back(colli);
            if (mGrid.mIsEnabled) {
                colli->GetGridPos(&mGrid);
            } else {
                colli->ClearGridPos();
            }
        }
    }
}

void ColliBase::GetGridPos(const ColliVec*) {}

void ColliList::fn_8004D258(int arg0, int arg1, int arg2, int arg3, int flag) {
    for (unsigned int i = 0; i < mItems.size(); i++) {
        ColliBase* colli = mItems[i];
        if ((colli->GetFlags() & 1) != 1) {
            continue;
        }
        if (flag && (colli->GetFlags() & 0x20) != 0x20) {
            continue;
        }
        if (!flag && (colli->GetFlags() & 0x20) == 0x20) {
            continue;
        }
        colli->Update(arg0, arg1, arg2, arg3);
    }
}

void ColliBase::Update(int, int, int, int) {}

int ColliList::fn_8004D314(Vector3* hit, const Vector3& start, const Vector3& move, float radius, unsigned int mask,
                           const ColliBase* ignore, int flag) {
    ColliEntry entry;
    if (fn_8004D388(&entry, start, move, radius, mask, ignore, flag) != 0) {
        if (hit != 0) {
            *hit = entry.mPosition;
        }
        return 1;
    }
    return 0;
}

// The two are inlined in 0x8004D388 and 0x8004ED34, the names are descriptive.
static inline float GetSquareDistance(const Vector3& a, const Vector3& b) {
    return (a - b).GetSquareLength();
}

static inline float GetDistance(const Vector3& a, const Vector3& b) {
    return (a - b).fn_8000D3A4();
}

// Flags of a result that come from the attributes of the surface. Some of them also keep the point of the hit.
// Inlined in 0x8004D388 and 0x8004ED34, the name is descriptive.
static inline unsigned int GetSurfaceFlags(const ColliEntry& entry, int isUnk9034, const Vector3& direction,
                                           Vector3* point) {
    unsigned int flags = 0;
    if (entry.mTransform != 0) {
        if ((entry.mTransform->mField04 & 0x100) == 0x100) {
            flags |= 4;
            if (isUnk9034) {
                flags |= 1;
            }
            if (entry.mUnk28.fn_801A03E8(direction) < -0.8660254f) {
                flags |= 8;
            }
        }
        if ((entry.mTransform->mField04 & 0x200) == 0x200) {
            flags |= 0x10;
        }
        if ((entry.mTransform->mField04 & 0x1000) == 0x1000) {
            flags |= 0x40;
            *point = entry.mUnk04;
        }
        if ((entry.mTransform->mField04 & 0x2000) == 0x2000) {
            flags |= 0x80;
            *point = entry.mUnk04;
        }
        if ((entry.mTransform->mField04 & 0x4000) == 0x4000) {
            flags |= 0x200;
            *point = entry.mUnk04;
        }
        if ((entry.mTransform->mField04 & 0x8000) == 0x8000) {
            flags |= 0x400;
        }
        if ((entry.mTransform->mField04 & 0x40000) == 0x40000) {
            flags |= 0x800;
        }
    }
    return flags;
}

int ColliList::fn_8004D388(ColliEntry* result, const Vector3& start, const Vector3& move, float radius,
                           unsigned int mask, const ColliBase* ignore, int flag) {
    if (radius <= 0.0f) {
        return 0;
    }
    int maxHits;
    int steps;
    Sphere sphere;
    Vector3 velocity = move;
    int isHit = 0;
    ColliEntry* entries = mEntries;
    unsigned int state = 0;
    ColliTransform* transform = 0;
    sphere.mCenter = start;
    sphere.mRadius = radius;
    Vector3 up(0.0f, 1.0f, 0.0f);
    float moveLength = velocity.GetSquareLength();
    Vector3 direction = moveLength > 0.0001f ? velocity.GetNormalize() : up;
    ColliBase* owner = 0;
    ColliEntry hits[8];
    Vector3 point(0.0f, 0.0f, 0.0f);

    if (moveLength > 0.25f * (radius * radius)) {
        ColliEntry entry;
        Vector3 end = velocity + start;
        if (fn_8004ED34(&entry, start, end, mask | 0x800000, ignore, flag)) {
            velocity = entry.mUnk04 - start;
            float length = velocity.fn_8000D3A4();
            if (length > 0.01f) {
                velocity -= velocity.GetNormalize() * MIN(0.5f * radius, 0.95f * length);
            }
            if (entry.mUnk28.fn_801A03E8(up) > 0.70710677f) {
                if (entry.mTransform != 0) {
                    transform = entry.mTransform;
                }
                if (entry.mOwner != 0 && (entry.mOwner->GetFlags() & 2) != 2) {
                    state |= 1;
                }
            } else if (entry.mUnk28.fn_801A03E8(up) < -0.70710677f) {
                if (entry.mOwner != 0 && (entry.mOwner->GetFlags() & 2) != 2) {
                    state |= 0x100;
                }
            } else if (entry.mOwner != 0 && (entry.mOwner->GetFlags() & 2) != 2) {
                state |= 0x20;
            }
            if (entry.mOwner != 0 && (entry.mOwner->GetFlags() & 2) == 2) {
                state |= 2;
                owner = entry.mOwner;
            }
            state |= GetSurfaceFlags(entry, mUnk9034, direction, &point);
        }
    }

    maxHits = 4;
    if ((mask & 0x20) == 0x20) {
        maxHits = 8;
    }
    if ((mask & 0x01000000) == 0x01000000) {
        steps = MIN(8, MAX(1, (int)(velocity.fn_8000D3A4() / (0.2f * radius))));
    } else {
        steps = 1;
    }
    float rate = 1.0f / steps;
    Vector3 stepMove = velocity * rate;
    for (int step = 0; step < steps; step++) {
        velocity = stepMove;
        int num = 0;
        while (num < maxHits) {
            Vector3 last = sphere.mCenter;
            sphere.mCenter += velocity;
            int count = fn_8004CCA0(entries, ARRAY_SIZE(mEntries), &sphere, mask, ignore, flag);
            if (count == 0) {
                break;
            }

            // The nearest hit, surfaces before edges and corners.
            float nearest = 1e16f;
            int index = -1;
            unsigned int nearestType = 4;
            for (int i = 0; i < count; i++) {
                if ((entries[i].mTransform->mField04 & 0x400) == 0x400) {
                    state |= 4;
                    continue;
                }
                if (nearestType >= entries[i].mUnk00) {
                    float distance = GetSquareDistance(last, entries[i].mUnk04);
                    for (int j = 0; j < num; j++) {
                        if (hits[j].mUnk40 == entries[i].mUnk40) {
                            distance += 4.0f * (radius * radius);
                        }
                    }
                    if (nearestType > entries[i].mUnk00 || nearest > distance) {
                        nearest = distance;
                        nearestType = entries[i].mUnk00;
                        index = i;
                    }
                }
            }
            if (index < 0) {
                break;
            }

            // The nearest other wall.
            float cosine = 0.0f;
            float secondNearest = 1e16f;
            int isOldWall = 0;
            int second = -1;
            for (int i = 0; i < count; i++) {
                if ((entries[i].mTransform->mField04 & 0x400) == 0x400 || i == index || entries[i].mUnk00 != 1) {
                    continue;
                }
                float distance = GetSquareDistance(last, entries[i].mUnk04);
                if (secondNearest > distance && entries[i].mUnk28.fn_801A03E8(up) < 0.25881904f) {
                    float dot = entries[index].mUnk28.fn_801A03E8(entries[i].mUnk28);
                    if (dot > -0.9659258f && dot < 0.9659258f) {
                        secondNearest = distance;
                        second = i;
                        cosine = dot;
                    }
                }
            }

            float upDot = entries[index].mUnk28.fn_801A03E8(up);
            hits[num] = entries[index];
            int found = -1;
            for (int i = 0; i < num; i++) {
                if (hits[i].mUnk40 == hits[num].mUnk40) {
                    found = i;
                    break;
                }
            }
            if (found >= 0) {
                if (entries[index].mUnk00 == 1) {
                    if (upDot < 0.25881904f && num >= 2) {
                        int other = -1;
                        for (int i = 0; i < num; i++) {
                            if (hits[i].mUnk00 == 1 && hits[i].mUnk40 != entries[index].mUnk40 &&
                                hits[i].mUnk28.fn_801A03E8(up) < 0.25881904f) {
                                float dot = entries[index].mUnk28.fn_801A03E8(hits[i].mUnk28);
                                if (dot > -0.9659258f && dot < 0.9659258f) {
                                    cosine = dot;
                                    other = i;
                                    break;
                                }
                            }
                        }
                        if (other >= 0) {
                            isOldWall = 1;
                            second = index == 0;
                            entries[second] = hits[other];
                        }
                    }
                } else if ((mask & 0x20) != 0x20) {
                    break;
                }
            }
            num++;
            isHit = 1;

            // Between two walls the sphere stops where it touches both.
            int isSliding = 1;
            if (second >= 0 && entries[index].mUnk00 == 1 && upDot < 0.25881904f) {
                float halfCosine = (float)cos(0.5f * (float)acos(cosine));
                Vector3 middle = entries[index].mUnk28 + entries[second].mUnk28;
                if (middle.GetSquareLength() > 1e-05f) {
                    middle.fn_800F7FF0();
                    Vector3 flat(direction.x, 0.0f, direction.z);
                    if (isOldWall || (flat.GetSquareLength() > 1e-05f &&
                                      flat.GetNormalize().fn_801A03E8(-middle) >= halfCosine)) {
                        ColliRay wall;
                        wall.mOrigin = entries[index].mUnk04;
                        wall.mOrigin.y = 0.0f;
                        wall.mDirection = entries[index].mUnk28.fn_8013C394(up);
                        ColliRay otherWall;
                        otherWall.mOrigin = entries[second].mUnk04;
                        otherWall.mOrigin.y = 0.0f;
                        otherWall.mDirection = entries[second].mUnk28.fn_8013C394(up);
                        Vector3 position = entries[index].mPosition;
                        position.y = 0.0f;
                        if (fn_80050900(position, otherWall, 0) < sphere.mRadius * sphere.mRadius) {
                            ColliSegment line;
                            fn_80050C38(wall, otherWall, &line);
                            Vector3 corner = (line.mStart + line.mEnd) * 0.5f;
                            Vector3 toWall = wall.mOrigin - corner;
                            Vector3 toOtherWall = otherWall.mOrigin - corner;
                            Vector3 toMiddle = toWall + toOtherWall;
                            if (toMiddle.GetSquareLength() > 1e-05f && toMiddle.fn_801A03E8(middle) > 0.0f) {
                                Vector3 center = middle * ((0.01f + sphere.mRadius) / halfCosine) + corner;
                                center.y = sphere.mCenter.y;
                                if ((sphere.mCenter - center).GetSquareLength() < sphere.mRadius * sphere.mRadius) {
                                    isSliding = 0;
                                    sphere.mCenter = center;
                                    velocity.Set(0.0f, 0.0f, 0.0f);
                                }
                            }
                        }
                    }
                }
            }
            if (isSliding) {
                if (upDot > 0.5f && entries[index].mOwner != 0 && (entries[index].mOwner->GetFlags() & 2) != 2 &&
                    entries[index].mUnk00 == 1) {
                    // On the ground it only moves up.
                    float distance = (float)sqrt(nearest);
                    float height = distance / upDot;
                    float offset = radius * height / distance - height;
                    offset += 1e-07f;
                    sphere.mCenter.y += offset;
                    if (sphere.mCenter.y < 0.001f + entries[index].mPosition.y) {
                        sphere.mCenter.y = 0.001f + entries[index].mPosition.y;
                    }
                    velocity.Set(0.0f, 0.0f, 0.0f);
                } else {
                    velocity = sphere.mCenter - entries[index].mPosition;
                    Vector3 offset = entries[index].mUnk1C * 0.001f;
                    sphere.mCenter = entries[index].mPosition + offset;
                    Vector3 blocked = entries[index].mUnk1C * velocity.fn_801A03E8(entries[index].mUnk1C);
                    velocity -= blocked;
                }
            }

            if (upDot > 0.70710677f) {
                if (entries[index].mTransform != 0) {
                    transform = entries[index].mTransform;
                }
                if (entries[index].mOwner != 0 && (entries[index].mOwner->GetFlags() & 2) != 2) {
                    state |= 1;
                }
            } else if (upDot < -0.70710677f) {
                if (entries[index].mOwner != 0 && (entries[index].mOwner->GetFlags() & 2) != 2) {
                    state |= 0x100;
                }
            } else if (entries[index].mOwner != 0 && (entries[index].mOwner->GetFlags() & 2) != 2) {
                state |= 0x20;
            }
            if (entries[index].mOwner != 0 && (entries[index].mOwner->GetFlags() & 2) == 2) {
                state |= 2;
                owner = entries[index].mOwner;
            }
            state |= GetSurfaceFlags(entries[index], mUnk9034, direction, &point);
        }
    }

    // Did it go through something on the whole way.
    int isMoved = 0;
    Vector3 way = sphere.mCenter - start;
    if (way.GetSquareLength() > 0.25f * (radius * radius)) {
        way.fn_800F7FF0();
        ColliEntry entry;
        Vector3 end = sphere.mCenter + way * radius;
        if (fn_8004ED34(&entry, start, end, mask | 0x80000000, ignore, flag)) {
            sphere.mCenter = entry.mUnk04 + entry.mUnk1C * radius;
            if (entry.mUnk28.fn_801A03E8(up) > 0.70710677f) {
                if (entry.mTransform != 0) {
                    transform = entry.mTransform;
                }
                if (entry.mOwner != 0 && (entry.mOwner->GetFlags() & 2) != 2) {
                    state |= 1;
                }
            } else if (entry.mUnk28.fn_801A03E8(up) < -0.70710677f) {
                if (entry.mOwner != 0 && (entry.mOwner->GetFlags() & 2) != 2) {
                    state |= 0x100;
                }
            } else if (entry.mOwner != 0 && (entry.mOwner->GetFlags() & 2) != 2) {
                state |= 0x20;
            }
            if (entry.mOwner != 0 && (entry.mOwner->GetFlags() & 2) == 2) {
                state |= 2;
                owner = entry.mOwner;
            }
            state |= GetSurfaceFlags(entry, mUnk9034, direction, &point);
        }
        isMoved = 1;
    }

    if (result != 0) {
        result->mPosition = sphere.mCenter;
        result->mUnk04 = sphere.mCenter;
        result->mTransform = transform;
        result->mUnk3C = state;
        result->mOwner = owner;
        result->mUnk44 = point;
        float limit = 10000.0f + (radius * radius + move.GetSquareLength());
        if (!((result->mPosition.x - start.x) * (result->mPosition.x - start.x) < limit &&
              (result->mPosition.y - start.y) * (result->mPosition.y - start.y) < limit &&
              (result->mPosition.z - start.z) * (result->mPosition.z - start.z) < limit)) {
            result->mPosition = start;
            result->mUnk04 = start;
            result->mTransform = 0;
            result->mUnk3C = 0;
            result->mOwner = 0;
            return 0;
        }
    }

    if (result != 0 && isHit && (isMoved || (state & 2) == 2)) {
        if ((mask & 0x02000000) == 0x02000000 && (mask & 0x01000000) != 0x01000000) {
            velocity = sphere.mCenter - start;
            if (velocity.GetSquareLength() > 0.04f * (radius * radius)) {
                fn_8004D388(result, start, velocity, radius, mask | 0x81000000, ignore, flag);
                result->mTransform = transform;
                result->mUnk3C = state;
                result->mOwner = owner;
                result->mUnk44 = point;
            }
        }
    }
    return isHit;
}

int ColliList::fn_8004ECC0(Vector3* hit, const Vector3& start, const Vector3& end, unsigned int mask,
                           const ColliBase* ignore, int flag) {
    ColliEntry entry;
    if (fn_8004ED34(&entry, start, end, mask, ignore, flag) != 0) {
        if (hit != 0) {
            *hit = entry.mPosition;
        }
        return 1;
    }
    return 0;
}

int ColliList::fn_8004ED34(ColliEntry* result, const Vector3& start, const Vector3& end, unsigned int mask,
                           const ColliBase* ignore, int flag) {
    ColliEntry* entries = mEntries;
    ColliSegment segment;
    segment.mStart = start;
    segment.mEnd = end;
    Vector3 direction = end - start;
    float squareLength = direction.GetSquareLength();
    if (squareLength < 1e-07f) {
        return 0;
    }
    direction.fn_800F7FF0();
    // Long lines are tested in parts.
    while (true) {
        float length = (segment.mEnd - segment.mStart).fn_8000D3A4();
        if (fabsf(length) < FLT_EPSILON) {
            return 0;
        }
        bool isLong = length > 200.0f;
        if (isLong) {
            segment.mEnd = segment.mStart + direction * 200.0f;
        }
        int count = FindHits(entries, ARRAY_SIZE(mEntries), &segment, mask, ignore, flag);
        if (count != 0) {
            float nearest = 1e16f;
            int index = -1;
            for (int i = 0; i < count; i++) {
                if (mUnk9030 != 0 && entries[i].mPosition.y > mUnk902C) {
                    continue;
                }
                float distance = GetDistance(segment.mStart, entries[i].mUnk04);
                if (nearest > distance) {
                    nearest = distance;
                    index = i;
                }
            }
            if (index != -1) {
                if (result != 0) {
                    *result = entries[index];
                    float dot = entries[index].mUnk28.fn_801A03E8(Vector3(0.0f, 1.0f, 0.0f));
                    if (dot > 0.70710677f) {
                        if (entries[index].mOwner != 0 && (entries[index].mOwner->GetFlags() & 2) != 2) {
                            result->mUnk3C |= 1;
                        }
                    } else if (dot < -0.70710677f) {
                        if (entries[index].mOwner != 0 && (entries[index].mOwner->GetFlags() & 2) != 2) {
                            result->mUnk3C |= 0x100;
                        }
                    } else if (entries[index].mOwner != 0 && (entries[index].mOwner->GetFlags() & 2) != 2) {
                        result->mUnk3C |= 0x20;
                    }
                    if (entries[index].mOwner != 0 && (entries[index].mOwner->GetFlags() & 2) == 2) {
                        result->mUnk3C |= 2;
                        result->mOwner = entries[index].mOwner;
                    }
                    result->mUnk3C |= GetSurfaceFlags(entries[index], mUnk9034, direction, &result->mUnk44);
                    if (!((result->mUnk04.x - start.x) * (result->mUnk04.x - start.x) < 10000.0f + squareLength &&
                          (result->mUnk04.y - start.y) * (result->mUnk04.y - start.y) < 10000.0f + squareLength &&
                          (result->mUnk04.z - start.z) * (result->mUnk04.z - start.z) < 10000.0f + squareLength)) {
                        return 0;
                    }
                }
                return 1;
            }
        }
        if (!isLong) {
            break;
        }
        segment.mStart = segment.mEnd;
        segment.mEnd = end;
    }
    return 0;
}

void AABB::fn_8004F45C(const Vector3* points, int num) {
    mMin = points[0];
    mMax = points[0];
    for (int i = 1; i < num; i++) {
        if (points[i].x < mMin.x) {
            mMin.x = points[i].x;
        } else if (points[i].x > mMax.x) {
            mMax.x = points[i].x;
        }
        if (points[i].y < mMin.y) {
            mMin.y = points[i].y;
        } else if (points[i].y > mMax.y) {
            mMax.y = points[i].y;
        }
        if (points[i].z < mMin.z) {
            mMin.z = points[i].z;
        } else if (points[i].z > mMax.z) {
            mMax.z = points[i].z;
        }
    }
}

void Frustum::fn_8004F50C(const Matrix3x4& matrix, float angle, float aspect, float near, float far) {
    float slope = (float)tan(0.5f * angle);
    float top = slope * near;
    float right = top * aspect;
    fn_8004F5B8(matrix, 0, top, -top, -right, right, near, far, far / near);
}

void Frustum::fn_8004F5B8(const Matrix3x4& matrix, int isOrtho, float top, float bottom, float left, float right,
                          float near, float far, float farScale) {
    Matrix3x4 inverse = matrix;
    PSMTXInverse(inverse.m, inverse.m);
    mMtx = matrix;
    Vector3 origin(0.0f, 0.0f, 0.0f);
    Vector3 corners[8];
    corners[0].Set(left, top, -near);
    corners[1].Set(right, top, -near);
    corners[2].Set(right, bottom, -near);
    corners[3].Set(left, bottom, -near);
    corners[4].Set(farScale * left, farScale * top, -far);
    corners[5].Set(farScale * right, farScale * top, -far);
    corners[6].Set(farScale * right, farScale * bottom, -far);
    corners[7].Set(farScale * left, farScale * bottom, -far);
    mNear = -near;
    mFar = -far;
    mOrtho = isOrtho;
    if (isOrtho) {
        mViewPlanes[0].mNormal = Vector3(1.0f, 0.0f, 0.0f);
        mViewPlanes[0].mDistance = -left;
        mViewPlanes[1].mNormal = Vector3(-1.0f, 0.0f, 0.0f);
        mViewPlanes[1].mDistance = right;
        mViewPlanes[2].mNormal = Vector3(0.0f, -1.0f, 0.0f);
        mViewPlanes[2].mDistance = top;
        mViewPlanes[3].mNormal = Vector3(0.0f, 1.0f, 0.0f);
        mViewPlanes[3].mDistance = -bottom;
    } else {
        mViewPlanes[0].Set(origin, corners[0], corners[3]);
        mViewPlanes[1].Set(origin, corners[2], corners[1]);
        mViewPlanes[2].Set(origin, corners[1], corners[0]);
        mViewPlanes[3].Set(origin, corners[3], corners[2]);
    }
    for (int i = 0; i < 8; i++) {
        corners[i].fn_80011410(inverse);
    }
    origin.fn_80011410(inverse);
    mBounds.fn_8004F45C(corners, 8);
    mWorldPlanes[0].Set(origin, corners[0], corners[3]);
    mWorldPlanes[1].Set(origin, corners[2], corners[1]);
    mWorldPlanes[2].Set(corners[0], corners[2], corners[1]);
    mWorldPlanes[3].Set(corners[4], corners[6], corners[7]);
    mWorldPlanes[4].Set(origin, corners[1], corners[0]);
    mWorldPlanes[5].Set(origin, corners[3], corners[2]);
}

int Frustum::fn_8004FF58(const Sphere& sphere) const {
    Vector3 center = sphere.mCenter;
    center.fn_80011410(mMtx);
    if (center.z - sphere.mRadius > mNear) {
        return 0;
    }
    if (center.z + sphere.mRadius < mFar) {
        return 0;
    }
    if (mOrtho) {
        if (sphere.mRadius + (center.x + mViewPlanes[0].mDistance) < 0.0f) {
            return 0;
        }
        if (sphere.mRadius + (-center.x + mViewPlanes[1].mDistance) < 0.0f) {
            return 0;
        }
        if (sphere.mRadius + (center.y + mViewPlanes[2].mDistance) < 0.0f) {
            return 0;
        }
        if (sphere.mRadius + (-center.y + mViewPlanes[3].mDistance) < 0.0f) {
            return 0;
        }
    } else {
        if (center.x * mViewPlanes[0].mNormal.x + center.z * mViewPlanes[0].mNormal.z > sphere.mRadius) {
            return 0;
        }
        if (center.x * mViewPlanes[1].mNormal.x + center.z * mViewPlanes[1].mNormal.z > sphere.mRadius) {
            return 0;
        }
        if (center.y * mViewPlanes[2].mNormal.y + center.z * mViewPlanes[2].mNormal.z > sphere.mRadius) {
            return 0;
        }
        if (center.y * mViewPlanes[3].mNormal.y + center.z * mViewPlanes[3].mNormal.z > sphere.mRadius) {
            return 0;
        }
    }
    return 1;
}

int Frustum::fn_800500FC(const AABB& box) const {
    int result = 2;
    if (!mBounds.IsCrossing(box)) {
        return 0;
    }
    for (int i = 0; i < 6; i++) {
        int inside = 0;
        int outside = 0;
        for (int j = 0; j < 8 && (inside == 0 || outside == 0); j++) {
            Vector3 corner((j & 1) ? box.mMin.x : box.mMax.x, (j & 2) ? box.mMin.y : box.mMax.y,
                           (j & 4) ? box.mMin.z : box.mMax.z);
            bool isOutside = mWorldPlanes[i].mNormal.fn_801A03E8(corner) + mWorldPlanes[i].mDistance > 0.0f;
            if (isOutside) {
                outside++;
            }
            if (!isOutside) {
                inside++;
            }
        }
        if (inside == 0) {
            return 0;
        }
        if (outside != 0) {
            result = 1;
        }
    }
    return result;
}

int Frustum::fn_800502A8(const AABB& box) const {
    if (!mBounds.IsCrossing(box)) {
        return 0;
    }
    for (int i = 0; i < 6; i++) {
        // The corner that is farthest inside.
        Vector3 corner;
        corner.x = mWorldPlanes[i].mNormal.x >= 0.0f ? box.mMin.x : box.mMax.x;
        corner.y = mWorldPlanes[i].mNormal.y >= 0.0f ? box.mMin.y : box.mMax.y;
        corner.z = mWorldPlanes[i].mNormal.z >= 0.0f ? box.mMin.z : box.mMax.z;
        if (mWorldPlanes[i].mNormal.fn_801A03E8(corner) + mWorldPlanes[i].mDistance > 0.0f) {
            return 0;
        }
    }
    return 1;
}

// Can the line touch the box. Inlined in 0x80050420, the name is descriptive.
static inline bool IsNear(const AABB& box, const ColliSegment& line) {
    if (box.mMin.x > line.mStart.x && box.mMin.x > line.mEnd.x) {
        return false;
    }
    if (box.mMin.y > line.mStart.y && box.mMin.y > line.mEnd.y) {
        return false;
    }
    if (box.mMin.z > line.mStart.z && box.mMin.z > line.mEnd.z) {
        return false;
    }
    if (box.mMax.x < line.mStart.x && box.mMax.x < line.mEnd.x) {
        return false;
    }
    if (box.mMax.y < line.mStart.y && box.mMax.y < line.mEnd.y) {
        return false;
    }
    if (box.mMax.z < line.mStart.z && box.mMax.z < line.mEnd.z) {
        return false;
    }
    return true;
}

// The part of the line behind the plane, false if there is none. Inlined in 0x80050420, the name is descriptive.
static inline int CutLine(const Plane2& plane, const ColliSegment& line, ColliSegment* result) {
    const Vector3* points[2] = {&line.mStart, &line.mEnd};
    float sides[2];
    for (int i = 0; i < 2; i++) {
        sides[i] = points[i]->fn_801A03E8(plane.mNormal) + plane.mDistance;
    }
    bool isStartOutside = sides[0] > 0.0f;
    bool isEndOutside = sides[1] > 0.0f;
    if (isStartOutside && isEndOutside) {
        result->mStart = *points[0];
        result->mEnd = *points[1];
        return 0;
    }
    if (isStartOutside) {
        float rate = sides[0] / (sides[0] - sides[1]);
        Vector3 point = *points[0] + (*points[1] - *points[0]) * rate;
        result->mStart = point;
        result->mEnd = *points[1];
        return 1;
    }
    if (isEndOutside) {
        result->mStart = *points[0];
        float rate = sides[0] / (sides[0] - sides[1]);
        Vector3 point = *points[0] + (*points[1] - *points[0]) * rate;
        result->mEnd = point;
        return 1;
    }
    result->mStart = *points[0];
    result->mEnd = *points[1];
    return 1;
}

bool Frustum::fn_80050420(const ColliSegment& line, ColliSegment* result) const {
    *result = line;
    if (!IsNear(mBounds, line)) {
        return false;
    }
    bool isInside = false;
    for (int i = 0; i < 6; i++) {
        ColliSegment part;
        if (CutLine(mWorldPlanes[i], line, &part)) {
            isInside = true;
            if ((result->mStart - line.mStart).GetSquareLength() < (part.mStart - line.mStart).GetSquareLength()) {
                result->mStart = part.mStart;
            }
            if ((result->mEnd - line.mEnd).GetSquareLength() < (part.mEnd - line.mEnd).GetSquareLength()) {
                result->mEnd = part.mEnd;
            }
        }
    }
    return isInside;
}

}  // namespace atn

atn::ColliList* lbl_8087EE98;
