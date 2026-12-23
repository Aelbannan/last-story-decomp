#include "TutorialTask.h"

#include "CharaTask.h"
#include "Config.h"
#include "EnvSeManager.h"
#include "GameScene.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "HomeButtonMenu.h"
#include "MenuCommonTask.h"
#include "SetConfig.h"
#include "TutorialPopup.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/D2A_Task.h"
#include "atn/File.h"
#include "atn/Font.h"
#include "atn/Keyboard.h"
#include "atn/MatrixUtil.h"
#include "atn/MemoryManager.h"
#include "atn/Pad.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"
#include "atn/SE.h"
#include "atn/SoundManager.h"
#include "atn/StringUtil.h"
#include "db/TutorialInfo.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern "C" {
int fn_80097E80(atn::Model* model, int a);  // updates the motions; have the nodes changed
void fn_803606CC(EnvSeManager* manager, int, int, int frame);
void fn_80360780(EnvSeManager* manager, int, int, int frame);
void fn_8037529C(GameTask* game, int a, int color, int b, int c, int frame);  // starts a fade
}

extern HomeButtonMenu* lbl_8087F4E8;

static const char* const sPageSound = "SE_UICOM_022";

// Movies that exist once for every language.
static const char* sLanguageMovies[] = { "tt005", "tt006", "tt007", "tt007b", "tt009" };

// Motions of the pages in the model of the character.
enum { MOTION_TUTORIAL = 0xEA };

// Function object for the next function; the name is descriptive.
struct ToLower {
    char operator()(char c) const { return tolower(c); }
};

// Stands in for std::transform, which the <algorithm> of the library does not have yet.
template <typename In, typename Out, typename Function>
static inline Out Transform(In first, In last, Out out, Function function) {
    for (; first != last; ++first, ++out) {
        *out = function(*first);
    }
    return out;
}

// 0x805B9ECC
TutorialTask::PageInfo::~PageInfo() {
    if (mVideo != 0) {
        delete mVideo;
    }
}

// 0x805B9F54
TutorialTask* TutorialTask::SetTask(atn::Task* parent, int id, CharaTask* chara) {
    return new (MEMORY_TAG_4, "", "", 0) TutorialTask(parent, id, chara);
}

// 0x805B9FC8
TutorialTask::TutorialTask(atn::Task* parent, int id, CharaTask* chara)
    : atn::Task(parent), mId(id), mInfo(db::GetTutorialInfo(id)), mChara(chara), mTimer(0.0f), mState(STATE_LOAD),
      mLoading(1), mPage(0), mUnk5B4(0), mUnk5B8(0), mUnk5BC(0), mUnk5C0(0) {
    char path[0x100];
    sprintf(path, "database/tutorial/%s", mInfo->mFileName.c_str());
    mFile.VFunc01(path);
    if (mChara != 0) {
        mChara->GetModel()->SetUnk34C(1);
        mChara->GetModel()->SetUnk20(0, 1.0f);
        mChara->GetModel()->SetMotionSpeed(0, 0.0f);
    }
}

// 0x805BA16C
bool TutorialTask::Query() {
    if (mLoading != 0) {
        if (!mFile.IsLoading()) {
            mLoading = 0;
            fn_805BB658();
            mFile.Release();
        }
    } else {
        int loading = 0;
        for (unsigned int i = 0; i < mPages.size(); i++) {
            PageInfo& page = mPages[i];
            if (page.mUsed != 0 && page.mMotion.IsLoading()) {
                loading = 1;
            }
        }
        if (loading == 0 && IsChildTaskAllQueried()) {
            for (unsigned int i = 0; i < mPages.size(); i++) {
                PageInfo& page = mPages[i];
                if (page.mUsed != 0) {
                    page.mLayout->FreezeTask();
                    page.mLayout->SetTaskPause(0);
                    page.mLayout->SetVString("comment", mInfo->mComment.c_str());
                    if (page.mVideo != 0) {
                        page.mLayout->GetVars().SetVariableString("string0009(1)(1)",
                                                                       fn_80116FC0(0, page.mUnk44));
                        page.mLayout->GetVars().SetVariableString("string0009(1)",
                                                                       fn_80116FC0(0, page.mUnk48));
                    }
                    if (page.mMovieLayout != 0) {
                        page.mMovieLayout->FreezeTask();
                        page.mMovieLayout->SetTaskPause(0);
                        page.mMovieLayout->SetTimerStep(0.0f);
                        page.mMovieLayout->SetLoop(0);
                    }
                }
            }
            return true;
        }
    }
    return false;
}

