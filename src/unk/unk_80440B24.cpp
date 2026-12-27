#include "HomeButtonMenuUtil.h"

#include <revolution/GX.h>
#include <revolution/MTX.h>
#include <revolution/SC.h>
#include <revolution/VI.h>
#include <revolution/WPAD.h>
#include <string.h>

#include "MemoryTag.h"
#include "atn/File.h"
#include "atn/GraphicsDevice.h"
#include "atn/Matrix4x4.h"
#include "atn/MatrixUtil.h"
#include "atn/MemoryManager.h"
#include "atn/WiiPad.h"

// Missing in HBMApi.h.
extern "C" int HBMGetSelectBtnNum(void);

// The names of all functions and constants of this file are unknown or descriptive.

static const char* const sDirectory = "/hbm/HomeButton2";
static const u32 sSoundBufferSize = 0x18700;

static inline float Clamp(float value) {
    return value > 1.0f ? 1.0f : value < -1.0f ? -1.0f : value;
}

static inline atn::Matrix4x4 MakeOrthoMatrix(float left, float right, float top, float bottom, float near, float far) {
    atn::Matrix4x4 matrix;
    C_MTXOrtho(matrix.m, top, bottom, left, right, near, far);
    return matrix;
}

// 0x80440B24: the library asks before it plays a sound
static int fn_80440B24(int event, int arg) {
    return 0;
}

// 0x80440B2C: loads the layouts in the language of the console and sets the options
static void fn_80440B2C(HBMDataInfo* info) {
    char name[256];
    strcpy(name, sDirectory);
    info->region = SCGetLanguage();
    switch (info->region) {
    case SC_LANG_JP:
        strcat(name, "/homeBtn.arc");
        break;
    case SC_LANG_EN:
        strcat(name, "/homeBtn_ENG.arc");
        break;
    case SC_LANG_DE:
        strcat(name, "/homeBtn_GER.arc");
        break;
    case SC_LANG_FR:
        strcat(name, "/homeBtn_FRA.arc");
        break;
    case SC_LANG_SP:
        strcat(name, "/homeBtn_SPA.arc");
        break;
    case SC_LANG_IT:
        strcat(name, "/homeBtn_ITA.arc");
        break;
    case SC_LANG_NL:
        strcat(name, "/homeBtn_NED.arc");
        break;
    case SC_LANG_ZH_S:
        strcat(name, "/homeBtn_CHN.arc");
        break;
    case SC_LANG_KR:
        strcat(name, "/homeBtn_KOR.arc");
        break;
    default:
        info->region = SC_LANG_JP;
        strcat(name, "/homeBtn.arc");
        break;
    }

    unsigned int size = 0;
    char* buffer = atn::FileReadBuffer(name, size, false);
    info->layoutBuf = atn::MemoryManager::Instance()->AllocFromMem2(size, 0x20, MEMORY_TAG_1, "", "", 0, 0);
    memcpy(info->layoutBuf, buffer, size);
    atn::FileFreeBuffer(buffer, false);

    strcpy(name, sDirectory);
    strcat(name, "/SpeakerSe.arc");
    info->spkSeBuf = atn::FileReadBuffer(name, size, false);

    strcpy(name, sDirectory);
    strcat(name, "/home.csv");
    info->msgBuf = atn::FileReadBuffer(name, size, false);

    strcpy(name, sDirectory);
    strcat(name, "/config.txt");
    info->configBuf = atn::FileReadBuffer(name, size, false);
    info->configBufSize = size;

    info->sound_callback = fn_80440B24;
    info->backFlag = FALSE;
    info->cursor = FALSE;
    info->adjust.x = 1.0f;
    info->adjust.y = 1.0f;
    info->frameDelta = 1.0f;
    info->mem = 0;
    info->memSize = 0;
    info->pAllocator = &atn::MemoryManager::Instance()->mMem1Allocator;
    info->messageFlag = FALSE;
}

// 0x80440DC0: moves the pointer with the control pad of the classic controller, returns whether it is pressed
static BOOL fn_80440DC0(u32 hold, Vec2* pos) {
    const float speed = 0.0703125f;
    const float diagonalSpeed = speed * 0.7071f;

    switch (hold & (WPAD_BUTTON_CL_UP | WPAD_BUTTON_CL_LEFT | WPAD_BUTTON_CL_DOWN | WPAD_BUTTON_CL_RIGHT)) {
    case WPAD_BUTTON_CL_UP:
        pos->y -= speed;
        break;
    case WPAD_BUTTON_CL_LEFT:
        pos->x -= speed;
        break;
    case WPAD_BUTTON_CL_DOWN:
        pos->y += speed;
        break;
    case WPAD_BUTTON_CL_RIGHT:
        pos->x += speed;
        break;
    case WPAD_BUTTON_CL_UP | WPAD_BUTTON_CL_LEFT:
        pos->y -= diagonalSpeed;
        pos->x -= diagonalSpeed;
        break;
    case WPAD_BUTTON_CL_UP | WPAD_BUTTON_CL_RIGHT:
        pos->y -= diagonalSpeed;
        pos->x += diagonalSpeed;
        break;
    case WPAD_BUTTON_CL_DOWN | WPAD_BUTTON_CL_LEFT:
        pos->y += diagonalSpeed;
        pos->x -= diagonalSpeed;
        break;
    case WPAD_BUTTON_CL_DOWN | WPAD_BUTTON_CL_RIGHT:
        pos->y += diagonalSpeed;
        pos->x += diagonalSpeed;
        break;
    default:
        return FALSE;
    }
    pos->x = Clamp(pos->x);
    pos->y = Clamp(pos->y);
    return TRUE;
}

