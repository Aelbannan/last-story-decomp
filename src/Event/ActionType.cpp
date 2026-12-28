// Table of the types of actions of the event sequences, with a description of their parameters. The editor that wrote the
// sequence files used the same table. The name of the file is not known.
#include "Event/Action.h"

#include "atn/Crc.h"

// Parameters that all actions have.
static const ActionType::Param s_CommonParams[] = {
    {"name", fn_800DC880("name", 0), 28, ToParamDefault(0)},
    {"frame_start", fn_800DC880("frame_start", 0), 0, ToParamDefault(0)},
    {"frame_end", fn_800DC880("frame_end", 0), 0, ToParamDefault(0)},
    {"frame_in", fn_800DC880("frame_in", 0), 0, ToParamDefault(0)},
    {"frame_out", fn_800DC880("frame_out", 0), 0, ToParamDefault(0)},
};

static const ActionType::Selection s_EffectPlayContinueTypes[] = {
    {"再生", "play"},
    {"停止", "stop"},
};
static const ActionType::Selection s_EffectPlayContinueSlots[] = {
    {"0", "0"},
    {"1", "1"},
    {"2", "2"},
    {"3", "3"},
};
static const ActionType::Param s_EffectPlayParams[] = {
    {"id", fn_800DC880("id", 0), 16, ToParamDefault(0)},
    {"actor", fn_800DC880("actor", 0), 7, ToParamDefault(0)},
    {"node", fn_800DC880("node", 0), 19, ToParamDefault(0)},
    {"offset_x", fn_800DC880("offset_x", 0), 4, ToParamDefault(0)},
    {"offset_y", fn_800DC880("offset_y", 0), 5, ToParamDefault(0)},
    {"offset_z", fn_800DC880("offset_z", 0), 6, ToParamDefault(0)},
    {"scale", fn_800DC880("scale", 0), 1, ToParamDefault(1.0f)},
    {"fix_rot", fn_800DC880("fix_rot", 0), 2, ToParamDefault(0)},
    {"rot_x", fn_800DC880("rot_x", 0), 3, ToParamDefault(0)},
    {"rot_y", fn_800DC880("rot_y", 0), 3, ToParamDefault(0)},
    {"rot_z", fn_800DC880("rot_z", 0), 3, ToParamDefault(0)},
    {"stop", fn_800DC880("stop", 0), 2, ToParamDefault(0)},
    {"continue", fn_800DC880("continue", 0), 2, ToParamDefault(0)},
    {"continue_type", fn_800DC880("continue_type", 0), 31, ToParamDefault(0), 2, s_EffectPlayContinueTypes},
    {"continue_slot", fn_800DC880("continue_slot", 0), 31, ToParamDefault(0), 4, s_EffectPlayContinueSlots},
};

static const ActionType::Param s_AnimPlayParams[] = {
    {"id", fn_800DC880("id", 0), 21, ToParamDefault(0)},
    {"speed", fn_800DC880("speed", 0), 1, ToParamDefault(1.0f)},
    {"loop", fn_800DC880("loop", 0), 2, ToParamDefault(1)},
    {"continue", fn_800DC880("continue", 0), 2, ToParamDefault(0)},
};

static const ActionType::Param s_MessageChoiceParams[] = {
    {"id", fn_800DC880("id", 0), 17, ToParamDefault(0)},
    {"label1", fn_800DC880("label1", 0), 8, ToParamDefault(-1)},
    {"label2", fn_800DC880("label2", 0), 8, ToParamDefault(-1)},
    {"label3", fn_800DC880("label3", 0), 8, ToParamDefault(-1)},
    {"timeout", fn_800DC880("timeout", 0), 8, ToParamDefault(-1)},
};

static const ActionType::Param s_MessageWindowParams[] = {
    {"id", fn_800DC880("id", 0), 17, ToParamDefault(0)},
    {"continue", fn_800DC880("continue", 0), 2, ToParamDefault(0)},
};

static const ActionType::Selection s_MessagePrintAligns[] = {
    {"center", "center"},
    {"left", "left"},
    {"right", "right"},
};
static const ActionType::Selection s_MessagePrintLayouts[] = {
    {"bottom/center", "bottom/center"},
    {"middle/center", "middle/center"},
    {"bottom/right", "bottom/right"},
};
static const ActionType::Param s_MessagePrintParams[] = {
    {"num", fn_800DC880("num", 0), 0, ToParamDefault(0)},
    {"id", fn_800DC880("id", 0), 17, ToParamDefault(0)},
    {"pos_x", fn_800DC880("pos_x", 0), 1, ToParamDefault(0.0f)},
    {"offset", fn_800DC880("offset", 0), 1, ToParamDefault(0.0f)},
    {"layout", fn_800DC880("layout", 0), 31, ToParamDefault(0), 3, s_MessagePrintLayouts},
    {"align", fn_800DC880("align", 0), 31, ToParamDefault(0), 3, s_MessagePrintAligns},
    {"color", fn_800DC880("color", 0), 20, ToParamDefault(0xFFFFFFFFu)},
    {"continue", fn_800DC880("continue", 0), 2, ToParamDefault(0)},
};

static const ActionType::Param s_AudioSoundParams[] = {
    {"id", fn_800DC880("id", 0), 13, ToParamDefault(0)},
    {"3d", fn_800DC880("3d", 0), 2, ToParamDefault(1)},
    {"actor", fn_800DC880("actor", 0), 7, ToParamDefault(0)},
    {"node", fn_800DC880("node", 0), 19, ToParamDefault(0)},
    {"offset_x", fn_800DC880("offset_x", 0), 4, ToParamDefault(0)},
    {"offset_y", fn_800DC880("offset_y", 0), 5, ToParamDefault(0)},
    {"offset_z", fn_800DC880("offset_z", 0), 6, ToParamDefault(0)},
    {"volume", fn_800DC880("volume", 0), 1, ToParamDefault(1.0f)},
    {"reverb", fn_800DC880("reverb", 0), 1, ToParamDefault(0.0f)},
    {"pitch", fn_800DC880("pitch", 0), 1, ToParamDefault(1.0f)},
    {"forget", fn_800DC880("forget", 0), 2, ToParamDefault(1)},
    {"speaker", fn_800DC880("speaker", 0), 2, ToParamDefault(0)},
};

static const ActionType::Param s_AudioMusicParams[] = {
    {"id", fn_800DC880("id", 0), 14, ToParamDefault(0)},
    {"volume", fn_800DC880("volume", 0), 1, ToParamDefault(1.0f)},
};

static const ActionType::Selection s_AudioEnvTypes[] = {
    {"event play", "event play"},
    {"event stop", "event stop"},
    {"map ambient", "map ambient"},
    {"map 3d", "map 3d"},
    {"foot step", "foot step"},
};
static const ActionType::Selection s_AudioEnvSlots[] = {
    {"1", "1"},
    {"2", "2"},
    {"3", "3"},
    {"4", "4"},
};
static const ActionType::Param s_AudioEnvParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 5, s_AudioEnvTypes},
    {"param1", fn_800DC880("param1", 0), 34},
    {"param2", fn_800DC880("param2", 0), 34},
    {"param3", fn_800DC880("param3", 0), 34},
    {"param4", fn_800DC880("param4", 0), 34},
    {"param5", fn_800DC880("param5", 0), 34},
};

static const ActionType::Param s_AudioEnvEventPlayParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 5, s_AudioEnvTypes},
    {"slot", fn_800DC880("slot", 0), 31, ToParamDefault(0), 4, s_AudioEnvSlots},
    {"id", fn_800DC880("id", 0), 13, ToParamDefault(0)},
    {"volume", fn_800DC880("volume", 0), 1, ToParamDefault(1.0f)},
    {"reverb", fn_800DC880("reverb", 0), 1, ToParamDefault(0.0f)},
    {"pitch", fn_800DC880("pitch", 0), 1, ToParamDefault(1.0f)},
};

static const ActionType::Param s_AudioEnvEventStopParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 5, s_AudioEnvTypes},
    {"slot", fn_800DC880("slot", 0), 31, ToParamDefault(0), 4, s_AudioEnvSlots},
    {"param2", fn_800DC880("param2", 0), 40},
    {"param3", fn_800DC880("param3", 0), 40},
    {"param4", fn_800DC880("param4", 0), 40},
    {"param5", fn_800DC880("param5", 0), 40},
};

static const ActionType::Param s_AudioEnvMapAmbientParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 5, s_AudioEnvTypes},
    {"enable", fn_800DC880("enable", 0), 2, ToParamDefault(1)},
    {"param2", fn_800DC880("param2", 0), 40},
    {"param3", fn_800DC880("param3", 0), 40},
    {"param4", fn_800DC880("param4", 0), 40},
    {"param5", fn_800DC880("param5", 0), 40},
};

static const ActionType::Param s_AudioEnvMap3dParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 5, s_AudioEnvTypes},
    {"enable", fn_800DC880("enable", 0), 2, ToParamDefault(1)},
    {"param2", fn_800DC880("param2", 0), 40},
    {"param3", fn_800DC880("param3", 0), 40},
    {"param4", fn_800DC880("param4", 0), 40},
    {"param5", fn_800DC880("param5", 0), 40},
};

static const ActionType::Param s_AudioEnvFootStepParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 5, s_AudioEnvTypes},
    {"enable", fn_800DC880("enable", 0), 2, ToParamDefault(1)},
    {"param2", fn_800DC880("param2", 0), 40},
    {"param3", fn_800DC880("param3", 0), 40},
    {"param4", fn_800DC880("param4", 0), 40},
    {"param5", fn_800DC880("param5", 0), 40},
};

static const ActionType::Param* s_AudioEnvVariants[] = {
    s_AudioEnvEventPlayParams,
    s_AudioEnvEventStopParams,
    s_AudioEnvMapAmbientParams,
    s_AudioEnvMap3dParams,
    s_AudioEnvFootStepParams,
};

static const ActionType::Param s_AudioEffectParams[] = {
    {"reverb", fn_800DC880("reverb", 0), 15, ToParamDefault(1)},
};

static const ActionType::Param s_AudioVoiceParams[] = {
    {"id", fn_800DC880("id", 0), 13, ToParamDefault(0)},
    {"3d", fn_800DC880("3d", 0), 2, ToParamDefault(0)},
    {"actor", fn_800DC880("actor", 0), 7, ToParamDefault(0)},
    {"node", fn_800DC880("node", 0), 19, ToParamDefault(0)},
    {"offset_x", fn_800DC880("offset_x", 0), 4, ToParamDefault(0)},
    {"offset_y", fn_800DC880("offset_y", 0), 5, ToParamDefault(0)},
    {"offset_z", fn_800DC880("offset_z", 0), 6, ToParamDefault(0)},
    {"volume", fn_800DC880("volume", 0), 1, ToParamDefault(1.0f)},
    {"reverb", fn_800DC880("reverb", 0), 1, ToParamDefault(0.0f)},
    {"pitch", fn_800DC880("pitch", 0), 1, ToParamDefault(1.0f)},
    {"forget", fn_800DC880("forget", 0), 2, ToParamDefault(1)},
    {"lips", fn_800DC880("lips", 0), 2, ToParamDefault(1)},
};

static const ActionType::Selection s_AudioMultiTypes[] = {
    {"play", "play"},
    {"stop", "stop"},
};
static const ActionType::Param s_AudioMultiParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 2, s_AudioMultiTypes},
    {"param1", fn_800DC880("param1", 0), 34},
    {"param2", fn_800DC880("param2", 0), 34},
    {"param3", fn_800DC880("param3", 0), 34},
    {"param4", fn_800DC880("param4", 0), 34},
    {"param5", fn_800DC880("param5", 0), 34},
    {"param6", fn_800DC880("param6", 0), 34},
};