// 0x805BA358
void TutorialTask::Start(const atn::Camera& camera) {
    for (unsigned int i = 0; i < mPages.size(); i++) {
        PageInfo& page = mPages[i];
        if (page.mUsed != 0) {
            if (page.mMotion.IsLoaded() && mChara != 0) {
                mChara->GetModel()->fn_80097A9C(i + MOTION_TUTORIAL, page.mMotion);
            }
            page.mLayout->SetTimer(0.0f);
            page.mLayout->FreezeTask();
        }
    }
    mPage = 0;
    mCamera = camera;
    mNextCamera = mCamera;
    if (mChara != 0) {
        mPosition = mChara->GetPosition();
        mRotation = mChara->GetDirection();
    } else {
        mPosition = lbl_807C7030;
        mRotation = lbl_807C7030;
    }
    fn_805BA938();
}

// 0x805BA938
void TutorialTask::fn_805BA938() {
    mTimer = 0.0f;
    mUnk5B4 = 0;
    mUnk5C0 = 0;
    if (mPages[mPage].mType == 1) {
        mUnk5B4 = !SetConfig::GetInstance()->fn_801231B8();
    }
    mState = STATE_PAGE;
    fn_805BC1C4();
    atn::SE::Play(sPageSound, 0.5f, 0, -1);
    mUnk5BC = 1;
    lbl_8087F4E8->mField04.mField84 = 1;
    if (mPages[mPage].mVideo != 0) {
        mUnk5BC = 0;
        mPages[mPage].mVideo->VFunc06();
        mPages[mPage].mLayout->fn_801F45F4();
        atn::D2ARect rect = mPages[mPage].mLayout->GetRect("tt_mv");
        float depth = rect.mField10;
        mPages[mPage].mVideo->mPosition = atn::Vector2(rect.mField00, rect.mField04);
        mPages[mPage].mVideo->mUnk10 = depth;
        mPages[mPage].mVideo->mUnk04 = 1;
        mPages[mPage].mVideo->mUnk0C = 1;
        rect.mField00 -= 256.0f;
        rect.mField04 -= 112.0f;
        rect.mField10 -= 0.0001f;
        mPages[mPage].mMovieLayout->GetVars().SetVariablePos("basePoint", rect.mField00, 0);
        mPages[mPage].mMovieLayout->GetVars().SetVariablePos("basePoint", rect.mField04, 1);
        mPages[mPage].mMovieLayout->GetVars().SetVariablePos("basePoint", rect.mField10, 4);
        if (atn::SoundManager::instance_ != 0 && atn::SoundManager::instance_->fn_800D089C(1, 0) > 0 &&
            EnvSeManager::instance_ != 0) {
            fn_803606CC(EnvSeManager::instance_, 0, 8, 15);
            fn_80360780(EnvSeManager::instance_, 0, 8, 15);
        }
        lbl_8087F4E8->mField04.mField84 = 0;
    }
}

