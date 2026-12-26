#include "ErrorManager.h"

#include <stdio.h>
#include <string.h>

#include "GameTask.h"
#include "HomeButtonMenu.h"
#include "MP/Manager2.h"
#include "MP/ManagerMP.h"
#include "MemoryTag.h"
#include "atn/AudioDevice.h"
#include "atn/Color.h"
#include "atn/D2A_Task.h"
#include "atn/DrawHelper.h"
#include "atn/FadeColor.h"
#include "atn/File.h"
#include "atn/Font.h"
#include "atn/GraphicsDevice.h"
#include "atn/NandManager.h"
#include "atn/Pad.h"
#include "atn/SE.h"
#include "atn/SequenceControl.h"
#include "atn/SoundHandle.h"
#include "atn/SoundManager.h"
#include "atn/VideoTHP.h"
#include "atn/WiiPad.h"

#include <revolution/GX.h>
#include <revolution/MTX.h>
#include <revolution/dvd/dvd.h>
#include <revolution/dvd/dvdfatal.h>

// Missing in dvd.h of libs/.
extern "C" s32 __DVDGetDriveStatus(void);

// Sizes of the font of the console with its header. Missing in OSFont.h of libs/.
#define OS_FONT_SIZE_ANSI (288 + 131072)
#define OS_FONT_SIZE_SJIS (3840 + 1179648)

// Instances of other classes. The original names are unknown.
extern atn::Task* lbl_8087F530;      // parent of the tasks that always exist
extern atn::VideoTHP* lbl_8087F010;  // the movie that is playing

ErrorManager* ErrorManager::instance_;

// Converts a message for the current language, returns the number of characters. The text of the other languages is
// Windows-1252 and not UTF-8.
unsigned int fn_80363C28(wchar_t* dest, const char* text, unsigned long size) {
    if (atn::fn_8006BA30() == 0) {
        return atn::Font::instance_->ConvertUnicode(dest, text, size);
    }
    if (dest == 0 || text == 0) {
        return 0;
    }
    unsigned int count = 0;
    unsigned int length = strlen(text);
    for (unsigned int i = 0; i < length; i++) {
        dest[count++] = (unsigned char)*text;
        if (count >= size - 1) {
            break;
        }
        text++;
    }
    dest[count] = 0;
    return count + 1;
}

