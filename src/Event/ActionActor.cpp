#include "Event/ActionActor.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "CharaTask.h"
#include "Event/Manager.h"
#include "Event/Sequence.h"
#include "atn/Crc.h"
#include "atn/File.h"
#include "atn/Material.h"
#include "atn/MatrixUtil.h"
#include "atn/Model.h"
#include "atn/ModelChunk.h"
#include "atn/NodeChunk.h"
#include "atn/PBoneInterface.h"
#include "atn/RenderManager.h"
#include "std/ios_base/Init.h"

extern "C" {


// Methods of atn::ModelBase.
// Sets three colors of the material with this name (+0x18, +0x20 and +0x1C).
}

// Distance of two points, weak at 0x805523E0.
inline float fn_805523E0(const atn::Vector3& a, const atn::Vector3& b) {
    return (b - a).fn_8000D3A4();
}

// Inlined in Clamp; the names are descriptive.
template <typename T>
inline T Min(T a, T b) {
    return a <= b ? a : b;
}
template <typename T>
inline T Max(T a, T b) {
    return a >= b ? a : b;
}
// Limits a value. The instance for float is weak at 0x80552434, behind the other weak functions of 0x80551198: a template.
// The names are descriptive.
template <typename T>
inline T Clamp(T value, T min, T max) {
    return Max(min, Min(max, value));
}

// The names of these are descriptive.
static inline float RandomRange(float range) {
    float value = 2.0f * range * (rand() / 32767.0f);
    return value - range;
}

// 0xAARRGGBB
static inline unsigned int ToArgb(const atn::Color& color) {
    unsigned int red = atn::Color::ToByte(color.r);
    unsigned int green = atn::Color::ToByte(color.g);
    unsigned int blue = atn::Color::ToByte(color.b);
    unsigned int alpha = atn::Color::ToByte(color.a);
    return (alpha << 24) | (red << 16) | (green << 8) | blue;
}

static inline atn::Color ToColor(GXColor color) {
    atn::Color result;
    result.r = color.r / 255.0f;
    result.g = color.g / 255.0f;
    result.b = color.b / 255.0f;
    result.a = color.a / 255.0f;
    return result;
}

// Frames until the fade in of an action is over.
static inline float CalcFadeInRest(float frame, int start, int fadeIn) {
    float rest = start + fadeIn - frame;
    if (rest < Event::Manager::GetInstance()->GetFrameStep()) {
        rest = 0.0f;
    }
    return rest;
}
static inline float GetFadeInRest(Event::Action* action) {
    return CalcFadeInRest(action->fn_805381CC()->GetUnk198(), action->fn_802239F8(), action->fn_80223EB8());
}

inline void Event::Actor::fn_805521DC(const atn::Vector3& direction) {
    fn_80010490(atn::fn_80011034(direction));
}

// Turns a displacement that takes some frames into a velocity.
extern "C" void fn_8055110C(atn::Vector3* displacement, float frames) {
    float length = displacement->fn_8000D3A4();
    if (length > 0.0f) {
        float velocity = length / frames;
        float step = Event::Manager::s_Instance->mFrameStep;
        velocity = velocity * step;
        displacement->fn_800F7FF0();
        *displacement *= velocity;
    }
}