static const ActionType::Param s_AudioMultiPlayParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 2, s_AudioMultiTypes},
    {"id", fn_800DC880("id", 0), 13, ToParamDefault(0)},
    {"volume", fn_800DC880("volume", 0), 1, ToParamDefault(1.0f)},
    {"stopBgm", fn_800DC880("stopBgm", 0), 2, ToParamDefault(0)},
    {"stop2d", fn_800DC880("stop2d", 0), 2, ToParamDefault(0)},
    {"stop3d", fn_800DC880("stop3d", 0), 2, ToParamDefault(0)},
    {"stopStep", fn_800DC880("stopStep", 0), 2, ToParamDefault(0)},
};

static const ActionType::Param s_AudioMultiStopParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 2, s_AudioMultiTypes},
    {"param1", fn_800DC880("param1", 0), 40},
    {"param2", fn_800DC880("param2", 0), 40},
    {"param3", fn_800DC880("param3", 0), 40},
    {"param4", fn_800DC880("param4", 0), 40},
    {"param5", fn_800DC880("param5", 0), 40},
    {"param6", fn_800DC880("param6", 0), 40},
};

static const ActionType::Param* s_AudioMultiVariants[] = {
    s_AudioMultiPlayParams,
    s_AudioMultiStopParams,
};

static const ActionType::Selection s_MoviePlaySizes[] = {
    {"full screen", "full screen"},
    {"center", "center"},
    {"fit width", "fit width"},
};
static const ActionType::Param s_MoviePlayParams[] = {
    {"movie", fn_800DC880("movie", 0), 11, ToParamDefault(0)},
    {"size", fn_800DC880("size", 0), 31, ToParamDefault(0), 3, s_MoviePlaySizes},
    {"loop", fn_800DC880("loop", 0), 2, ToParamDefault(0)},
    {"volume", fn_800DC880("volume", 0), 1, ToParamDefault(1.0f)},
};

static const ActionType::Selection s_CheckTypes[] = {
    {"jump", "jump"},
    {"target", "target"},
    {"key press", "key press"},
    {"pad motion", "pad motion"},
};
static const ActionType::Param s_CheckParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 4, s_CheckTypes},
    {"param1", fn_800DC880("param1", 0), 34},
    {"param2", fn_800DC880("param2", 0), 34},
    {"param3", fn_800DC880("param3", 0), 34},
    {"param4", fn_800DC880("param4", 0), 34},
    {"param5", fn_800DC880("param5", 0), 34},
    {"param6", fn_800DC880("param6", 0), 34},
    {"param7", fn_800DC880("param7", 0), 34},
    {"param8", fn_800DC880("param8", 0), 34},
};

static const ActionType::Param s_CheckJumpParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 4, s_CheckTypes},
    {"label", fn_800DC880("label", 0), 8, ToParamDefault(-1)},
    {"param2", fn_800DC880("param2", 0), 40},
    {"param3", fn_800DC880("param3", 0), 40},
    {"param4", fn_800DC880("param4", 0), 40},
    {"param5", fn_800DC880("param5", 0), 40},
    {"param6", fn_800DC880("param6", 0), 40},
    {"param7", fn_800DC880("param7", 0), 40},
    {"param8", fn_800DC880("param8", 0), 40},
};

static const ActionType::Param s_CheckTargetParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 4, s_CheckTypes},
    {"label", fn_800DC880("label", 0), 8, ToParamDefault(-1)},
    {"target_actor", fn_800DC880("target_actor", 0), 7, ToParamDefault(0)},
    {"target_node", fn_800DC880("target_node", 0), 19, ToParamDefault(0)},
    {"target_offset_x", fn_800DC880("target_offset_x", 0), 4, ToParamDefault(0.0f)},
    {"target_offset_y", fn_800DC880("target_offset_y", 0), 5, ToParamDefault(0.0f)},
    {"target_offset_z", fn_800DC880("target_offset_z", 0), 6, ToParamDefault(0.0f)},
    {"radius", fn_800DC880("radius", 0), 1, ToParamDefault(10.0f)},
    {"param8", fn_800DC880("param8", 0), 40},
};

static const ActionType::Selection s_CheckActions[] = {
    {"press count", "press count"},
    {"press timer", "press timer"},
    {"release count", "release count"},
    {"release timer", "release timer"},
    {"hold count", "hold count"},
};
static const ActionType::Param s_CheckKeyPressParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 4, s_CheckTypes},
    {"key", fn_800DC880("key", 0), 18, ToParamDefault(0)},
    {"action", fn_800DC880("action", 0), 31, ToParamDefault(0), 5, s_CheckActions},
    {"count", fn_800DC880("count", 0), 0, ToParamDefault(0)},
    {"timer", fn_800DC880("timer", 0), 0, ToParamDefault(0)},
    {"label", fn_800DC880("label", 0), 8, ToParamDefault(-1)},
    {"failure", fn_800DC880("failure", 0), 2, ToParamDefault(0)},
    {"param7", fn_800DC880("param7", 0), 40},
    {"param8", fn_800DC880("param8", 0), 40},
};

static const ActionType::Selection s_CheckSources[] = {
    {"wiimote_x", "wiimote_x"},
    {"wiimote_y", "wiimote_y"},
    {"wiimote_z", "wiimote_z"},
    {"nunchuk_x", "nunchuk_x"},
    {"nunchuk_y", "nunchuk_y"},
    {"nunchuk_z", "nunchuk_z"},
};
static const ActionType::Selection s_CheckOperators[] = {
    {"sign_change", "sign_change"},
};
static const ActionType::Param s_CheckPadMotionParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 4, s_CheckTypes},
    {"source", fn_800DC880("source", 0), 31, ToParamDefault(0), 6, s_CheckSources},
    {"operator", fn_800DC880("operator", 0), 31, ToParamDefault(0), 1, s_CheckOperators},
    {"count", fn_800DC880("count", 0), 0, ToParamDefault(0)},
    {"timer", fn_800DC880("timer", 0), 0, ToParamDefault(0)},
    {"label", fn_800DC880("label", 0), 8, ToParamDefault(-1)},
    {"failure", fn_800DC880("failure", 0), 2, ToParamDefault(0)},
    {"param7", fn_800DC880("param7", 0), 40},
    {"param8", fn_800DC880("param8", 0), 40},
};

static const ActionType::Param* s_CheckVariants[] = {
    s_CheckJumpParams,
    s_CheckTargetParams,
    s_CheckKeyPressParams,
    s_CheckPadMotionParams,
};

static const ActionType::Selection s_NotifyOperators[] = {
    {"set", "set"},
    {"add", "add"},
    {"substract", "substract"},
    {"multiply", "multiply"},
    {"divide", "divide"},
};
static const ActionType::Param s_NotifyParams[] = {
    {"operator", fn_800DC880("operator", 0), 31, ToParamDefault(0), 5, s_NotifyOperators},
    {"value", fn_800DC880("value", 0), 0, ToParamDefault(0)},
};

static const ActionType::Param s_GodRayParams[] = {
    {"color", fn_800DC880("color", 0), 20, ToParamDefault(0xFFFFFFFFu)},
    {"blur", fn_800DC880("blur", 0), 1, ToParamDefault(-3.0f)},
};

static const ActionType::Param s_LightSunParams[] = {
    {"area", fn_800DC880("area", 0), 24, ToParamDefault(-1)},
    {"light", fn_800DC880("light", 0), 0, ToParamDefault(0)},
    {"dir_x", fn_800DC880("dir_x", 0), 1, ToParamDefault(-0.5774f)},
    {"dir_y", fn_800DC880("dir_y", 0), 1, ToParamDefault(-0.5774f)},
    {"dir_z", fn_800DC880("dir_z", 0), 1, ToParamDefault(-0.5774f)},
    {"color", fn_800DC880("color", 0), 20, ToParamDefault(0xFFFFFFFFu)},
};

static const ActionType::Param s_LightAmbientParams[] = {
    {"area", fn_800DC880("area", 0), 24, ToParamDefault(-1)},
    {"color", fn_800DC880("color", 0), 20, ToParamDefault(0xFFFFFFFFu)},
};

static const ActionType::Param s_LightSpotParams[] = {
    {"target_actor", fn_800DC880("target_actor", 0), 7, ToParamDefault(0)},
    {"target_node", fn_800DC880("target_node", 0), 19, ToParamDefault(0)},
    {"target_offset_x", fn_800DC880("target_offset_x", 0), 4, ToParamDefault(0.0f)},
    {"target_offset_y", fn_800DC880("target_offset_y", 0), 5, ToParamDefault(0.0f)},
    {"target_offset_z", fn_800DC880("target_offset_z", 0), 6, ToParamDefault(0.0f)},
    {"size", fn_800DC880("size", 0), 1, ToParamDefault(0.0f)},
};

static const ActionType::Selection s_LightPointNumbers[] = {
    {"0", "0"},
    {"1", "1"},
};
static const ActionType::Param s_LightPointParams[] = {
    {"number", fn_800DC880("number", 0), 31, ToParamDefault(0), 2, s_LightPointNumbers},
    {"target_actor", fn_800DC880("target_actor", 0), 7, ToParamDefault(0)},
    {"target_node", fn_800DC880("target_node", 0), 19, ToParamDefault(0)},
    {"target_offset_x", fn_800DC880("target_offset_x", 0), 4, ToParamDefault(0.0f)},
    {"target_offset_y", fn_800DC880("target_offset_y", 0), 5, ToParamDefault(0.0f)},
    {"target_offset_z", fn_800DC880("target_offset_z", 0), 6, ToParamDefault(0.0f)},
    {"radius", fn_800DC880("radius", 0), 1, ToParamDefault(0.0f)},
    {"color", fn_800DC880("color", 0), 20, ToParamDefault(0xFFFFFFFFu)},
};

static const ActionType::Param s_LightSpot2Params[] = {
    {"target_actor", fn_800DC880("target_actor", 0), 7, ToParamDefault(0)},
    {"target_node", fn_800DC880("target_node", 0), 19, ToParamDefault(0)},
    {"target_offset_x", fn_800DC880("target_offset_x", 0), 4, ToParamDefault(0.0f)},
    {"target_offset_y", fn_800DC880("target_offset_y", 0), 5, ToParamDefault(0.0f)},
    {"target_offset_z", fn_800DC880("target_offset_z", 0), 6, ToParamDefault(0.0f)},
    {"dir_x", fn_800DC880("dir_x", 0), 1, ToParamDefault(0.0f)},
    {"dir_y", fn_800DC880("dir_y", 0), 1, ToParamDefault(1.0f)},
    {"dir_z", fn_800DC880("dir_z", 0), 1, ToParamDefault(0.0f)},
    {"length", fn_800DC880("length", 0), 1, ToParamDefault(200.0f)},
    {"angle", fn_800DC880("angle", 0), 1, ToParamDefault(100.0f)},
    {"color", fn_800DC880("color", 0), 20, ToParamDefault(0xFFFFFFFFu)},
};

static const ActionType::Param s_LightSurroundParams[] = {
    {"color", fn_800DC880("color", 0), 20, ToParamDefault(0xFFFFFFFFu)},
};

