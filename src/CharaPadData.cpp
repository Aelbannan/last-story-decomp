// CharaPadData, the input of the player (declared in Config.h). The file name follows the class: the game links these files in
// alphabetical order and this one stands between CharaMotionCommand and CharaPointMove.
#include "Config.h"

#include <string.h>

#include "GameTask.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "SetConfig.h"
#include "TacView.h"
#include "atn/Camera.h"
#include "atn/MatrixUtil.h"
#include "atn/Pad.h"
#include "atn/RenderManager.h"

// Is a menu of the player open while the game runs normally. Inlined everywhere; the name is descriptive.
static bool IsPlayerMenu() {
    if (GameTask::Order() != 0 && GameTask::Order()->mState == GameTask::STATE_PLAY) {
        if (TacView::GetInstance() != 0 && TacView::GetInstance()->mIsOpen == 0) {
            const PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetCharaTop() : 0;
            if (player != 0) {
                return player->IsControlLocked() == true;
            }
        }
    }
    return false;
}

// The next functions ask the pad for a button; isChecked: none is pressed while a menu of the player is open.
// 0x80121F08, name descriptive
bool PressKey(int key, int isChecked) {
    if (key == atn::Pad::KEY_33 || (isChecked && IsPlayerMenu())) {
        return false;
    }
    return atn::Pad::instance_->Press(atn::Pad::PORT_0, (atn::Pad::Key)key) != 0;
}

// 0x80121FD4, name descriptive
bool RepeatKey(int key, int isChecked) {
    if (key == atn::Pad::KEY_33 || (isChecked && IsPlayerMenu())) {
        return false;
    }
    return atn::Pad::instance_->Repeat(atn::Pad::PORT_0, (atn::Pad::Key)key) != 0;
}

// 0x801220A0, name descriptive
bool ReleaseKey(int key, int isChecked) {
    if (key == atn::Pad::KEY_33 || (isChecked && IsPlayerMenu())) {
        return false;
    }
    return atn::Pad::instance_->Release(atn::Pad::PORT_0, (atn::Pad::Key)key) != 0;
}

// 0x8012216C, name descriptive
bool OnKey(int key, int isChecked) {
    if (key == atn::Pad::KEY_33 || (isChecked && IsPlayerMenu())) {
        return false;
    }
    return atn::Pad::instance_->On(atn::Pad::PORT_0, (atn::Pad::Key)key) != 0;
}

// Is a stick moved farther than a value. Only inlined; the name is descriptive.
static inline bool IsAnalog(atn::Pad::AnalogStick stick, float value, int isChecked) {
    if (isChecked && IsPlayerMenu()) {
        return false;
    }
    return atn::Pad::instance_->IsAnalogMoved(atn::Pad::PORT_0, stick, value) != 0;
}

// 0x80122238, name descriptive: button that attacks if the settings do not let the player attack by himself
int GetAttackKey() {
    if (atn::Pad::instance_->IsClassicController(atn::Pad::PORT_0)) {
        return atn::Pad::KEY_15;
    }
    return SetConfig::GetInstance()->GetController().mInTacviewType == 0;
}

// 0x80122288, name descriptive
bool IsGatheringEnabled() {
    bool result = true;
    if (GameTask::Order() != 0 && GameTask::Order()->GetGlobalFlag(0xD0) != 0) {
        result = false;
    }
    return result;
}

// 0x801222D4
CharaPadData::CharaPadData() : mGatheringButtonFrame(0), mWindButtonFrame(0), mAction3Frame(0), mCameraRotationY(0.0f), mKeepDirectionFrame(0), mGuardButtonFrame(0) {
    memset(mLocked, 0, sizeof(mLocked));
}