// Moves the actor of an ActionActorPosition; rest is the number of frames until the fade in is over.
extern "C" void fn_80551198(Event::Action* action, float rest) {
    Event::Section* section = action->fn_805381A4();
    Event::Sequence* sequence = action->fn_805381CC();
    Event::Actor* actor = sequence->fn_80551D24().Find(section->fn_80224618());
    atn::Vector3 oldPosition = actor->fn_80010374();
    int isFitted = 0;
    int motion = 0;
    int type = action->fn_80551D34(0)->fn_80551D2C();
    if (type == 0) {
        // Position relative to an actor or one of its nodes.
        int targetId = action->fn_80551D34(1)->fn_80551D70();
        Event::Actor* target = sequence->fn_80551D24().Find(targetId);
        atn::Vector3 offset = action->fn_805381F4(3);
        int isWorldOffset = action->fn_80551D34(6)->fn_80224610();
        int isWorldAngle = action->fn_80551D34(10)->fn_80224610();
        if (target->fn_80551D78()) {
            offset = sequence->fn_80541BDC(offset);
        }
        atn::Vector3 position = target->fn_80010374();
        atn::Vector3 current = actor->fn_80010374();
        const atn::Matrix3x4* matrix = 0;
        atn::ModelBase* model = target->fn_8001296C();
        if (model != 0) {
            unsigned int nodeId = action->fn_80551D34(2)->fn_80551D8C();
            matrix = model->GetNodeMtx(nodeId);
            if (matrix != 0) {
                position.Set(0.0f, 0.0f, 0.0f);
            }
        }
        position += offset;
        atn::Vector3 rotation = lbl_807C7030;
        atn::Vector3 direction = position - current;
        int isLookAt = action->fn_80551D34(11)->fn_80224610();
        if (isLookAt) {
            if (matrix == 0) {
                rotation = atn::fn_80011034(direction);
            }
        } else {
            rotation = action->fn_80538C18(7);
            atn::fn_80243EF8(rotation);
            if (target->fn_80551D78()) {
                rotation.y = sequence->fn_80541CF4(rotation.y);
            }
            if (isWorldAngle && matrix == 0) {
                rotation += action->fn_80538C18(14);
            }
        }
        if (rest > 0.0f) {
            float rate = 1.0f - rest / action->fn_80223EB8();
            rate = Event::Manager::GetInstance()->fn_8048BD04(actor->fn_80551DFC(), rate);
            atn::Vector3 start = actor->fn_80551E04();
            atn::Vector3 way = position - start;
            float length = way.fn_8000D3A4();
            if (length > 0.0f) {
                way.fn_800F7FF0();
                length *= rate;
            }
            if (matrix == 0) {
                actor->fn_8001011C(start + length * way);
            } else {
                atn::Matrix3x4 nodeMatrix(*matrix);
                atn::Vector3 nodeWay = position + nodeMatrix.GetTranslation() - start;
                float nodeLength = nodeWay.fn_8000D3A4();
                if (nodeLength > 0.0f) {
                    nodeWay.fn_800F7FF0();
                    nodeLength *= rate;
                }
                atn::Vector3 nodePosition = start + nodeLength * nodeWay;
                offset = nodePosition - nodeMatrix.GetTranslation();
            }
            if (!isLookAt || direction.fn_8000D3A4() > 0.0f) {
                atn::Vector3 startRotation = actor->fn_80551E18();
                atn::Vector3 turn = rotation - startRotation;
                fn_8055110C(&turn, rest);
                rotation = startRotation + turn;
                actor->fn_80010490(rotation);
                actor->fn_80551E2C(rotation);
            }
        } else {
            if (matrix == 0) {
                actor->fn_80551E40(position);
            } else {
                atn::Vector3 nodePosition = position + matrix->GetTranslation();
                actor->fn_80551E40(nodePosition);
            }
            actor->fn_8001011C(position);
            if (!isLookAt || direction.fn_8000D3A4() > 0.0f) {
                actor->fn_80010490(rotation);
                actor->fn_80551E2C(rotation);
            }
        }
        atn::Matrix3x4 local = atn::Matrix3x4::fn_80551E54();
        if (matrix != 0 && (actor->fn_80551E90() == 7 || actor->fn_80551E90() == 1)) {
            atn::Matrix3x4 nodeRotation(*matrix);
            nodeRotation.fn_8010F668();
            if (!isLookAt && !isWorldAngle) {
                rotation += atn::fn_80011034(nodeRotation.fn_80551DE0());
            }
            if (!isWorldOffset) {
                nodeRotation.fn_80551E98();
                offset.fn_80011410(nodeRotation);
                position = offset;
            }
            local = atn::EulerMatrixYXZ(rotation);
            local.SetTranslation(position);
        }
        actor->fn_8001122C(matrix, 1, 1, local);
        isFitted = action->fn_80551D34(12)->fn_80224610();
        motion = action->fn_80551D34(13)->fn_802245B8();
    } else if (type == 1) {
        // Position on a path.
        if (action->fn_80551D34(1)->fn_80552028() != -1) {
            float rate = Clamp(1.0f - rest / action->fn_80223EB8(), 0.0f, 1.0f);
            atn::Vector3 position = sequence->fn_80541BDC(actor->fn_80552030(rate));
            actor->fn_8001011C(position);
            int turn = action->fn_80551D34(2)->fn_80551D2C();
            if (turn != 0) {
                float before = Clamp(rate - 0.001f, 0.0f, 1.0f);
                float after = Clamp(rate + 0.001f, 0.0f, 1.0f);
                atn::Vector3 from = sequence->fn_80541BDC(actor->fn_80552030(before));
                atn::Vector3 to = sequence->fn_80541BDC(actor->fn_80552030(after));
                if (turn == 1) {
                    actor->fn_80011420(atn::fn_80011034(to - from).y);
                } else if (turn == 2) {
                    actor->fn_805521DC(to - from);
                }
            }
        }
        isFitted = action->fn_80551D34(3)->fn_80224610();
        motion = action->fn_80551D34(4)->fn_802245B8();
    } else if (type == 2) {
        // Position without a rotation.
        int targetId = action->fn_80551D34(1)->fn_80551D70();
        Event::Actor* target = sequence->fn_80551D24().Find(targetId);
        atn::Vector3 position = target->fn_80010374();
        atn::Vector3 offset = action->fn_805381F4(3);
        if (target->fn_80551D78()) {
            offset = sequence->fn_80541BDC(offset);
        }
        atn::ModelBase* model = target->fn_8001296C();
        if (model != 0) {
            const atn::Matrix3x4* matrix = model->GetNodeMtx(action->fn_80551D34(2)->fn_80551D8C());
            if (matrix != 0) {
                position = matrix->GetTranslation();
                atn::Matrix3x4 nodeRotation(*matrix);
                nodeRotation.fn_8010F668();
                if (action->fn_80551D34(6)->fn_80224610()) {
                    offset.fn_80011410(nodeRotation);
                }
            }
        }
        position += offset;
        if (rest > 0.0f) {
            float rate = 1.0f - rest / action->fn_80223EB8();
            rate = Event::Manager::GetInstance()->fn_8048BD04(actor->fn_80551DFC(), rate);
            atn::Vector3 start = actor->fn_80551E04();
            atn::Vector3 way = position - start;
            float length = way.fn_8000D3A4();
            if (length > 0.0f) {
                way.fn_800F7FF0();
                length *= rate;
            }
            actor->fn_8001011C(start + length * way);
        } else {
            actor->fn_80551E40(position);
            actor->fn_8001011C(position);
        }
        isFitted = action->fn_80551D34(8)->fn_80224610();
        motion = action->fn_80551D34(9)->fn_802245B8();
    } else if (type == 3) {
        // Rotation without a position.
        int targetId = action->fn_80551D34(1)->fn_80551D70();
        Event::Actor* target = sequence->fn_80551D24().Find(targetId);
        const atn::Matrix3x4* matrix = action->fn_805389BC(1);
        int isWorldAngle = action->fn_80551D34(6)->fn_80224610();
        atn::Vector3 rotation = action->fn_80538C18(3);
        atn::fn_80243EF8(rotation);
        if (target->fn_80551D78()) {
            rotation.y = sequence->fn_80541CF4(rotation.y);
        }
        atn::Vector3 startRotation = actor->fn_80551E18();
        if (isWorldAngle && matrix == 0) {
            rotation += action->fn_80538C18(7);
        }
        if (rest > 0.0f) {
            if (matrix == 0) {
                atn::Vector3 turn = rotation - startRotation;
                fn_8055110C(&turn, rest);
                rotation = startRotation + turn;
                actor->fn_80010490(rotation);
                actor->fn_80551E2C(rotation);
            }
        } else {
            if (matrix == 0) {
                actor->fn_80010490(rotation);
            }
            actor->fn_80551E2C(rotation);
        }
        atn::Matrix3x4 local = atn::Matrix3x4::fn_80551E54();
        if (matrix != 0) {
            local = atn::EulerMatrixYXZ(rotation);
        }
        actor->fn_8001122C(matrix, 0, 1, local);
    }
    if (isFitted) {
        actor->fn_800121F0(fn_805523E0(oldPosition, actor->fn_80010374()), motion);
    }
}

namespace Event {

// Gives the points of a path to the actor. The name is descriptive.
static inline void SetPath(Actor* actor, const Path* path) {
    std::vector<atn::Vector3> points(path->mPoints.size());
    for (int i = 0; i < (int)path->mPoints.size(); i++) {
        points[i] = path->mPoints[i].mPosition;
    }
    actor->mPath.fn_8032AF90(points);
}

int ActionActorPosition::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START: {
        int type = action->GetParamInt(0);
        if (type == 0) {
            Section* section = action->fn_805381A4();
            Sequence* sequence = action->fn_805381CC();
            Actor* actor = sequence->fn_80551D24().Find(section->fn_80224618());
            action->fn_80538CE4(14, actor->fn_80010B68());
            if (action->GetParamInt(12) != 0) {
                actor->fn_800119C0(0, action->GetParamInt(13), 1, 10, sequence, 0, 1, 1.0f, 0.0f);
            }
            if (action->fn_80223EB8() > 0) {
                actor->mUnk130 = Manager::GetInstance()->fn_8048B3B8(action->GetParamInt(17));
            }
            fn_80551198(action, GetFadeInRest(action));
        } else if (type == 1) {
            Section* section = action->fn_805381A4();
            Sequence* sequence = action->fn_805381CC();
            Actor* actor = sequence->fn_80551D24().Find(section->fn_80224618());
            int pathId = action->GetParamInt(1);
            if (pathId != -1) {
                Path* path = sequence->mPaths.Find(pathId);
                if (path != 0) {
                    SetPath(actor, path);
                }
            }
            if (action->GetParamInt(3) != 0) {
                actor->fn_800119C0(0, action->GetParamInt(4), 1, 10, sequence, 0, 1, 1.0f, 0.0f);
            }
        } else if (type == 2) {
            Section* section = action->fn_805381A4();
            Sequence* sequence = action->fn_805381CC();
            Actor* actor = sequence->fn_80551D24().Find(section->fn_80224618());
            if (action->GetParamInt(8) != 0) {
                actor->fn_800119C0(0, action->GetParamInt(9), 1, 10, sequence, 0, 1, 1.0f, 0.0f);
            }
            if (action->fn_80223EB8() > 0) {
                actor->mUnk130 = Manager::GetInstance()->fn_8048B3B8(action->GetParamInt(10));
            }
        } else if (type == 3) {
            Section* section = action->fn_805381A4();
            Sequence* sequence = action->fn_805381CC();
            Actor* actor = sequence->fn_80551D24().Find(section->fn_80224618());
            action->fn_80538CE4(7, actor->fn_80010B68());
        }
        break;
    }
    case MODE_END: {
        int type = action->GetParamInt(0);
        if ((type == 0 || type == 2) && action->fn_80223EB8() > 0) {
            Section* section = action->fn_805381A4();
            Sequence* sequence = action->fn_805381CC();
            Actor* actor = sequence->fn_80551D24().Find(section->fn_80224618());
            Manager::s_Instance->fn_8048C884(actor->mUnk130);
        }
        break;
    }
    case MODE_UNK5:
        if (action->GetParamInt(0) == 1) {
            int pathId = action->GetParamInt(1);
            if (pathId != -1) {
                Section* section = action->fn_805381A4();
                Sequence* sequence = action->fn_805381CC();
                Actor* actor = sequence->fn_80551D24().Find(section->fn_80224618());
                Path* path = sequence->mPaths.Find(pathId);
                if (path != 0) {
                    SetPath(actor, path);
                }
            }
        }
        fn_80551198(action, 0.0f);
        break;
    case MODE_IMPORT:
        if (action->GetParamInt(0) == 0) {
            Sequence* sequence = action->fn_805381CC();
            Actor* target = sequence->fn_80551D24().Find(action->GetParamInt(1));
            if (target->GetState() == 6) {
                action->fn_80538DC8(3);
                float angle = sequence->fn_80541CF4(atn::math::DegreeToRadian(action->GetParamFloat(8)));
                action->SetParam(8, 3, atn::RadToDeg(angle));
            }
        }
        break;
    }
    return 0;
}

