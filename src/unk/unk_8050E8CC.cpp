#include <string.h>
#include <wchar.h>

#include "atn/Font.h"
#include "atn/NandManager.h"
#include "atn/StringUtil.h"
#include "atn/net/Manager.h"
#include "dwc/dwc_account.h"

extern "C" {
wchar_t* wcsncpy(wchar_t* dest, const wchar_t* src, size_t n);  // missing in the header of the library
unsigned int fn_800DC500(const unsigned char* data, unsigned int size);  // checksum

// Friend list of the SDK, src/dwc/dwc_friend.c. Its header needs the ones of GameSpy.
u8 fn_806ABCF0(const DWCAccount* account, char* statusString);
BOOL fn_806ABF40();
void DWC_DeleteBuddyFriendData(DWCAccount* account);
BOOL fn_806AC0A0(char* data, int arg1);
}

namespace atn {
namespace net {

// Names of the keys for the search of a session.
static const char* sKeyNames[] = {"lw_mode", "lw_group", "lw_level", "lw_penalty", "lw_invite"};

int UserData::sFriendIndex;

UserData::UserData() : mUnk1E0(1), mUnk1E4(0), mUnk1E8(0), mUnk1EC(0), mKey(0), mUnkA04(0) {
    mName[0] = 0;
    memset(&mSetting, 0, sizeof(mSetting));
    memset(mFriendNames, 0, sizeof(mFriendNames));
    memset(mKeys, 0, sizeof(mKeys));
    for (int i = 0; i < FRIEND_NUM; i++) {
        atn::swprintf(mFriendNames[i], L"Friend%02d\0", i + 1);
    }
}

// Writes a friend to the log of the SDK.
inline void UserData::ReportFriend(int no) const {
    char status[0x101];
    status[0] = 0;
    std::wstring text(fn_8050F85C(no, status, 0));
    char sjis[0x200];
    atn::Font::instance_->ConvertSjis(sjis, text.c_str(), sizeof(sjis));
    fn_806D05A0(&mUserData, &mFriends[no]);
}

inline void UserData::ReportFriends() const {
    for (int i = 0; i < FRIEND_NUM; i++) {
        if (fn_806CFAC0(&mFriends[i])) {
            ReportFriend(i);
        }
    }
}

int UserData::fn_8050E998() {
    fn_806CFB00(&mUserData);
    fn_806D0810(&mUserData);
    memset(mFriends, 0, sizeof(mFriends));
    ReportFriends();
    wcsncpy(mName, L"", 16);
    memset(&mSetting, 0, sizeof(mSetting));
    return 1;
}

int UserData::fn_8050EAE8() {
    return fn_806CFE90(&mUserData);
}

inline unsigned int UserData::CalcCheckSum() const {
    return fn_800DC500((const unsigned char*)this, (const unsigned char*)&mCheckSum - (const unsigned char*)this);
}

int UserData::fn_8050EAEC() {
    mUnk1E0 = 1;
    mCheckSum = CalcCheckSum();
    return 1;
}

int UserData::fn_8050EB30() const {
    if (mUnk1E0 >= 1) {
        return mCheckSum != CalcCheckSum();
    }
    return 0;
}

int UserData::fn_8050EB8C() {
    mKey = fn_806D01C0(&mUserData);
    return mKey != 0;
}

void UserData::Save() {
    if (fn_806CFE90(&mUserData)) {
        fn_806CFEA0(&mUserData);
        atn::NandManager::fn_800A5218("online/playerinfo7", 0, (const signed char*)&mUserData, sizeof(mUserData));
    }
    atn::NandManager::fn_800A5218("online/playerinfo7", sizeof(mUserData), (const signed char*)mFriends, 0x9B0);
}

inline int UserData::HasFriend(const DWCAccount* account) const {
    for (int i = 0; i < FRIEND_NUM; i++) {
        if (fn_806D04E0(&mFriends[i], account)) {
            return 1;
        }
    }
    return 0;
}

int UserData::fn_8050EBCC(u64 key, int save) {
    char text[0x200];
    atn::Font::instance_->ConvertSjis(text, fn_8050F474(key).c_str(), sizeof(text));
    if (key == mKey && key != 0) {
        mUnkA04 = 1;
        return 0;
    }
    if (key == 0 || !fn_806CF2F0(&mUserData, key)) {
        mUnkA04 = 3;
        return 0;
    }
    int no;
    for (no = fn_8050F5AC(0); no != -1; no = fn_8050F668(0)) {
        if (key == fn_8050F768(no)) {
            mUnkA04 = 2;
            return 0;
        }
    }
    no = fn_8050F408();
    if (no == -1) {
        mUnkA04 = 4;
        return 0;
    }
    if (!fn_806ABF40()) {
        mUnkA04 = 5;
        return 0;
    }
    DWCAccount account;
    fn_806D0260(&account, key);
    if (HasFriend(&account)) {
        return 0;
    }
    mFriends[no] = account;
    fn_8050F738(no, L"");
    memcpy(&mKeys[no], &key, sizeof(key));
    if (save) {
        Save();
    }
    mUnkA04 = 0;
    return 1;
}

int UserData::fn_8050EF18(int no, int save) {
    if (!fn_806ABF40()) {
        return 0;
    }
    DWC_DeleteBuddyFriendData(&mFriends[no]);
    if (save) {
        Save();
    }
    return 1;
}

void UserData::fn_8050EFD0(const wchar_t* name, int save) {
    if (wcscmp(mName, name) != 0) {
        wcscpy(mName, name);
        if (save) {
            Save();
        }
        fn_8050F19C();
    }
}

void UserData::fn_8050F19C() {
    std::wstring text(L"\\name\\");
    text += mName;
    char sjis[0x100];
    atn::Font::instance_->ConvertSjis(sjis, text.c_str(), text.size() * sizeof(wchar_t));
    fn_806AC0A0(sjis, 0);
}

const wchar_t* UserData::fn_8050F2F4(const DWCAccount* account, char* status, int* state) const {
    if (status != 0) {
        status[0] = 0;
    }
    if (account == 0) {
        return 0;
    }
    unsigned char result = fn_806ABCF0(account, status);
    if (state != 0) {
        *state = result;
    }
    switch (result) {
        case 0:
            return L"OFFLINE";
        case 1:
            return L"ONLINE";
        case 2:
            return L"PLAYING";
        case 3:
            return L"MATCH ANYBODY";
        case 4:
            return L"MATCH FRIEND";
        case 6:
            return L"MATCH SERVER";
        case 5:
            return L"MATCH CLIENT";
        default:
            return 0;
    }
}

int UserData::fn_8050F408() const {
    for (int i = 0; i < FRIEND_NUM; i++) {
        if (!fn_806CFAC0(&mFriends[i])) {
            return i;
        }
    }
    return -1;
}

std::wstring UserData::fn_8050F468() const {
    return fn_8050F474(mKey);
}

std::wstring UserData::fn_8050F474(u64 key) {
    wchar_t text[0x100];
    if (key != 0) {
        u64 high = key / 10000;
        int part2 = key % 10000;
        int part1 = high % 10000;
        int part0 = high / 10000 % 10000;
        atn::swprintf(text, L"%04d-%04d-%04d", part0, part1, part2);
    } else {
        atn::swprintf(text, L"--------------");
    }
    return std::wstring(text);
}

inline bool UserData::IsAccepted(const DWCAccount* account) {
    if (fn_806CF1B0(account) == DWC_ACCOUNT_GS_PROFILE && fn_806CF0E0(account)) {
        return true;
    }
    return false;
}

int UserData::fn_8050F5AC(unsigned int kind) {
    sFriendIndex = 0;
    return fn_8050F668(kind);
}

int UserData::fn_8050F668(unsigned int kind) {
    for (int i = sFriendIndex; i < sizeof(mFriends) / sizeof(mFriends[0]); i++) {
        sFriendIndex++;
        if (kind == 1 && !IsAccepted(&mFriends[i])) {
            continue;
        }
        if (fn_806CFAC0(&mFriends[i])) {
            return i;
        }
    }
    return -1;
}

const wchar_t* UserData::fn_8050F728(int no) const {
    return mFriendNames[no];
}

void UserData::fn_8050F738(int no, const wchar_t* name) {
    atn::swprintf(mFriendNames[no], L"%s\0", name);
}

int UserData::fn_8050F758(int no) const {
    return fn_806D0060(&mUserData, &mFriends[no]);
}

u64 UserData::fn_8050F768(int no) const {
    u64 key = fn_806D0030(&mFriends[no]);
    if (key == 0) {
        memcpy(&key, &mKeys[no], sizeof(key));
    }
    return key;
}

int UserData::fn_8050F7DC(int no) const {
    switch (fn_806ABCF0(&mFriends[no], 0)) {
        case 0:
            return 0;
        case 1:
            return 1;
        case 2:
        case 3:
        case 4:
        case 5:
            return 2;
        case 6:
            return 3;
        default:
            return -1;
    }
}

const wchar_t* UserData::fn_8050F85C(int no, char* status, int* state) const {
    return fn_8050F2F4(&mFriends[no], status, state);
}

bool UserData::fn_8050F86C(int no) const {
    return fn_806CF1B0(&mFriends[no]) == DWC_ACCOUNT_GS_PROFILE;
}

int UserData::fn_8050F8A4(int no) const {
    return fn_806CF160(&mFriends[no]);
}

const char* UserData::fn_8050F8B4(int no) const {
    return sKeyNames[no];
}

void UserData::fn_8050F8C8(unsigned int start) {
    if (start == 1) {
        mUnk1E8 += 5;
        if (mUnk1E8 > 0x80) {
            mUnk1E8 = 0x80;
        }
    } else {
        mUnk1EC++;
        if (mUnk1EC % 10 == 0) {
            mUnk1E8 -= 10;
        }
        mUnk1E8 -= 5;
        if (mUnk1E8 < 0) {
            mUnk1E8 = 0;
        }
    }
}

}  // namespace net
}  // namespace atn