// 0x805BAC18
void TutorialTask::LoopExecute() {
    PageInfo& page = mPages[mPage];
    switch (mState) {
    case STATE_PAGE: {
        if (page.mMotion.IsLoaded() && mChara != 0) {
            atn::RenderConfig::GetInstance()->fn_80366DF8(1);
            mTimer += 1.0f;
            float rate = 1.0f < mTimer / 15.0f ? 1.0f : mTimer / 15.0f;
            atn::Vector3 cameraPosition(page.mCameraPosition);
            atn::Vector3 cameraTarget(page.mCameraTarget);
            atn::Vector3 position = atn::Lerp(mPosition, mNextPosition, 1.0f < 1.5f * rate ? 1.0f : 1.5f * rate);
            atn::Quaternion oldRotation = atn::fn_805BB510(mRotation.y);
            atn::Quaternion newRotation = atn::fn_805BB510(mNextRotation.y);
            atn::Quaternion rotation = atn::fn_805BB548(oldRotation, newRotation, 1.0f < 1.5f * rate ? 1.0f : 1.5f * rate);
            atn::Matrix3x4 matrix = atn::fn_80147A08(rotation);
            atn::Matrix3x4 newMatrix = atn::fn_80147A08(newRotation);
            cameraPosition.fn_80011410(newMatrix);
            cameraTarget.fn_80011410(newMatrix);
            atn::Vector3 oldDirection = mCamera.GetTarget() - mCamera.GetPosition();
            atn::Vector3 newDirection = cameraTarget - cameraPosition;
            atn::Quaternion oldAngle = atn::fn_801498F0(atn::fn_80011034(oldDirection));
            atn::Quaternion newAngle = atn::fn_801498F0(atn::fn_80011034(newDirection));
            atn::Quaternion angle = atn::fn_805BB548(oldAngle, newAngle, rate);
            atn::Vector3 direction(0.0f, 0.0f,
                                   atn::Lerp(oldDirection.fn_8000D3A4(), newDirection.fn_8000D3A4(), rate));
            direction.fn_80011410(atn::fn_80147A08(angle));
            cameraTarget = atn::Lerp(mCamera.GetTarget(), position + cameraTarget, rate);
            cameraPosition = cameraTarget - direction;
            float angleOfView = atn::Lerp(mCamera.GetAngleOfView(), page.mAngleOfView, rate);
            mNextCamera.SetPosition(cameraPosition);
            mNextCamera.SetTarget(cameraTarget);
            mNextCamera.SetAngleOfView(angleOfView);
            mNextCamera.CalcMatrix();
            atn::RenderManager::GetInstance()->SetCamera(mNextCamera);

            atn::Matrix3x4 world = atn::TransMatrix(position);
            world = atn::fn_8008CD50(matrix, world);
            world.fn_80372754(mChara->fn_803727D4());
            mChara->GetModel()->fn_80316E38(world);
            mChara->GetModel()->SetMotion(0, mPage + MOTION_TUTORIAL, 0.0f, 1, 0, 0.1f, 1);
            mChara->GetModel()->SetMotionFrame(0, page.mMotionFrame);
            fn_80097E80(mChara->GetModel(), 1);
            mChara->GetModel()->fn_8000D430(atn::Model::MotionCallback());
            mChara->fn_80148B38(10.0f);
        } else if (mTimer < 15.0f) {
            mTimer = 15.0f;
        }

        if (mTimer >= 15.0f) {
            if (page.mLayout->IsFreezeTask()) {
                page.mLayout->MeltTask();
                if (page.mVideo != 0) {
                    page.mVideo->fn_805BB55C();
                    page.mMovieLayout->MeltTask();
                }
            }
            if (page.mVideo != 0 && page.mVideo->fn_805BB568()) {
                mUnk5C0 = 1;
            }
            int finished = page.mLayout->IsFinished();
            if (page.mType != 0 && page.mLayout->GetTimer() >= page.mLoopFrame - 1.0f) {
                if (mUnk5B4 == 0) {
                    if (page.mLayout->GetTimer() >= 1.0f + page.mLoopFrame) {
                        page.mLayout->SetTimerStep(-1.0f);
                    } else {
                        page.mLayout->SetTimerStep(1.0f);
                        page.mLayout->SetTimer(page.mLoopFrame - 1.0f);
                        finished = 1;
                    }
                } else {
                    page.mLayout->SetTimerStep(1.0f);
                }
            }
            if (page.mVideo != 0) {
                if (!page.mLayout->IsFinished() && page.mVideo->fn_805BB570() == 4) {
                    page.mVideo->fn_805BB578();
                } else if (page.mLayout->IsFinished() && page.mVideo->fn_805BB570() == 5) {
                    page.mVideo->fn_805BB584();
                }
                if (page.mMovieLayout != 0) {
                    page.mMovieLayout->SetTimer((unsigned int)page.mVideo->VFunc10());
                }
            }
            if (finished != 0) {
                if (mPages[mPage].mType == 1) {
                    if (Config::GetInstance()->GetKeyInput().fn_801231D0(0x25)) {
                        SetConfig::GetInstance()->fn_80122280().mUnk04 = 0;
                    }
                    if (Config::GetInstance()->GetKeyInput().fn_801231D0(0x26)) {
                        SetConfig::GetInstance()->fn_80122280().mUnk04 = 1;
                    }
                    mUnk5B4 = !SetConfig::GetInstance()->fn_801231B8();
                }
                int close = 0;
                if (page.mVideo != 0) {
                    if (mUnk5BC == 0) {
                        if (Config::GetInstance()->GetKeyInput().fn_801231D0(0x29)) {
                            mUnk5BC = 1;
                        }
                        if (atn::Keyboard::GetInstance() != 0 &&
                            atn::Keyboard::GetInstance()->Press(atn::Keyboard::PORT_0, 0xF1B1)) {
                            mUnk5BC = 1;
                        }
                    } else {
                        if (Config::GetInstance()->GetKeyInput().fn_801231D0(0x2A)) {
                            close = 1;
                        }
                        if (atn::Keyboard::GetInstance() != 0 &&
                            atn::Keyboard::GetInstance()->Press(atn::Keyboard::PORT_0, 0xF1B1)) {
                            close = 1;
                        } else if (Config::GetInstance()->GetKeyInput().fn_801231D0(1)) {
                            mUnk5BC = 0;
                        }
                    }
                } else {
                    if (Config::GetInstance()->GetKeyInput().fn_801231D0(0)) {
                        close = 1;
                    }
                    if (atn::Keyboard::GetInstance() != 0 &&
                        atn::Keyboard::GetInstance()->Press(atn::Keyboard::PORT_0, 0xF1B1)) {
                        close = 1;
                    }
                }
                if (mUnk5C0 != 0) {
                    mUnk5BC = 1;
                }
                if (mUnk5BC != 0 && MenuCommonTask::GetInstance() != 0) {
                    if (page.mVideo != 0) {
                        MenuCommonTask::GetInstance()->fn_804A5E40(7, lbl_807C7030, 0);
                    } else {
                        MenuCommonTask::GetInstance()->fn_804A5E40(6, lbl_807C7030, 0);
                    }
                }
                if (close != 0) {
                    atn::RenderConfig::GetInstance()->fn_80366DF8(0);
                    if (mUnk5B8 != 0) {
                        mUnk5B8->VFunc00(0x12);
                    } else {
                        GameTask::GetInstance()->fn_805BB598(0x12);
                    }
                    if (page.mVideo != 0 && page.mMovieLayout != 0) {
                        page.mMovieLayout->FreezeTask();
                    }
                    mState = STATE_CLOSE;
                }
            }
        }
        break;
    }
    case STATE_CLOSE:
        if (mUnk5B8 != 0) {
            mUnk5B8->VFunc01(-1, 0xFFFFFF, 0, 0, 15);
        } else {
            fn_8037529C(GameTask::GetInstance(), -1, 0xFFFFFF, 0, 0, 15);
        }
        fn_805BBD80();
        break;
    case STATE_NEXT_PAGE:
        mTimer += 1.0f;
        if (mTimer >= 15.0f) {
            mCamera = mNextCamera;
            mPosition = mNextPosition;
            mRotation = mNextRotation;
            fn_805BA938();
        }
        break;
    }
}