int ActionActorPosition::vfunc0(Action* action) {
    fn_80551198(action, GetFadeInRest(action));
    return 0;
}

int ActionActorMotion::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START: {
        Section* section = action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        Actor* actor = sequence->fn_80551D24().Find(section->fn_80224618());
        int blend = action->GetParamInt(0);
        int motion0 = action->GetParamInt(1);
        float playSpeed0 = action->GetParamFloat(2);
        float start0 = (float)action->GetParamInt(3);
        int loop0 = action->GetParamInt(4);
        int isSplit = action->GetParamInt(5);
        int motion1 = action->GetParamInt(6);
        float playSpeed1 = action->GetParamFloat(7);
        float start1 = (float)action->GetParamInt(8);
        int loop1 = action->GetParamInt(9);
        int param10 = action->GetParamInt(10);
        int param11 = action->GetParamInt(11);
        actor->fn_80012540(param10);
        int slot = actor->AddMotion(action);
        if (slot != -1) {
            if (isSplit) {
                actor->fn_800119C0(1, motion0, loop0, blend, sequence, slot, param11, playSpeed0, start0);
                actor->fn_800119C0(2, motion1, loop1, blend, sequence, slot, param11, playSpeed1, start1);
            } else {
                actor->fn_800119C0(0, motion0, loop0, blend, sequence, slot, param11, playSpeed0, start0);
                actor->fn_80012294(2, 0, 0);
            }
        }
        break;
    }
    case MODE_END:
    case MODE_STOP: {
        Section* section = action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        Actor* actor = sequence->fn_80551D24().Find(section->fn_80224618());
        actor->RemoveMotion(action);
        break;
    }
    }
    return 0;
}

int ActionActorFacial::vfunc1(Action* action, int mode) {
    if (mode == MODE_START) {
        Section* section = action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        Actor* actor = sequence->fn_80551D24().Find(section->fn_80224618());
        int param0 = action->GetParamInt(0);
        float param1 = action->GetParamFloat(1);
        float param2 = (float)action->GetParamInt(2);
        int param4 = action->GetParamInt(4);
        int param5 = action->GetParamInt(5);
        int param6 = action->GetParamInt(6);
        actor->fn_80011E98(param0, sequence, param4, param5, param6, action->GetParamFloat(7));
    }
    return 0;
}

}  // namespace Event

// Lets the eyes of the actor tremble around a node of another one.
extern "C" void fn_80553A78(Event::Action* action, float frame) {
    Event::Section* section = action->fn_805381A4();
    Event::Sequence* sequence = action->fn_805381CC();
    Event::Actor* actor = sequence->fn_80551D24().Find(section->fn_80224618());
    float time = frame - action->mStartFrame;
    float rate = 1.0f;
    Event::Actor* target = sequence->fn_80551D24().Find(action->GetParamInt(0));
    unsigned int nodeId = action->GetParam(1)->fn_80551D8C();
    atn::Vector3 position = atn::RenderManager::GetInstance()->GetCamera().GetPosition();
    float limit = action->GetParamFloat(14);
    int fadeIn = action->fn_80223EB8();
    int fadeOut = action->fn_80223EC0();
    int length = action->fn_8000D3A4();
    if (fadeIn > time && fadeIn >= 1) {
        limit *= time / fadeIn;
    } else if (length - fadeOut < time && fadeOut >= 1) {
        limit *= (length - time) / fadeOut;
    }
    limit = atn::math::DegreeToRadian(limit);
    float rangeX = fabsf(atn::math::DegreeToRadian(action->GetParamFloat(10)));
    float rangeY = fabsf(atn::math::DegreeToRadian(action->GetParamFloat(11)));
    atn::Vector3 offset = lbl_807C7030;
    offset.x = RandomRange(rangeX);
    offset.y = RandomRange(rangeY);
    actor->fn_80012D34(target, nodeId, position, 0, offset, 1, rate, limit);
}

// Moves the eyes a part of the way to the next random direction.
extern "C" void fn_80553DCC(Event::Action* action, atn::Vector3* offset, const atn::Vector3* goal, int isAngle,
                            float frames) {
    Event::Section* section = action->fn_805381A4();
    Event::Sequence* sequence = action->fn_805381CC();
    Event::Actor* actor = sequence->fn_80551D24().Find(section->fn_80224618());
    float rate = 1.0f;
    Event::Actor* target = sequence->fn_80551D24().Find(action->GetParamInt(0));
    unsigned int nodeId = action->GetParam(1)->fn_80551D8C();
    *offset = atn::Lerp(*offset, *goal, 1.0f / frames);
    if (isAngle) {
        atn::Vector3 angle;
        angle.x = atn::math::DegreeToRadian(action->GetParamFloat(6));
        angle.y = atn::math::DegreeToRadian(action->GetParamFloat(7));
        angle.z = atn::math::DegreeToRadian(action->GetParamFloat(8));
        actor->fn_80012D34(target, nodeId, angle, isAngle, *offset, 0, rate, 0.0f);
    } else {
        atn::Vector3 position = action->fn_805381F4(2);
        if (target->GetState() == 6) {
            position = sequence->fn_80541BDC(position);
        }
        actor->fn_80012D34(target, nodeId, position, isAngle, *offset, 0, rate, 0.0f);
    }
}

