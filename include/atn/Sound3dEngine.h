#pragma once
#ifndef ATN_SOUND3DENGINE_H
#define ATN_SOUND3DENGINE_H

namespace nw4r {
namespace snd {
namespace detail {

class Sound3DEngineInterface {
public:
    virtual ~Sound3DEngineInterface() {}
};

}  // namespace detail

class Sound3DEngine : public detail::Sound3DEngineInterface {
public:
    virtual ~Sound3DEngine();

    float mField04;  // +0x04
    float mField08;  // +0x08
    float mField0C;  // +0x0C
    float mField10;  // +0x10
};

}  // namespace snd
}  // namespace nw4r

namespace atn {

struct Sound3dEngineParam;

class Sound3dEngine : public nw4r::snd::Sound3DEngine {
public:
    virtual ~Sound3dEngine();

    Sound3dEngineParam* mField14;  // +0x14
    Sound3dEngineParam* mField18;  // +0x18
};

}  // namespace atn

#endif  // ATN_SOUND3DENGINE_H