// 0x80122330
void CharaPadData::Update(int isReset) {
    if (isReset) {
        mGatheringButtonFrame = 0;
        ResetCameraRotation();
        UpdateLocks();
        return;
    }
    if (On(0x11) && IsGatheringEnabled()) {
        mGatheringButtonFrame++;
    } else {
        mGatheringButtonFrame = 0;
    }
    if (OnKey(GetKey(8), 1) || ReleaseKey(GetKey(8), 1)) {
        mWindButtonFrame++;
    } else {
        mWindButtonFrame = 0;
    }
    if (On(3)) {
        mAction3Frame++;
    } else {
        mAction3Frame = 0;
    }
    if (On(7)) {
        mGuardButtonFrame++;
    } else {
        mGuardButtonFrame = 0;
    }
    float offset = 0.0f;
    if (GameTask::Order() != 0) {
        const GameCamera& camera = GameTask::Order()->GetCamera();
        offset = camera.GetDefaultParam().mOffsetX / 5.0f;
        offset *= (float)M_PI / 25.0f;
        offset *= 40.0f / camera.GetDefaultParam().mLength;
    }
    if (GetStick(0) < 0.4f) {
        mCameraRotationY = offset + atn::RenderManager::Order()->GetCamera().GetRotation().y;
        mKeepDirectionFrame--;
    } else {
        // The direction is kept for a while after the camera turned.
        float direction = offset + atn::RenderManager::Order()->GetCamera().GetRotation().y;
        if (mKeepDirectionFrame > 0 && atn::fn_80122560(atn::NormalizeAngle(direction - mCameraRotationY)) > (float)M_PI / 4) {
            direction = mCameraRotationY;
        } else {
            mCameraRotationY = direction;
            mKeepDirectionFrame--;
        }
    }
    UpdateLocks();
}

// 0x8012256C
void CharaPadData::UpdateLocks() {
    for (int i = 0; i < ACTION_NUM; i++) {
        if (mLocked[i]) {
            mLocked[i] = 0;
            if (!On(i)) {
                mLocked[i] = 0;
            } else {
                mLocked[i] = 1;
            }
        }
    }
}

// 0x80122C70
// The results are values of atn::Pad::Key.
int CharaPadData::GetKey(int id) const {
    if (mLocked[id]) {
        return 33;
    }
    const Config::PlayerConfig& player = Config::Order()->GetPlayer();
    switch (id) {
        case 0:
            return 4;
        case 1:
            return 5;
        case 2:
            if (SetConfig::GetInstance()->IsAutoAttack()) {
                return 4;
            }
            return GetAttackKey();
        case 3:
            return 4;
        case 4:
            return SetConfig::GetInstance()->IsAutoAttack() ? 33 : 4;
        case 5:
            return 4;
        case 6:
            return 4;
        case 7:
            return atn::Pad::GetInstance()->IsClassicController(atn::Pad::PORT_0) ? 32 : 5;
        case 8:
            return SetConfig::GetInstance()->GetController().mGatheringType == 0 ? 6 : 9;
        case 9:
            switch (SetConfig::GetInstance()->GetWindKey()) {
                case 0:
                    return 4;
                case 1:
                    return 4;
                case 2:
                    return 6;
            }
            break;
        case 10:
            return player.mUnk34 ? 33 : 14;
        case 11:
            return 15;
        case 12:
            return 15;
        case 14:
            return 0;
        case 15:
            return 1;
        case 16:
            return atn::Pad::GetInstance()->IsClassicController(atn::Pad::PORT_0) ? 14 : 15;
        case 17:
            return SetConfig::GetInstance()->GetController().mGatheringType == 0 ? 9 : 6;
        case 18:
            return SetConfig::GetInstance()->GetController().mGatheringType == 0 ? 9 : 6;
        case 19:
            if (SetConfig::GetInstance()->IsAutoAttack()) {
                return 4;
            }
            return GetAttackKey();
        case 20:
            return GetKey(2);
        case 21:
            if (SetConfig::GetInstance()->GetController().mGatheringType == 0) {
                return IsGatheringEnabled() ? 9 : 33;
            }
            return IsGatheringEnabled() ? 6 : 33;
        case 22:
            if (SetConfig::GetInstance()->IsAutoAttack()) {
                return 4;
            }
            return GetAttackKey();
        case 23:
            return 0;
        case 24:
            return 1;
        case 25:
            return 1;
        case 26:
            return 2;
        case 27:
            return 3;
        case 28:
            return SetConfig::GetInstance()->GetController().mAttackType ? atn::Pad::KEY_3 : atn::Pad::KEY_0;
        case 29:
            return SetConfig::GetInstance()->GetController().mAttackType ? atn::Pad::KEY_2 : atn::Pad::KEY_1;
        case 30:
            return SetConfig::GetInstance()->GetController().mGatheringType == 0 ? 9 : 6;
        case 32:
            return player.mUnk38 ? 4 : 33;
        case 31:
            return player.mUnk38 ? 5 : 4;
        case 35:
            return 4;
        case 36:
            return GetKey(7);
        case 37:
            return 12;
        case 38:
            return 13;
        case 39:
        case 41:
            return 4;
        case 40:
        case 42:
            return atn::Pad::GetInstance()->IsClassicController(atn::Pad::PORT_0) ? 15 : 14;
        case 43:
        case 45:
            return atn::Pad::GetInstance()->IsClassicController(atn::Pad::PORT_0) ? 13 : 14;
        case 44:
            return atn::Pad::GetInstance()->IsClassicController(atn::Pad::PORT_0) ? atn::Pad::KEY_7 : atn::Pad::KEY_0;
        case 46:
            return atn::Pad::GetInstance()->IsClassicController(atn::Pad::PORT_0) ? 15 : 14;
        case 48:
            return atn::Pad::GetInstance()->IsClassicController(atn::Pad::PORT_0) ? 15 : 14;
        case 49:
            if (atn::Pad::GetInstance()->IsClassicController(atn::Pad::PORT_0)) {
                return 0;
            }
            return SetConfig::GetInstance()->GetController().mInTacviewType != 0;
        case 50:
            return atn::Pad::GetInstance()->IsClassicController(atn::Pad::PORT_0) ? 6 : 10;
        case 51:
            return atn::Pad::GetInstance()->IsClassicController(atn::Pad::PORT_0) ? 9 : 31;
        case 52:
            return atn::Pad::GetInstance()->IsClassicController(atn::Pad::PORT_0) ? 7 : 15;
        case 53:
            return atn::Pad::GetInstance()->IsClassicController(atn::Pad::PORT_0) ? 8 : 14;
    }
    return 33;
}