// Lines of the messages, by language and Error. The octal numbers are Windows-1252.
static const char* const sUnk8074CCD0[6][ErrorManager::ERROR_NUM][4] = {
    // Japanese
    {
        {"", "", "", ""},
        {"", "", "", ""},
        {"ラストストーリーのディスクを", "セットしてください。", "", ""},
        {"ラストストーリーのディスクを", "セットしてください。", "", ""},
        {"ディスクを読めませんでした。", "くわしくはWii本体の取扱説明書を", "お読みください。", ""},
        {"Wiiリモコンの通信が切れました。", "", "", ""},
        {"Wiiリモコンにヌンチャクまたは", "クラシックコントローラを", "接続してください。", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"Wii本体保存メモリの書き込み/読み出しができませんでした。", "くわしくはWii本体の取扱説明書をお読みください。", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"データが壊れているため、セーブデータを使用できません。", "セーブデータを作り直しますか？", "$Baはい", "$Bmbいいえ"},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"データが壊れているため、セーブデータを使用できません。", "セーブデータを作り直しますか？", "$Baはい", "$Bmbいいえ"},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"Wii本体保存メモリの空き容量が不足しています。",
         "Wiiメニューのデータ管理画面でデータをSDカードに移動するか",
         "データを消去して11ブロックの空きブロックを用意してください。",
         ""},
        {"Wii本体保存メモリの空きファイル数が不足しています。", "Wiiメニューのデータ管理画面でデータをSDカードに移動するか", "データを消去してください。", ""},
        {"Wii本体保存メモリの空き容量が不足しています。",
         "Wiiメニューのデータ管理画面でデータをSDカードに移動するか",
         "データを消去して11ブロックの空きブロックを用意してください。",
         ""},
        {"Wii本体保存メモリの空きファイル数が不足しています。", "Wiiメニューのデータ管理画面でデータをSDカードに移動するか", "データを消去してください。", ""},
        {"", "", "", ""},
        {"Wiiメニューのデータ管理画面を開きますか？", "", "$Baはい", "$Bmbいいえ"},
    },
    // English
    {
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "Please insert The Last Story disc.", "", ""},
        {"", "Please insert The Last Story disc.", "", ""},
        {"The disc could not be read.", "Refer to the Wii Operations", "Manual for details.", ""},
        {"", "Communications with the Wii Remote have been interrupted.", "", ""},
        {"Connect a Nunchuk or", "Classic Controller to", "the Wii Remote.", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"Could not access the Wii System Memory.",
         "Refer to the Wii Operations Manual for details.",
         "",
         ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"The save data cannot be used because the data is corrupted.",
         "Recreate save data?",
         "$BaYes",
         "$BmbNo"},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"The save data cannot be used because the data is corrupted.",
         "Recreate save data?",
         "$BaYes",
         "$BmbNo"},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"There is not enough available space in the Wii System Memory.",
         "Create 11 blocks of free space either by moving data to an SD Card",
         "or deleting data in the Wii console's Data Management screen.",
         ""},
        {"There is not enough available space in the Wii System Memory.",
         "Either move data to an SD Card or delete data in",
         "the Wii console's Data Management screen.",
         ""},
        {"There is not enough available space in the Wii System Memory.",
         "Create 11 blocks of free space either by moving data to an SD Card",
         "or deleting data in the Wii console's Data Management screen.",
         ""},
        {"There is not enough available space in the Wii System Memory.",
         "Either move data to an SD Card or delete data in",
         "the Wii console's Data Management screen.",
         ""},
        {"", "", "", ""},
        {"Return to the Wii Menu Data Management screen?", "", "$BaYes", "$BmbNo"},
    },
    // German
    {
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "Bitte schiebe die The Last Story-Disc ein.", "", ""},
        {"", "Bitte schiebe die The Last Story-Disc ein.", "", ""},
        {"Diese Disc kann nicht gelesen werden.",
         "Bitte lies die Wii-Bedienungsanleitung,",
         "um weitere Informationen zu erhalten.",
         ""},
        {"", "Die Verbindung zur Wii-Fernbedienung wurde unterbrochen.", "", ""},
        {"Bitte ein Nunchuk oder einen Classic Controller",
         "an die Wii-Fernbedienung anschlie\337en.",
         "",
         ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"Auf den Speicher der Wii-Konsole konnte nicht zugegriffen",
         "werden. Bitte lies die Wii-Bedienungsanleitung, um weitere",
         "Informationen zu erhalten.",
         ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"Die Datei ist fehlerhaft und kann daher nicht verwendet werden.",
         "Speicherdaten wiederherstellen?",
         "$BaJa",
         "$BmbNein"},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"Die Datei ist fehlerhaft und kann daher nicht verwendet werden.",
         "Speicherdaten wiederherstellen?",
         "$BaJa",
         "$BmbNein"},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"Nicht gen\374gend freier Platz im Speicher der Wii-Konsole vorhanden.",
         "Bitte rufe den Datenverwaltungsbildschirm der Wii-Konsole auf, um",
         "Daten auf eine SD Card zu verschieben oder zu l\366schen",
         "(erforderliche Bl\366cke: 11)."},
        {"Nicht gen\374gend freier Platz im Speicher der Wii-Konsole vorhanden.",
         "Bitte rufe den Datenverwaltungsbildschirm der Wii-Konsole auf, um",
         "Daten auf eine SD Card zu verschieben oder zu l\366schen.",
         ""},
        {"Nicht gen\374gend freier Platz im Speicher der Wii-Konsole vorhanden.",
         "Bitte rufe den Datenverwaltungsbildschirm der Wii-Konsole auf, um",
         "Daten auf eine SD Card zu verschieben oder zu l\366schen",
         "(erforderliche Bl\366cke: 11)."},
        {"Nicht gen\374gend freier Platz im Speicher der Wii-Konsole vorhanden.",
         "Bitte rufe den Datenverwaltungsbildschirm der Wii-Konsole auf, um",
         "Daten auf eine SD Card zu verschieben oder zu l\366schen.",
         ""},
        {"", "", "", ""},
        {"Zum Datenverwaltungsbildschirm?", "", "$BaJa", "$BmbNein"},
    },
    // French
    {
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "Veuillez ins\351rer le disque The Last Story.", "", ""},
        {"", "Veuillez ins\351rer le disque The Last Story.", "", ""},
        {"Impossible de lire le disque.",
         "Veuillez vous r\351f\351rer au mode",
         "d'emploi Wii pour plus de d\351tails.",
         ""},
        {"", "La connexion avec la t\351l\351commande Wii a \351t\351 interrompue.", "", ""},
        {"Veuillez connecter un Nunchuk ou ",
         "une manette classique \340 la t\351l\351commande Wii.",
         "",
         ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"Impossible d'acc\351der \340 la m\351moire de la console Wii. ",
         "Veuillez vous r\351f\351rer au mode d'emploi Wii pour plus de d\351tails.",
         "",
         ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"Ces donn\351es de sauvegarde ne peuvent pas \352tre utilis\351es car ",
         "le fichier est corrompu. Cr\351er de nouvelles donn\351es de sauvegarde ?",
         "$BaOui",
         "$BmbNon"},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"Ces donn\351es de sauvegarde ne peuvent pas \352tre utilis\351es car ",
         "le fichier est corrompu. Cr\351er de nouvelles donn\351es de sauvegarde ?",
         "$BaOui",
         "$BmbNon"},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"Il n'y a pas assez d'espace libre dans la m\351moire de la console Wii. ",
         "Lib\351rez 11 blocs en transf\351rant des donn\351es vers une carte SD ou ",
         "en les effa\347ant depuis l'\351cran de gestion des donn\351es de la console Wii.",
         ""},
        {"Il n'y a pas assez d'espace libre dans la m\351moire de la console Wii.",
         "Transf\351rez des donn\351es sur une carte SD ou effacez des donn\351es ",
         "inutiles depuis l'\351cran de gestion des donn\351es de la console Wii.",
         ""},
        {"Il n'y a pas assez d'espace libre dans la m\351moire de la console Wii. ",
         "Lib\351rez 11 blocs en transf\351rant des donn\351es vers une carte SD ou ",
         "en les effa\347ant depuis l'\351cran de gestion des donn\351es de la console Wii.",
         ""},
        {"Il n'y a pas assez d'espace libre dans la m\351moire de la console Wii.",
         "Transf\351rez des donn\351es sur une carte SD ou effacez des donn\351es ",
         "inutiles depuis l'\351cran de gestion des donn\351es de la console Wii.",
         ""},
        {"", "", "", ""},
        {"Retourner \340 l'\351cran de gestion des donn\351es du menu Wii ?",
         "",
         "$BaOui",
         "$BmbNon"},
    },
    // Spanish
    {
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "Inserta el disco de The Last Story.", "", ""},
        {"", "Inserta el disco de The Last Story.", "", ""},
        {"No se puede leer el disco. Consulta el",
         "manual de instrucciones de la consola Wii",
         "para obtener m\341s informaci\363n.",
         ""},
        {"", "Se ha interrumpido la conexi\363n con el mando de Wii.", "", ""},
        {"", "Conecta un Nunchuk o un mando cl\341sico al mando de Wii.", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"No se ha podido acceder a la memoria de la consola Wii.",
         "Consulta el manual de instrucciones de la consola Wii",
         "para obtener m\341s informaci\363n.",
         ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"Los datos est\341n da\361ados y no se pueden usar.",
         "\277Quieres crear datos de guardado nuevos?",
         "$BaS\355",
         "$BmbNo"},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"Los datos est\341n da\361ados y no se pueden usar.",
         "\277Quieres crear datos de guardado nuevos?",
         "$BaS\355",
         "$BmbNo"},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"No hay suficiente espacio libre en la memoria de la consola Wii.",
         "Bloques libres necesarios: 11. Transfiere datos a una tarjeta SD o borra",
         "los que no necesites en la pantalla de gesti\363n de datos de la consola Wii.",
         ""},
        {"No hay suficiente espacio libre en la memoria de la consola Wii.",
         "Transfiere datos a una tarjeta SD o borra los que no necesites",
         "en la pantalla de gesti\363n de datos de la consola Wii.",
         ""},
        {"No hay suficiente espacio libre en la memoria de la consola Wii.",
         "Bloques libres necesarios: 11. Transfiere datos a una tarjeta SD o borra",
         "los que no necesites en la pantalla de gesti\363n de datos de la consola Wii.",
         ""},
        {"No hay suficiente espacio libre en la memoria de la consola Wii.",
         "Transfiere datos a una tarjeta SD o borra los que no necesites",
         "en la pantalla de gesti\363n de datos de la consola Wii.",
         ""},
        {"", "", "", ""},
        {"\277Ir a la pantalla de gesti\363n de datos del men\372 de Wii?",
         "",
         "$BaS\355",
         "$BmbNo"},
    },
    // Italian
    {
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "Inserisci il disco di The Last Story.", "", ""},
        {"", "Inserisci il disco di The Last Story.", "", ""},
        {"Impossibile leggere il disco. Per",
         "maggiori informazioni, consulta il",
         "manuale di istruzioni della console Wii.",
         ""},
        {"", "Il collegamento con il telecomando Wii si \350 interrotto.", "", ""},
        {"Collega un Nunchuk o un controller", "tradizionale al telecomando Wii.", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"Impossibile accedere alla memoria della console Wii.",
         "Per maggiori informazioni, consulta il manuale",
         "di istruzioni della console Wii.",
         ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"Il file di salvataggio non pu\362 essere usato perch\351 i dati",
         "sono danneggiati. Ricreare i dati di salvataggio?",
         "$BaS\354",
         "$BmbNo"},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"Il file di salvataggio non pu\362 essere usato perch\351 i dati",
         "sono danneggiati. Ricreare i dati di salvataggio?",
         "$BaS\354",
         "$BmbNo"},
        {"", "", "", ""},
        {"", "", "", ""},
        {"", "", "", ""},
        {"Non c'\350 abbastanza spazio libero nella memoria della console Wii.",
         "Blocchi liberi necessari: 11. Per creare spazio, vai allo schermo",
         "Gestione dati della console Wii e cancella alcuni dati o trasferiscili",
         "in una scheda SD."},
        {"Non c'\350 abbastanza spazio libero nella memoria della console Wii.",
         "Per creare spazio, vai allo schermo Gestione dati della console Wii",
         "e cancella alcuni dati o trasferiscili in una scheda SD.",
         ""},
        {"Non c'\350 abbastanza spazio libero nella memoria della console Wii.",
         "Blocchi liberi necessari: 11. Per creare spazio, vai allo schermo",
         "Gestione dati della console Wii e cancella alcuni dati o trasferiscili",
         "in una scheda SD."},
        {"Non c'\350 abbastanza spazio libero nella memoria della console Wii.",
         "Per creare spazio, vai allo schermo Gestione dati della console Wii",
         "e cancella alcuni dati o trasferiscili in una scheda SD.",
         ""},
        {"", "", "", ""},
        {"Vuoi andare allo schermo Gestione dati del menu Wii?", "", "$BaS\354", "$BmbNo"},
    },
};