// Turns the eyes while the action fades in and after it.
extern "C" void fn_8055408C(Event::Action* action, int length, const atn::Vector3* start, int isAngle, float rest,
                            float frame) {
    Event::Section* section = action->fn_805381A4();
    Event::Sequence* sequence = action->fn_805381CC();
    Event::Actor* actor = sequence->fn_80551D24().Find(section->fn_80224618());
    float speed = 1.0f;
    Event::Actor* target = sequence->fn_80551D24().Find(action->GetParamInt(0));
    unsigned int nodeId = action->GetParam(1)->fn_80551D8C();
    int fadeIn = action->mFadeIn;
    float rate = 1.0f;
    if (rest > 0.0f) {
        rate -= rest / fadeIn;
        int curve = actor->mUnk138;
        rate = Event::Manager::GetInstance()->fn_8048BD04(curve, rate);
    }
    if (isAngle) {
        atn::Vector3 angle;
        angle.x = atn::math::DegreeToRadian(action->GetParamFloat(6));
        angle.y = atn::math::DegreeToRadian(action->GetParamFloat(7));
        angle.z = atn::math::DegreeToRadian(action->GetParamFloat(8));
        atn::Vector3 rotation;
        rotation = lbl_807C7030;
        rotation += angle;
        if (1.0f == rate) {
            rotation = angle;
            actor->mUnkF4 = angle;
        } else {
            atn::Vector3 from = actor->mUnkF4;
            atn::Vector3 turn = rotation - from;
            rotation = from + rate * turn;
        }
        actor->fn_80012D34(target, nodeId, rotation, isAngle, lbl_807C7030, 0, speed, 0.0f);
    } else {
        atn::Vector3 offset;
        offset.x = action->GetParamFloat(2);
        offset.y = action->GetParamFloat(3);
        offset.z = action->GetParamFloat(4);
        atn::Vector3 present = actor->mUnk100;
        atn::Vector3 position = target->fn_80010374();
        if (target->fn_8001296C() != 0) {
            const atn::Matrix3x4* matrix = target->fn_8001296C()->GetNodeMtx(nodeId);
            if (matrix != 0) {
                position = matrix->GetTranslation();
            }
        }
        position += offset;
        if (1.0f == rate) {
            atn::Vector3 direction = position - actor->fn_80010374();
            if (direction.fn_8000D3A4() > 0.0f) {
                direction.fn_800F7FF0();
                atn::Vector3 rotation = atn::fn_80011034(direction);
                atn::Vector3 actorRotation = atn::fn_80011034(actor->fn_800112E0());
                rotation -= actorRotation;
            }
            position = offset;
            actor->mUnk100 = position;
        } else {
            atn::Vector3 from = actor->mUnk100;
            atn::Vector3 way = position - from;
            float distance = way.fn_8000D3A4();
            if (distance > 0.0f) {
                distance *= rate;
                way.fn_800F7FF0();
            }
            position = from + distance * way;
            present = position;
        }
        actor->fn_80012D34(target, nodeId, position, isAngle, lbl_807C7030, 0, speed, 0.0f);
    }
}

namespace Event {

int ActionActorEyes::vfunc0(Action* action) {
    float frame = action->fn_805381CC()->GetUnk198();
    float interval = action->GetParamFloat(12);
    int isTrembling = action->GetParamInt(13);
    int isAngle = action->GetParamInt(9);
    Section* section = action->fn_805381A4();
    Sequence* sequence = action->fn_805381CC();
    Actor* actor = sequence->fn_80551D24().Find(section->fn_80224618());
    int start = action->fn_802239F8();
    float time = frame - start;  // unused here; fn_80553A78 has the same line, inferred from the stack places after it
    Actor* target = sequence->fn_80551D24().Find(action->GetParamInt(0));
    int end = action->fn_80223A00();
    int fadeOut = action->mFadeOut;
    int length = action->fn_8000D3A4();
    if (fadeOut > 0 && end - sequence->GetUnk198() < fadeOut) {
        return 0;
    }
    if (isTrembling) {
        fn_80553A78(action, frame);
        return 0;
    }
    int isRandom = 1;
    if (interval <= 0.0f) {
        isRandom = 0;
    }
    if (start + action->fn_80223EB8() > frame || end - fadeOut < frame) {
        isRandom = 0;
    }
    if (isRandom) {
        if (actor->mEyeMotion.mFrame <= 0) {
            target = sequence->fn_80551D24().Find(action->GetParamInt(0));
            float rangeX = fabsf(atn::math::DegreeToRadian(action->GetParamFloat(10)));
            float rangeY = fabsf(atn::math::DegreeToRadian(action->GetParamFloat(11)));
            actor->mEyeMotion.mUnk04.Set(RandomRange(rangeX), RandomRange(rangeY), 0.0f);
            actor->mEyeMotion.mFrame = (int)interval;
        } else {
            fn_80553DCC(action, &actor->mEyeMotion.mUnk10, &actor->mEyeMotion.mUnk04, isAngle, interval);
            actor->mEyeMotion.mFrame--;
        }
    } else {
        fn_8055408C(action, length, &actor->mEyeMotion.mUnk1C, isAngle, CalcFadeInRest(action->fn_805381CC()->GetUnk198(), start, action->fn_80223EB8()), frame);
        return 0;
    }
    return 0;
}

int ActionActorEyes::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START: {
        Section* section = action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        Actor* actor = sequence->fn_80551D24().Find(section->fn_80224618());
        // The speed, the target and the node are not used here, but the game reads what they need.
        int fadeIn = action->fn_80223EB8();
        float speed = fadeIn > 0 ? 2.0f / fadeIn : 1.0f;
        Actor* target = sequence->fn_80551D24().Find(action->GetParamInt(0));
        unsigned int nodeId = action->GetParam(1)->fn_80551D8C();
        int isAngle = action->GetParamInt(9);
        if (action->fn_80223EB8() > 0) {
            actor->mUnk138 = Manager::s_Instance->fn_8048B3B8(action->GetParamInt(15));
        }
        if (isAngle) {
            if (actor->mUnk145) {
                atn::Vector3 rotation(0.0f, 0.0f, 0.0f);
                actor->mUnkF4 = rotation;
                actor->mUnk145 = 0;
            }
        } else if (actor->mUnk145) {
            atn::Vector3 position = actor->fn_80010374();
            if (actor->fn_8001296C() != 0) {
                const atn::Matrix3x4* eye = actor->fn_8001296C()->GetNodeMatrix("eye_R");
                const atn::Matrix3x4* reference = actor->fn_8001296C()->GetNodeMatrix("reference");
                if (eye != 0 && reference != 0) {
                    float height = eye->GetTranslation().y - reference->GetTranslation().y;
                    atn::Vector3 center = reference->GetTranslation();
                    center.y += height;
                    float distance = (center - position).fn_8000D3A4();
                    position = center;
                }
            }
            position += actor->fn_800112E0() * 10.0f;
            actor->mUnk100 = position;
            actor->mUnk145 = 0;
            actor->mEyeMotion.mUnk28 = position;
        }
        actor->mEyeMotion.mFrame = 0;
        break;
    }
    case MODE_FADE_OUT: {
        Section* section = action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        Actor* actor = sequence->fn_80551D24().Find(section->fn_80224618());
        if (action->fn_80223EB8() > 0) {
            Manager::GetInstance()->fn_8048C884(actor->mUnk138);
        }
        if (action->GetParamInt(5) == 0) {
            int fadeOut = action->fn_80223EC0();
            float speed = fadeOut > 0 ? 2.0f / fadeOut : 1.0f;
            actor->fn_80013530(speed);
        }
        break;
    }
    case MODE_END: {
        Section* section = action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        Actor* actor = sequence->fn_80551D24().Find(section->fn_80224618());
        if (action->GetParamInt(5) == 0) {
            actor->fn_80013530(1.0f);
            actor->mEyeMotion.mUnk1C = lbl_807C7030;
        } else {
            atn::Vector3 angle;
            angle.x = atn::math::DegreeToRadian(action->GetParamFloat(6));
            angle.y = atn::math::DegreeToRadian(action->GetParamFloat(7));
            angle.z = atn::math::DegreeToRadian(action->GetParamFloat(8));
            actor->mEyeMotion.mUnk1C = angle;
        }
    }
    case MODE_IMPORT: {
        Sequence* sequence = action->fn_805381CC();
        int targetId = action->GetParamInt(0);
        Actor* target = sequence->fn_80551D24().Find(targetId);
        if (target->GetState() == 6) {
            action->fn_80538DC8(2);
        }
        break;
    }
    }
    return 0;
}