// 0x805BB5A0
void TutorialTask::Draw() {
    if (mState == STATE_PAGE && mPage < mPages.size() && mPages[mPage].mVideo != 0) {
        atn::D2ARect rect = mPages[mPage].mLayout->GetRect("tt_mv");
        if (mPages[mPage].mLayout->GetTimer() >= rect.mField08) {
            mPages[mPage].mVideo->VFunc08();
        }
    }
}

// 0x805BB658
void TutorialTask::fn_805BB658() {
    atn::Csv csv(mFile.GetBuffer(), mFile.GetSize());
    while (csv.NextLine()) {
        int no = atoi(csv.GetNextCell()) - 1;
        if (no >= 0 && no < (int)mPages.size()) {
            PageInfo& page = mPages[no];
            page.mUsed = 1;
            page.mLayout = atn::D2A_Task::SetTask(this, csv.GetNextCell(), 0);
            page.mLayout->SetTaskPause(1);
            page.mLayout->SetLoop(0);
            page.mType = atoi(csv.GetNextCell());
            page.mLoopFrame = atn::atof(csv.GetNextCell());
            const char* motion = csv.GetNextCell();
            if (*motion != 0) {
                page.mMotion.LoadRequest(motion);
            }
            page.mMotionFrame = atn::atof(csv.GetNextCell());
            page.mCameraPosition.x = atn::atof(csv.GetNextCell());
            page.mCameraPosition.y = atn::atof(csv.GetNextCell());
            page.mCameraPosition.z = atn::atof(csv.GetNextCell());
            page.mCameraTarget.x = atn::atof(csv.GetNextCell());
            page.mCameraTarget.y = atn::atof(csv.GetNextCell());
            page.mCameraTarget.z = atn::atof(csv.GetNextCell());
            page.mAngleOfView = atn::math::DegreeToRadian(atn::atof(csv.GetNextCell()));
            if (strcmp(csv.GetNextCell(), "") != 0) {
                std::string name = csv.GetCell();
                std::string path = "movie/" + name;
                if (atn::fn_8006BA30() != 0 && atn::fn_8006BA30() != 1) {
                    std::string movie = atn::FileGetNameWithoutExtension(name);
                    Transform(movie.begin(), movie.end(), &movie[0], ToLower());
                    for (unsigned int i = 0; i < 5; i++) {
                        if (movie == sLanguageMovies[i]) {
                            path = "movie/" + movie + "_" + atn::GetLangTypeStr() + "." + atn::FileGetExtension(name);
                            break;
                        }
                    }
                }
                page.mVideo = new (MEMORY_TAG_6, "", "", 0) atn::VideoTHP(path.c_str());
                page.mUnk44 = atoi(csv.GetNextCell());
                page.mUnk48 = atoi(csv.GetNextCell());
                std::string layout = "mv_" + atn::FileChangeExtension(name, "d2b");
                page.mMovieLayout = atn::D2A_Task::SetTask(this, layout.c_str(), 0);
                page.mMovieLayout->SetTaskPause(1);
                page.mMovieLayout->SetLoop(0);
            }
        }
    }
}