static const ActionType::Selection s_BrightnessLevels[] = {
    {"普通", "SCALE_1"},
    {"やや明るい", "SCALE_2"},
    {"明るい", "SCALE_4"},
    {"暗い", "DIVIDE_2"},
};
static const ActionType::Param s_BrightnessParams[] = {
    {"brightness", fn_800DC880("brightness", 0), 31, ToParamDefault(0), 4, s_BrightnessLevels},
};

static const ActionType::Selection s_ColorMatrixPresets[] = {
    {"custom", "custom"},
    {"default", "default"},
    {"grayscale", "grayscale"},
    {"sepia", "sepia"},
    {"negative", "negative"},
    {"brightness -0.5", "brightness -0.5"},
    {"brightness -0.2", "brightness -0.2"},
    {"brightness +0.2", "brightness +0.2"},
    {"brightness +0.5", "brightness +0.5"},
    {"constrast -0.5", "constrast -0.5"},
    {"constrast -0.2", "constrast -0.2"},
    {"constrast +1.2", "constrast +1.2"},
    {"constrast +2.0", "constrast +2.0"},
};
static const ActionType::Param s_ColorMatrixParams[] = {
    {"preset", fn_800DC880("preset", 0), 31, ToParamDefault(0), 13, s_ColorMatrixPresets},
    {"r_r", fn_800DC880("r_r", 0), 1, ToParamDefault(1.0f)},
    {"r_g", fn_800DC880("r_g", 0), 1, ToParamDefault(0.0f)},
    {"r_b", fn_800DC880("r_b", 0), 1, ToParamDefault(0.0f)},
    {"g_r", fn_800DC880("g_r", 0), 1, ToParamDefault(0.0f)},
    {"g_g", fn_800DC880("g_g", 0), 1, ToParamDefault(1.0f)},
    {"g_b", fn_800DC880("g_b", 0), 1, ToParamDefault(0.0f)},
    {"b_r", fn_800DC880("b_r", 0), 1, ToParamDefault(0.0f)},
    {"b_g", fn_800DC880("b_g", 0), 1, ToParamDefault(0.0f)},
    {"b_b", fn_800DC880("b_b", 0), 1, ToParamDefault(1.0f)},
    {"r_add", fn_800DC880("r_add", 0), 1, ToParamDefault(0.0f)},
    {"g_add", fn_800DC880("g_add", 0), 1, ToParamDefault(0.0f)},
    {"b_add", fn_800DC880("b_add", 0), 1, ToParamDefault(0.0f)},
};

static const ActionType::Selection s_ColorGradationNumbers[] = {
    {"0", "0"},
    {"1", "1"},
};
static const ActionType::Param s_ColorGradationParams[] = {
    {"enable", fn_800DC880("enable", 0), 2, ToParamDefault(1)},
    {"number", fn_800DC880("number", 0), 31, ToParamDefault(0), 2, s_ColorGradationNumbers},
    {"pos_x", fn_800DC880("pos_x", 0), 1, ToParamDefault(320.0f)},
    {"pos_y", fn_800DC880("pos_y", 0), 1, ToParamDefault(240.0f)},
    {"width", fn_800DC880("width", 0), 1, ToParamDefault(640.0f)},
    {"height", fn_800DC880("height", 0), 1, ToParamDefault(480.0f)},
    {"rotation", fn_800DC880("rotation", 0), 1, ToParamDefault(0.0f)},
    {"color", fn_800DC880("color", 0), 20, ToParamDefault(0xFF000000u)},
    {"ratio", fn_800DC880("ratio", 0), 1, ToParamDefault(0.8f)},
};

static const ActionType::Param s_LocatorHideParams[] = {
    {"loc_01", fn_800DC880("loc_01", 0), 25, ToParamDefault(-1)},
    {"loc_02", fn_800DC880("loc_02", 0), 25, ToParamDefault(-1)},
    {"loc_03", fn_800DC880("loc_03", 0), 25, ToParamDefault(-1)},
    {"loc_04", fn_800DC880("loc_04", 0), 25, ToParamDefault(-1)},
    {"loc_05", fn_800DC880("loc_05", 0), 25, ToParamDefault(-1)},
    {"loc_06", fn_800DC880("loc_06", 0), 25, ToParamDefault(-1)},
    {"loc_07", fn_800DC880("loc_07", 0), 25, ToParamDefault(-1)},
    {"loc_08", fn_800DC880("loc_08", 0), 25, ToParamDefault(-1)},
    {"loc_09", fn_800DC880("loc_09", 0), 25, ToParamDefault(-1)},
    {"loc_10", fn_800DC880("loc_10", 0), 25, ToParamDefault(-1)},
    {"loc_11", fn_800DC880("loc_11", 0), 25, ToParamDefault(-1)},
    {"loc_12", fn_800DC880("loc_12", 0), 25, ToParamDefault(-1)},
};

static const ActionType::Param s_MapReflectParams[] = {
    {"reflect", fn_800DC880("reflect", 0), 2, ToParamDefault(0)},
};

static const ActionType::Param s_SettingParams[] = {
    {"speed", fn_800DC880("speed", 0), 1, ToParamDefault(1.0f)},
};

static const ActionType::Param s_AdjustParams[] = {
    {"apply_abbreviation", fn_800DC880("apply_abbreviation", 0), 2, ToParamDefault(0)},
};

static const ActionType::Selection s_CameraModeModes[] = {
    {"target", "target"},
    {"firstPerson", "firstPerson"},
    {"zoom", "zoom"},
    {"gameplay", "gameplay"},
    {"path", "path"},
    {"movable", "movable"},
};
static const ActionType::Selection s_CameraModeTransitions[] = {
    {"none", "none"},
    {"linear", "linear"},
    {"distance", "distance"},
    {"angular", "angular"},
};
static const ActionType::Param s_CameraModeParams[] = {
    {"mode", fn_800DC880("mode", 0), 31, ToParamDefault(0), 6, s_CameraModeModes},
    {"transition", fn_800DC880("transition", 0), 31, ToParamDefault(0), 4, s_CameraModeTransitions},
    {"trans_curve", fn_800DC880("trans_curve", 0), 27, ToParamDefault(0)},
    {"param1", fn_800DC880("param1", 0), 34},
    {"param2", fn_800DC880("param2", 0), 34},
    {"param3", fn_800DC880("param3", 0), 34},
    {"param4", fn_800DC880("param4", 0), 34},
    {"param5", fn_800DC880("param5", 0), 34},
    {"param6", fn_800DC880("param6", 0), 34},
    {"param7", fn_800DC880("param7", 0), 34},
    {"param8", fn_800DC880("param8", 0), 34},
    {"param9", fn_800DC880("param9", 0), 34},
    {"param10", fn_800DC880("param10", 0), 34},
    {"param11", fn_800DC880("param11", 0), 34},
    {"param12", fn_800DC880("param12", 0), 34},
    {"param13", fn_800DC880("param13", 0), 34},
};

static const ActionType::Param s_CameraModeTargetParams[] = {
    {"mode", fn_800DC880("mode", 0), 31, ToParamDefault(0), 6, s_CameraModeModes},
    {"transition", fn_800DC880("transition", 0), 31, ToParamDefault(0), 4, s_CameraModeTransitions},
    {"trans_curve", fn_800DC880("trans_curve", 0), 27, ToParamDefault(0)},
    {"position_actor", fn_800DC880("position_actor", 0), 7, ToParamDefault(0)},
    {"position_node", fn_800DC880("position_node", 0), 19, ToParamDefault(0)},
    {"position_offset_x", fn_800DC880("position_offset_x", 0), 4, ToParamDefault(0.0f)},
    {"position_offset_y", fn_800DC880("position_offset_y", 0), 5, ToParamDefault(0.0f)},
    {"position_offset_z", fn_800DC880("position_offset_z", 0), 6, ToParamDefault(0.0f)},
    {"target_actor", fn_800DC880("target_actor", 0), 7, ToParamDefault(0)},
    {"target_node", fn_800DC880("target_node", 0), 19, ToParamDefault(0)},
    {"target_offset_x", fn_800DC880("target_offset_x", 0), 4, ToParamDefault(0.0f)},
    {"target_offset_y", fn_800DC880("target_offset_y", 0), 5, ToParamDefault(0.0f)},
    {"target_offset_z", fn_800DC880("target_offset_z", 0), 6, ToParamDefault(0.0f)},
    {"rotation_z", fn_800DC880("rotation_z", 0), 3, ToParamDefault(0.0f)},
    {"no_reset", fn_800DC880("no_reset", 0), 2, ToParamDefault(0)},
    {"movement", fn_800DC880("movement", 0), 27, ToParamDefault(0)},
};

static const ActionType::Param s_CameraModeFirstPersonParams[] = {
    {"mode", fn_800DC880("mode", 0), 31, ToParamDefault(0), 6, s_CameraModeModes},
    {"transition", fn_800DC880("transition", 0), 31, ToParamDefault(0), 4, s_CameraModeTransitions},
    {"trans_curve", fn_800DC880("trans_curve", 0), 27, ToParamDefault(0)},
    {"position_actor", fn_800DC880("position_actor", 0), 7, ToParamDefault(0)},
    {"position_node", fn_800DC880("position_node", 0), 19, ToParamDefault(0)},
    {"position_offset_x", fn_800DC880("position_offset_x", 0), 4, ToParamDefault(0.0f)},
    {"position_offset_y", fn_800DC880("position_offset_y", 0), 5, ToParamDefault(0.0f)},
    {"position_offset_z", fn_800DC880("position_offset_z", 0), 6, ToParamDefault(0.0f)},
    {"limit_x", fn_800DC880("limit_x", 0), 3, ToParamDefault(80.0f)},
    {"limit_z", fn_800DC880("limit_z", 0), 3, ToParamDefault(120.0f)},
    {"noflash", fn_800DC880("noflash", 0), 2, ToParamDefault(0)},
    {"continue", fn_800DC880("continue", 0), 2, ToParamDefault(0)},
    {"no_reset", fn_800DC880("no_reset", 0), 2, ToParamDefault(0)},
    {"ap_head", fn_800DC880("ap_head", 0), 2, ToParamDefault(0)},
    {"param12", fn_800DC880("param12", 0), 40},
    {"param13", fn_800DC880("param13", 0), 40},
};

static const ActionType::Param s_CameraModeZoomParams[] = {
    {"mode", fn_800DC880("mode", 0), 31, ToParamDefault(0), 6, s_CameraModeModes},
    {"transition", fn_800DC880("transition", 0), 31, ToParamDefault(0), 4, s_CameraModeTransitions},
    {"trans_curve", fn_800DC880("trans_curve", 0), 27, ToParamDefault(0)},
    {"target_actor", fn_800DC880("target_actor", 0), 7, ToParamDefault(0)},
    {"target_node", fn_800DC880("target_node", 0), 19, ToParamDefault(0)},
    {"target_offset_x", fn_800DC880("target_offset_x", 0), 4, ToParamDefault(0.0f)},
    {"target_offset_y", fn_800DC880("target_offset_y", 0), 5, ToParamDefault(0.0f)},
    {"target_offset_z", fn_800DC880("target_offset_z", 0), 6, ToParamDefault(0.0f)},
    {"rotation_z", fn_800DC880("rotation_z", 0), 3, ToParamDefault(0.0f)},
    {"distance", fn_800DC880("distance", 0), 1, ToParamDefault(1.0f)},
    {"no_reset", fn_800DC880("no_reset", 0), 2, ToParamDefault(0)},
    {"param9", fn_800DC880("param9", 0), 40},
    {"param10", fn_800DC880("param10", 0), 40},
    {"param11", fn_800DC880("param11", 0), 40},
    {"param12", fn_800DC880("param12", 0), 40},
    {"param13", fn_800DC880("param13", 0), 40},
};