int ActionActorPose::vfunc1(Action* action, int mode) {
    if (mode == MODE_START) {
        Section* section = action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        Actor* actor = sequence->fn_80551D24().Find(section->fn_80224618());
        PoseData* pose = sequence->mPoses.Find(action->GetParam(0)->fn_80552028());
        atn::ModelBase* model = actor->fn_8001296C();
        if (model != 0) {
            atn::SimpleVector<Actor::NodeVar> variations(actor->mUnk24.mNodeVars);
            for (int i = 0; i < (int)pose->GetElements().size(); i++) {
                const Actor::NodeVar& element = pose->GetElements()[i];
                int index = -1;
                for (int j = 0; j < (int)variations.size(); j++) {
                    if (element.mNameCrc == variations[j].mNameCrc) {
                        index = j;
                        break;
                    }
                }
                if (index >= 0) {
                    variations[index] = element;
                } else {
                    variations.push_back(element);
                }
            }
            model->fn_80094420(variations);
        }
    }
    return 0;
}

int ActionActorHeading::vfunc0(Action* action) {
    if (!(action->fn_805381CC()->GetUnk198() >= 1.0f)) {
        return 0;
    }
    Section* section = action->fn_805381A4();
    Sequence* sequence = action->fn_805381CC();
    Actor* actor = sequence->fn_80551D24().Find(section->fn_80224618());
    Actor* target = sequence->fn_80551D24().Find(action->GetParamInt(0));
    unsigned int nodeId = action->GetParam(1)->fn_80551D8C();
    atn::Vector3 offset;
    offset.x = action->GetParamFloat(2);
    offset.y = action->GetParamFloat(3);
    offset.z = action->GetParamFloat(4);
    atn::Vector3 angle;
    angle.x = atn::math::DegreeToRadian(action->GetParamFloat(5));
    angle.y = atn::math::DegreeToRadian(action->GetParamFloat(6));
    angle.z = atn::math::DegreeToRadian(action->GetParamFloat(7));
    if (target->GetState() == 6) {
        offset = sequence->fn_80541BDC(offset);
    }
    float rate = 1.0f;
    if (action->fn_80223EB8() > 0) {
        float frame = sequence->GetUnk198();
        float rest = action->fn_80223EB8() + action->fn_802239F8() - frame;
        if (rest > 0.0f) {
            int curve = actor->mUnk134;
            rate = Manager::GetInstance()->fn_8048BD04(curve, rate - rest / action->fn_80223EB8());
        }
    }
    if (action->fn_80223EC0() > 0) {
        float frame = sequence->GetUnk198();
        float rest = action->fn_80223A00() - frame;
        if (rest < action->fn_80223EC0()) {
            return 0;
        }
    }
    atn::Vector3 position = actor->fn_80010374();
    if (actor->fn_8001296C() != 0) {
        unsigned int neckId = atn::crc32("neck");
        const atn::Matrix3x4* matrix = actor->fn_8001296C()->GetNodeMtx(neckId);
        if (matrix != 0) {
            position = matrix->GetTranslation();
        }
    }
    if (0.0f != angle.GetSquareLength()) {
        if (1.0f == rate) {
            atn::Vector3 direction = actor->fn_800112E0();
            direction.fn_80011410(atn::EulerMatrix(angle));
            position += direction * 10.0f;
            actor->mUnkE8 = position;
            actor->mUnkDC = angle;
        } else {
            atn::Vector3 from = actor->mUnkDC;
            atn::Vector3 turn = angle - from;
            turn *= rate;
            angle = from + turn;
        }
        actor->fn_80012CBC(angle, 1.0f);
    } else {
        atn::Vector3 goal = target->fn_80010374();
        if (target->fn_8001296C() != 0) {
            const atn::Matrix3x4* matrix = target->fn_8001296C()->GetNodeMtx(nodeId);
            if (matrix != 0) {
                goal = matrix->GetTranslation();
            }
        }
        goal += offset;
        if (1.0f == rate) {
            atn::Vector3 direction = goal - position;
            if (direction.fn_8000D3A4() > 0.0f) {
                direction.fn_800F7FF0();
                atn::Vector3 rotation = atn::fn_80011034(direction);
                atn::Vector3 actorRotation = atn::fn_80011034(actor->fn_800112E0());
                rotation -= actorRotation;
                actor->mUnkDC = rotation;
            }
            actor->mUnkE8 = goal;
        } else {
            atn::Vector3 from = actor->mUnkE8;
            atn::Vector3 way = goal - from;
            float distance = way.fn_8000D3A4();
            if (distance > 0.0f) {
                distance *= rate;
                way.fn_800F7FF0();
            }
            goal = from + distance * way;
        }
        actor->fn_80012CE4(goal, 1.0f);
    }
    return 0;
}

int ActionActorHeading::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START: {
        Section* section = action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        Actor* actor = sequence->fn_80551D24().Find(section->fn_80224618());
        if (action->fn_80223EB8() > 0) {
            actor->mUnk134 = Manager::s_Instance->fn_8048B3B8(action->GetParamInt(9));
        }
        if (actor->mUnk144) {
            atn::Vector3 position = actor->fn_80010374();
            if (actor->fn_8001296C() != 0) {
                const atn::Matrix3x4* neck = actor->fn_8001296C()->GetNodeMatrix("neck");
                const atn::Matrix3x4* reference = actor->fn_8001296C()->GetNodeMatrix("reference");
                if (neck != 0 && reference != 0) {
                    float height = neck->GetTranslation().y - reference->GetTranslation().y;
                    atn::Vector3 center = reference->GetTranslation();
                    center.y += height;
                    float distance = (center - position).fn_8000D3A4();
                    if (distance <= height) {
                        position = center;
                    }
                }
            }
            position += actor->fn_800112E0() * 10.0f;
            actor->mUnkE8 = position;
            actor->mUnk144 = 0;
        }
        break;
    }
    case MODE_END:
        if (action->fn_80223EB8() > 0) {
            Section* section = action->fn_805381A4();
            Sequence* sequence = action->fn_805381CC();
            int id = section->fn_80224618();
            Actor* actor = sequence->fn_80551D24().Find(id);
            Manager::GetInstance()->fn_8048C884(actor->mUnk134);
        }
        break;
    case MODE_FADE_OUT:
        if (action->GetParamInt(8) == 0) {
            Section* section = action->fn_805381A4();
            Sequence* sequence = action->fn_805381CC();
            int id = section->fn_80224618();
            Actor* actor = sequence->fn_80551D24().Find(id);
            int fadeOut = action->fn_80223EC0();
            float speed = fadeOut > 0 ? 1.0f / fadeOut : 1.0f;
            actor->fn_80012D0C(speed);
        }
        break;
    case MODE_IMPORT: {
        Sequence* sequence = action->fn_805381CC();
        int targetId = action->GetParamInt(0);
        Actor* target = sequence->fn_80551D24().Find(targetId);
        if (target->GetState() == 6) {
            action->fn_80538DC8(2);
        }
        break;
    }
    }
    return 0;
}