// 0x805BBD80
void TutorialTask::fn_805BBD80() {
    lbl_8087F4E8->mField04.mField84 = 1;
    mPages[mPage].mLayout->FreezeTask();
    if (mPages[mPage].mVideo != 0) {
        mPages[mPage].mVideo->VFunc07();
        if (mPages[mPage].mMovieLayout != 0) {
            mPages[mPage].mMovieLayout->FreezeTask();
        }
        if (EnvSeManager::instance_ != 0) {
            fn_803606CC(EnvSeManager::instance_, 1, 8, 15);
            fn_80360780(EnvSeManager::instance_, 1, 8, 15);
        }
    }
    mPage++;
    while (mPage < mPages.size()) {
        if (mPages[mPage].mUsed != 0) {
            break;
        }
        mPage++;
    }
    if (mPage < mPages.size()) {
        if (mPages[mPage].mMotion.IsLoaded()) {
            mState = STATE_NEXT_PAGE;
            mTimer = 0.0f;
        } else {
            mCamera = mNextCamera;
            mPosition = mNextPosition;
            mRotation = mNextRotation;
            fn_805BA938();
        }
    } else {
        mState = STATE_END;
        for (unsigned int i = 0; i < mPages.size(); i++) {
            PageInfo& page = mPages[i];
            if (page.mUsed != 0) {
                if (mChara != 0) {
                    mChara->GetModel()->fn_80097A20(i + MOTION_TUTORIAL);
                }
                page.mLayout->FreezeTask();
            }
        }
    }
}

// The same as atn::NormalizeAngle, but fmod gets the full turn as a float.
static inline float NormalizeAngle(float angle) {
    angle = fmod(angle, 2 * (float)M_PI);
    if (angle > (float)M_PI) {
        angle -= 2 * (float)M_PI;
    }
    if (angle < -(float)M_PI) {
        angle += 2 * (float)M_PI;
    }
    return angle;
}