static const ActionType::Param s_CameraModeGameplayParams[] = {
    {"mode", fn_800DC880("mode", 0), 31, ToParamDefault(0), 6, s_CameraModeModes},
    {"transition", fn_800DC880("transition", 0), 31, ToParamDefault(0), 4, s_CameraModeTransitions},
    {"trans_curve", fn_800DC880("trans_curve", 0), 27, ToParamDefault(0)},
    {"no_reset", fn_800DC880("no_reset", 0), 2, ToParamDefault(0)},
    {"param2", fn_800DC880("param2", 0), 40},
    {"param3", fn_800DC880("param3", 0), 40},
    {"param4", fn_800DC880("param4", 0), 40},
    {"param5", fn_800DC880("param5", 0), 40},
    {"param6", fn_800DC880("param6", 0), 40},
    {"param7", fn_800DC880("param7", 0), 40},
    {"param8", fn_800DC880("param8", 0), 40},
    {"param9", fn_800DC880("param9", 0), 40},
    {"param10", fn_800DC880("param10", 0), 40},
    {"param11", fn_800DC880("param11", 0), 40},
    {"param12", fn_800DC880("param12", 0), 40},
    {"param13", fn_800DC880("param13", 0), 40},
};

static const ActionType::Param s_CameraModePathParams[] = {
    {"mode", fn_800DC880("mode", 0), 31, ToParamDefault(0), 6, s_CameraModeModes},
    {"transition", fn_800DC880("transition", 0), 31, ToParamDefault(0), 4, s_CameraModeTransitions},
    {"trans_curve", fn_800DC880("trans_curve", 0), 27, ToParamDefault(0)},
    {"pos_path", fn_800DC880("pos_path", 0), 12, ToParamDefault(-1)},
    {"tar_path", fn_800DC880("tar_path", 0), 12, ToParamDefault(-1)},
    {"target_actor", fn_800DC880("target_actor", 0), 7, ToParamDefault(0)},
    {"target_node", fn_800DC880("target_node", 0), 19, ToParamDefault(0)},
    {"target_offset_x", fn_800DC880("target_offset_x", 0), 4, ToParamDefault(0.0f)},
    {"target_offset_y", fn_800DC880("target_offset_y", 0), 5, ToParamDefault(0.0f)},
    {"target_offset_z", fn_800DC880("target_offset_z", 0), 6, ToParamDefault(0.0f)},
    {"rotation_z", fn_800DC880("rotation_z", 0), 3, ToParamDefault(0.0f)},
    {"movement", fn_800DC880("movement", 0), 27, ToParamDefault(0)},
    {"no_reset", fn_800DC880("no_reset", 0), 2, ToParamDefault(0)},
    {"param11", fn_800DC880("param11", 0), 40},
    {"param12", fn_800DC880("param12", 0), 40},
    {"param13", fn_800DC880("param13", 0), 40},
};

static const ActionType::Param s_CameraModeMovableParams[] = {
    {"mode", fn_800DC880("mode", 0), 31, ToParamDefault(0), 6, s_CameraModeModes},
    {"transition", fn_800DC880("transition", 0), 31, ToParamDefault(0), 4, s_CameraModeTransitions},
    {"trans_curve", fn_800DC880("trans_curve", 0), 27, ToParamDefault(0)},
    {"pos_path", fn_800DC880("pos_path", 0), 12, ToParamDefault(-1)},
    {"tar_path", fn_800DC880("tar_path", 0), 12, ToParamDefault(-1)},
    {"target_actor", fn_800DC880("target_actor", 0), 7, ToParamDefault(0)},
    {"target_node", fn_800DC880("target_node", 0), 19, ToParamDefault(0)},
    {"target_offset_x", fn_800DC880("target_offset_x", 0), 4, ToParamDefault(0.0f)},
    {"target_offset_y", fn_800DC880("target_offset_y", 0), 5, ToParamDefault(0.0f)},
    {"target_offset_z", fn_800DC880("target_offset_z", 0), 6, ToParamDefault(0.0f)},
    {"rotation_z", fn_800DC880("rotation_z", 0), 3, ToParamDefault(0.0f)},
    {"movement", fn_800DC880("movement", 0), 27, ToParamDefault(0)},
    {"speed", fn_800DC880("speed", 0), 1, ToParamDefault(1.0f)},
    {"start", fn_800DC880("start", 0), 1, ToParamDefault(0.5f)},
    {"no_reset", fn_800DC880("no_reset", 0), 2, ToParamDefault(0)},
    {"param13", fn_800DC880("param13", 0), 40},
};

static const ActionType::Param* s_CameraModeVariants[] = {
    s_CameraModeTargetParams,
    s_CameraModeFirstPersonParams,
    s_CameraModeZoomParams,
    s_CameraModeGameplayParams,
    s_CameraModePathParams,
    s_CameraModeMovableParams,
};

static const ActionType::Selection s_CameraEffectTypes[] = {
    {"blur", "blur"},
    {"bloom", "bloom"},
    {"fog", "fog"},
    {"capture fade", "fade"},
    {"damage", "damage"},
    {"rain", "rain"},
    {"haze", "haze"},
    {"color fade", "color fade"},
};
static const ActionType::Param s_CameraEffectParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 8, s_CameraEffectTypes},
    {"param1", fn_800DC880("param1", 0), 34},
    {"param2", fn_800DC880("param2", 0), 34},
    {"param3", fn_800DC880("param3", 0), 34},
    {"param4", fn_800DC880("param4", 0), 34},
    {"param5", fn_800DC880("param5", 0), 34},
    {"param6", fn_800DC880("param6", 0), 34},
    {"param7", fn_800DC880("param7", 0), 34},
    {"param8", fn_800DC880("param8", 0), 34},
    {"param9", fn_800DC880("param9", 0), 34},
    {"param10", fn_800DC880("param10", 0), 34},
    {"param11", fn_800DC880("param11", 0), 34},
    {"param12", fn_800DC880("param12", 0), 34},
    {"param13", fn_800DC880("param13", 0), 34},
    {"param14", fn_800DC880("param14", 0), 34},
};

static const ActionType::Param s_CameraEffectBlurParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 8, s_CameraEffectTypes},
    {"blur", fn_800DC880("blur", 0), 2, ToParamDefault(0)},
    {"scale", fn_800DC880("scale", 0), 1, ToParamDefault(1.0f)},
    {"shift", fn_800DC880("shift", 0), 1, ToParamDefault(0.0f)},
    {"param4", fn_800DC880("param4", 0), 40},
    {"param5", fn_800DC880("param5", 0), 40},
    {"param6", fn_800DC880("param6", 0), 40},
    {"param7", fn_800DC880("param7", 0), 40},
    {"param8", fn_800DC880("param8", 0), 40},
    {"param9", fn_800DC880("param9", 0), 40},
    {"param10", fn_800DC880("param10", 0), 40},
    {"param11", fn_800DC880("param11", 0), 40},
    {"param12", fn_800DC880("param12", 0), 40},
    {"param13", fn_800DC880("param13", 0), 40},
    {"param14", fn_800DC880("param14", 0), 40},
};

static const ActionType::Selection s_CameraEffectBiases[] = {
    {"0", "ZERO"},
    {"1", "ADDHALF"},
    {"2", "SUBHALF"},
};
static const ActionType::Selection s_CameraEffectScales[] = {
    {"0", "SCALE_1"},
    {"1", "SCALE_2"},
    {"2", "SCALE_4"},
    {"3", "DIVIDE_2"},
};
static const ActionType::Param s_CameraEffectBloomParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 8, s_CameraEffectTypes},
    {"bloom", fn_800DC880("bloom", 0), 2, ToParamDefault(0)},
    {"color", fn_800DC880("color", 0), 20, ToParamDefault(0xFFFFFFFFu)},
    {"bias1", fn_800DC880("bias1", 0), 31, ToParamDefault(0), 3, s_CameraEffectBiases},
    {"bias2", fn_800DC880("bias2", 0), 31, ToParamDefault(0), 3, s_CameraEffectBiases},
    {"bias3", fn_800DC880("bias3", 0), 31, ToParamDefault(0), 3, s_CameraEffectBiases},
    {"scale1", fn_800DC880("scale1", 0), 31, ToParamDefault(0), 4, s_CameraEffectScales},
    {"scale2", fn_800DC880("scale2", 0), 31, ToParamDefault(0), 4, s_CameraEffectScales},
    {"scale3", fn_800DC880("scale3", 0), 31, ToParamDefault(0), 4, s_CameraEffectScales},
    {"strength", fn_800DC880("strength", 0), 0, ToParamDefault(1)},
    {"param10", fn_800DC880("param10", 0), 40},
    {"param11", fn_800DC880("param11", 0), 40},
    {"param12", fn_800DC880("param12", 0), 40},
    {"param13", fn_800DC880("param13", 0), 40},
    {"param14", fn_800DC880("param14", 0), 40},
};

static const ActionType::Selection s_CameraEffectFogModes[] = {
    {"linear", "linear"},
    {"exponential", "exponential"},
    {"exponential2", "exponential2"},
    {"reverse exp", "reverse exp"},
    {"reverse exp 2", "reverse exp 2"},
};
static const ActionType::Param s_CameraEffectFogParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 8, s_CameraEffectTypes},
    {"fog_enable", fn_800DC880("fog_enable", 0), 2, ToParamDefault(0)},
    {"fog_mode", fn_800DC880("fog_mode", 0), 31, ToParamDefault(0), 5, s_CameraEffectFogModes},
    {"fog_start", fn_800DC880("fog_start", 0), 1, ToParamDefault(600.0f)},
    {"fog_end", fn_800DC880("fog_end", 0), 1, ToParamDefault(1000.0f)},
    {"fog_colot", fn_800DC880("fog_colot", 0), 20, ToParamDefault(0xFFFFFFFFu)},
    {"param6", fn_800DC880("param6", 0), 40},
    {"param7", fn_800DC880("param7", 0), 40},
    {"param8", fn_800DC880("param8", 0), 40},
    {"param9", fn_800DC880("param9", 0), 40},
    {"param10", fn_800DC880("param10", 0), 40},
    {"param11", fn_800DC880("param11", 0), 40},
    {"param12", fn_800DC880("param12", 0), 40},
    {"param13", fn_800DC880("param13", 0), 40},
    {"param14", fn_800DC880("param14", 0), 40},
};

static const ActionType::Param s_CameraEffectFadeParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 8, s_CameraEffectTypes},
    {"param1", fn_800DC880("param1", 0), 40},
    {"param2", fn_800DC880("param2", 0), 40},
    {"param3", fn_800DC880("param3", 0), 40},
    {"param4", fn_800DC880("param4", 0), 40},
    {"param5", fn_800DC880("param5", 0), 40},
    {"param6", fn_800DC880("param6", 0), 40},
    {"param7", fn_800DC880("param7", 0), 40},
    {"param8", fn_800DC880("param8", 0), 40},
    {"param9", fn_800DC880("param9", 0), 40},
    {"param10", fn_800DC880("param10", 0), 40},
    {"param11", fn_800DC880("param11", 0), 40},
    {"param12", fn_800DC880("param12", 0), 40},
    {"param13", fn_800DC880("param13", 0), 40},
    {"param14", fn_800DC880("param14", 0), 40},
};