// The same with the left stick, inlined in 0x804411DC.
static inline BOOL MoveByStick(float x, float y, Vec2* pos) {
    if (x > 1.0f) {
        x = 1.0f;
    } else if (x < -1.0f) {
        x = -1.0f;
    }
    if (y > 1.0f) {
        y = 1.0f;
    } else if (y < -1.0f) {
        y = -1.0f;
    }
    if (x == 0.0f && y == 0.0f) {
        return FALSE;
    }
    pos->x = Clamp(pos->x + x);
    pos->y = Clamp(pos->y - y);
    return TRUE;
}

void fn_80440F64(HBMDataInfo* info, unsigned char** soundData, unsigned char** soundBuffer) {
    BOOL isPal = VIGetTvFormat() == VI_TVFORMAT_PAL;
    BOOL isWide = atn::GraphicsDevice::instance_->mIsWide;

    fn_80440B2C(info);
    if (!isWide) {
        info->adjust.x = 1.0f;
        info->adjust.y = 1.0f;
    } else {
        info->adjust.x = 832.0f / 608.0f;
        info->adjust.y = 1.0f;
    }
    // The game draws every second picture.
    if (isPal) {
        info->frameDelta = 2.4f;
    } else {
        info->frameDelta = 2.0f;
    }
    HBMCreate(info);

    unsigned int size = 0;
    char name[64];
    strcpy(name, sDirectory);
    strcat(name, "/HomeButtonSe.arc");
    char* buffer = atn::FileReadBuffer(name, size, false);
    *soundData = atn::MemoryManager::Instance()->AllocFromMem2(size, 0x20, MEMORY_TAG_1, "", "", 0, 0);
    memcpy(*soundData, buffer, size);
    atn::FileFreeBuffer(buffer, false);
    *soundBuffer = atn::MemoryManager::Instance()->AllocFromMem2(sSoundBufferSize, 0x20, MEMORY_TAG_1, "", "", 0, 0);
    HBMCreateSound(*soundData, *soundBuffer, sSoundBufferSize);
}

void fn_804410C0(HBMDataInfo* info, unsigned char** soundData, unsigned char** soundBuffer) {
    HBMDelete();
    HBMDeleteSound();
    if (info->mem != 0) {
        atn::MemoryManager::Instance()->Free(info->mem);
    }
    atn::MemoryManager::Instance()->Free(info->layoutBuf);
    atn::MemoryManager::Instance()->Free(info->spkSeBuf);
    atn::FileFreeBuffer(static_cast<char*>(info->msgBuf), false);
    atn::FileFreeBuffer(static_cast<char*>(info->configBuf), false);
    atn::MemoryManager::Instance()->Free(*soundData);
    atn::MemoryManager::Instance()->Free(*soundBuffer);
}

void fn_80441170(HBMControllerData* controllers) {
    HBMInit();
    HBMSetAdjustFlag(TRUE);
    for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
        controllers->wiiCon[i].pos.x = 0.0f;
        controllers->wiiCon[i].pos.y = 0.0f;
        controllers->wiiCon[i].use_devtype = 0;
    }
}

int fn_804411DC(HBMControllerData* controllers) {
    HBMUpdateSound();
    u32 type;
    for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
        HBMKPadData* con = &controllers->wiiCon[i];
        s32 result = WPADProbe(i, &type);
        con->use_devtype = type;
        switch (result) {
        case WPAD_ERR_COMMUNICATION_ERROR:
        case WPAD_ERR_TRANSFER:
        case WPAD_ERR_INVALID:
        case WPAD_ERR_CORRUPTED:
        case WPAD_ERR_OK:
            con->kpad = &atn::WiiPad::instance_->mStatus[i][0];
            BOOL isMoved = fn_80440DC0(con->kpad->ex_status.cl.hold, &con->pos);
            isMoved |= MoveByStick(con->kpad->ex_status.cl.lstick.x / 14.222222f,
                                   con->kpad->ex_status.cl.lstick.y / 14.222222f, &con->pos);
            if (!isMoved && con->kpad->dpd_valid_fg > 0) {
                con->pos.x = con->kpad->pos.x;
                con->pos.y = con->kpad->pos.y;
            }
            break;
        default:
            con->kpad = 0;
            break;
        }
    }
    if (HBMCalc(controllers) >= 0) {
        return HBMGetSelectBtnNum();
    }
    return -1;
}

void fn_804413D4() {
    atn::GraphicsDevice* device = atn::GraphicsDevice::instance_;
    // Not used below, but the game still stores the upper halves of the two conversions (0x804413E4).
    float width = device->GetWidth();
    float height = device->GetHeight();
    GXSetColorUpdate(GX_TRUE);

    atn::Matrix4x4 projection;
    if (!device->mIsWide) {
        float scale = 1.0f;
        C_MTXOrtho(projection.m, 228.0f * scale, 228.0f * -scale, 304.0f * -scale, 304.0f * scale, 0.0f, 500.0f);
    } else {
        float scale = 1.0f;
        C_MTXOrtho(projection.m, 228.0f * scale, 228.0f * -scale, 416.0f * -scale, 416.0f * scale, 0.0f, 500.0f);
    }
    device->SetProjectionMatrixOrtho(projection);
    HBMDraw();

    device->SetDefaultState();
    projection = MakeOrthoMatrix(0.0f, device->GetWidth(), 0.0f, device->GetHeight(), 0.0f, -100.0f);
    device->SetProjectionMatrixOrtho(projection);
    device->SetRenderState(atn::STATE_TYPE_6, 0);
    device->SetZMode(0, 7, false);
    device->SetBlend(4, 5);
}