// 0x801231D0
int CharaPadData::Press(int id) const {
    const Config::PlayerConfig& player = Config::Order()->GetPlayer();
    switch (id) {
        case 4:
            return PressKey(GetKey(id), 1);
        case 7:
        case 0x24:
            if (atn::Pad::GetInstance()->IsClassicController(atn::Pad::PORT_0)) {
                return PressKey(atn::Pad::KEY_11, 1) || PressKey(GetKey(id), 1);
            }
            return PressKey(GetKey(id), 1);
        case 0x12:
            if (SetConfig::GetInstance()->GetController().mGatheringType == 0) {
                return OnKey(atn::Pad::KEY_9, 1) && mGatheringButtonFrame == 10;
            }
            return OnKey(atn::Pad::KEY_6, 1) && mGatheringButtonFrame == 10;
        case 0x16:
            switch (SetConfig::GetInstance()->GetController().mDiveType) {
                case 0:
                    if (PressKey(GetAttackKey(), 1) && GetStick(0) > 0.4f) {
                        return 1;
                    }
                    if (PressKey(GetKey(id), 1) && GetStick(0) > 0.4f) {
                        return 1;
                    }
                    break;
                case 1:
                    if (PressKey(GetAttackKey(), 1) && GetStick(0) > 0.4f) {
                        return 1;
                    }
                    if (GetStick(0) > 0.4f) {
                        return (On(7) && PressKey(GetKey(id), 1)) ||
                               (OnKey(GetKey(id), 1) && Press(7));
                    }
                    break;
            }
            break;
        case 0xB:
            if (atn::Fabs(atn::Pad::GetInstance()->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_4, 0)) >
                    2.0f &&
                SetConfig::GetInstance()->GetSwingReplay()) {
                return 1;
            }
            return PressKey(GetKey(id), 1);
        case 0xC:
            if (PressKey(GetKey(1), 1)) {
                return 1;
            }
            break;
        case 0xD:
            if (!PressKey(GetKey(0), 1) && RepeatKey(GetKey(0), 1)) {
                return 1;
            }
            break;
        case 0x20:
            if (player.mUnk38) {
                if (!SetConfig::GetInstance()->IsAutoAttack() && !mLocked[0x16] && OnKey(GetAttackKey(), 1)) {
                    return 1;
                }
                return PressKey(GetKey(0x20), 1);
            }
            {
                float value = -atn::Pad::GetInstance()->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_6, 0);
                value += atn::Pad::GetInstance()->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_5, 0);
                return value > 0.6f;
            }
        case 0x21:
            if (player.mUnk38) {
                if (SetConfig::GetInstance()->IsAutoAttack()) {
                    return !OnKey(atn::Pad::KEY_4, 1);
                }
                return !OnKey(GetAttackKey(), 1) && !OnKey(atn::Pad::KEY_4, 1);
            }
            return atn::Pad::GetInstance()->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_6, 0) > 2.0f;
        case 0x23:
            return OnKey(atn::Pad::KEY_4, 1) && mAction3Frame == 8;
        case 8:
            if (SetConfig::GetInstance()->GetWindKey() == 2) {
                return ReleaseKey(GetKey(id), 1) && mWindButtonFrame < 7;
            }
            return PressKey(GetKey(id), 1);
        case 0x2F:
            return PressKey(atn::Pad::KEY_6, 1) || PressKey(atn::Pad::KEY_9, 1);
        case 0x10:
            {
                atn::Pad::Key key = (atn::Pad::Key)GetKey(id);
                return atn::Pad::GetInstance()->Press(atn::Pad::PORT_0, key) != 0;
            }
        case 0x27:
        case 0x28:
            switch (SetConfig::GetInstance()->GetEventUI().mEventSkipType) {
                case 0:
                    return 0;
                case 1:
                case 2:
                    return PressKey(GetKey(id), 1);
                default:
                    return 0;
            }
        case 0x2B:
        case 0x2D:
            return PressKey(GetKey(id), 0);
        default:
            return PressKey(GetKey(id), 1);
    }
    return 0;
}