int ActionActorNode::vfunc0(Action* action) {
    float frame = action->fn_805381CC()->GetUnk198();
    Section* section = action->fn_805381A4();
    Sequence* sequence = action->fn_805381CC();
    int id = section->mUnk10;
    Actor* owner = sequence->fn_80551D24().Find(id);
    Actor* actor = sequence->fn_80551D24().Find(id);
    atn::ModelBase* model = owner->fn_8001296C();
    if (model == 0) {
        return 0;
    }
    atn::ModelChunk* chunk = model->fn_8000DD04();
    if (chunk == 0) {
        return 0;
    }
    unsigned int nodeId = action->GetParam(0)->fn_80551D8C();
    if (nodeId == 0) {
        return 0;
    }
    atn::Vector3 goalTranslation;
    goalTranslation.x = action->GetParamFloat(1);
    goalTranslation.y = action->GetParamFloat(2);
    goalTranslation.z = action->GetParamFloat(3);
    atn::Vector3 goalRotation = action->fn_80538C18(4);
    atn::fn_80243EF8(goalRotation);
    int nodeNo = model->fn_800928B0(nodeId, 0);
    const atn::ModelNodeVariation* variation = model->GetNodeVariation(chunk->mNodes[nodeNo]->mName);
    atn::Vector3 translation;
    atn::Vector3 rotation;
    translation = goalTranslation;
    rotation = goalRotation;
    atn::Vector3 scale = variation != 0 ? variation->mUnk20 : atn::Vector3(1.0f, 1.0f, 1.0f);
    unsigned int flags = variation != 0 ? variation->mUnk04 : 0;
    int fadeIn = action->fn_80223EB8();
    int start = action->fn_802239F8();
    int end = action->fn_80223A00();
    int fadeOut = action->mFadeOut;
    int length = action->fn_8000D3A4();
    float rate = 1.0f;
    if (frame <= start + fadeIn && fadeIn >= 1) {
        float rest = GetFadeInRest(action);
        if (rest > 0.0f) {
            rate -= rest / fadeIn;
        }
        int curve = actor->mUnk13C;
        rate = Manager::GetInstance()->fn_8048BD04(curve, rate);
        if (1.0f == rate) {
            atn::Vector3 newTranslation = actor->GetNodeTranslation(nodeNo) + goalTranslation;
            atn::Vector3 newRotation = actor->GetNodeRotation(nodeNo) + goalRotation;
            actor->SetNodeTranslation(nodeNo, newTranslation);
            actor->SetNodeRotation(nodeNo, newRotation);
        } else {
            atn::Vector3 oldTranslation = actor->GetNodeTranslation(nodeNo);
            atn::Vector3 oldRotation = actor->GetNodeRotation(nodeNo);
            atn::Vector3 way = translation - oldTranslation;
            atn::Vector3 turn = rotation - oldRotation;
            float distance = way.fn_8000D3A4();
            if (distance > 0.0f) {
                distance *= rate;
                way.fn_800F7FF0();
            }
            translation = oldTranslation + distance * way;
            rotation = oldRotation + rate * turn;
        }
    } else if (frame >= length - fadeOut && fadeOut >= 1) {
        rate = 1.0f - (frame - (end - fadeOut)) / fadeOut;
        translation *= rate;
        rotation *= rate;
    }
    model->SetNodeVariation(chunk->mNodes[nodeNo]->mName, translation, rotation, scale, flags);
    return 0;
}

int ActionActorNode::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START: {
        Section* section = action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        Actor* actor = sequence->fn_80551D24().Find(section->fn_80224618());
        if (action->fn_80223EB8() > 0) {
            actor->mUnk13C = Manager::GetInstance()->fn_8048B3B8(action->GetParamInt(7));
        }
        if (actor->mUnk146 || action->fn_8000D3A4() == 0) {
            actor->mUnk118.clear();
            actor->mUnk124.clear();
            actor->mUnk146 = 0;
        }
        break;
    }
    case MODE_FADE_OUT: {
        Section* section = action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        Actor* actor = sequence->fn_80551D24().Find(section->fn_80224618());
        if (action->fn_80223EC0() >= 1) {
            actor->mUnk146 = 1;
        }
    }
    case MODE_END: {
        Section* section = action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        int id = section->mUnk10;
        Actor* actor = sequence->fn_80551D24().Find(id);
        if (action->GetParamInt(8) == 0) {
            Actor* owner = sequence->fn_80551D24().Find(id);
            actor = sequence->fn_80551D24().Find(id);
            atn::ModelBase* model = owner->fn_8001296C();
            if (model == 0) {
                return 0;
            }
            atn::ModelChunk* chunk = model->fn_8000DD04();
            int nodeNo = model->fn_800928B0(action->GetParamInt(0), 0);
            model->GetNodeVariation(chunk->mNodes[nodeNo]->mName);
            atn::Vector3 scale(1.0f, 1.0f, 1.0f);
            model->SetNodeVariation(chunk->mNodes[nodeNo]->mName, lbl_807C7030, lbl_807C7030, scale, 0);
            actor->mUnk146 = 1;
        }
        break;
    }
    }
    return 0;
}

// Does this moving part belong to the hair of the player with this number.
int ActionActorSetting::fn_80557E04(int player, const char* name) {
    switch (player) {
    case 0:
    case 2:
    case 3:
        if (strcmp(name, "hair_b") == 0 || strcmp(name, "hair_f") == 0) {
            return 1;
        }
    case 1:
        if (strcmp(name, "hair_b") == 0) {
            return 1;
        }
    case 4:
        if (strcmp(name, "hair_f") == 0 || strcmp(name, "hair_b_long1") == 0) {
            return 1;
        }
    case 5:
        if (strcmp(name, "hair_b1") == 0 || strcmp(name, "hair_l") == 0 || strcmp(name, "hair_r") == 0) {
            return 1;
        }
    case 6:
        if (strcmp(name, "hair_b1") == 0 || strcmp(name, "hair_f") == 0) {
            return 1;
        }
    }
    return 0;
}

// The same for the earrings, the waist cloth and the bust. The names are descriptive.
int ActionActorSetting::IsEarring(int player, const char* name) {
    switch (player) {
    case 0:
        if (strcmp(name, "earring_L") == 0) {
            return 1;
        }
    case 2:
    case 6:
        if (strcmp(name, "earring_L") == 0 || strcmp(name, "earring_R") == 0) {
            return 1;
        }
    }
    return 0;
}

int ActionActorSetting::IsWaistcloth(int player, const char* name) {
    switch (player) {
    case 0:
    case 1:
    case 3:
        if (strcmp(name, "waistcloth_L2") == 0 || strcmp(name, "waistcloth_R2") == 0) {
            return 1;
        }
    case 5:
        if (strcmp(name, "waistcloth_L1") == 0 || strcmp(name, "waistcloth_R1") == 0) {
            return 1;
        }
    }
    return 0;
}

int ActionActorSetting::IsBust(int player, const char* name) {
    switch (player) {
    case 2:
    case 5:
    case 6:
        if (strcmp(name, "bust_L") == 0 || strcmp(name, "bust_R") == 0) {
            return 1;
        }
    }
    return 0;
}