// Variables of the layouts for the lines.
static const char* sUnk80789EB0[] = {"select00_text", "select01_text", "select02_text", "string0007(1)"};
static const char* sUnk80789EC0[] = {"select00_text", "select01_text"};

void ErrorManager::fn_80363CE4() {
    if (instance_ == 0) {
        instance_ = new (MEMORY_TAG_1, "", "", 0) ErrorManager;
    }
}

ErrorManager::ErrorManager()
    : mUnk00(ERROR_NONE),
      mUnk04(ERROR_NONE),
      mUnk08(0),
      mUnk0C(0),
      mUnk10(0),
      mUnk14(0),
      mUnk18(0),
      mUnk1C(0),
      mUnk20(0),
      mUnk24(0),
      mUnk28(0),
      mUnk2C(0),
      mUnk30(0),
      mUnk34(0),
      mUnk38(0),
      mUnk3C(0),
      mUnk40(0),
      mUnk44(0) {
    DVDSetAutoFatalMessaging(TRUE);
}

void ErrorManager::fn_80363DBC() {
    if (mUnk20) {
        return;
    }
    if (mUnk24 == 0) {
        if (!mUnk1C) {
            mUnk24 = atn::D2A_Task::SetTask(lbl_8087F530, "/data/d2anime/camp_info4.d2a", 0);
            mUnk24->SetTaskPause(1);
            mUnk24->SetField108(0x13);
            mUnk28 = atn::D2A_Task::SetTask(lbl_8087F530, "/data/d2anime/camp_info4.d2a", 0);
            mUnk28->SetTaskPause(1);
            mUnk2C = atn::D2A_Task::SetTask(lbl_8087F530, "/data/d2anime/camp_info7.d2a", 0);
            mUnk2C->SetTaskPause(1);
            mUnk30 = atn::D2A_Task::SetTask(lbl_8087F530, "/data/d2anime/camp_cursor.d2a", 0);
            mUnk30->SetTaskPause(1);
        }
    } else if (!mUnk34) {
        if (mUnk24->IsQueriedTask() && mUnk28->IsQueriedTask() && mUnk2C->IsQueriedTask()) {
            mUnk24->SetTaskPause(0);
            mUnk24->FreezeTask();
            mUnk24->SetLoop(0);
            mUnk24->GetVars().SetVariablePos("pos0001(1)", -15000.0f, 4);
            mUnk28->SetTaskPause(0);
            mUnk28->FreezeTask();
            mUnk28->SetLoop(0);
            mUnk2C->SetTaskPause(0);
            mUnk2C->FreezeTask();
            mUnk2C->SetLoop(0);
            mUnk30->SetTaskPause(0);
            mUnk30->FreezeTask();
            mUnk30->SetLoop(1);
            mUnk34 = 1;
        }
    }
    if (mUnk44 == 0 && lbl_8087F530 != 0) {
        mUnk44 = atn::FadeColor::fn_8006A250(lbl_8087F530, 1, 0, 0xFF000000);
        mUnk44->mDepth = -10000.0f;
    }

    if (mUnk00 == ERROR_NONE && mUnk04 != ERROR_NONE) {
        mUnk04 = ERROR_NONE;
    }

    int error = ERROR_NONE;
    if (!IsLoading()) {
        if (mUnk0C) {
            atn::WiiPad* pad = atn::WiiPad::instance_;
            if (pad != 0 && !(HomeButtonMenu::instance_ != 0 && HomeButtonMenu::instance_->IsOpen())) {
                if (!atn::WiiPad::instance_->IsConnected(0)) {
                    error = ERROR_PAD_DISCONNECTED;
                }
                int type = pad->mStatus[0][0].dev_type;
                if (mUnk00 != ERROR_PAD_DISCONNECTED && error == ERROR_NONE && mUnk10 <= 0 &&
                    type != WPAD_DEV_FREESTYLE && type != WPAD_DEV_CLASSIC) {
                    error = ERROR_PAD_NO_EXTENSION;
                }
            }
        }
        if (mUnk10 > 0) {
            mUnk10--;
        }
    }
    switch (DVDGetDriveStatus()) {
    case DVD_STATE_FATAL:
        error = ERROR_DVD_FATAL;
        break;
    case DVD_STATE_NO_DISK:
        error = ERROR_DVD_NO_DISK;
        break;
    case DVD_STATE_WRONG_DISK_ID:
        error = ERROR_DVD_WRONG_DISK;
        break;
    case DVD_STATE_DISK_ERROR:
        error = ERROR_DVD_RETRY;
        break;
    }
    // A message of the drive stays while __DVDGetDriveStatus() is 0, one of the Wii Remote while the home button menu is
    // open.
    if (error == ERROR_NONE) {
        if (mUnk00 >= ERROR_DVD_FATAL && mUnk00 <= ERROR_DVD_RETRY && __DVDGetDriveStatus() == 0) {
            error = mUnk00;
        }
        if (GetUnk00() >= ERROR_PAD_DISCONNECTED && GetUnk00() <= ERROR_PAD_NO_EXTENSION &&
            HomeButtonMenu::instance_ != 0 && HomeButtonMenu::instance_->IsOpen()) {
            error = mUnk00;
        }
    }

    if (error == ERROR_NONE) {
        if (mUnk08 > 0) {
            mUnk08--;
        } else if (mUnk00 != ERROR_NONE) {
            if (mUnk00 == ERROR_PAD_DISCONNECTED) {
                mUnk10 = 15;
            }
            mUnk04 = mUnk00;
            mUnk00 = error;
            if (mUnk34 && !mUnk24->IsFreezeTask()) {
                mUnk24->SetTimerStep(-1.0f);
                mUnk38 = 1;
            }
            if (mUnk44 != 0 && mUnk44->mActive) {
                mUnk44->mHold = 0;
                mUnk44->mStep = -1;
                mUnk44->mTime = mUnk44->mDuration + mUnk44->mStart + mUnk44->mHold;
                mUnk44->mActive = 1;
            }
            mUnk48.reset();
        }
    } else if (mUnk00 != error) {
        mUnk00 = error;
        mUnk08 = 3;
        if (!IsLoading()) {
            mUnk38 = 0;
            for (int i = 0; i < 4; i++) {
                wchar_t text[0x100];
                fn_80363C28(text, sUnk8074CCD0[atn::fn_8006BA30()][mUnk00][i], 0x100);
                mUnk24->GetVars().SetVariableString(sUnk80789EB0[i], text);
            }
            mUnk24->SetTimerStep(1.0f);
            mUnk24->MeltTask();
        } else {
            if (mUnk44 != 0) {
                mUnk44->mHold = 30000;
                mUnk44->mStep = 1;
                mUnk44->mTime = 0;
                mUnk44->mActive = 1;
            }
            fn_80364BE8();
        }
        if (mUnk00 >= ERROR_DVD_FATAL && mUnk00 <= ERROR_DVD_RETRY && lbl_8087F610 != 0) {
            lbl_8087F610->fn_804FB534();
        }
    }

    if (mUnk38 && !mUnk24->IsFreezeTask() && mUnk24->GetTimer() <= 0.0f) {
        mUnk24->FreezeTask();
        mUnk38 = 0;
    }
    if (mUnk3C) {
        if (!mUnk28->IsFreezeTask() && mUnk28->GetTimer() <= 0.0f) {
            mUnk28->FreezeTask();
            mUnk3C = 0;
        }
        if (!mUnk2C->IsFreezeTask() && mUnk2C->GetTimer() <= 0.0f) {
            mUnk2C->FreezeTask();
            mUnk3C = 0;
        }
    }
    if (mUnk44 != 0 && mUnk44->mActive && mUnk44->mStep > 0.0f && mUnk44->mTime >= mUnk44->mDuration) {
        mUnk44->mStep = 0;
    }

    if (mUnk00 == ERROR_NONE) {
        if (mUnk14) {
            if (atn::SequenceControl::m_pSequenceControl != 0 && (mUnk14 & 1) == 1) {
                atn::SequenceControl::m_pSequenceControl->SetTaskPause(0);
            }
            if (atn::SoundManager::instance_ != 0 && (mUnk14 & 2) == 2) {
                atn::SoundManager::instance_->SetPauseAll(0, 8, 9);
            }
            if (atn::AudioDevice::instance_ != 0 && (mUnk14 & 4) == 4) {
                atn::AudioDevice::instance_->fn_8004A2CC(0, 8, 0);
            }
            if (lbl_8087F010 != 0 && lbl_8087F010->fn_805BB570() == 5 && (mUnk14 & 8) == 8) {
                lbl_8087F010->fn_805BB584();
            }
            if (GameTask::instance_ != 0) {
                GameTask::instance_->fn_8037177C();
            }
            mUnk14 = 0;
        }
    } else {
        int canPause = 1;
        if (lbl_8087F610 != 0 && lbl_8087F628->IsConnected()) {
            canPause = 0;
        }
        if (atn::NandManager::instance_ != 0 && atn::NandManager::instance_->IsBusy()) {
            canPause = 0;
        }
        if (canPause && !mUnk14) {
            if (atn::SequenceControl::m_pSequenceControl != 0 &&
                !atn::SequenceControl::m_pSequenceControl->IsDeletedTask()) {
                atn::SequenceControl::m_pSequenceControl->SetTaskPause(1);
                mUnk14 |= 1;
            }
            if (atn::SoundManager::instance_ != 0) {
                atn::SoundManager::instance_->SetPauseAll(1, 8, 0);
                mUnk14 |= 2;
            }
            if (atn::AudioDevice::instance_ != 0) {
                atn::AudioDevice::instance_->fn_8004A2CC(1, 8, 0);
                mUnk14 |= 4;
            }
            if (lbl_8087F010 != 0 && lbl_8087F010->fn_805BB570() == 4) {
                lbl_8087F010->fn_805BB578();
                mUnk14 |= 8;
            }
        }
    }
}