// 0x805BC1C4
void TutorialTask::fn_805BC1C4() {
    if (GameTask::instance_ != 0 && mChara != 0) {
        GameScene* scene = GameTask::instance_->mUnk10D8;
        int no = scene->fn_803C1560(mPosition, mChara->fn_80179D44(), 0, 0, -1.0f, 1);
        atn::Vector3 position = scene->fn_8030C190(no)->mPosition;
        atn::Vector3 rotation = mRotation;
        atn::Vector3 cameraPosition = mPages[mPage].mCameraPosition;
        atn::Vector3 cameraTarget = mPages[mPage].mCameraTarget;
        float angle = -atn::fn_80011034(cameraTarget - cameraPosition).y;
        // The camera needs 20 units of free space in front of the character: first at the place where it is, then at
        // the nearest MovePoint in four directions.
        for (int i = -1; i < 4; i++) {
            position = i == -1 ? mPosition : scene->fn_8030C190(no)->mPosition;
            atn::Vector3 point = position;
            point.y += 5.0f;
            atn::Vector3 front(0.0f, 0.0f, 1.0f);
            front.fn_80011410(atn::RotMatrix('y', rotation.y + angle));
            atn::Vector3 end = point + front * 20.0f;
            if (!atn::ColliList::GetInstance()->fn_8004ED34(0, point, end, 0x80000008, 0, 0)) {
                break;
            }
            if (i >= 0) {
                rotation.y = NormalizeAngle(rotation.y + (float)(M_PI / 2));
            }
        }
        mNextPosition = position;
        mNextRotation = rotation;
    } else {
        mNextPosition = mPosition;
        mNextRotation = mRotation;
    }
}

// 0x805BC6CC
TutorialPopup* TutorialPopup::SetTask(atn::Task* parent, int id, CharaTask* chara) {
    return new (MEMORY_TAG_4, "", "", 0) TutorialPopup(parent, id, chara);
}

// 0x805BC740
TutorialPopup::TutorialPopup(atn::Task* parent, int id, CharaTask* chara)
    : atn::Task(parent), mId(id), mInfo(db::GetTutorialInfo(id)), mChara(chara), mTimer(0.0f), mState(STATE_LOAD),
      mLoading(1), mPage(0), mUnkAC(0.65f), mUnkB0(0) {
    char path[0x100];
    if (atn::FileGetExtension(mInfo->mFileName.c_str()) == "d2b") {
        sprintf(path, "database/tutorial/tutorial_popup_temp.csv");
    } else {
        sprintf(path, "database/tutorial/%s", mInfo->mFileName.c_str());
    }
    mFile.VFunc01(path);
    if (id != 0x8E) {
        mUnkB0 = atn::D2A_Task::SetTask(this, "tips_shd.d2a", 0);
        mUnkB0->SetTaskPause(1);
    }
}

// 0x805BC9F4
bool TutorialPopup::Query() {
    if (mLoading != 0) {
        if (!mFile.IsLoading()) {
            mLoading = 0;
            fn_805BCF08();
            mFile.Release();
        }
    } else if (IsChildTaskAllQueried()) {
        float y = -16.0f;
        if (Config::instance_ != 0) {
            y = Config::instance_->mUI.mTipsYOffset;
        }
        if (mId == 0xC6) {
            y = 0.0f;
        }
        for (unsigned int i = 0; i < mPages.size(); i++) {
            PageInfo& page = mPages[i];
            if (page.mUsed != 0) {
                page.mLayout->FreezeTask();
                page.mLayout->SetTaskPause(0);
                page.mLayout->SetVString("comment", mInfo->mComment.c_str());
                page.mLayout->GetVars().SetVariablePos("basePoint", y, 1);
            }
        }
        if (mUnkB0 != 0) {
            mUnkB0->SetTaskPause(0);
            mUnkB0->SetTimerStep(0.0f);
            mUnkB0->SetLoop(0);
            mUnkB0->SetTimer(0.0f);
            mUnkB0->GetVars().SetVariablePos("basePoint", y, 1);
            atn::Font* font = atn::Font::instance_;
            float width = font->GetFontSizeUnicode(15.0f, fn_80116FC0(0, 0x895472), true, 1, 0.0f);
            mUnkB0->GetVars().SetVariablePos("pos0011(1)", 445.0f - width, 0);
            mUnkB0->GetVars().SetVariablePos("pos0002(1)", 404.0f - width, 0);
        }
        for (unsigned int i = 0; i < mPages.size(); i++) {
            PageInfo& page = mPages[i];
            if (page.mUsed != 0) {
                page.mLayout->SetTimer(0.0f);
                page.mLayout->FreezeTask();
            }
        }
        mPage = 0;
        if (mPages[mPage].mType == 2 && SetConfig::instance_->mUnk24.mUnk04 != 0) {
            mPage = 1;
        }
        mPages[mPage].mLayout->MeltTask();
        mTimer = 0.0f;
        mState = STATE_OPEN;
        return true;
    }
    return false;
}

