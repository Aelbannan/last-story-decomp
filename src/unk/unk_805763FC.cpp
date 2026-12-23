// Reads the binary file of an Event::Sequence: chunks of an identifier, a size and the data. The file name is not known.
#include "Event/Sequence.h"
#include "MemoryTag.h"
#include "atn/Crc.h"
#include "atn/File.h"
#include "atn/Vector2.h"
#include "db/MapTable.h"

#include <string.h>

// Fixed offsets that ActionMessagePrint can choose from.
extern const atn::Vector2 lbl_807C8AB0[3];

extern "C" {
Event::Cut* fn_80540A0C(Event::Sequence* sequence);              // adds a cut
Event::Label* fn_8053B034(Event::Cut* cut, int id);              // adds a label
Event::Section* fn_8053B82C(Event::Cut* cut, int type);          // adds a section
Event::Channel* fn_8053C78C(Event::Section* section);            // adds a channel
Event::Action* fn_8053A514(Event::Channel* channel, int index);  // adds an action
void fn_805393FC(Event::Action* action, const Event::Action::ForcePoint* point);
void fn_80548760(Event::Path* path);  // makes the curve from the points
void fn_80542050(Event::Sequence* sequence, int id, const Event::Sequence::BezierCurve* curve);
Event::Sequence::BezierCurve* fn_80543064(Event::Sequence* sequence, int id);
void fn_80541F1C(Event::Sequence* sequence);
unsigned int fn_80575F10(Event::Sequence* sequence);  // size of the file
const char* fn_80575F70(Event::Sequence* sequence);   // data of the file
void fn_80575FD0(Event::Sequence* sequence);          // frees the file
int fn_800696B4();
}

// The objects that the chunks being read belong to, sizeof 0x5C (0x8057D8C4). The name is not known.
struct SequenceReader {
    SequenceReader()
        : mUnk00(0), mSequence(0), mCut(0), mLabel(0), mSection(0), mChannel(0), mAction(0), mParam(0), mMotion(0),
          mAnimation(0), mEffect(0), mModel(0), mDummy(0), mSound(0), mCamera(0), mPose(0), mMovie(0), mPath(0),
          mActor(0), mCurve(0) {}
    ~SequenceReader() {
        for (int i = 0; i < (int)mNodes.size(); i++) {
            delete mNodes[i];
        }
    }

    int mUnk00;                              // +0x00
    std::vector<Event::Node*> mNodes;        // +0x04: always empty; only the virtual destructor of the elements is known
    Event::Sequence* mSequence;              // +0x10
    Event::Cut* mCut;                        // +0x14
    Event::Label* mLabel;                    // +0x18
    Event::Section* mSection;                // +0x1C
    Event::Channel* mChannel;                // +0x20
    Event::Action* mAction;                  // +0x24
    Event::Action::Param* mParam;            // +0x28
    Event::MotionData* mMotion;              // +0x2C
    Event::AnimationData* mAnimation;        // +0x30
    Event::EffectData* mEffect;              // +0x34
    Event::ModelData* mModel;                // +0x38
    Event::DummyData* mDummy;                // +0x3C
    Event::StringData* mSound;               // +0x40
    Event::CameraData* mCamera;              // +0x44
    Event::PoseData* mPose;                  // +0x48
    Event::MovieData* mMovie;                // +0x4C
    Event::Path* mPath;                      // +0x50
    Event::Actor* mActor;                    // +0x54
    Event::Sequence::BezierCurve* mCurve;    // +0x58
};

// Reads the data of a chunk and returns how many bytes it used.
typedef int (*ChunkFunction)(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);

struct ChunkEntry {
    unsigned int mId;
    ChunkFunction mFunction;
};

struct ChunkHeader {
    unsigned int mId;
    int mSize;
};

