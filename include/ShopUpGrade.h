#pragma once
#ifndef SHOPUPGRADE_H
#define SHOPUPGRADE_H

#include "ShopBase.h"
#include "atn/Vector3.h"
#include "atn/static_vector.h"
#include "std/vector.h"

namespace atn {
class D2A_Task;
template <int VAR_MAX, int TEXT_MAX>
class D2A_TaskInstanceBase;
}  // namespace atn

// sizeof 0x26118. Creator 0x8058ABF8, constructor 0x8058AC94, destructor 0x8058B408, vtable 0x80796A44.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class ShopUpGrade : public ShopBase {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk25B7C;
    struct Unk25BCC;
    struct Unk25BD0;
    struct Unk25BD8;
    struct Unk25BDC;
    struct Unk260A4;

    // sizeof 0xC.
    struct Unk260B4 {
        int mUnk00;  // +0x00, 0x8058C058
        int mUnk04;  // +0x04, 0x8058C05C
        int mUnk08;  // +0x08, 0x8058C060
    };

    ShopUpGrade(atn::Task* parent, int arg1, int arg2, int arg3);
    virtual ~ShopUpGrade();           // slot 0, 0x8058B408
    virtual bool Query();             // slot 1, 0x8058B4A8
    virtual void LoopExecute();       // slot 2, 0x8058B868
    virtual void Draw();              // slot 3, 0x8058B930
    virtual void VFunc05(int state);  // slot 5, 0x8058BBB4
    virtual void VFunc06(int state);  // slot 6, 0x8058BE7C
    virtual int GetShopType();        // slot 13, 0x80598870
    virtual void VFunc14();           // slot 14, 0x805987C8

    int mUnk25B68;                                // +0x25B68, 0x8058ACCC
    atn::D2A_Task* mUnk25B6C;                     // +0x25B6C, /data/d2anime/shop_upgrade_top_base.d2a, /data/d2anime/shop_rotta_top_base.d2a, /data/d2an
    atn::D2A_Task* mUnk25B70;                     // +0x25B70, /data/d2anime/shop_upgrade_content.d2a
    atn::D2A_Task* mUnk25B74;                     // +0x25B74, /data/d2anime/shop_material_noitem.d2a
    atn::D2A_Task* mUnk25B78;                     // +0x25B78, /data/d2anime/shop_material_list_base.d2a
    Unk25B7C* mUnk25B7C[10];                      // +0x25B7C, indexed at 0x8058D240; length up to the next known member
    atn::D2A_TaskInstanceBase<32, 8>* mUnk25BA4;  // +0x25BA4, /data/d2anime/shop_color_list.d2a
    atn::Task* mUnk25BA8;                         // +0x25BA8, 0x8058B678
    unsigned char mUnk25BAC[0x4];                 // +0x25BAC, unknown
    atn::Task* mUnk25BB0;                         // +0x25BB0, 0x8058B6A0
    unsigned char mUnk25BB4[0x4];                 // +0x25BB4, unknown
    atn::D2A_TaskInstanceBase<32, 8>* mUnk25BB8;  // +0x25BB8, /data/d2anime/shop_color_list_noitem.d2a
    atn::Task* mUnk25BBC;                         // +0x25BBC, 0x8058B6E8
    unsigned char mUnk25BC0[0x8];                 // +0x25BC0, unknown
    atn::Task* mUnk25BC8;                         // +0x25BC8, 0x8058B72C
    Unk25BCC* mUnk25BCC;                          // +0x25BCC, 0x8058BA44
    Unk25BD0* mUnk25BD0;                          // +0x25BD0, 0x8058BA64
    atn::Task* mUnk25BD4;                         // +0x25BD4, 0x8058B74C
    Unk25BD8* mUnk25BD8;                          // +0x25BD8, 0x8058BA54
    Unk25BDC* mUnk25BDC;                          // +0x25BDC, 0x8058BA74
    atn::D2A_Task* mUnk25BE0;                     // +0x25BE0, indexed at 0x8058BE38; length up to the next known member
    atn::D2A_Task* mUnk25BE4;                     // +0x25BE4, data/d2anime/ui_upgrade00.d2a
    atn::D2A_Task* mUnk25BE8;                     // +0x25BE8, data/d2anime/camp_cursor_upgrade.d2a
    atn::D2A_Task* mUnk25BEC;                     // +0x25BEC, /data/d2anime/camp_sort.d2a
    unsigned char mUnk25BF0[0x138];               // +0x25BF0, constructed by 0x8021154C; an equipment record with its status, see include/db
    atn::Vector3 mUnk25D28;                       // +0x25D28, 0x80597AF8
    float mUnk25D34;                              // +0x25D34, 0x8058AD0C
    float mUnk25D38;                              // +0x25D38, 0x8058AD10
    float mUnk25D3C;                              // +0x25D3C, 0x8058AD14
    float mUnk25D40;                              // +0x25D40, 0x8058AD18
    float mUnk25D44;                              // +0x25D44, 0x8058AD1C
    int mUnk25D48;                                // +0x25D48, 0x8058AD20
    int mUnk25D4C;                                // +0x25D4C, 0x8058AD24
    float mUnk25D50;                              // +0x25D50, 0x8058AD28
    float mUnk25D54;                              // +0x25D54, 0x8058AD2C
    int mUnk25D58;                                // +0x25D58, 0x8058AD30
    int mUnk25D5C;                                // +0x25D5C, 0x8058AD34
    float mUnk25D60;                              // +0x25D60, 0x8058AD38
    float mUnk25D64;                              // +0x25D64, 0x8058AD40
    float mUnk25D68;                              // +0x25D68, 0x8058AD48
    float mUnk25D6C;                              // +0x25D6C, 0x8058AD50
    float mUnk25D70;                              // +0x25D70, 0x8058AD58
    float mUnk25D74;                              // +0x25D74, 0x8058AD60
    float mUnk25D78;                              // +0x25D78, 0x8058AD68
    float mUnk25D7C;                              // +0x25D7C, 0x8058AD3C
    float mUnk25D80;                              // +0x25D80, 0x8058AD44
    float mUnk25D84;                              // +0x25D84, 0x8058AD4C
    float mUnk25D88;                              // +0x25D88, 0x8058AD54
    float mUnk25D8C;                              // +0x25D8C, 0x8058AD5C
    float mUnk25D90;                              // +0x25D90, 0x8058AD64
    float mUnk25D94;                              // +0x25D94, 0x8058AD6C
    unsigned char mUnk25D98[0x8];                 // +0x25D98, unknown
    int mUnk25DA0;                                // +0x25DA0, 0x8058AD70
    unsigned char mUnk25DA4[0x4];                 // +0x25DA4, unknown
    int mUnk25DA8;                                // +0x25DA8, 0x8058AD74
    int mUnk25DAC;                                // +0x25DAC, 0x8058AE3C
    int mUnk25DB0;                                // +0x25DB0, 0x8058AE40
    bool mUnk25DB4;                               // +0x25DB4, 0x8058AD78
    unsigned char mUnk25DB5[0x2F];                // +0x25DB5, unknown; +0x25DD4: address passed to memset at 0x8058AE1C
    int mUnk25DE4;                                // +0x25DE4, 0x8058AD7C
    int mUnk25DE8;                                // +0x25DE8, 0x8058AD80
    int mUnk25DEC;                                // +0x25DEC, 0x8058AD84
    int mUnk25DF0;                                // +0x25DF0, 0x8058AD88
    int mUnk25DF4;                                // +0x25DF4, 0x8058AD8C
    int mUnk25DF8;                                // +0x25DF8, 0x8058AD90
    int mUnk25DFC;                                // +0x25DFC, 0x8058AD94
    int mUnk25E00;                                // +0x25E00, 0x8058ADBC; also indexed with stride 0x14
    int mUnk25E04;                                // +0x25E04, 0x8058ADC0; also indexed with stride 0x14
    int mUnk25E08;                                // +0x25E08, 0x8058ADC4; also indexed with stride 0x14
    int mUnk25E0C;                                // +0x25E0C, 0x8058ADC8; also indexed with stride 0x14
    int mUnk25E10;                                // +0x25E10, 0x8058ADCC; also indexed with stride 0x14
    int mUnk25E14;                                // +0x25E14, 0x8058ADE0
    int mUnk25E18;                                // +0x25E18, 0x8058ADF0
    bool mUnk25E1C;                               // +0x25E1C, 0x8058ADF4
    unsigned char mUnk25E1D[0xF];                 // +0x25E1D, unknown
    bool mUnk25E2C;                               // +0x25E2C, 0x8058ADF8
    unsigned char mUnk25E2D[0xF];                 // +0x25E2D, unknown
    int mUnk25E3C;                                // +0x25E3C, 0x8058ADFC
    int mUnk25E40;                                // +0x25E40, 0x8058AE00
    int mUnk25E44;                                // +0x25E44, 0x8058AE04
    int mUnk25E48;                                // +0x25E48, 0x8058AE08
    int mUnk25E4C;                                // +0x25E4C, 0x8058AE0C
    int mUnk25E50;                                // +0x25E50, 0x8058AE10
    int mUnk25E54;                                // +0x25E54, 0x8058AE14
    atn::Vector3 mUnk25E58;                       // +0x25E58, 0x80597AD4
    float mUnk25E64;                              // +0x25E64, 0x8058AE50
    float mUnk25E68;                              // +0x25E68, 0x8058AE54
    float mUnk25E6C;                              // +0x25E6C, 0x8058AE58
    float mUnk25E70;                              // +0x25E70, 0x8058AE5C
    float mUnk25E74;                              // +0x25E74, 0x8058AE60
    int mUnk25E78;                                // +0x25E78, 0x8058AE64
    int mUnk25E7C;                                // +0x25E7C, 0x8058AE68
    float mUnk25E80;                              // +0x25E80, 0x8058AE6C
    float mUnk25E84;                              // +0x25E84, 0x8058AE70
    int mUnk25E88;                                // +0x25E88, 0x8058AE74
    int mUnk25E8C;                                // +0x25E8C, 0x8058AE78
    float mUnk25E90;                              // +0x25E90, 0x8058AE7C
    float mUnk25E94;                              // +0x25E94, 0x8058AE84
    float mUnk25E98;                              // +0x25E98, 0x8058AE8C
    float mUnk25E9C;                              // +0x25E9C, 0x8058AE94
    float mUnk25EA0;                              // +0x25EA0, 0x8058AE9C
    float mUnk25EA4;                              // +0x25EA4, 0x8058AEA4
    float mUnk25EA8;                              // +0x25EA8, 0x8058AEAC
    float mUnk25EAC;                              // +0x25EAC, 0x8058AE80
    float mUnk25EB0;                              // +0x25EB0, 0x8058AE88
    float mUnk25EB4;                              // +0x25EB4, 0x8058AE90
    float mUnk25EB8;                              // +0x25EB8, 0x8058AE98
    float mUnk25EBC;                              // +0x25EBC, 0x8058AEA0
    float mUnk25EC0;                              // +0x25EC0, 0x8058AEA8
    float mUnk25EC4;                              // +0x25EC4, 0x8058AEB0
    unsigned char mUnk25EC8[0x8];                 // +0x25EC8, unknown
    int mUnk25ED0;                                // +0x25ED0, 0x8058AEB4
    int mUnk25ED4;                                // +0x25ED4, 0x8058AEB8
    int mUnk25ED8;                                // +0x25ED8, 0x8058AF48
    int mUnk25EDC;                                // +0x25EDC, 0x8058AF50
    bool mUnk25EE0;                               // +0x25EE0, 0x8058AEBC
    unsigned char mUnk25EE1[0x33];                // +0x25EE1, unknown; +0x25F04: address passed to memset at 0x8058AF28
    int mUnk25F14;                                // +0x25F14, 0x8058AEC0
    bool mUnk25F18;                               // +0x25F18, 0x8058AEC4
    unsigned char mUnk25F19[0xF];                 // +0x25F19, unknown
    bool mUnk25F28;                               // +0x25F28, 0x8058AEC8
    unsigned char mUnk25F29[0xF];                 // +0x25F29, unknown
    int mUnk25F38;                                // +0x25F38, 0x8058AECC
    int mUnk25F3C;                                // +0x25F3C, 0x8058AED0
    int mUnk25F40;                                // +0x25F40, 0x8058AED4
    int mUnk25F44;                                // +0x25F44, 0x8058AED8
    int mUnk25F48;                                // +0x25F48, 0x8058AEDC
    int mUnk25F4C;                                // +0x25F4C, 0x8058AEE0
    int mUnk25F50;                                // +0x25F50, 0x8058AF00; also indexed with stride 0x14
    int mUnk25F54;                                // +0x25F54, 0x8058AF04; also indexed with stride 0x14
    int mUnk25F58;                                // +0x25F58, 0x8058AF08; also indexed with stride 0x14
    int mUnk25F5C;                                // +0x25F5C, 0x8058AF0C; also indexed with stride 0x14
    int mUnk25F60;                                // +0x25F60, 0x8058AF10; also indexed with stride 0x14
    float mUnk25F64;                              // +0x25F64, 0x8058AF54
    float mUnk25F68;                              // +0x25F68, 0x8058AF58
    float mUnk25F6C;                              // +0x25F6C, 0x8058AF5C
    float mUnk25F70;                              // +0x25F70, 0x8058AF60
    float mUnk25F74;                              // +0x25F74, 0x8058AF64
    float mUnk25F78;                              // +0x25F78, 0x8058AF68
    float mUnk25F7C;                              // +0x25F7C, 0x8058AF6C
    float mUnk25F80;                              // +0x25F80, 0x8058AF70
    int mUnk25F84;                                // +0x25F84, 0x8058AF74
    int mUnk25F88;                                // +0x25F88, 0x8058AF78
    float mUnk25F8C;                              // +0x25F8C, 0x8058AF7C
    float mUnk25F90;                              // +0x25F90, 0x8058AF80
    int mUnk25F94;                                // +0x25F94, 0x8058AF84
    int mUnk25F98;                                // +0x25F98, 0x8058AF88
    float mUnk25F9C;                              // +0x25F9C, 0x8058AF8C
    float mUnk25FA0;                              // +0x25FA0, 0x8058AF94
    float mUnk25FA4;                              // +0x25FA4, 0x8058AF9C
    float mUnk25FA8;                              // +0x25FA8, 0x8058AFA4
    float mUnk25FAC;                              // +0x25FAC, 0x8058AFAC
    float mUnk25FB0;                              // +0x25FB0, 0x8058AFB4
    float mUnk25FB4;                              // +0x25FB4, 0x8058AFBC
    float mUnk25FB8;                              // +0x25FB8, 0x8058AF90
    float mUnk25FBC;                              // +0x25FBC, 0x8058AF98
    float mUnk25FC0;                              // +0x25FC0, 0x8058AFA0
    float mUnk25FC4;                              // +0x25FC4, 0x8058AFA8
    float mUnk25FC8;                              // +0x25FC8, 0x8058AFB0
    float mUnk25FCC;                              // +0x25FCC, 0x8058AFB8
    float mUnk25FD0;                              // +0x25FD0, 0x8058AFC0
    unsigned char mUnk25FD4[0x8];                 // +0x25FD4, unknown
    int mUnk25FDC;                                // +0x25FDC, 0x8058AFC4
    int mUnk25FE0;                                // +0x25FE0, 0x8058AFC8
    int mUnk25FE4;                                // +0x25FE4, 0x8058B054
    int mUnk25FE8;                                // +0x25FE8, 0x8058B05C
    bool mUnk25FEC;                               // +0x25FEC, 0x8058AFCC
    unsigned char mUnk25FED[0x33];                // +0x25FED, unknown; +0x26010: address passed to memset at 0x8058B040
    int mUnk26020;                                // +0x26020, 0x8058AFD0
    bool mUnk26024;                               // +0x26024, 0x8058AFD4
    unsigned char mUnk26025[0xF];                 // +0x26025, unknown
    bool mUnk26034;                               // +0x26034, 0x8058AFD8
    unsigned char mUnk26035[0xF];                 // +0x26035, unknown
    int mUnk26044;                                // +0x26044, 0x8058AFDC
    int mUnk26048;                                // +0x26048, 0x8058AFE0
    int mUnk2604C;                                // +0x2604C, 0x8058AFE4
    int mUnk26050;                                // +0x26050, 0x8058AFE8
    int mUnk26054;                                // +0x26054, 0x8058AFEC
    int mUnk26058;                                // +0x26058, 0x8058AFF0
    int mUnk2605C;                                // +0x2605C, 0x8058B018; also indexed with stride 0x14
    int mUnk26060;                                // +0x26060, 0x8058B01C; also indexed with stride 0x14
    int mUnk26064;                                // +0x26064, 0x8058B020; also indexed with stride 0x14
    int mUnk26068;                                // +0x26068, 0x8058B024; also indexed with stride 0x14
    int mUnk2606C;                                // +0x2606C, 0x8058B028; also indexed with stride 0x14
    int mUnk26070;                                // +0x26070, 0x8058B060
    int mUnk26074;                                // +0x26074, 0x8058B064
    int mUnk26078;                                // +0x26078, 0x8058B068
    int mUnk2607C;                                // +0x2607C, 0x8058B06C
    int mUnk26080;                                // +0x26080, 0x8058B070
    int mUnk26084;                                // +0x26084, 0x8058B074
    int mUnk26088;                                // +0x26088, 0x8058B078
    int mUnk2608C[3];                             // +0x2608C, indexed at 0x8058BCA0; length up to the next known member
    int mUnk26098[3];                             // +0x26098, indexed at 0x8058BCE0; length up to the next known member
    std::vector<Unk260A4> mUnk260A4;              // +0x260A4, destroyed at 0x8058B46C, element type unknown (stride 0x58)
    atn::static_vector<Unk260B4, 7> mUnk260B0;    // +0x260B0, count and elements of 0xC bytes
    int mUnk26108;                                // +0x26108, 0x8058B08C
    int mUnk2610C;                                // +0x2610C, 0x8058B090
    int mUnk26110;                                // +0x26110, 0x8058B094
    unsigned char mUnk26114[0x4];                 // +0x26114, unknown
};

#endif  // SHOPUPGRADE_H