static const ActionType::Param s_CameraEffectDamageParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 8, s_CameraEffectTypes},
    {"color", fn_800DC880("color", 0), 20, ToParamDefault(0xFFFFFFFFu)},
    {"angle", fn_800DC880("angle", 0), 3, ToParamDefault(0.0f)},
    {"scale", fn_800DC880("scale", 0), 1, ToParamDefault(0.0f)},
    {"zoom", fn_800DC880("zoom", 0), 1, ToParamDefault(0.0f)},
    {"param5", fn_800DC880("param5", 0), 40},
    {"param6", fn_800DC880("param6", 0), 40},
    {"param7", fn_800DC880("param7", 0), 40},
    {"param8", fn_800DC880("param8", 0), 40},
    {"param9", fn_800DC880("param9", 0), 40},
    {"param10", fn_800DC880("param10", 0), 40},
    {"param11", fn_800DC880("param11", 0), 40},
    {"param12", fn_800DC880("param12", 0), 40},
    {"param13", fn_800DC880("param13", 0), 40},
    {"param14", fn_800DC880("param14", 0), 40},
};

static const ActionType::Param s_CameraEffectRainParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 8, s_CameraEffectTypes},
    {"enable", fn_800DC880("enable", 0), 2, ToParamDefault(0)},
    {"rate", fn_800DC880("rate", 0), 1, ToParamDefault(0.05f)},
    {"warp", fn_800DC880("warp", 0), 1, ToParamDefault(1.0f)},
    {"param4", fn_800DC880("param4", 0), 40},
    {"param5", fn_800DC880("param5", 0), 40},
    {"param6", fn_800DC880("param6", 0), 40},
    {"param7", fn_800DC880("param7", 0), 40},
    {"param8", fn_800DC880("param8", 0), 40},
    {"param9", fn_800DC880("param9", 0), 40},
    {"param10", fn_800DC880("param10", 0), 40},
    {"param11", fn_800DC880("param11", 0), 40},
    {"param12", fn_800DC880("param12", 0), 40},
    {"param13", fn_800DC880("param13", 0), 40},
    {"param14", fn_800DC880("param14", 0), 40},
};

static const ActionType::Param s_CameraEffectHazeParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 8, s_CameraEffectTypes},
    {"enable", fn_800DC880("enable", 0), 2, ToParamDefault(0)},
    {"warp", fn_800DC880("warp", 0), 1, ToParamDefault(0.2f)},
    {"scale_x", fn_800DC880("scale_x", 0), 1, ToParamDefault(10.0f)},
    {"scale_y", fn_800DC880("scale_y", 0), 1, ToParamDefault(5.0f)},
    {"scroll_x", fn_800DC880("scroll_x", 0), 1, ToParamDefault(0.0f)},
    {"scroll_y", fn_800DC880("scroll_y", 0), 1, ToParamDefault(0.01f)},
    {"position_x", fn_800DC880("position_x", 0), 1, ToParamDefault(0.0f)},
    {"position_y", fn_800DC880("position_y", 0), 1, ToParamDefault(224.0f)},
    {"size_x", fn_800DC880("size_x", 0), 1, ToParamDefault(640.0f)},
    {"size_y", fn_800DC880("size_y", 0), 1, ToParamDefault(224.0f)},
    {"fade_x", fn_800DC880("fade_x", 0), 1, ToParamDefault(0.0f)},
    {"fade_y", fn_800DC880("fade_y", 0), 1, ToParamDefault(0.0f)},
    {"fade_z", fn_800DC880("fade_z", 0), 1, ToParamDefault(1.0f)},
    {"fade_w", fn_800DC880("fade_w", 0), 1, ToParamDefault(1.0f)},
};

static const ActionType::Param s_CameraEffectColorFadeParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 8, s_CameraEffectTypes},
    {"color", fn_800DC880("color", 0), 20, ToParamDefault(0xFF000000u)},
    {"param2", fn_800DC880("param2", 0), 40},
    {"param3", fn_800DC880("param3", 0), 40},
    {"param4", fn_800DC880("param4", 0), 40},
    {"param5", fn_800DC880("param5", 0), 40},
    {"param6", fn_800DC880("param6", 0), 40},
    {"param7", fn_800DC880("param7", 0), 40},
    {"param8", fn_800DC880("param8", 0), 40},
    {"param9", fn_800DC880("param9", 0), 40},
    {"param10", fn_800DC880("param10", 0), 40},
    {"param11", fn_800DC880("param11", 0), 40},
    {"param12", fn_800DC880("param12", 0), 40},
    {"param13", fn_800DC880("param13", 0), 40},
    {"param14", fn_800DC880("param14", 0), 40},
};

static const ActionType::Param* s_CameraEffectVariants[] = {
    s_CameraEffectBlurParams,
    s_CameraEffectBloomParams,
    s_CameraEffectFogParams,
    s_CameraEffectFadeParams,
    s_CameraEffectDamageParams,
    s_CameraEffectRainParams,
    s_CameraEffectHazeParams,
    s_CameraEffectColorFadeParams,
};

static const ActionType::Param s_CameraShakeParams[] = {
    {"amp_x", fn_800DC880("amp_x", 0), 1, ToParamDefault(0.0f)},
    {"amp_y", fn_800DC880("amp_y", 0), 1, ToParamDefault(0.0f)},
    {"amp_z", fn_800DC880("amp_z", 0), 1, ToParamDefault(0.0f)},
    {"amp_rnd", fn_800DC880("amp_rnd", 0), 1, ToParamDefault(0.0f)},
    {"frq_x", fn_800DC880("frq_x", 0), 1, ToParamDefault(0.0f)},
    {"frq_y", fn_800DC880("frq_y", 0), 1, ToParamDefault(0.0f)},
    {"frq_z", fn_800DC880("frq_z", 0), 1, ToParamDefault(0.0f)},
    {"frq_rnd", fn_800DC880("frq_rnd", 0), 1, ToParamDefault(0.0f)},
};

static const ActionType::Param s_CameraSettingParams[] = {
    {"reset", fn_800DC880("reset", 0), 2, ToParamDefault(0)},
    {"fov", fn_800DC880("fov", 0), 3, ToParamDefault(0.0f)},
    {"aspect", fn_800DC880("aspect", 0), 1, ToParamDefault(0.0f)},
    {"near_clip", fn_800DC880("near_clip", 0), 1, ToParamDefault(0.0f)},
    {"far_clip", fn_800DC880("far_clip", 0), 1, ToParamDefault(0.0f)},
};

static const ActionType::Selection s_CameraFocusBlurs[] = {
    {"0.5/0.5", "0.5/0.5"},
    {"1.0/1.0", "1.0/1.0"},
    {"1.5/1.5", "1.5/1.5"},
    {"0.1/0.1", "0.1/0.1"},
    {"0.01/0.01", "0.01/0.01"},
};
static const ActionType::Param s_CameraFocusParams[] = {
    {"enable", fn_800DC880("enable", 0), 2, ToParamDefault(1)},
    {"far_start", fn_800DC880("far_start", 0), 1, ToParamDefault(200.0f)},
    {"far_end", fn_800DC880("far_end", 0), 1, ToParamDefault(600.0f)},
    {"near_start", fn_800DC880("near_start", 0), 1, ToParamDefault(50.0f)},
    {"near_end", fn_800DC880("near_end", 0), 1, ToParamDefault(1.0f)},
    {"blur_w/h", fn_800DC880("blur_w/h", 0), 31, ToParamDefault(2), 5, s_CameraFocusBlurs},
    {"clear_far", fn_800DC880("clear_far", 0), 2, ToParamDefault(0)},
};

static const ActionType::Param s_CameraMotionParams[] = {
    {"id", fn_800DC880("id", 0), 22, ToParamDefault(0)},
    {"speed", fn_800DC880("speed", 0), 1, ToParamDefault(1.0f)},
    {"trans", fn_800DC880("trans", 0), 1, ToParamDefault(1.0f)},
    {"rotation", fn_800DC880("rotation", 0), 1, ToParamDefault(1.0f)},
    {"start", fn_800DC880("start", 0), 0, ToParamDefault(0)},
    {"global", fn_800DC880("global", 0), 2, ToParamDefault(0)},
};

static const ActionType::Selection s_CameraChangeTypes[] = {
    {"pad", "pad"},
    {"nearest", "nearest"},
    {"no collide", "no collide"},
};
static const ActionType::Selection s_CameraChangeCameras[] = {
    {"none", "none"},
    {"main", "main"},
    {"sub 1", "sub 1"},
    {"sub 2", "sub 2"},
    {"sub 3", "sub 3"},
};
static const ActionType::Param s_CameraChangeParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 3, s_CameraChangeTypes},
    {"camera1", fn_800DC880("camera1", 0), 31, ToParamDefault(0), 5, s_CameraChangeCameras},
    {"camera2", fn_800DC880("camera2", 0), 31, ToParamDefault(0), 5, s_CameraChangeCameras},
    {"camera3", fn_800DC880("camera3", 0), 31, ToParamDefault(0), 5, s_CameraChangeCameras},
    {"camera4", fn_800DC880("camera4", 0), 31, ToParamDefault(0), 5, s_CameraChangeCameras},
    {"timer", fn_800DC880("timer", 0), 0, ToParamDefault(30)},
};

static const ActionType::Param s_CameraInertiaParams[] = {
    {"accel", fn_800DC880("accel", 0), 1, ToParamDefault(1.0f)},
    {"decel", fn_800DC880("decel", 0), 1, ToParamDefault(1.0f)},
};

static const ActionType::Selection s_DialogSpeakerMoods[] = {
    {"デフォルト", "default"},
    {"怒り", "angry"},
    {"哀しい", "sad"},
    {"笑い", "happy"},
    {"special1", "special1"},
    {"special2", "special2"},
    {"special3", "special3"},
};
static const ActionType::Selection s_DialogSpeakerMoodIds[] = {
    {"1", "0"},
    {"2", "1"},
    {"3", "2"},
    {"4", "3"},
};
static const ActionType::Selection s_DialogSpeakerScenes[] = {
    {"Normal", "normal"},
    {"Dark", "dark"},
    {"Bright", "bright"},
};
static const ActionType::Param s_DialogSpeakerParams[] = {
    {"actor", fn_800DC880("actor", 0), 7, ToParamDefault(0)},
    {"mood", fn_800DC880("mood", 0), 31, ToParamDefault(0), 7, s_DialogSpeakerMoods},
    {"replace", fn_800DC880("replace", 0), 2, ToParamDefault(0)},
    {"mood_id", fn_800DC880("mood_id", 0), 31, ToParamDefault(0), 4, s_DialogSpeakerMoodIds},
    {"scene", fn_800DC880("scene", 0), 31, ToParamDefault(0), 3, s_DialogSpeakerScenes},
};

static const ActionType::Selection s_DialogTextAnims[] = {
    {"static", "static"},
    {"from left", "from left"},
    {"from right", "from right"},
    {"from top", "from top"},
};
static const ActionType::Selection s_DialogTextSizes[] = {
    {"small", "small"},
    {"normal", "normal"},
    {"big", "big"},
};
static const ActionType::Selection s_DialogTextStyles[] = {
    {"normal", "normal"},
    {"bold", "bold"},
};
static const ActionType::Selection s_DialogTextAppends[] = {
    {"line break", "line break"},
    {"next", "next"},
    {"next (with space)", "next (with space)"},
};
static const ActionType::Param s_DialogTextParams[] = {
    {"id", fn_800DC880("id", 0), 17, ToParamDefault(0)},
    {"anim", fn_800DC880("anim", 0), 31, ToParamDefault(0), 4, s_DialogTextAnims},
    {"size", fn_800DC880("size", 0), 31, ToParamDefault(1), 3, s_DialogTextSizes},
    {"style", fn_800DC880("style", 0), 31, ToParamDefault(0), 2, s_DialogTextStyles},
    {"color", fn_800DC880("color", 0), 20, ToParamDefault(0xFFFFFFFFu)},
    {"append", fn_800DC880("append", 0), 31, ToParamDefault(0), 3, s_DialogTextAppends},
    {"speed", fn_800DC880("speed", 0), 1, ToParamDefault(0.5f)},
};