void ErrorManager::LoadFontTexture(void* texture) {
    GXTexObj object;
    GXInitTexObj(&object, texture, mUnk48->sheetWidth, mUnk48->sheetHeight, (GXTexFmt)mUnk48->sheetFormat, GX_CLAMP,
                 GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&object, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&object, GX_TEXMAP0);
    Mtx matrix;
    PSMTXScale(matrix, 1.0f / mUnk48->sheetWidth, 1.0f / mUnk48->sheetHeight, 1.0f);
    GXLoadTexMtxImm(matrix, GX_TEXMTX0, GX_MTX_2x4);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);
}

void ErrorManager::DrawString(int x, int y, const char* message) {
    char buffer[0x100];
    int offset = 0;
    sprintf(buffer, "%s\0", message);  // the string pool of the game has a second 0 here (0x8074D927)
    const char* text = buffer;
    while (*text != 0) {
        void* texture;
        u32 u;
        u32 v;
        u32 width;
        text = OSGetFontTexture(text, &texture, &u, &v, &width);
        LoadFontTexture(texture);
        fn_80364DB4(x + offset, y, u, v);
        offset += width;
    }
}

void ErrorManager::fn_803646C4() {
    if (!IsLoading()) {
        if (mUnk00 != ERROR_NONE && (!mUnk34 || mUnk24 == 0 || mUnk24->IsFreezeTask())) {
            float size = 20.0f;
            for (unsigned int i = 0; i < 4; i++) {
                wchar_t text[0x100];
                fn_80363C28(text, sUnk8074CCD0[atn::fn_8006BA30()][mUnk00][i], 0x100);
                atn::DrawHelper::instance_->DrawFontU(80.0f, 80.0f + 1.1f * size * i, -100000.0f, size, size, text,
                                                      0xFFFFFFFF, true, 1, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
            }
        }
    } else if (mUnk00 != ERROR_NONE) {
        if (mUnk48) {
            atn::GraphicsDevice* device = atn::GraphicsDevice::GetInstance();
            device->mClearColor = atn::Color(0.0f, 0.0f, 0.0f, 1.0f).ToArgb();
            device->fn_8007192C();
            device->fn_80075DEC();
            for (unsigned int i = 0; i < 4; i++) {
                DrawString(50, i * 30 + 50, sUnk8074CCD0[atn::fn_8006BA30()][mUnk00][i]);
            }
            device->fn_80071AFC();
            device->fn_80071D60(1);
        } else if (!mUnk34 || mUnk24->IsFreezeTask()) {
            fn_80364BE8();
        }
    }
}

void ErrorManager::fn_80364BE8() {
    if (OSGetFontEncode() == OS_FONT_ENCODE_SJIS) {
        mUnk48.reset((OSFontHeader*)new (MEMORY_TAG_1, "", "", 0) unsigned char[OS_FONT_SIZE_SJIS]);
    } else {
        mUnk48.reset((OSFontHeader*)new (MEMORY_TAG_1, "", "", 0) unsigned char[OS_FONT_SIZE_ANSI]);
    }
    OSInitFont(mUnk48.get());

    Mtx44 projection;
    C_MTXOrtho(projection, 0.0f, (float)atn::GraphicsDevice::instance_->mHeight, 0.0f,
               (float)atn::GraphicsDevice::instance_->mWidth, 0.0f, -100.0f);
    GXSetProjection(projection, GX_ORTHOGRAPHIC);
    Mtx modelView;
    PSMTXIdentity(modelView);
    GXLoadPosMtxImm(modelView, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_CLEAR);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S16, 0);
}