inline bool TutorialPopup::IsWaiting() const {
    if (mPages[mPage].mType == 1) {
        return mChara == 0 || mChara->GetUnk12A4_40() || mChara->IsUnkM();
    }
    return false;
}

// 0x805BCD00
void TutorialPopup::LoopExecute() {
    if (mState == STATE_END) {
        return;
    }
    PageInfo& page = mPages[mPage];
    switch (mState) {
    case STATE_OPEN:
        if (page.mLayout->IsFinished()) {
            mTimer = 0.0f;
            mState = STATE_WAIT;
        }
        break;
    case STATE_WAIT:
        mTimer += mUnkAC;
        if (atn::Keyboard::instance_ != 0 && atn::Keyboard::instance_->Press(atn::Keyboard::PORT_0, 0xF1B1)) {
            mTimer = page.mFrame;
        }
        if (atn::Pad::instance_ != 0 && Config::instance_->mUnk48C.fn_801231D0(0x2B)) {
            mTimer = page.mFrame;
        }
        if (mTimer >= page.mFrame || IsWaiting()) {
            mState = STATE_CLOSE;
            page.mLayout->SetTimerStep(-1.0f);
        }
        break;
    case STATE_CLOSE:
        if (page.mLayout->GetTimer() <= 1.0f) {
            fn_805BD29C();
        }
        break;
    }
    if (mUnkB0 != 0) {
        mUnkB0->SetTimer(page.mLayout->GetTimer());
    }
}

// 0x805BCF08
void TutorialPopup::fn_805BCF08() {
    atn::Csv csv(mFile.GetBuffer(), mFile.GetSize());
    while (csv.NextLine()) {
        int no = atoi(csv.GetNextCell()) - 1;
        if (no >= 0 && no < (int)mPages.size()) {
            PageInfo& page = mPages[no];
            page.mUsed = 1;
            std::string path = atn::fn_8006B46C(mInfo->mFileName.c_str());
            if (atn::FileGetExtension(mInfo->mFileName.c_str()) == "d2b" && atn::FileExist(path.c_str())) {
                csv.GetNextCell();
                page.mLayout = atn::D2A_Task::SetTask(this, path.c_str(), 0);
            } else {
                page.mLayout = atn::D2A_Task::SetTask(this, csv.GetNextCell(), 0);
            }
            page.mLayout->SetTaskPause(1);
            page.mLayout->SetLoop(0);
            page.mFrame = atn::atof(csv.GetNextCell());
            page.mType = atoi(csv.GetNextCell());
        }
    }
}

// 0x805BD29C
void TutorialPopup::fn_805BD29C() {
    mPages[mPage].mLayout->FreezeTask();
    mPage++;
    while (mPage < mPages.size()) {
        if (mPages[mPage].mUsed != 0) {
            break;
        }
        mPage++;
    }
    if (mPage < mPages.size() && mPages[mPage].mType != 2) {
        mPages[mPage].mLayout->MeltTask();
        mTimer = 0.0f;
        mState = STATE_OPEN;
    } else {
        mState = STATE_END;
        for (unsigned int i = 0; i < mPages.size(); i++) {
            PageInfo& page = mPages[i];
            if (page.mUsed != 0) {
                page.mLayout->FreezeTask();
            }
        }
    }
}

// 0x805BD3B0
TutorialTask::~TutorialTask() {}

// 0x805BD450
TutorialPopup::~TutorialPopup() {}