static const ActionType::Selection s_ActorBehaviorTypes[] = {
    {"moveto", "moveto"},
    {"follow", "follow"},
    {"gesture", "gesture"},
};
static const ActionType::Param s_ActorBehaviorParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 3, s_ActorBehaviorTypes},
    {"param1", fn_800DC880("param1", 0), 34},
    {"param2", fn_800DC880("param2", 0), 34},
    {"param3", fn_800DC880("param3", 0), 34},
    {"param4", fn_800DC880("param4", 0), 34},
    {"param5", fn_800DC880("param5", 0), 34},
    {"param6", fn_800DC880("param6", 0), 34},
    {"param7", fn_800DC880("param7", 0), 34},
    {"param8", fn_800DC880("param8", 0), 34},
    {"param9", fn_800DC880("param9", 0), 34},
    {"param10", fn_800DC880("param10", 0), 34},
};

static const ActionType::Selection s_ActorBehaviorPaces[] = {
    {"walk", "walk"},
    {"run", "run"},
};
static const ActionType::Param s_ActorBehaviorMovetoParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 3, s_ActorBehaviorTypes},
    {"target", fn_800DC880("target", 0), 7, ToParamDefault(0)},
    {"offset_x", fn_800DC880("offset_x", 0), 4, ToParamDefault(0)},
    {"offset_y", fn_800DC880("offset_y", 0), 5, ToParamDefault(0)},
    {"offset_z", fn_800DC880("offset_z", 0), 6, ToParamDefault(0)},
    {"distance", fn_800DC880("distance", 0), 1, ToParamDefault(1.0f)},
    {"pace", fn_800DC880("pace", 0), 31, ToParamDefault(0), 2, s_ActorBehaviorPaces},
    {"param7", fn_800DC880("param7", 0), 40},
    {"param8", fn_800DC880("param8", 0), 40},
    {"param9", fn_800DC880("param9", 0), 40},
    {"param10", fn_800DC880("param10", 0), 40},
};

static const ActionType::Param s_ActorBehaviorFollowParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 3, s_ActorBehaviorTypes},
    {"target", fn_800DC880("target", 0), 7, ToParamDefault(0)},
    {"offset_x", fn_800DC880("offset_x", 0), 4, ToParamDefault(0)},
    {"offset_y", fn_800DC880("offset_y", 0), 5, ToParamDefault(0)},
    {"offset_z", fn_800DC880("offset_z", 0), 6, ToParamDefault(0)},
    {"distance", fn_800DC880("distance", 0), 1, ToParamDefault(1.0f)},
    {"pace", fn_800DC880("pace", 0), 31, ToParamDefault(0), 2, s_ActorBehaviorPaces},
    {"param7", fn_800DC880("param7", 0), 40},
    {"param8", fn_800DC880("param8", 0), 40},
    {"param9", fn_800DC880("param9", 0), 40},
    {"param10", fn_800DC880("param10", 0), 40},
};

static const ActionType::Param s_ActorBehaviorGestureParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 3, s_ActorBehaviorTypes},
    {"key1", fn_800DC880("key1", 0), 18, ToParamDefault(0)},
    {"motion1", fn_800DC880("motion1", 0), 9, ToParamDefault(0)},
    {"key2", fn_800DC880("key2", 0), 18, ToParamDefault(0)},
    {"motion2", fn_800DC880("motion2", 0), 9, ToParamDefault(0)},
    {"key3", fn_800DC880("key3", 0), 18, ToParamDefault(0)},
    {"motion 3", fn_800DC880("motion 3", 0), 9, ToParamDefault(0)},
    {"key 4", fn_800DC880("key 4", 0), 18, ToParamDefault(0)},
    {"motion 4", fn_800DC880("motion 4", 0), 9, ToParamDefault(0)},
    {"param9", fn_800DC880("param9", 0), 40},
    {"param10", fn_800DC880("param10", 0), 40},
};

static const ActionType::Param* s_ActorBehaviorVariants[] = {
    s_ActorBehaviorMovetoParams,
    s_ActorBehaviorFollowParams,
    s_ActorBehaviorGestureParams,
};

static const ActionType::Selection s_ActorPositionTypes[] = {
    {"point", "point"},
    {"path", "path"},
    {"point-position", "point-position"},
    {"point-orientation", "point-orientation"},
};
static const ActionType::Param s_ActorPositionParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 4, s_ActorPositionTypes},
    {"param1", fn_800DC880("param1", 0), 34},
    {"param2", fn_800DC880("param2", 0), 34},
    {"param3", fn_800DC880("param3", 0), 34},
    {"param4", fn_800DC880("param4", 0), 34},
    {"param5", fn_800DC880("param5", 0), 34},
    {"param6", fn_800DC880("param6", 0), 34},
    {"param7", fn_800DC880("param7", 0), 34},
    {"param8", fn_800DC880("param8", 0), 34},
    {"param9", fn_800DC880("param9", 0), 34},
    {"param10", fn_800DC880("param10", 0), 34},
    {"param11", fn_800DC880("param11", 0), 34},
    {"param12", fn_800DC880("param12", 0), 34},
    {"param13", fn_800DC880("param13", 0), 34},
    {"param14", fn_800DC880("param14", 0), 34},
    {"param15", fn_800DC880("param15", 0), 34},
    {"param16", fn_800DC880("param16", 0), 34},
    {"param17", fn_800DC880("param17", 0), 34},
};

static const ActionType::Param s_ActorPositionPointParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 4, s_ActorPositionTypes},
    {"position", fn_800DC880("position", 0), 7, ToParamDefault(0)},
    {"node", fn_800DC880("node", 0), 19, ToParamDefault(0)},
    {"offset_x", fn_800DC880("offset_x", 0), 4, ToParamDefault(0.0f)},
    {"offset_y", fn_800DC880("offset_y", 0), 5, ToParamDefault(0.0f)},
    {"offset_z", fn_800DC880("offset_z", 0), 6, ToParamDefault(0.0f)},
    {"local_pos", fn_800DC880("local_pos", 0), 2, ToParamDefault(0)},
    {"ang_x", fn_800DC880("ang_x", 0), 3, ToParamDefault(0.0f)},
    {"orientation", fn_800DC880("orientation", 0), 3, ToParamDefault(0.0f)},
    {"ang_z", fn_800DC880("ang_z", 0), 3, ToParamDefault(0.0f)},
    {"local_ang", fn_800DC880("local_ang", 0), 2, ToParamDefault(0)},
    {"facing", fn_800DC880("facing", 0), 2, ToParamDefault(0)},
    {"sync_use", fn_800DC880("sync_use", 0), 2, ToParamDefault(0)},
    {"sync_mot", fn_800DC880("sync_mot", 0), 9, ToParamDefault(0)},
    {"temp_x", fn_800DC880("temp_x", 0), 3, ToParamDefault(0.0f)},
    {"temp_y", fn_800DC880("temp_y", 0), 3, ToParamDefault(0.0f)},
    {"temp_z", fn_800DC880("temp_z", 0), 3, ToParamDefault(0.0f)},
    {"trans_curve", fn_800DC880("trans_curve", 0), 27, ToParamDefault(0)},
};

static const ActionType::Selection s_ActorPositionFacings[] = {
    {"none", "none"},
    {"horizontal", "horizontal"},
    {"3d", "3d"},
};
static const ActionType::Param s_ActorPositionPathParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 4, s_ActorPositionTypes},
    {"path", fn_800DC880("path", 0), 12, ToParamDefault(-1)},
    {"facing", fn_800DC880("facing", 0), 31, ToParamDefault(0), 3, s_ActorPositionFacings},
    {"sync_use", fn_800DC880("sync_use", 0), 2, ToParamDefault(0)},
    {"sync_mot", fn_800DC880("sync_mot", 0), 9, ToParamDefault(0)},
    {"param5", fn_800DC880("param5", 0), 40},
    {"param6", fn_800DC880("param6", 0), 40},
    {"param7", fn_800DC880("param7", 0), 40},
    {"param8", fn_800DC880("param8", 0), 40},
    {"param9", fn_800DC880("param9", 0), 40},
    {"param10", fn_800DC880("param10", 0), 40},
    {"param11", fn_800DC880("param11", 0), 40},
    {"param12", fn_800DC880("param12", 0), 40},
    {"param13", fn_800DC880("param13", 0), 40},
    {"param14", fn_800DC880("param14", 0), 40},
    {"param15", fn_800DC880("param15", 0), 40},
    {"param16", fn_800DC880("param16", 0), 40},
    {"param17", fn_800DC880("param17", 0), 40},
};

static const ActionType::Param s_ActorPositionPointPositionParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 4, s_ActorPositionTypes},
    {"position", fn_800DC880("position", 0), 7, ToParamDefault(0)},
    {"node", fn_800DC880("node", 0), 19, ToParamDefault(0)},
    {"offset_x", fn_800DC880("offset_x", 0), 4, ToParamDefault(0.0f)},
    {"offset_y", fn_800DC880("offset_y", 0), 5, ToParamDefault(0.0f)},
    {"offset_z", fn_800DC880("offset_z", 0), 6, ToParamDefault(0.0f)},
    {"local_pos", fn_800DC880("local_pos", 0), 2, ToParamDefault(0)},
    {"facing", fn_800DC880("facing", 0), 2, ToParamDefault(0)},
    {"sync_use", fn_800DC880("sync_use", 0), 2, ToParamDefault(0)},
    {"sync_mot", fn_800DC880("sync_mot", 0), 9, ToParamDefault(0)},
    {"trans_curve", fn_800DC880("trans_curve", 0), 27, ToParamDefault(0)},
    {"param11", fn_800DC880("param11", 0), 40},
    {"param12", fn_800DC880("param12", 0), 40},
    {"param13", fn_800DC880("param13", 0), 40},
    {"param14", fn_800DC880("param14", 0), 40},
    {"param15", fn_800DC880("param15", 0), 40},
    {"param16", fn_800DC880("param16", 0), 40},
    {"param17", fn_800DC880("param17", 0), 40},
};

static const ActionType::Param s_ActorPositionPointOrientationParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 4, s_ActorPositionTypes},
    {"position", fn_800DC880("position", 0), 7, ToParamDefault(0)},
    {"node", fn_800DC880("node", 0), 19, ToParamDefault(0)},
    {"ang_x", fn_800DC880("ang_x", 0), 3, ToParamDefault(0.0f)},
    {"orientation", fn_800DC880("orientation", 0), 3, ToParamDefault(0.0f)},
    {"ang_z", fn_800DC880("ang_z", 0), 3, ToParamDefault(0.0f)},
    {"local_ang", fn_800DC880("local_ang", 0), 2, ToParamDefault(0)},
    {"temp_x", fn_800DC880("temp_x", 0), 3, ToParamDefault(0.0f)},
    {"temp_y", fn_800DC880("temp_y", 0), 3, ToParamDefault(0.0f)},
    {"temp_z", fn_800DC880("temp_z", 0), 3, ToParamDefault(0.0f)},
    {"param10", fn_800DC880("param10", 0), 40},
    {"param11", fn_800DC880("param11", 0), 40},
    {"param12", fn_800DC880("param12", 0), 40},
    {"param13", fn_800DC880("param13", 0), 40},
    {"param14", fn_800DC880("param14", 0), 40},
    {"param15", fn_800DC880("param15", 0), 40},
    {"param16", fn_800DC880("param16", 0), 40},
    {"param17", fn_800DC880("param17", 0), 40},
};

