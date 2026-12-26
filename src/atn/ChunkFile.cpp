// The name of the original file is not known. The callback of ChunkFile and fn_8047202C are in one file: the weak function
// of the callback (0x80472340) follows fn_8047202C, and its constant (0x8078FBE0) stands before the one of fn_80471FD0.
#include "atn/ChunkFile.h"

#include "atn/ModelChunk.h"
#include "atn/MotionChunk.h"
#include "atn/NodeChunk.h"
#include "atn/OccluderChunk.h"
#include "atn/SceneChunk.h"
#include "atn/TextureChunk.h"

#include <revolution/OS.h>

namespace atn {

// Sections of which only the pointers are known. The names are descriptive.
struct PrimitiveChunk {
    ChunkHeader mHeader;  // +0x00
    int mUnk10[2];        // +0x10
    char* mUnk18;         // +0x18
};

struct TextureMapChunk {
    ChunkHeader mHeader;  // +0x00
    int mUnk10;           // +0x10
    char* mUnk14;         // +0x14
};

inline void ChunkFile::FixVertices(VertexChunk* vertices) {
    FixPointer(vertices->mName);
    FixPointer(vertices->mLayout);
    FixPointer(vertices->mPositions);
}

inline void ChunkFile::FixVertexLayout(VertexLayout* layout) {
    FixPointer(layout->mPosition);
}

inline void ChunkFile::FixSubMesh(SubMeshChunk* mesh) {
    FixPointer(mesh->mDisplayList);
}

inline void ChunkFile::FixPrimitive(PrimitiveChunk* primitive) {
    FixPointer(primitive->mUnk18);
}

inline void ChunkFile::FixNode(NodeChunk* node) {
    FixPointer(node->mName);
    FixPointer(node->mMeshes);
    FixPointer(node->mUserData);
}

inline void ChunkFile::FixTextureMap(TextureMapChunk* map) {
    FixPointer(map->mUnk14);
}

inline void ChunkFile::FixDisplayList(DisplayList* list) {
    FixPointer(list->mData);
}

inline void ChunkFile::FixMotion(MotionChunk* motion) {
    FixPointer(motion->mNodes);
    for (int i = 0; i < motion->mNodeCount; i++) {
        FixPointer(motion->mNodes[i]);
    }
}

inline void ChunkFile::FixCamera(CameraChunk* camera) {
    FixPointer(camera->mName);
    MotionCurve* curves = camera->mCurves;
    for (int i = 0; i < 15; i++) {
        FixPointer(curves[i].mValues);
    }
}

inline void ChunkFile::FixAmbientLight(AmbientLightChunk* light) {
    FixPointer(light->mName);
    MotionCurve* curves = light->mCurves;
    for (int i = 0; i < 4; i++) {
        FixPointer(curves[i].mValues);
    }
}

inline void ChunkFile::FixLight(LightChunk* light) {
    FixPointer(light->mName);
    MotionCurve* curves = light->mCurves;
    for (int i = 0; i < 17; i++) {
        FixPointer(curves[i].mValues);
    }
}

inline void ChunkFile::FixTexture(TextureChunk* texture) {
    FixPointer(texture->mUnk20);
    FixPointer(texture->mImage);
}

inline void ChunkFile::FixOccluder(OccluderChunk* occluder) {
    FixPointer(occluder->mParts);
    for (int i = 0; i < occluder->mPartCount; i++) {
        FixPointer(occluder->mParts[i]);
    }
}

inline void ChunkFile::FixOccluderPart(OccluderChunk::Part* part) {
    FixPointer(part->mName);
    FixPointer(part->mIndices);
}

ChunkFile::ChunkFile() : mBuffer(0) {}

void ChunkFile::fn_804714B0(char* buffer, unsigned int size, Callback callback, void* arg) {
    mBuffer = buffer;
    ChunkHeader* file = (ChunkHeader*)buffer;
    if (file->mType != 'fixd') {
        char* end = buffer + size;
        char* chunk = buffer + sizeof(ChunkHeader);
        while (chunk < end) {
            if ((unsigned int)chunk % 16 != 0) {
                chunk += (16 - (unsigned int)chunk) % 16;
            }
            char* next = fn_804716B8((const ChunkHeader*)chunk, chunk);
            if (callback) {
                callback(arg, (const ChunkHeader*)chunk, chunk);
            }
            chunk = next;
        }
        file->mType = 'fixd';
    }
}

char* ChunkFile::fn_804716B8(const ChunkHeader* header, char* data) {
    switch (header->mType) {
    case 'modl':
        fn_80470CC0(header, (ModelChunk*)data);
        break;
    case 'strm':
        FixVertices((VertexChunk*)data);
        break;
    case 'sdsc':
        FixVertexLayout((VertexLayout*)data);
        break;
    case 'mtrx':
        fn_80470FA4(header, (MatrixPalette*)data);
        break;
    case 'mesh':
        fn_80471078(header, (MeshChunk*)data);
        break;
    case 'subm':
        FixSubMesh((SubMeshChunk*)data);
        break;
    case 'prim':
        FixPrimitive((PrimitiveChunk*)data);
        break;
    case 'node':
        FixNode((NodeChunk*)data);
        break;
    case 'data':
        fn_804711B0(header, (UserDataChunk*)data);
        break;
    case 'matr':
        fn_8047123C(header, (MaterialChunk*)data);
        break;
    case 'tmap':
        FixTextureMap((TextureMapChunk*)data);
        break;
    case 'dlst':
        FixDisplayList((DisplayList*)data);
        break;
    case 'anim':
        FixMotion((MotionChunk*)data);
        break;
    case 'anmn':
        fn_804707D4(header, (MotionNode*)data);
        break;
    case 'camr':
        FixCamera((CameraChunk*)data);
        break;
    case 'lita':
        FixAmbientLight((AmbientLightChunk*)data);
        break;
    case 'lite':
        FixLight((LightChunk*)data);
        break;
    case 'scen':
        fn_804708AC(header, (SceneChunk*)data);
        break;
    case 'text':
        FixTexture((TextureChunk*)data);
        break;
    case 'loct':
    case 'locs':
        fn_80470A54(header, (LocatorFile*)data);
        break;
    case 'omdl':
        FixOccluder((OccluderChunk*)data);
        break;
    case 'occl':
        FixOccluderPart((OccluderChunk::Part*)data);
        break;
    case 'occt':
        fn_80470C20(header, (OccluderTree*)data);
        break;
    }
    return data + header->mSize;
}

// Keys of a MotionCurve, with values in the fixed point format of the curve. The names are descriptive.
struct LinearKey {
    short mFrame;  // +0x00
    short mValue;  // +0x02
};

struct HermiteKey {
    short mFrame;    // +0x00
    short mValue;    // +0x02
    short mTangent;  // +0x04
};

// Coefficients of the Hermite polynomials.
static float sUnk8078FBF0[8] = {
    2.0f, 1.0f, -3.0f, -2.0f, -2.0f, 1.0f, 3.0f, -1.0f,
};

// Reads a fixed point value. The game reads these with psq_l and the scale in GQR6, which C++ cannot do.
static inline float ReadValue(const short* value, int fraction) {
    return (float)*value / (float)(1 << fraction);
}

static inline float ReadFrame(const short* frame) {
    return __OSs16tof32((short*)frame);
}

// Hermite interpolation between two keys. basis is sUnk8078FBF0; start and end point to a value and its tangent.
// Not written yet: the 0x5C bytes at 0x80471FD0 are paired singles that read the keys with the scale in GQR6. For
// t = frame / length they compute (2t^3 - 3t^2 + 1) * start[0] + (3t^2 - 2t^3) * end[0] +
// ((t^3 - 2t^2 + t) * start[1] + (t^3 - t^2) * end[1]) * length.
float fn_80471FD0(const short* start, const short* end, const float* basis, float frame, float length);

float fn_8047202C(const MotionCurve* curve, short* lastKey, float frame) {
    if (curve->mType == 0) {
        return curve->mValues[0];
    }
    if (curve->mType == 3) {
        OSSetGQR6(OS_GQR_TYPE_S16, curve->mUnk06);
        const LinearKey* keys = (const LinearKey*)curve->mValues;
        int count = curve->mCount;
        if (frame <= ReadFrame(&keys[0].mFrame)) {
            return ReadValue(&keys[0].mValue, curve->mUnk06);
        }
        const LinearKey* last = &keys[count - 1];
        if (frame >= ReadFrame(&last->mFrame)) {
            return ReadValue(&last->mValue, curve->mUnk06);
        }
        if (*lastKey > count - 2 || *lastKey < 0) {
            *lastKey = 0;
        }
        if (frame < ReadFrame(&keys[*lastKey].mFrame)) {
            *lastKey = 0;
        }
        while (frame >= ReadFrame(&keys[*lastKey + 1].mFrame) && *lastKey < count - 1) {
            (*lastKey)++;
        }
        short next = *lastKey + 1;
        const LinearKey* a = &keys[*lastKey];
        const LinearKey* b = &keys[next];
        float start = ReadFrame(&a->mFrame);
        float end = ReadFrame(&b->mFrame);
        float startValue = ReadValue(&a->mValue, curve->mUnk06);
        float endValue = ReadValue(&b->mValue, curve->mUnk06);
        float length = end - start;
        float rate = (frame - start) / length;
        return endValue * rate + (1.0f - rate) * startValue;
    }
    if (curve->mType == 4) {
        OSSetGQR6(OS_GQR_TYPE_S16, curve->mUnk06);
        const short* values = (const short*)curve->mValues;
        if (frame < 0.0f) {
            return ReadValue(values, curve->mUnk06);
        }
        int key = (int)frame;
        if (key >= curve->mCount - 1) {
            return ReadValue(values + curve->mCount - 1, curve->mUnk06);
        }
        float rate = frame - (float)key;
        const short* start = values + key;
        float startValue = ReadValue(start, curve->mUnk06);
        float endValue = ReadValue(start + 1, curve->mUnk06);
        return endValue * rate + (1.0f - rate) * startValue;
    }
    OSSetGQR6(OS_GQR_TYPE_S16, curve->mUnk06);
    const HermiteKey* keys = (const HermiteKey*)curve->mValues;
    int count = curve->mCount;
    if (frame <= ReadFrame(&keys[0].mFrame)) {
        return ReadValue(&keys[0].mValue, curve->mUnk06);
    }
    const HermiteKey* last = &keys[count - 1];
    if (frame >= ReadFrame(&last->mFrame)) {
        return ReadValue(&last->mValue, curve->mUnk06);
    }
    if (*lastKey > count - 2 || *lastKey < 0) {
        *lastKey = 0;
    }
    if (frame < ReadFrame(&keys[*lastKey].mFrame)) {
        *lastKey = 0;
    }
    while (frame >= ReadFrame(&keys[*lastKey + 1].mFrame) && *lastKey < count - 1) {
        (*lastKey)++;
    }
    short next = *lastKey + 1;
    const HermiteKey* a = &keys[*lastKey];
    const HermiteKey* b = &keys[next];
    float start = ReadFrame(&a->mFrame);
    float end = ReadFrame(&b->mFrame);
    return fn_80471FD0(&a->mValue, &b->mValue, sUnk8078FBF0, frame - start, end - start);
}

}  // namespace atn