void ErrorManager::fn_80364DB4(int x, int y, int u, int v) {
    s16 left = x;
    s16 right = left + mUnk48->cellWidth;
    s16 top = y;
    s16 bottom = top + mUnk48->cellHeight;
    s16 textureLeft = u;
    s16 textureRight = u + mUnk48->cellWidth;
    s16 textureTop = v;
    s16 textureBottom = v + mUnk48->cellHeight;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(left, top, 0);
    GXTexCoord2s16(textureLeft, textureTop);
    GXPosition3s16(right, top, 0);
    GXTexCoord2s16(textureRight, textureTop);
    GXPosition3s16(right, bottom, 0);
    GXTexCoord2s16(textureRight, textureBottom);
    GXPosition3s16(left, bottom, 0);
    GXTexCoord2s16(textureLeft, textureBottom);
    GXEnd();
}

void ErrorManager::fn_80364E7C(int error) {
    if (!mUnk34) {
        return;
    }
    if (error == ERROR_NAND_BROKEN2 || error == ERROR_NAND_BROKEN || error == ERROR_OPEN_DATA_MANAGER) {
        for (int i = 0; i < 2; i++) {
            wchar_t text[0x100];
            fn_80363C28(text, sUnk8074CCD0[atn::fn_8006BA30()][error][i], 0x100);
            mUnk2C->GetVars().SetVariableString(sUnk80789EC0[i], text);
        }
        mUnk2C->SetTimerStep(1.0f);
        mUnk2C->SetTimer(0.0f);
        mUnk2C->MeltTask();
        mUnk30->SetTimerStep(1.0f);
        mUnk30->SetTimer(0.0f);
        mUnk30->MeltTask();
        mUnk40 = 1;
        fn_8036503C();
    } else {
        for (int i = 0; i < 4; i++) {
            wchar_t text[0x100];
            fn_80363C28(text, sUnk8074CCD0[atn::fn_8006BA30()][error][i], 0x100);
            mUnk28->GetVars().SetVariableString(sUnk80789EB0[i], text);
        }
        mUnk28->SetTimerStep(1.0f);
        mUnk28->SetTimer(0.0f);
        mUnk28->MeltTask();
        mUnk40 = 0;
    }
}