static const ActionType::Param* s_ActorPositionVariants[] = {
    s_ActorPositionPointParams,
    s_ActorPositionPathParams,
    s_ActorPositionPointPositionParams,
    s_ActorPositionPointOrientationParams,
};

static const ActionType::Param s_ActorMotionParams[] = {
    {"transition", fn_800DC880("transition", 0), 0, ToParamDefault(0)},
    {"motion", fn_800DC880("motion", 0), 9, ToParamDefault(0)},
    {"speed", fn_800DC880("speed", 0), 1, ToParamDefault(1.0f)},
    {"start", fn_800DC880("start", 0), 0, ToParamDefault(0)},
    {"loop", fn_800DC880("loop", 0), 2, ToParamDefault(1)},
    {"part_mot", fn_800DC880("part_mot", 0), 2, ToParamDefault(0)},
    {"up_mot", fn_800DC880("up_mot", 0), 9, ToParamDefault(0)},
    {"up_speed", fn_800DC880("up_speed", 0), 1, ToParamDefault(1.0f)},
    {"up_start", fn_800DC880("up_start", 0), 0, ToParamDefault(0)},
    {"up_loop", fn_800DC880("up_loop", 0), 2, ToParamDefault(1)},
    {"ref_matrix", fn_800DC880("ref_matrix", 0), 2, ToParamDefault(1)},
    {"eye_motion", fn_800DC880("eye_motion", 0), 2, ToParamDefault(1)},
};

static const ActionType::Param s_ActorFacialParams[] = {
    {"motion", fn_800DC880("motion", 0), 9, ToParamDefault(0)},
    {"speed", fn_800DC880("speed", 0), 1, ToParamDefault(1.0f)},
    {"start", fn_800DC880("start", 0), 0, ToParamDefault(0)},
    {"loop", fn_800DC880("loop", 0), 2, ToParamDefault(1)},
    {"eyes", fn_800DC880("eyes", 0), 2, ToParamDefault(0)},
    {"neck", fn_800DC880("neck", 0), 2, ToParamDefault(0)},
    {"hair", fn_800DC880("hair", 0), 2, ToParamDefault(0)},
    {"blend_max", fn_800DC880("blend_max", 0), 1, ToParamDefault(1.0f)},
};

static const ActionType::Param s_ActorEyesParams[] = {
    {"actor", fn_800DC880("actor", 0), 7, ToParamDefault(0)},
    {"node", fn_800DC880("node", 0), 19, ToParamDefault(0)},
    {"offset_x", fn_800DC880("offset_x", 0), 4, ToParamDefault(0.0f)},
    {"offset_y", fn_800DC880("offset_y", 0), 5, ToParamDefault(0.0f)},
    {"offset_z", fn_800DC880("offset_z", 0), 6, ToParamDefault(0.0f)},
    {"continue", fn_800DC880("continue", 0), 2, ToParamDefault(0)},
    {"ang_x", fn_800DC880("ang_x", 0), 3, ToParamDefault(0.0f)},
    {"orientation", fn_800DC880("orientation", 0), 3, ToParamDefault(0.0f)},
    {"ang_z", fn_800DC880("ang_z", 0), 3, ToParamDefault(0.0f)},
    {"ang_onry", fn_800DC880("ang_onry", 0), 2, ToParamDefault(0)},
    {"blr_x", fn_800DC880("blr_x", 0), 3, ToParamDefault(0.0f)},
    {"blr_y", fn_800DC880("blr_y", 0), 3, ToParamDefault(0.0f)},
    {"blr_inter", fn_800DC880("blr_inter", 0), 1, ToParamDefault(0.0f)},
    {"cont_cam_eye", fn_800DC880("cont_cam_eye", 0), 2, ToParamDefault(0.0f)},
    {"eye_speed_max", fn_800DC880("eye_speed_max", 0), 1, ToParamDefault(0.0f)},
    {"trans_curve", fn_800DC880("trans_curve", 0), 27, ToParamDefault(0)},
};

static const ActionType::Param s_ActorPoseParams[] = {
    {"pose", fn_800DC880("pose", 0), 10, ToParamDefault(0)},
};

static const ActionType::Param s_ActorHeadingParams[] = {
    {"actor", fn_800DC880("actor", 0), 7, ToParamDefault(0)},
    {"node", fn_800DC880("node", 0), 19, ToParamDefault(0)},
    {"pos_x", fn_800DC880("pos_x", 0), 4, ToParamDefault(0.0f)},
    {"pos_y", fn_800DC880("pos_y", 0), 5, ToParamDefault(0.0f)},
    {"pos_z", fn_800DC880("pos_z", 0), 6, ToParamDefault(0.0f)},
    {"ang_x", fn_800DC880("ang_x", 0), 3, ToParamDefault(0.0f)},
    {"ang_y", fn_800DC880("ang_y", 0), 3, ToParamDefault(0.0f)},
    {"ang_z", fn_800DC880("ang_z", 0), 3, ToParamDefault(0.0f)},
    {"continue", fn_800DC880("continue", 0), 2, ToParamDefault(0)},
    {"trans_curve", fn_800DC880("trans_curve", 0), 27, ToParamDefault(0)},
};

static const ActionType::Param s_ActorNodeParams[] = {
    {"node", fn_800DC880("node", 0), 19, ToParamDefault(0)},
    {"pos_x", fn_800DC880("pos_x", 0), 1, ToParamDefault(0.0f)},
    {"pos_y", fn_800DC880("pos_y", 0), 1, ToParamDefault(0.0f)},
    {"pos_z", fn_800DC880("pos_z", 0), 1, ToParamDefault(0.0f)},
    {"ang_x", fn_800DC880("ang_x", 0), 3, ToParamDefault(0.0f)},
    {"ang_y", fn_800DC880("ang_y", 0), 3, ToParamDefault(0.0f)},
    {"ang_z", fn_800DC880("ang_z", 0), 3, ToParamDefault(0.0f)},
    {"trans_curve", fn_800DC880("trans_curve", 0), 27, ToParamDefault(0)},
    {"       continue", fn_800DC880("       continue", 0), 2, ToParamDefault(1)},
};

static const ActionType::Selection s_ActorSettingTypes[] = {
    {"display", "display"},
    {"collision", "collision"},
    {"equip", "equip"},
    {"eyes blink", "eyes blink"},
    {"trigger", "trigger"},
    {"model effect", "model effect"},
    {"node visibility", "node visibility"},
    {"motion command", "motion command"},
    {"shield visibility", "shield visibility"},
    {"stone effect", "stone effect"},
    {"pbone", "pbone"},
};
static const ActionType::Param s_ActorSettingParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 11, s_ActorSettingTypes},
    {"param1", fn_800DC880("param1", 0), 34},
    {"param2", fn_800DC880("param2", 0), 34},
    {"param3", fn_800DC880("param3", 0), 34},
    {"param4", fn_800DC880("param4", 0), 34},
    {"param5", fn_800DC880("param5", 0), 34},
};

static const ActionType::Param s_ActorSettingDisplayParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 11, s_ActorSettingTypes},
    {"display", fn_800DC880("display", 0), 2, ToParamDefault(1)},
    {"param2", fn_800DC880("param2", 0), 40},
    {"param3", fn_800DC880("param3", 0), 40},
    {"param4", fn_800DC880("param4", 0), 40},
    {"param5", fn_800DC880("param5", 0), 40},
};

static const ActionType::Param s_ActorSettingCollisionParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 11, s_ActorSettingTypes},
    {"collision", fn_800DC880("collision", 0), 2, ToParamDefault(1)},
    {"param2", fn_800DC880("param2", 0), 40},
    {"param3", fn_800DC880("param3", 0), 40},
    {"param4", fn_800DC880("param4", 0), 40},
    {"param5", fn_800DC880("param5", 0), 40},
};

static const ActionType::Param s_ActorSettingEquipParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 11, s_ActorSettingTypes},
    {"equipment", fn_800DC880("equipment", 0), 23, ToParamDefault(-1)},
    {"param2", fn_800DC880("param2", 0), 40},
    {"param3", fn_800DC880("param3", 0), 40},
    {"param4", fn_800DC880("param4", 0), 40},
    {"param5", fn_800DC880("param5", 0), 40},
};

static const ActionType::Param s_ActorSettingEyesBlinkParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 11, s_ActorSettingTypes},
    {"enable", fn_800DC880("enable", 0), 2, ToParamDefault(1)},
    {"frequency", fn_800DC880("frequency", 0), 1, ToParamDefault(10.0f)},
    {"randomize", fn_800DC880("randomize", 0), 1, ToParamDefault(0.0f)},
    {"brend_R", fn_800DC880("brend_R", 0), 1, ToParamDefault(1.0f)},
    {"param5", fn_800DC880("param5", 0), 40},
    {0},
};

static const ActionType::Param s_ActorSettingTriggerParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 11, s_ActorSettingTypes},
    {"trigger", fn_800DC880("trigger", 0), 0, ToParamDefault(1)},
    {"immediate", fn_800DC880("immediate", 0), 2, ToParamDefault(0)},
    {"param3", fn_800DC880("param3", 0), 40},
    {"param4", fn_800DC880("param4", 0), 40},
    {"param5", fn_800DC880("param5", 0), 40},
};

static const ActionType::Param s_ActorSettingModelEffectParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 11, s_ActorSettingTypes},
    {"effect", fn_800DC880("effect", 0), 2, ToParamDefault(0)},
    {"param2", fn_800DC880("param2", 0), 40},
    {"param3", fn_800DC880("param3", 0), 40},
    {"param4", fn_800DC880("param4", 0), 40},
    {"param5", fn_800DC880("param5", 0), 40},
};

static const ActionType::Param s_ActorSettingNodeVisibilityParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 11, s_ActorSettingTypes},
    {"node", fn_800DC880("node", 0), 19, ToParamDefault(0)},
    {"visible", fn_800DC880("visible", 0), 2, ToParamDefault(0)},
    {"param3", fn_800DC880("param3", 0), 40},
    {"param4", fn_800DC880("param4", 0), 40},
    {"param5", fn_800DC880("param5", 0), 40},
};

static const ActionType::Param s_ActorSettingMotionCommandParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 11, s_ActorSettingTypes},
    {"motion", fn_800DC880("motion", 0), 2, ToParamDefault(0)},
    {"param2", fn_800DC880("param2", 0), 40},
    {"param3", fn_800DC880("param3", 0), 40},
    {"param4", fn_800DC880("param4", 0), 40},
    {"param5", fn_800DC880("param5", 0), 40},
};

static const ActionType::Param s_ActorSettingShieldVisibilityParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 11, s_ActorSettingTypes},
    {"shield", fn_800DC880("shield", 0), 2, ToParamDefault(1)},
    {"param2", fn_800DC880("param2", 0), 40},
    {"param3", fn_800DC880("param3", 0), 40},
    {"param4", fn_800DC880("param4", 0), 40},
    {"param5", fn_800DC880("param5", 0), 40},
};