// Lets only the selected parts of a player move.
void ActionActorSetting::fn_80557F88(Actor* actor, int hair, int earring, int waistcloth, int bust) {
    CharaTask* chara = actor->GetChara();
    if (chara == 0) {
        return;
    }
    std::string name = atn::FileGetLeaf(chara->mModel.GetName());
    name = name.substr(0, 5);
    int player = -1;
    if (name.compare("pc101") == 0) {
        player = 0;
    } else if (name.compare("pc102") == 0) {
        player = 1;
    } else if (name.compare("pc103") == 0) {
        player = 2;
    } else if (name.compare("pc104") == 0) {
        player = 3;
    } else if (name.compare("pc105") == 0) {
        player = 4;
    } else if (name.compare("pc106") == 0) {
        player = 5;
    } else if (name.compare("pc107") == 0) {
        player = 6;
    }
    const atn::static_vector<atn::PBoneInterface*, 8>& bones = chara->mModel.GetPBones();
    int isHair = 0;
    int isEarring = 0;
    int isWaistcloth = 0;
    int isBust = 0;
    for (int i = 0; i < (int)bones.size(); i++) {
        const char* boneName = bones[i]->GetName();
        if (hair) {
            isHair = fn_80557E04(player, boneName);
        }
        if (earring) {
            isEarring = IsEarring(player, boneName);
        }
        if (waistcloth) {
            isWaistcloth = IsWaistcloth(player, boneName);
        }
        if (bust) {
            isBust = IsBust(player, boneName);
        }
        if (isHair || isEarring || isWaistcloth || isBust) {
            bones[i]->SetEnabled(1);
        } else {
            bones[i]->SetEnabled(0);
        }
    }
}

int ActionActorSetting::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START: {
        Section* section = action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        Actor* actor = sequence->fn_80551D24().Find(section->fn_80224618());
        switch (action->GetParamInt(0)) {
        case 0:
            actor->fn_8001256C(action->GetParamInt(1));
            break;
        case 1:
            actor->fn_800125C8(action->GetParamInt(1));
            break;
        case 2: {
            int number = action->GetParam(1)->mShort[1];
            actor->fn_8001282C(number, action->GetParam(1)->mShort[0]);
            break;
        }
        case 3: {
            CharaTask* chara = actor != 0 ? actor->GetChara() : 0;
            if (chara != 0) {
                int length = action->fn_8000D3A4();
                if (length > 0) {
                    float param4 = action->GetParamFloat(4);
                    float fadeIn = action->fn_80223EB8();
                    float fadeOut = action->fn_80223EC0();
                    float frames = length;
                    if ((fadeIn >= 1.0f || fadeOut >= 1.0f) && frames >= 1.0f) {
                        chara->mFaceControl.StartBlink(param4, 1.0f, frames, fadeIn, fadeOut);
                        chara->mFaceControl.mUnk78 = 1;
                    } else if ((atn::fn_80011220(fadeIn) < FLT_EPSILON && atn::fn_80011220(fadeOut) < FLT_EPSILON) ||
                               0.0f == frames) {
                        chara->mFaceControl.StartBlink(param4, 1.0f, frames, 3.0f, 4.0f);
                        if (frames >= 1.0f) {
                            chara->mFaceControl.mUnk78 = 1;
                        }
                    } else {
                        chara->mFaceControl.StartBlink(param4, 1.0f, 0.0f, 0.0f, 0.0f);
                    }
                }
            }
            break;
        }
        case 4: {
            int param1 = action->GetParamInt(1);
            actor->fn_8001268C(param1, action->GetParamInt(2));
            break;
        }
        case 5:
            actor->fn_80012638(action->GetParamInt(1));
            break;
        case 6: {
            unsigned int nodeId = action->GetParam(1)->fn_80551D8C();
            int visible = action->GetParamInt(2);
            atn::ModelBase* model = actor->fn_8001296C();
            if (model != 0) {
                action->mWork.mInt = model->fn_80093D28(nodeId);
                model->fn_800937E8(nodeId, visible);
            }
            break;
        }
        case 7:
            actor->fn_8001271C(action->GetParamInt(1));
            break;
        case 8: {
            CharaTask* chara = actor->GetChara();
            if (chara != 0) {
                if (action->GetParamInt(1) != 0) {
                    chara->mUnk6A0 |= 0x10;
                } else {
                    chara->mUnk6A0 &= ~0x10;
                }
            }
            break;
        }
        case 9: {
            CharaTask* chara = actor->GetChara();
            if (chara != 0) {
                if (action->GetParamInt(1) != 0) {
                    chara->mUnkF94 = chara->mUnkF98 - 1;
                } else {
                    chara->mUnkF94 = 0;
                }
                chara->mUnk12A5_80 = 1;
            }
            break;
        }
        case 10: {
            int hair = action->GetParamInt(1);
            int earring = action->GetParamInt(2);
            fn_80557F88(actor, hair, earring, action->GetParamInt(3), 0);
            break;
        }
        }
        break;
    }
    case MODE_UNK5: {
        Section* section = action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        int id = section->fn_80224618();
        Actor* actor = sequence->fn_80551D24().Find(id);
        if (action->GetParamInt(0) == 4) {
            actor->fn_8001268C(action->GetParamInt(1), 1);
        }
        break;
    }
    case MODE_END: {
        Section* section = action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        int id = section->fn_80224618();
        Actor* actor = sequence->fn_80551D24().Find(id);
        int type = action->GetParamInt(0);
        if (type == 3) {
            CharaTask* chara = actor != 0 ? actor->GetChara() : 0;
            if (chara != 0 && action->fn_8000D3A4() > 0) {
                chara->mFaceControl.mUnk78 = 0;
            }
        } else if (type == 6) {
            unsigned int nodeId = action->GetParam(1)->fn_80551D8C();
            int visible = action->GetWork();
            atn::ModelBase* model = actor->fn_8001296C();
            if (model != 0) {
                if (visible == -1) {
                    model->fn_80093C20(nodeId);
                } else {
                    model->fn_800937E8(nodeId, visible != 0);
                }
            }
        } else if (type == 9) {
            CharaTask* chara = actor->GetChara();
            if (chara != 0) {
                if (action->GetParamInt(1) != 0) {
                    chara->mUnkF94 = 0;
                } else {
                    chara->mUnkF94 = chara->mUnkF98 - 1;
                    chara->mUnk12A5_80 = 0;
                }
            }
        }
        break;
    }
    }
    return 0;
}

int ActionActorSetting::vfunc0(Action* action) {
    Section* section = action->fn_805381A4();
    Sequence* sequence = action->fn_805381CC();
    int id = section->fn_80224618();
    Actor* actor = sequence->fn_80551D24().Find(id);
    switch (action->GetParamInt(0)) {
    case 3: {
        CharaTask* chara = actor != 0 ? actor->GetChara() : 0;
        if (chara != 0) {
            int length = action->fn_8000D3A4();
            if (length == 0) {
                float param4 = action->GetParamFloat(4);
                float fadeIn = action->fn_80223EB8();
                float fadeOut = action->fn_80223EC0();
                float frames = length;
                if ((fadeIn >= 1.0f || fadeOut >= 1.0f) && frames >= 1.0f) {
                    chara->mFaceControl.StartBlink(param4, 1.0f, frames, fadeIn, fadeOut);
                    chara->mFaceControl.mUnk78 = 1;
                } else if ((atn::fn_80011220(fadeIn) < FLT_EPSILON && atn::fn_80011220(fadeOut) < FLT_EPSILON) ||
                           0.0f == frames) {
                    chara->mFaceControl.StartBlink(param4, frames, 0.0f, 3.0f, 4.0f);
                    if (frames >= 1.0f) {
                        chara->mFaceControl.mUnk78 = 1;
                    }
                } else {
                    chara->mFaceControl.StartBlink(param4, 1.0f, 0.0f, 0.0f, 0.0f);
                }
            }
        }
        break;
    }
    case 9: {
        int isFadeOut = action->GetParamInt(1);
        CharaTask* chara = actor != 0 ? actor->GetChara() : 0;
        if (chara != 0) {
            float max = chara->mUnkF98;
            float value = Clamp<float>(chara->mUnkF94, 0.0f, max);
            float rest = action->fn_80223A00() - sequence->GetUnk198();
            if (isFadeOut) {
                value = value - value / rest;
            } else {
                value = value + (max - value) / rest;
            }
            chara->mUnkF94 = (int)Clamp(value, 0.0f, max - 1.0f);
        }
        break;
    }
    }
    return 0;
}