static int fn_805763FC(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_805767D8(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_8057683C(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_80576B08(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_80576BD0(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_80576C6C(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_80576F74(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_80577578(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_805776B4(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_80577CC4(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_80577E00(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_80578410(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_8057854C(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_80578CE0(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_80578E1C(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_80578F58(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_80579684(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_805797C0(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_80579DBC(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_80579EF8(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_8057A508(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_8057A644(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_8057AC40(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_8057AD7C(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_8057B03C(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_8057B0D8(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_8057B4A4(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_8057BAC0(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_8057BC0C(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_8057C238(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_8057C384(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_8057C478(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_8057CCF0(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_8057CDA8(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_8057CE08(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_8057CED0(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_8057CF3C(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_8057D004(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_8057D078(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_8057D140(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_8057D1B8(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_8057D280(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_8057D354(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_8057D41C(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_8057D518(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);
static int fn_8057D59C(unsigned int id, unsigned int size, const char* data, SequenceReader* reader);

static const ChunkEntry lbl_80760DE8[] = {
    {'CAT ', fn_805767D8},
    {'SEQ2', fn_8057683C},
    {'SENA', fn_80576B08},
    {'SEMS', fn_80576BD0},
    {'ARGR', fn_805763FC},
    {'ARNU', fn_80576C6C},
    {'MOGR', fn_805763FC},
    {'MOID', fn_80576F74},
    {'MONA', fn_80577578},
    {'ANGR', fn_805763FC},
    {'ANID', fn_805776B4},
    {'ANNA', fn_80577CC4},
    {'EFGR', fn_805763FC},
    {'EFID', fn_80577E00},
    {'EFNA', fn_80578410},
    {'MDGR', fn_805763FC},
    {'MDID', fn_8057854C},
    {'MDNA', fn_80578CE0},
    {'MDMA', fn_80578E1C},
    {'DUGR', fn_805763FC},
    {'DUID', fn_80578F58},
    {'DUNA', fn_80579684},
    {'CAGR', fn_805763FC},
    {'CAID', fn_805797C0},
    {'CANA', fn_80579DBC},
    {'POGR', fn_805763FC},
    {'POID', fn_80579EF8},
    {'PONA', fn_8057A508},
    {'MVGR', fn_805763FC},
    {'MVID', fn_8057A644},
    {'MVNA', fn_8057AC40},
    {'PAGR', fn_805763FC},
    {'PATH', fn_8057AD7C},
    {'PANA', fn_8057B03C},
    {'POIN', fn_8057B0D8},
    {'ACGR', fn_805763FC},
    {'ACID', fn_8057B4A4},
    {'ACNA', fn_8057BAC0},
    {'STGR', fn_805763FC},
    {'STID', fn_8057BC0C},
    {'STNA', fn_8057C238},
    {'CUT ', fn_8057CCF0},
    {'CUFA', fn_8057CDA8},
    {'CUNA', fn_8057CE08},
    {'LABE', fn_8057CED0},
    {'LANA', fn_8057CF3C},
    {'SECT', fn_8057D004},
    {'SCNA', fn_8057D078},
    {'CHAN', fn_8057D140},
    {'CHNA', fn_8057D1B8},
    {'ACTI', fn_8057D280},
    {'ACT2', fn_8057D280},
    {'ATNA', fn_8057D354},
    {'PARA', fn_8057D41C},
    {'PAST', fn_8057D518},
    {'FORC', fn_8057D59C},
    {'CVGR', fn_805763FC},
    {'CURV', fn_8057C384},
    {'CVPT', fn_8057C478},
};

static SequenceReader* s_Reader;

// The groups have no data of their own.
static int fn_805763FC(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    return 0;
}

// Changes the actions of old files to the form that the game expects.
static void fn_80576404(Event::Action* action) {
    if (action->mType == 0xC) {
        float x = action->fn_80539334(fn_800DC880("pos_x", 0))->mFloat;
        float y = action->fn_80539334(fn_800DC880("offset", 0))->mFloat;
        if (0.0f != x || 0.0f != y) {
            float nearest = 999999.0f;
            int layout = 0;
            for (int i = 0; i < 3; i++) {
                float dx = x - lbl_807C8AB0[i].x;
                float dy = y - lbl_807C8AB0[i].y;
                float distance = dx * dx + dy * dy;
                if (distance < nearest) {
                    nearest = distance;
                    layout = i;
                }
            }
            Event::Action::Param* param = action->fn_80539334(fn_800DC880("layout", 0));
            param->mType = 0x1F;
            param->mInt = layout;
            param = action->fn_80539334(fn_800DC880("pos_x", 0));
            param->mType = 1;
            param->mFloat = 0.0f;
            param = action->fn_80539334(fn_800DC880("offset", 0));
            param->mType = 1;
            param->mFloat = 0.0f;
        }
    } else if (action->mType == 0x21) {
        if (action->mFadeIn != 0) {
            if (action->fn_80539334(fn_800DC880("transition", 0))->mInt == 0) {
                int fadeIn = action->mFadeIn;
                Event::Action::Param* param = action->fn_80539334(fn_800DC880("transition", 0));
                param->mType = 0;
                param->mInt = fadeIn;
            }
            action->mFadeIn = 0;
        }
    } else if (action->mType == 0x1A) {
        if (action->GetParamInt(0) == 3 && action->mFadeIn > 0) {
            action->mEndFrame = action->mStartFrame + action->mFadeIn;
            action->mFadeIn = 0;
        }
    }
}

static void fn_8057666C(Event::Sequence* sequence) {
    for (int i = 0; i < sequence->GetCutNum(); i++) {
        Event::Cut* cut = sequence->GetCut(i);
        for (int j = 0; j < cut->GetSectionCount(); j++) {
            Event::Section* section = cut->GetSection(j);
            for (int k = 0; k < section->GetChannelNum(); k++) {
                Event::Channel* channel = section->GetChannel(k);
                for (int l = 0; l < channel->GetActionCount(); l++) {
                    fn_80576404(channel->GetAction(l));
                }
            }
        }
    }
}

// CAT: the kind of the file. The text for another kind is not used.
static int fn_805767D8(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    unsigned int category;
    memcpy(&category, data, sizeof(category));
    if (category != 'EVEN') {
        char text[5];
        memcpy(text, data, 4);
        text[4] = 0;
    }
    return sizeof(category);
}

// SEQU, SEQ2: the sequence. The older form has fewer kinds, so its flags start four bits lower.
static int fn_8057683C(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    struct SequenceChunk {
        unsigned int mFlags;     // +0x00
        unsigned short mUnk04;   // +0x04
        unsigned char mUnk06;    // +0x06
        unsigned char mUnk07;    // +0x07
        short mUnk08;            // +0x08
        float mUnk0C[3];         // +0x0C
        float mUnk18[3];         // +0x18
        float mUnk24;            // +0x24
    };

    Event::Sequence* sequence = s_Reader->mSequence;
    s_Reader->mCut = 0;
    s_Reader->mLabel = 0;
    s_Reader->mSection = 0;
    s_Reader->mChannel = 0;
    s_Reader->mAction = 0;
    s_Reader->mParam = 0;
    if (id == 'SEQU') {
        SequenceChunk chunk;
        memcpy(&chunk, data, sizeof(chunk));
        sequence->mUnk50 = chunk.mFlags & 0xF;
        sequence->mUnk54 = chunk.mFlags >> 4 & 0xF;
        sequence->SetUnk98Bit28((chunk.mFlags & 0x20) != 0);
        sequence->SetUnk98Bit24((chunk.mFlags & 0x40) != 0);
        sequence->SetUnk98Bit27((chunk.mFlags & 0x80) != 0);
        sequence->SetUnk98Bit23((chunk.mFlags & 0x100) != 0);
        sequence->SetUnk98Bit22((chunk.mFlags & 0x200) != 0);
        sequence->mUnk58 = Event::Sequence::MapNo(chunk.mUnk04, chunk.mUnk06, chunk.mUnk07);
        sequence->mUnk94 = chunk.mUnk08;
        sequence->mUnk9C = atn::Vector3(chunk.mUnk0C[0], chunk.mUnk0C[1], chunk.mUnk0C[2]);
        sequence->mUnkA8 = atn::Vector3(chunk.mUnk18[0], chunk.mUnk18[1], chunk.mUnk18[2]);
        sequence->mUnkB4 = chunk.mUnk24;
        return sizeof(chunk);
    } else {
        SequenceChunk chunk;
        memcpy(&chunk, data, sizeof(chunk));
        sequence->mUnk50 = chunk.mFlags & 0xF;
        sequence->mUnk54 = chunk.mFlags >> 4 & 0xF;
        sequence->SetUnk98Bit28((chunk.mFlags & 0x100) != 0);
        sequence->SetUnk98Bit24((chunk.mFlags & 0x200) != 0);
        sequence->SetUnk98Bit27((chunk.mFlags & 0x400) != 0);
        sequence->SetUnk98Bit23((chunk.mFlags & 0x800) != 0);
        sequence->SetUnk98Bit22((chunk.mFlags & 0x1000) != 0);
        sequence->mUnk58 = Event::Sequence::MapNo(chunk.mUnk04, chunk.mUnk06, chunk.mUnk07);
        sequence->mUnk94 = chunk.mUnk08;
        sequence->mUnk9C = atn::Vector3(chunk.mUnk0C[0], chunk.mUnk0C[1], chunk.mUnk0C[2]);
        sequence->mUnkA8 = atn::Vector3(chunk.mUnk18[0], chunk.mUnk18[1], chunk.mUnk18[2]);
        sequence->mUnkB4 = chunk.mUnk24;
        return sizeof(chunk);
    }
}

// SENA: name of the sequence.
static int fn_80576B08(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    s_Reader->mSequence->SetName(data);
    return size;
}

// SEMS: another name of the sequence, for mUnk68.
static int fn_80576BD0(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    s_Reader->mSequence->SetUnk68(data);
    return size;
}

// ARNU: one of the numbers in mUnk5C.
static int fn_80576C6C(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    Event::Sequence* sequence = s_Reader->mSequence;
    struct NumberChunk {
        int mNumber;  // +0x00
    };

    NumberChunk chunk;
    memcpy(&chunk, data, sizeof(chunk));
    int number = chunk.mNumber;
    sequence->mUnk5C.push_back(number);
    return sizeof(chunk);
}

// MOID: number of a motion.
static int fn_80576F74(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    Event::Sequence* sequence = s_Reader->mSequence;
    int number;
    memcpy(&number, data, sizeof(number));
    number += 0xEF;
    s_Reader->mMotion = sequence->mMotions.Add(number, "");
    return sizeof(number);
}

// MONA: name of the motion.
static int fn_80577578(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    s_Reader->mMotion->SetName(data);
    return size;
}

// ANID: number of a 2D animation.
static int fn_805776B4(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    Event::Sequence* sequence = s_Reader->mSequence;
    int number;
    memcpy(&number, data, sizeof(number));
    s_Reader->mAnimation = sequence->mAnimations.Add(number, "");
    return sizeof(number);
}

// ANNA: name of the 2D animation.
static int fn_80577CC4(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    s_Reader->mAnimation->SetName(data);
    return size;
}

// EFID: number of an effect.
static int fn_80577E00(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    Event::Sequence* sequence = s_Reader->mSequence;
    int number;
    memcpy(&number, data, sizeof(number));
    s_Reader->mEffect = sequence->mEffects.Add(number, "");
    return sizeof(number);
}

// EFNA: name of the effect.
static int fn_80578410(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    s_Reader->mEffect->SetName(data);
    return size;
}

// MDID: number of a model.
static int fn_8057854C(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    Event::Sequence* sequence = s_Reader->mSequence;
    int number;
    memcpy(&number, data, sizeof(number));
    s_Reader->mModel = sequence->mModels.Add(number, "");
    return sizeof(number);
}

// MDNA: name of the model.
static int fn_80578CE0(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    s_Reader->mModel->SetName(data);
    return size;
}

// MDMA: second name of the model.
static int fn_80578E1C(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    s_Reader->mModel->SetUnk18(data);
    return size;
}

// DUID: number of a dummy.
static int fn_80578F58(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    Event::Sequence* sequence = s_Reader->mSequence;
    int number;
    memcpy(&number, data, sizeof(number));
    s_Reader->mDummy = sequence->mDummies.Add(number, "");
    return sizeof(number);
}

// DUNA: name of the dummy.
static int fn_80579684(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    s_Reader->mDummy->SetName(data);
    return size;
}

// CAID: number of a camera.
static int fn_805797C0(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    Event::Sequence* sequence = s_Reader->mSequence;
    int number;
    memcpy(&number, data, sizeof(number));
    s_Reader->mCamera = sequence->mCameras.Add(number, "");
    return sizeof(number);
}

// CANA: name of the camera.
static int fn_80579DBC(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    s_Reader->mCamera->SetName(data);
    return size;
}

// POID: number of a pose.
static int fn_80579EF8(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    Event::Sequence* sequence = s_Reader->mSequence;
    int number;
    memcpy(&number, data, sizeof(number));
    s_Reader->mPose = sequence->mPoses.Add(number, "");
    return sizeof(number);
}

// PONA: name of the pose.
static int fn_8057A508(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    s_Reader->mPose->SetName(data);
    return size;
}

// MVID: number of a movie.
static int fn_8057A644(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    Event::Sequence* sequence = s_Reader->mSequence;
    int number;
    memcpy(&number, data, sizeof(number));
    s_Reader->mMovie = sequence->mMovies.Add(number, "");
    return sizeof(number);
}

// MVNA: name of the movie.
static int fn_8057AC40(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    s_Reader->mMovie->SetName(data);
    return size;
}

// PATH: a path.
static int fn_8057AD7C(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    struct PathChunk {
        int mId;        // +0x00
        short mUnk04;   // +0x04
    };

    PathChunk chunk;
    memcpy(&chunk, data, sizeof(chunk));
    Event::Path* path = s_Reader->mSequence->mPaths.Add(chunk.mId, "");
    path->mUnk18 = chunk.mUnk04;
    s_Reader->mPath = path;
    return sizeof(chunk);
}

// PANA: name of the path.
static int fn_8057B03C(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    s_Reader->mPath->SetUnk1C(data);
    return size;
}

// POIN: a point of the path.
static int fn_8057B0D8(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    struct PointChunk {
        float mPosition[3];  // +0x00
        float mUnk0C;        // +0x0C
    };

    PointChunk chunk;
    memcpy(&chunk, data, sizeof(chunk));
    Event::Path* path = s_Reader->mPath;
    Event::Point point;
    point.mPosition.x = chunk.mPosition[0];
    point.mPosition.y = chunk.mPosition[1];
    point.mPosition.z = chunk.mPosition[2];
    point.mUnk0C = chunk.mUnk0C;
    path->mPoints.push_back(point);
    fn_80548760(path);
    return sizeof(chunk);
}

// ACID: number of an actor.
static int fn_8057B4A4(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    Event::Sequence* sequence = s_Reader->mSequence;
    int number;
    memcpy(&number, data, sizeof(number));
    if (sequence->mActors.Find(number) == 0) {
        s_Reader->mActor = sequence->mActors.Add(number, "");
    } else {
        s_Reader->mActor = 0;
    }
    return sizeof(number);
}

// ACNA: name of the actor.
static int fn_8057BAC0(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    if (s_Reader->mActor != 0) {
        s_Reader->mActor->SetName(data);
    }
    return size;
}

// STID: number of a sound.
static int fn_8057BC0C(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    Event::Sequence* sequence = s_Reader->mSequence;
    int number;
    memcpy(&number, data, sizeof(number));
    if (sequence->mSounds.Find(number) == 0) {
        s_Reader->mSound = sequence->mSounds.Add(number, "");
    } else {
        s_Reader->mSound = 0;
    }
    return sizeof(number);
}

// STNA: name of the sound.
static int fn_8057C238(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    if (s_Reader->mSound != 0) {
        s_Reader->mSound->SetName(data);
    }
    return size;
}

// CURV: number of a curve.
static int fn_8057C384(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    int number;
    memcpy(&number, data, sizeof(number));
    Event::Sequence* sequence = s_Reader->mSequence;
    Event::Sequence::BezierCurve curve;
    fn_80542050(sequence, number, &curve);
    s_Reader->mCurve = fn_80543064(sequence, number);
    return sizeof(number);
}

// CVPT: a point of the curve.
static int fn_8057C478(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    struct CurvePointChunk {
        float mX;  // +0x00
        float mY;  // +0x04
    };

    CurvePointChunk chunk;
    memcpy(&chunk, data, sizeof(chunk));
    Event::Sequence::BezierCurve* curve = s_Reader->mCurve;
    curve->mPoints.push_back(atn::Vector3(chunk.mX, chunk.mY, 0.0f));
    std::vector<atn::Vector3> points;
    for (int i = 0; i < (int)curve->mPoints.size(); i++) {
        points.push_back(curve->mPoints[i]);
    }
    curve->SetPoints(points.begin(), points.size());
    return sizeof(chunk);
}

// CUT: a cut.
static int fn_8057CCF0(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    struct CutChunk {
        int mId;               // +0x00
        unsigned int mFlags;   // +0x04
        int mUnk08;            // +0x08
        int mUnk0C;            // +0x0C
        int mUnk10;            // +0x10
    };

    Event::Cut* cut = fn_80540A0C(s_Reader->mSequence);
    s_Reader->mCut = cut;
    s_Reader->mLabel = 0;
    s_Reader->mSection = 0;
    s_Reader->mChannel = 0;
    s_Reader->mAction = 0;
    s_Reader->mParam = 0;
    CutChunk chunk;
    memcpy(&chunk, data, sizeof(chunk));
    cut->mUnk0C = chunk.mId;
    cut->mUnk10 = chunk.mFlags & 0xF;
    cut->mUnk14 = chunk.mFlags & 0x10;
    cut->mUnk28 = chunk.mUnk08;
    cut->mUnk2C = chunk.mUnk10;
    return sizeof(chunk);
}

// CUFA: fades of the cut.
static int fn_8057CDA8(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    struct CutFadeChunk {
        short mUnk00;  // +0x00
        short mUnk02;  // +0x02
        short mUnk04;  // +0x04
        short mUnk06;  // +0x06
    };

    Event::Cut* cut = s_Reader->mCut;
    CutFadeChunk chunk;
    memcpy(&chunk, data, sizeof(chunk));
    cut->mUnk18 = chunk.mUnk00;
    cut->mUnk1C = chunk.mUnk02;
    cut->mUnk20 = chunk.mUnk04;
    cut->mUnk24 = chunk.mUnk06;
    return sizeof(chunk);
}

// CUNA: name of the cut.
static int fn_8057CE08(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    s_Reader->mCut->SetName(data);
    return size;
}

// LABE: a label.
static int fn_8057CED0(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    struct LabelChunk {
        int mId;     // +0x00
        int mUnk04;  // +0x04
    };

    LabelChunk chunk;
    memcpy(&chunk, data, sizeof(chunk));
    Event::Label* label = fn_8053B034(s_Reader->mCut, chunk.mId);
    s_Reader->mLabel = label;
    s_Reader->mChannel = 0;
    s_Reader->mAction = 0;
    s_Reader->mParam = 0;
    label->mUnk10 = chunk.mUnk04;
    return sizeof(chunk);
}

// LANA: name of the label.
static int fn_8057CF3C(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    s_Reader->mLabel->SetName(data);
    return size;
}

// SECT: a section.
static int fn_8057D004(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    struct SectionChunk {
        int mUnk00;   // +0x00
        short mType;  // +0x04
    };

    SectionChunk chunk;
    memcpy(&chunk, data, sizeof(chunk));
    Event::Section* section = fn_8053B82C(s_Reader->mCut, chunk.mType);
    s_Reader->mSection = section;
    s_Reader->mChannel = 0;
    s_Reader->mAction = 0;
    s_Reader->mParam = 0;
    section->mUnk10 = chunk.mUnk00;
    section->mUnk0C = chunk.mType;
    return sizeof(chunk);
}

// SCNA: name of the section.
static int fn_8057D078(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    s_Reader->mSection->SetName(data);
    return size;
}

// CHAN: a channel.
static int fn_8057D140(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    struct ChannelChunk {
        short mType;   // +0x00
        short mUnk02;  // +0x02
    };

    Event::Channel* channel = fn_8053C78C(s_Reader->mSection);
    s_Reader->mChannel = channel;
    s_Reader->mAction = 0;
    s_Reader->mParam = 0;
    ChannelChunk chunk;
    memcpy(&chunk, data, sizeof(chunk));
    channel->mUnk0C = chunk.mType;
    return sizeof(chunk);
}

// CHNA: name of the channel.
static int fn_8057D1B8(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    s_Reader->mChannel->SetName(data);
    return size;
}

// ACTI, ACT2: an action.
static int fn_8057D280(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    struct ActionChunk {
        short mStartFrame;  // +0x00
        short mFadeIn;      // +0x02
        short mFadeOut;     // +0x04
        short mEndFrame;    // +0x06
    };
    struct Action2Chunk {
        short mStartFrame;  // +0x00
        short mFadeIn;      // +0x02
        short mFadeOut;     // +0x04
        short mEndFrame;    // +0x06
        int mUnk08;         // +0x08
    };

    Event::Action* action = fn_8053A514(s_Reader->mChannel, -1);
    s_Reader->mAction = action;
    s_Reader->mParam = 0;
    if (id == 'ACT2') {
        Action2Chunk chunk;
        memcpy(&chunk, data, sizeof(chunk));
        action->mStartFrame = chunk.mStartFrame;
        action->mFadeIn = chunk.mFadeIn;
        action->mFadeOut = chunk.mFadeOut;
        action->mEndFrame = chunk.mEndFrame;
        return sizeof(chunk);
    } else {
        ActionChunk chunk;
        memcpy(&chunk, data, sizeof(chunk));
        action->mStartFrame = chunk.mStartFrame;
        action->mFadeIn = chunk.mFadeIn;
        action->mFadeOut = chunk.mFadeOut;
        action->mEndFrame = chunk.mEndFrame;
        return sizeof(chunk);
    }
}

// ATNA: name of the action.
static int fn_8057D354(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    s_Reader->mAction->SetName(data);
    return size;
}

// PARA: a parameter of the action.
static int fn_8057D41C(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    struct ParamChunk {
        unsigned int mId;  // +0x00
        int mValue;        // +0x04
    };

    Event::Action* action = s_Reader->mAction;
    ParamChunk chunk;
    memcpy(&chunk, data, sizeof(chunk));
    Event::Action::Param* param = action->fn_80539334(chunk.mId);
    if (param != 0) {
        param->mInt = chunk.mValue;
        // The type of the value depends on another parameter.
        ActionType* type = fn_800081C0(action->mChannel->mUnk0C);
        if (type->mSelector >= 0) {
            int variant = action->GetParamInt(type->mSelector);
            int index = action->fn_805391E8(chunk.mId);
            param->mType = type->mVariants[variant][index].mUnk08[0];
        }
    }
    s_Reader->mParam = param;
    return sizeof(chunk);
}

// PAST: a parameter that names a motion.
static int fn_8057D518(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    Event::Action* action = s_Reader->mAction;
    unsigned int paramId;
    memcpy(&paramId, data, sizeof(paramId));
    int motion = db::GetMotionIdFromMotionName(data + sizeof(paramId));
    Event::Action::Param* param = action->fn_80539334(paramId);
    if (param != 0) {
        param->mInt = motion;
    }
    s_Reader->mParam = param;
    return size;
}

// FORC: a key of the curve of the action.
static int fn_8057D59C(unsigned int id, unsigned int size, const char* data, SequenceReader* reader) {
    struct ForceChunk {
        float mRate;   // +0x00
        float mForce;  // +0x04
    };

    Event::Action* action = s_Reader->mAction;
    ForceChunk chunk;
    memcpy(&chunk, data, sizeof(chunk));
    Event::Action::ForcePoint point;
    point.mRate = chunk.mRate;
    point.mForce = chunk.mForce;
    fn_805393FC(action, &point);
    return sizeof(chunk);
}

// Calls the function of a chunk; -1 if there is none.
static int ReadChunk(const ChunkHeader& header, const char* data, SequenceReader* reader) {
    int used = -1;
    for (int i = 0; i < (int)(sizeof(lbl_80760DE8) / sizeof(lbl_80760DE8[0])); i++) {
        const ChunkEntry& entry = lbl_80760DE8[i];
        if (entry.mFunction != 0 && entry.mId == header.mId) {
            used = lbl_80760DE8[i].mFunction(header.mId, header.mSize, data, reader);
            break;
        }
    }
    return used;
}

static void ReadChunks(const char* data, int size, SequenceReader* reader) {
    const char* p = data;
    while (p - data < size) {
        ChunkHeader header = {0, 0};
        memcpy(&header, p, sizeof(header));
        fn_800696B4();
        p += sizeof(header);
        int used = ReadChunk(header, p, reader);
        if (used == -1) {
            used = header.mSize;
        }
        p += used;
    }
}

namespace Event {

void Sequence::fn_8057D5F8(const char* name, unsigned long direct) {
    mUnk98Bit31 = direct;
    if (mUnk98Bit31 == 1) {
        mFileBuffer = atn::FileReadBuffer(name, mFileSize, false);
        if (fn_8057D8C4()) {
            mUnk194 = 4;
        } else {
            mUnk194 = 0;
        }
        fn_80575FD0(this);
        fn_80541F1C(this);
    } else {
        mFile.VFunc01(name);
        mUnk194 = 3;
    }
}

bool Sequence::fn_8057D8C4() {
    if (fn_80575F10(this) == 0) {
        return false;
    }
    if (s_Reader != 0) {
        return false;
    }
    s_Reader = new (MEMORY_TAG_4, "", "", 0) SequenceReader;
    s_Reader->mSequence = this;
    SequenceReader* reader = s_Reader;
    int size = fn_80575F10(this);
    ReadChunks(fn_80575F70(this), size, reader);
    if (s_Reader != 0) {
        delete s_Reader;
    }
    s_Reader = 0;
    fn_8057666C(this);
    return true;
}

}  // namespace Event