static const ActionType::Param s_ActorSettingStoneEffectParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 11, s_ActorSettingTypes},
    {"enable", fn_800DC880("enable", 0), 2, ToParamDefault(1)},
    {"param2", fn_800DC880("param2", 0), 40},
    {"param3", fn_800DC880("param3", 0), 40},
    {"param4", fn_800DC880("param4", 0), 40},
    {"param5", fn_800DC880("param5", 0), 40},
};

static const ActionType::Param s_ActorSettingPboneParams[] = {
    {"type", fn_800DC880("type", 0), 31, ToParamDefault(0), 11, s_ActorSettingTypes},
    {"hair", fn_800DC880("hair", 0), 2, ToParamDefault(0)},
    {"earring", fn_800DC880("earring", 0), 2, ToParamDefault(0)},
    {"waistcloth", fn_800DC880("waistcloth", 0), 2, ToParamDefault(0)},
    {"param4", fn_800DC880("param4", 0), 40},
    {"param5", fn_800DC880("param5", 0), 40},
};

static const ActionType::Param s_ActorMaterialParams[] = {
    {"material", fn_800DC880("material", 0), 30, ToParamDefault(0)},
    {"visible", fn_800DC880("visible", 0), 2, ToParamDefault(1)},
    {"def_a", fn_800DC880("def_a", 0), 1, ToParamDefault(0.0f)},
    {"def_r", fn_800DC880("def_r", 0), 1, ToParamDefault(0.0f)},
    {"def_g", fn_800DC880("def_g", 0), 1, ToParamDefault(0.0f)},
    {"def_b", fn_800DC880("def_b", 0), 1, ToParamDefault(0.0f)},
    {"reset_start", fn_800DC880("reset_start", 0), 2, ToParamDefault(0)},
    {"reset_original", fn_800DC880("reset_original", 0), 2, ToParamDefault(0)},
    {"trans_curve", fn_800DC880("trans_curve", 0), 27, ToParamDefault(0)},
};

static const ActionType::Param* s_ActorSettingVariants[] = {
    s_ActorSettingDisplayParams,
    s_ActorSettingCollisionParams,
    s_ActorSettingEquipParams,
    s_ActorSettingEyesBlinkParams,
    s_ActorSettingTriggerParams,
    s_ActorSettingModelEffectParams,
    s_ActorSettingNodeVisibilityParams,
    s_ActorSettingMotionCommandParams,
    s_ActorSettingShieldVisibilityParams,
    s_ActorSettingStoneEffectParams,
    s_ActorSettingPboneParams,
};

static const ActionType::Param s_ActorWindParams[] = {
    {"pos_x", fn_800DC880("pos_x", 0), 1, ToParamDefault(0.0f)},
    {"pos_y", fn_800DC880("pos_y", 0), 1, ToParamDefault(0.0f)},
    {"pos_z", fn_800DC880("pos_z", 0), 1, ToParamDefault(1.0f)},
    {"pow_min", fn_800DC880("pow_min", 0), 1, ToParamDefault(0.0f)},
    {"pow_max", fn_800DC880("pow_max", 0), 1, ToParamDefault(0.0f)},
};

static const ActionType s_ActionTypes[] = {
    {7, "Effect play", "effect.play", fn_800DC880("effect.play", 789456), 1, 15, s_EffectPlayParams, -1, 0, 0},
    {15, "Animation play", "anim.play", fn_800DC880("anim.play", 789456), 1, 4, s_AnimPlayParams, -1, 0, 0},
    {10, "Message choice", "message.choice", fn_800DC880("message.choice", 789456), 1, 5, s_MessageChoiceParams, -1, 0, 0},
    {11, "Message window", "message.window", fn_800DC880("message.window", 789456), 1, 2, s_MessageWindowParams, -1, 0, 0},
    {12, "Message print", "message.print", fn_800DC880("message.print", 789456), 1, 8, s_MessagePrintParams, -1, 0, 0},
    {1, "Sound play", "audio.sound", fn_800DC880("audio.sound", 789456), 1, 12, s_AudioSoundParams, -1, 0, 0},
    {2, "Environment SE", "audio.env", fn_800DC880("audio.env", 789456), 1, 6, s_AudioEnvParams, 0, 5, s_AudioEnvVariants},
    {4, "Music play", "audio.music", fn_800DC880("audio.music", 789456), 1, 2, s_AudioMusicParams, -1, 0, 0},
    {3, "Audio effect", "audio.effect", fn_800DC880("audio.effect", 789456), 1, 1, s_AudioEffectParams, -1, 0, 0},
    {5, "Voice play", "audio.voice", fn_800DC880("audio.voice", 789456), 1, 12, s_AudioVoiceParams, -1, 0, 0},
    {43, "Multi-audio play", "audio.multi", fn_800DC880("audio.multi", 789456), 1, 7, s_AudioMultiParams, 0, 2, s_AudioMultiVariants},
    {6, "Movie play", "movie.play", fn_800DC880("movie.play", 789456), 1, 4, s_MoviePlayParams, -1, 0, 0},
    {8, "Check", "check", fn_800DC880("check", 789456), 1, 9, s_CheckParams, 0, 4, s_CheckVariants},
    {9, "Notify", "notify", fn_800DC880("notify", 789456), 1, 2, s_NotifyParams, -1, 0, 0},
    {48, "GodRay", "god.ray", fn_800DC880("god.ray", 789456), 1, 2, s_GodRayParams, -1, 0, 0},
    {16, "Sun light", "light.sun", fn_800DC880("light.sun", 789456), 1, 6, s_LightSunParams, -1, 0, 0},
    {18, "Ambient light", "light.ambient", fn_800DC880("light.ambient", 789456), 1, 2, s_LightAmbientParams, -1, 0, 0},
    {17, "Cloud map", "light.spot", fn_800DC880("light.spot", 789456), 1, 6, s_LightSpotParams, -1, 0, 0},
    {47, "Point light", "light.point", fn_800DC880("light.point", 789456), 1, 8, s_LightPointParams, -1, 0, 0},
    {49, "Spot light", "light.spot2", fn_800DC880("light.spot2", 789456), 1, 11, s_LightSpot2Params, -1, 0, 0},
    {50, "Light surround", "light.surround", fn_800DC880("light.surround", 789456), 1, 1, s_LightSurroundParams, -1, 0, 0},
    {51, "Brightness", "brightness", fn_800DC880("brightness", 789456), 1, 1, s_BrightnessParams, -1, 0, 0},
    {19, "Color matrix", "color.matrix", fn_800DC880("color.matrix", 789456), 1, 13, s_ColorMatrixParams, -1, 0, 0},
    {52, "Gradation", "color.gradation", fn_800DC880("color.gradation", 789456), 1, 9, s_ColorGradationParams, -1, 0, 0},
    {29, "Camera change", "camera.change", fn_800DC880("camera.change", 789456), 1, 6, s_CameraChangeParams, -1, 0, 0},
    {20, "Hide locator", "locator.hide", fn_800DC880("locator.hide", 789456), 1, 12, s_LocatorHideParams, -1, 0, 0},
    {46, "Map reflect", "map.reflect", fn_800DC880("map.reflect", 789456), 1, 1, s_MapReflectParams, -1, 0, 0},
    {21, "Setting", "setting", fn_800DC880("setting", 789456), 1, 1, s_SettingParams, -1, 0, 0},
    {53, "Cut Adjust", "adjust", fn_800DC880("adjust", 789456), 1, 1, s_AdjustParams, -1, 0, 0},
    {22, "Camera mode", "camera.mode", fn_800DC880("camera.mode", 789456), 2, 16, s_CameraModeParams, 0, 6, s_CameraModeVariants},
    {26, "Camera effect", "camera.effect", fn_800DC880("camera.effect", 789456), 2, 15, s_CameraEffectParams, 0, 8, s_CameraEffectVariants},
    {25, "Camera shake", "camera.shake", fn_800DC880("camera.shake", 789456), 2, 8, s_CameraShakeParams, -1, 0, 0},
    {27, "Camera setting", "camera.setting", fn_800DC880("camera.setting", 789456), 2, 5, s_CameraSettingParams, -1, 0, 0},
    {24, "Camera focus", "camera.focus", fn_800DC880("camera.focus", 789456), 2, 7, s_CameraFocusParams, -1, 0, 0},
    {28, "Camera motion", "camera.motion", fn_800DC880("camera.motion", 789456), 2, 6, s_CameraMotionParams, -1, 0, 0},
    {30, "Camera inertia", "camera.inertia", fn_800DC880("camera.inertia", 789456), 2, 2, s_CameraInertiaParams, -1, 0, 0},
    {31, "Actor behavior", "actor.behavior", fn_800DC880("actor.behavior", 789456), 3, 11, s_ActorBehaviorParams, 0, 3, s_ActorBehaviorVariants},
    {37, "Actor position", "actor.position", fn_800DC880("actor.position", 789456), 3, 18, s_ActorPositionParams, 0, 4, s_ActorPositionVariants},
    {33, "Actor motion", "actor.motion", fn_800DC880("actor.motion", 789456), 3, 12, s_ActorMotionParams, -1, 0, 0},
    {32, "Actor facial", "actor.facial", fn_800DC880("actor.facial", 789456), 3, 8, s_ActorFacialParams, -1, 0, 0},
    {44, "Actor eyes", "actor.eyes", fn_800DC880("actor.eyes", 789456), 3, 16, s_ActorEyesParams, -1, 0, 0},
    {34, "Actor pose", "actor.pose", fn_800DC880("actor.pose", 789456), 3, 1, s_ActorPoseParams, -1, 0, 0},
    {35, "Actor heading", "actor.heading", fn_800DC880("actor.heading", 789456), 3, 10, s_ActorHeadingParams, -1, 0, 0},
    {45, "Actor node", "actor.node", fn_800DC880("actor.node", 789456), 3, 9, s_ActorNodeParams, -1, 0, 0},
    {38, "Actor setting", "actor.setting", fn_800DC880("actor.setting", 789456), 3, 6, s_ActorSettingParams, 0, 11, s_ActorSettingVariants},
    {39, "Actor wind", "actor.wind", fn_800DC880("actor.wind", 789456), 3, 5, s_ActorWindParams, -1, 0, 0},
    {54, "Actor Material", "actor.material", fn_800DC880("actor.material", 789456), 3, 9, s_ActorMaterialParams, -1, 0, 0},
    {41, "Dialog speaker", "dialog.speaker", fn_800DC880("dialog.speaker", 789456), 4, 5, s_DialogSpeakerParams, -1, 0, 0},
    {42, "Dialog text", "dialog.text", fn_800DC880("dialog.text", 789456), 4, 7, s_DialogTextParams, -1, 0, 0},
};
static int s_ActionTypeCount = sizeof(s_ActionTypes) / sizeof(s_ActionTypes[0]);

// Descriptive name. The game has it only inside 0x800081C0; the code there shows that a function of the file that uses the
// table stood before it.
const ActionType* GetActionType(int index) {
    return &s_ActionTypes[index];
}

const ActionType* fn_800081C0(int type) {
    for (int i = 0; i < s_ActionTypeCount; i++) {
        if (type == GetActionType(i)->mType) {
            return GetActionType(i);
        }
    }
    return 0;
}

const ActionType::Param* fn_80008210(int type, int* paramCount, int variant) {
    for (int i = 0; i < s_ActionTypeCount; i++) {
        if (type == s_ActionTypes[i].mType) {
            if (paramCount != 0) {
                *paramCount = s_ActionTypes[i].mParamCount;
            }
            if (variant >= 0) {
                return s_ActionTypes[i].mVariants[variant];
            }
            return s_ActionTypes[i].mParams;
        }
    }
    return 0;
}