// 0x801237F0
int CharaPadData::Repeat(int id) const {
    switch (id) {
        case 4:
            return RepeatKey(GetKey(id), 1);
        case 0x12:
            if (SetConfig::instance_->mController.mGatheringType == 0) {
                return OnKey(atn::Pad::KEY_9, 1) && mGatheringButtonFrame == 10;
            }
            return OnKey(atn::Pad::KEY_6, 1) && mGatheringButtonFrame == 10;
        case 0x23:
            return OnKey(atn::Pad::KEY_4, 1) && mAction3Frame == 8;
        case 0x27:
        case 0x28:
            switch (SetConfig::instance_->mEventUI.mEventSkipType) {
                case 1:
                case 2:
                    break;
                default:
                    return 0;
            }
            return RepeatKey(GetKey(id), 1);
        default:
            return RepeatKey(GetKey(id), 1);
    }
}

// 0x80123C7C
int CharaPadData::Release(int id) const {
    switch (id) {
        case 4:
            return ReleaseKey(GetKey(id), 1);
        case 0x12:
            if (SetConfig::instance_->mController.mGatheringType == 0) {
                return ReleaseKey(atn::Pad::KEY_9, 1);
            }
            return ReleaseKey(atn::Pad::KEY_6, 1);
        case 0x23:
            return ReleaseKey(atn::Pad::KEY_4, 1);
        case 0x27:
        case 0x28:
            switch (SetConfig::instance_->mEventUI.mEventSkipType) {
                case 1:
                case 2:
                    break;
                default:
                    return SetConfig::instance_->mEventUI.mEventSkipType == 0;
            }
            return ReleaseKey(GetKey(id), 1);
        default:
            return ReleaseKey(GetKey(id), 1);
    }
}

// 0x801240B4
int CharaPadData::On(int id) const {
    switch (id) {
        case 4:
            return OnKey(GetKey(id), 1);
        case 7:
        case 0x24:
            if (atn::Pad::instance_->IsClassicController(atn::Pad::PORT_0)) {
                return OnKey(atn::Pad::KEY_11, 1) || OnKey(GetKey(id), 1);
            }
            return OnKey(GetKey(id), 1);
        case 0x12:
            if (SetConfig::instance_->mController.mGatheringType == 0) {
                return OnKey(atn::Pad::KEY_9, 1) && mGatheringButtonFrame >= 10;
            }
            return OnKey(atn::Pad::KEY_6, 1) && mGatheringButtonFrame >= 10;
        case 0x23:
            return OnKey(atn::Pad::KEY_4, 1) && mAction3Frame >= 8;
        case 0x27:
        case 0x28:
            switch (SetConfig::instance_->mEventUI.mEventSkipType) {
                case 1:
                case 2:
                    break;
                default:
                    return 0;
            }
            return OnKey(GetKey(id), 1);
        default:
            return OnKey(GetKey(id), 1);
    }
}