int ActionActorWind::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START: {
        Section* section = action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        int id = section->mUnk10;
        Actor* actor = sequence->fn_80551D24().Find(id);
        atn::Model* model = actor->fn_8001296C();
        if (model != 0) {
            atn::Vector3 direction;
            direction = action->fn_80538B1C(0);
            float param3 = action->GetParamFloat(3);
            float param4 = action->GetParamFloat(4);
            model->SetPBoneForce(direction, param4, param3, action->fn_8000D3A4());
        }
        break;
    }
    case MODE_IMPORT:
        action->fn_80538FD8(0);
        break;
    }
    return 0;
}

int ActionActorMaterial::vfunc0(Action* action) {
    action->fn_805381CC();
    Section* section = action->fn_805381A4();
    Sequence* sequence = action->fn_805381CC();
    Actor* actor = sequence->fn_80551D24().Find(section->fn_80224618());
    int start = action->fn_802239F8();
    int fadeIn = action->fn_80223EB8();
    int length = action->fn_8000D3A4();
    int fadeOut = action->fn_80223EC0();
    atn::ModelBase* model = actor->fn_8001296C();
    atn::ModelChunk* chunk = model->fn_8000DD04();
    int materialNo = model->fn_8009290C(action->GetParamInt(0));
    if (materialNo >= 0) {
        int visible = action->GetParamInt(1);
        model->SetMaterialVisible(chunk->mMaterialNames[materialNo], visible);
        if (visible) {
            atn::Color goal;
            goal.a = action->GetParamFloat(2);
            goal.r = action->GetParamFloat(3);
            goal.g = action->GetParamFloat(4);
            goal.b = action->GetParamFloat(5);
            atn::Color from = actor->GetLastColor(materialNo);
            float frame = action->fn_805381CC()->GetUnk198();
            atn::Color color = ToColor(model->GetMaterialVariation(chunk->mMaterialNames[materialNo])->mUnk18);
            atn::Color color1C = ToColor(model->GetMaterialVariation(chunk->mMaterialNames[materialNo])->mUnk1C);
            atn::Color color20 = ToColor(model->GetMaterialVariation(chunk->mMaterialNames[materialNo])->mUnk20);
            float rate = 1.0f;
            if (frame <= start + fadeIn && fadeIn >= 1) {
                float rest = GetFadeInRest(action);
                if (rest > 0.0f) {
                    rate -= rest / fadeIn;
                }
                int curve = actor->mUnk140;
                rate = Manager::GetInstance()->fn_8048BD04(curve, rate);
                if (1.0f == rate) {
                    color.a = goal.a;
                    color.r = goal.r;
                    color.g = goal.g;
                    color.b = goal.b;
                } else {
                    color.a = rate * (goal.a - from.a) + from.a;
                    color.r = rate * (goal.r - from.r) + from.r;
                    color.g = rate * (goal.g - from.g) + from.g;
                    color.b = rate * (goal.b - from.b) + from.b;
                }
            }
            if (frame >= length - fadeOut && fadeOut >= 1) {
                atn::Color last;
                if (action->GetParamInt(6) != 0) {
                    last = actor->GetLastColor(materialNo);
                }
                if (action->GetParamInt(7) != 0) {
                    last = actor->GetFirstColor(materialNo);
                }
                if (frame == length) {
                    color.a = last.a;
                    color.r = last.r;
                    color.g = last.g;
                    color.b = last.b;
                } else {
                    color.a += (last.a - color.a) / fadeOut;
                    color.r += (last.r - color.r) / fadeOut;
                    color.g += (last.g - color.g) / fadeOut;
                    color.b += (last.b - color.b) / fadeOut;
                }
            }
            model->fn_80094958(chunk->mMaterialNames[materialNo], color, color20, color1C);
        }
    }
    return 0;
}

int ActionActorMaterial::vfunc1(Action* action, int mode) {
    switch (mode) {
    case MODE_START: {
        int fadeIn = action->fn_80223EB8();
        int length = action->fn_8000D3A4();
        Section* section = action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        Actor* actor = sequence->fn_80551D24().Find(section->fn_80224618());
        atn::ModelBase* model = actor->fn_8001296C();
        atn::ModelChunk* chunk = model->fn_8000DD04();
        int materialNo = model->fn_8009290C(action->GetParamInt(0));
        if (action->fn_80223EB8() > 0) {
            actor->mUnk140 = Manager::GetInstance()->fn_8048B3B8(action->GetParamInt(8));
        }
        if (actor->mUnk188) {
            actor->fn_80013558();
            actor->mUnk188 = 0;
        }
        if (materialNo >= 0) {
            atn::Material* material = model->GetMaterialVariation(chunk->mMaterialNames[materialNo]);
            if (length == 0 || fadeIn == 0) {
                atn::Color color;
                color.a = action->GetParamFloat(2);
                color.r = action->GetParamFloat(3);
                color.g = action->GetParamFloat(4);
                color.b = action->GetParamFloat(5);
                model->fn_80094958(chunk->mMaterialNames[materialNo], color, ToColor(material->mUnk20),
                            ToColor(material->mUnk1C));
            }
        }
        break;
    }
    case MODE_END:
    case MODE_STOP: {
        Section* section = action->fn_805381A4();
        Sequence* sequence = action->fn_805381CC();
        Actor* actor = sequence->fn_80551D24().Find(section->fn_80224618());
        atn::ModelBase* model = actor->fn_8001296C();
        atn::ModelChunk* chunk = model->fn_8000DD04();
        int materialNo = model->fn_8009290C(action->GetParamInt(0));
        atn::Material* material = model->GetMaterialVariation(chunk->mMaterialNames[materialNo]);
        if (materialNo >= 0) {
            int isReset = 0;
            if (action->GetParamInt(6) != 0) {
                atn::Color color = actor->GetLastColor(materialNo);
                model->fn_80094958(chunk->mMaterialNames[materialNo], color, ToColor(material->mUnk20),
                            ToColor(material->mUnk1C));
                model->SetMaterialVisible(chunk->mMaterialNames[materialNo], actor->mUnk17C[materialNo]);
                isReset = 1;
            }
            if (action->GetParamInt(7) != 0) {
                atn::Color color = actor->GetFirstColor(materialNo);
                model->fn_80094958(chunk->mMaterialNames[materialNo], color, ToColor(material->mUnk20),
                            ToColor(material->mUnk1C));
                model->SetMaterialVisible(chunk->mMaterialNames[materialNo], actor->mUnk164[materialNo]);
                actor->mUnk170[materialNo] = atn::Color(color);
                actor->mUnk17C[materialNo] = ToArgb(color);
                isReset = 1;
            }
            if (!isReset) {
                atn::Color color = ToColor(model->GetMaterialVariation(chunk->mMaterialNames[materialNo])->mUnk18);
                int visible = model->IsMaterialVisible(atn::crc32(chunk->mMaterialNames[materialNo]));
                actor->mUnk170[materialNo] = atn::Color(color);
                actor->mUnk17C[materialNo] = visible;
            }
        }
        break;
    }
    }
    return 0;
}

}  // namespace Event