void ErrorManager::fn_8036503C() {
    if (!mUnk34) {
        return;
    }
    if (mUnk2C->IsFreezeTask()) {
        return;
    }
    atn::D2ARect rect;
    if (mUnk40 == 0) {
        rect = mUnk2C->GetRect("cursor_point0");
    } else {
        rect = mUnk2C->GetRect("cursor_point1");
    }
    mUnk30->GetVars().SetVariablePos("cursor_pos", rect.mField00, 0);
    mUnk30->GetVars().SetVariablePos("cursor_pos", rect.mField04, 1);
    mUnk30->GetVars().SetVariablePos("cursor_pos", rect.mField10, 4);
    mUnk30->GetVars().SetVariableFloat("wRate", rect.mField08);
    mUnk30->GetVars().SetVariableFloat("hRate", rect.mField0C);

    atn::Pad* pad = atn::Pad::instance_;
    if (pad == 0) {
        return;
    }
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_0) || pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_26)) {
        mUnk40--;
        if (mUnk40 < 0) {
            mUnk40 += 2;
        }
        atn::SE::Play("SE_UICOM_003", 1.0f, 0, -1);
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_1) || pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_25)) {
        mUnk40++;
        if (mUnk40 >= sizeof(sUnk80789EC0) / sizeof(sUnk80789EC0[0])) {
            mUnk40 -= 2;
        }
        atn::SE::Play("SE_UICOM_003", 1.0f, 0, -1);
    }
}

void ErrorManager::fn_80365320() {
    if (!mUnk34) {
        return;
    }
    if (!mUnk28->IsFreezeTask()) {
        mUnk28->SetTimerStep(-1.0f);
    }
    if (!mUnk2C->IsFreezeTask()) {
        mUnk2C->SetTimerStep(-1.0f);
    }
    if (!mUnk30->IsFreezeTask()) {
        mUnk30->FreezeTask();
    }
    mUnk3C = 1;
}