// 0x8012476C
int CharaPadData::IsShaken(int id) const {
    if (id == 0x22) {
        if (SetConfig::instance_->mShakeType == 0) {
            return IsAnalog(atn::Pad::ANALOG_STICK_4, 2.0f, 1);
        }
        return IsAnalog(atn::Pad::ANALOG_STICK_0, 2.0f, 1);
    }
    return 0;
}

// 0x801248DC
float CharaPadData::GetStick(atn::Vector3* rotation) const {
    atn::Vector3 stick;
    stick.x = -atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_0, 0);
    stick.y = 0.0f;
    stick.z = -atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_1, 0);
    float length = stick.GetLength();
    if (rotation != 0) {
        atn::DirectionToRotation(stick);
        stick.y = mCameraRotationY - stick.y;
        *rotation = stick;
    }
    return length;
}

// 0x80124B60
int CharaPadData::IsPadDisable() const {
    return IsPlayerMenu();
}

// 0x80124BE4
void CharaPadData::ResetCameraRotation() {
    mCameraRotationY = atn::RenderManager::instance_->GetCamera().GetRotation().y;
    mKeepDirectionFrame = 0;
}

// 0x80124BFC
void CharaPadData::LockKey(int key, int lock) {
    for (int i = 0; i < ACTION_NUM; i++) {
        unsigned char old = mLocked[i];
        mLocked[i] = 0;
        if (key == GetKey(i)) {
            mLocked[i] = lock;
        } else {
            mLocked[i] = old;
        }
    }
}

// Pictures of the buttons in the texture of the controller. The names are descriptive.
struct ButtonTexture {
    wchar_t mName[4];   // +0x00
    atn::Vector4 mUV;   // +0x08
};

enum {
    BUTTON_A,
    BUTTON_B,
    BUTTON_C,
    BUTTON_Z,
    BUTTON_1,
    BUTTON_2,
    BUTTON_PLUS,
    BUTTON_MINUS,
    // The classic controller
    BUTTON_CLASSIC_A = 12,
    BUTTON_CLASSIC_B,
    BUTTON_CLASSIC_X,
    BUTTON_CLASSIC_Y,
    BUTTON_CLASSIC_L,
    BUTTON_CLASSIC_R,
    BUTTON_CLASSIC_ZL,
    BUTTON_CLASSIC_ZR,
    BUTTON_NONE,
    BUTTON_NUM
};

static ButtonTexture sButtonTextures[BUTTON_NUM] = {
    {L"A", atn::Vector4(0.0f, 0.0f, 0.25f, 0.25f)},
    {L"B", atn::Vector4(0.25f, 0.0f, 0.5f, 0.25f)},
    {L"C", atn::Vector4(0.0f, 0.25f, 0.25f, 0.5f)},
    {L"Z", atn::Vector4(0.75f, 0.0f, 1.0f, 0.25f)},
    {L"1", atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
    {L"2", atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
    {L"+", atn::Vector4(0.5f, 0.25f, 0.75f, 0.5f)},
    {L"-", atn::Vector4(0.5f, 0.0f, 0.75f, 0.25f)},
    {L"", atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
    {L"", atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
    {L"", atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
    {L"", atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
    {L"a", atn::Vector4(0.0f, 0.5f, 0.25f, 0.75f)},
    {L"b", atn::Vector4(0.25f, 0.25f, 0.5f, 0.5f)},
    {L"x", atn::Vector4(0.5f, 0.75f, 0.75f, 1.0f)},
    {L"y", atn::Vector4(0.5f, 0.5f, 0.75f, 0.75f)},
    {L"L", atn::Vector4(0.0f, 0.75f, 0.25f, 1.0f)},
    {L"R", atn::Vector4(0.25f, 0.75f, 0.5f, 1.0f)},
    {L"ZL", atn::Vector4(0.75f, 0.5f, 1.0f, 0.75f)},
    {L"ZR", atn::Vector4(0.25f, 0.5f, 0.5f, 0.75f)},
    {L"", atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
};

// 0x80124C6C
atn::Vector4 CharaPadData::GetButtonUv(int id) const {
    switch (id) {
        case 0:
            return atn::Pad::instance_->IsClassicController(atn::Pad::PORT_0) == 0
                       ? sButtonTextures[BUTTON_A].mUV
                       : sButtonTextures[BUTTON_CLASSIC_A].mUV;
        case 1:
            return atn::Pad::instance_->IsClassicController(atn::Pad::PORT_0) == 0
                       ? sButtonTextures[BUTTON_B].mUV
                       : sButtonTextures[BUTTON_CLASSIC_B].mUV;
        case 2:
            return atn::Pad::instance_->IsClassicController(atn::Pad::PORT_0) == 0
                       ? sButtonTextures[BUTTON_A].mUV
                       : sButtonTextures[BUTTON_CLASSIC_A].mUV;
        case 4:
            if (SetConfig::instance_->mController.mAttackType == 0) {
                return sButtonTextures[BUTTON_NONE].mUV;
            }
            return atn::Pad::instance_->IsClassicController(atn::Pad::PORT_0) == 0
                       ? sButtonTextures[BUTTON_A].mUV
                       : sButtonTextures[BUTTON_CLASSIC_A].mUV;
        case 0x10:
            return atn::Pad::instance_->IsClassicController(atn::Pad::PORT_0) == 0
                       ? sButtonTextures[BUTTON_MINUS].mUV
                       : sButtonTextures[BUTTON_CLASSIC_X].mUV;
        case 7:
            return atn::Pad::instance_->IsClassicController(atn::Pad::PORT_0) == 0
                       ? sButtonTextures[BUTTON_B].mUV
                       : sButtonTextures[BUTTON_CLASSIC_R].mUV;
        case 8:
            if (SetConfig::instance_->mController.mGatheringType == 0) {
                return atn::Pad::instance_->IsClassicController(atn::Pad::PORT_0) == 0
                       ? sButtonTextures[BUTTON_C].mUV
                       : sButtonTextures[BUTTON_CLASSIC_L].mUV;
            }
            return atn::Pad::instance_->IsClassicController(atn::Pad::PORT_0) == 0
                       ? sButtonTextures[BUTTON_Z].mUV
                       : sButtonTextures[BUTTON_CLASSIC_ZL].mUV;
        case 0x27:
        case 0x29:
            return atn::Pad::instance_->IsClassicController(atn::Pad::PORT_0) == 0
                       ? sButtonTextures[BUTTON_A].mUV
                       : sButtonTextures[BUTTON_CLASSIC_A].mUV;
        case 0x28:
        case 0x2A:
            return atn::Pad::instance_->IsClassicController(atn::Pad::PORT_0) == 0
                       ? sButtonTextures[BUTTON_PLUS].mUV
                       : sButtonTextures[BUTTON_CLASSIC_Y].mUV;
        case 0x2B:
            return sButtonTextures[BUTTON_PLUS].mUV;
        case 0x30:
            return atn::Pad::instance_->IsClassicController(atn::Pad::PORT_0) == 0
                       ? sButtonTextures[BUTTON_PLUS].mUV
                       : sButtonTextures[BUTTON_CLASSIC_Y].mUV;
        case 0x32:
            return atn::Pad::instance_->IsClassicController(atn::Pad::PORT_0) == 0
                       ? sButtonTextures[BUTTON_C].mUV
                       : sButtonTextures[BUTTON_CLASSIC_L].mUV;
        case 0x33:
            return atn::Pad::instance_->IsClassicController(atn::Pad::PORT_0) == 0
                       ? sButtonTextures[BUTTON_Z].mUV
                       : sButtonTextures[BUTTON_CLASSIC_ZL].mUV;
    }
    return sButtonTextures[BUTTON_NONE].mUV;
}
