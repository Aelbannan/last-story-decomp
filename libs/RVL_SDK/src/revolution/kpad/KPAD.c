#include <revolution/OS.h>
#include <revolution/KPAD.h>

#include <math.h>
#include <string.h>

/* Internal pad state (stride 0x688, 4 pads in lbl_80828318). */
typedef struct KPADObject {
    Vec2 center;  // at 0x0
    s8 error_fg;   // at 0x8
    s8 state_fg;  // at 0x9
    u8 pad[2]; // at 0xA
} KPADObject;

typedef struct KPADInternal {
    KPADStatus status;               // at 0x0
    f32 pos_play_radius;             // at 0xF0
    f32 pos_sensitivity;             // at 0xF4
    f32 hor_play_radius;             // at 0xF8
    f32 hor_sensitivity;             // at 0xFC
    f32 dist_play_radius;            // at 0x100
    f32 dist_sensitivity;            // at 0x104
    f32 acc_play_radius;             // at 0x108
    f32 acc_sensitivity;             // at 0x10C
    f32 dist_init;                   // at 0x110
    Vec2 unk_d4;                     // at 0x114
    Vec2 sec_nrm_hori;               // at 0x11C
    Vec2 center;                     // at 0x124
    f32 dpd_scale;                   // at 0x12C
    KPADObject kobj_sample[4];       // at 0x130
    KPADObject kobj_regular[2];      // at 0x160
    s16 valid_objs;                  // at 0x178
    u8 buf_idx;                      // at 0x17A
    u8 buf_count;                    // at 0x17B
    KPADStatus* mpls_status;         // at 0x17C
    KPADUnifiedWpadStatus kp_ex[16]; // at 0x180
    KPADUnifiedWpadStatus* kp_ex_ptr; // at 0x5A0
    u32 kp_ex_count;                 // at 0x5A4
    f32 sec_length;                  // at 0x5A8
    Vec2 sec_nrm;                    // at 0x5AC
    f32 sec_dist;                    // at 0x5B4
    f32 trust_sec_length;            // at 0x5B8
    Vec hard_acc;                    // at 0x5BC
    Vec2 obj_horizon;                // at 0x5C8
    Vec2 acc_horizon;                // at 0x5D0
    Vec2 unk_5d8;                    // at 0x5D8
    Vec2 ah_circle_pos;              // at 0x5E0
    u16 ah_circle_ct_pad;            // at 0x5E8
    u8 unk_5ea;                      // at 0x5EA
    u8 reading;                      // at 0x5EB
    u16 btn_repeat_time;             // at 0x5EC
    u16 btn_repeat_next;             // at 0x5EE
    u16 btn_repeat_delay;            // at 0x5F0
    u16 btn_repeat_pulse;            // at 0x5F2
    u16 btn_cl_repeat_time;          // at 0x5F4
    u16 btn_cl_repeat_next;          // at 0x5F6
    WPADCallback dpd_callback;       // at 0x5F8
    f32 acc_scale_x;                 // at 0x5FC
    f32 acc_scale_y;                 // at 0x600
    f32 acc_scale_z;                 // at 0x604
    f32 fs_acc_scale_x;              // at 0x608
    f32 fs_acc_scale_y;              // at 0x60C
    f32 fs_acc_scale_z;              // at 0x610
    f32 kobj_frame_min_x;            // at 0x614
    f32 kobj_frame_min_y;            // at 0x618
    f32 kobj_frame_max_x;            // at 0x61C
    f32 kobj_frame_max_y;            // at 0x620
    f32 dist_speed_1;                // at 0x624
    f32 dist_speedM_1;               // at 0x628
    f32 ah_circle_radius2;           // at 0x62C
    f32 unk_630;                     // at 0x630
    f32 unk_634;                     // at 0x634
    WPADSamplingCallback sampling_cb; // at 0x638
    KPADConnectCallback connect_cb;  // at 0x63C
    u8 enable;                       // at 0x640
    u8 unk_641;                      // at 0x641
    u8 dpd_request;                  // at 0x642
    u8 dpd_enabled;                  // at 0x643
    u8 dpd_busy;                     // at 0x644
    u8 dpd_command;                  // at 0x645
    u8 dpd_cb_off_sent;              // at 0x646
    u8 dpd_cb_on_sent;               // at 0x647
    u8 center_changed;               // at 0x648
    u8 aiming_mode;                  // at 0x649
    u8 unk_64a;                      // at 0x64A
    u8 unk_64b;                      // at 0x64B
    u32 pos_mode;                    // at 0x64C
    u32 hor_mode;                    // at 0x650
    u32 dist_mode;                   // at 0x654
    u32 acc_mode;                    // at 0x658
    u32 last_dev_type;               // at 0x65C
    u32 sampling_tick[5];            // at 0x660
    u8 sampling_count[2];            // at 0x674
    u8 mpls_command;                 // at 0x676
    u8 mpls_mode;                    // at 0x677
    u8 mpls_next;                    // at 0x678
    u8 mpls_request;                 // at 0x679
    u8 mpls_busy;                    // at 0x67A
    u8 mpls_cb_pending;              // at 0x67B
    u8 mpls_cb_sent;                 // at 0x67C
    u8 mpls_wait;                    // at 0x67D
    u8 acc_scale_changed;            // at 0x67E
    WPADCallback mpls_callback;      // at 0x680
} KPADInternal;


/* Global tuning/statics - declaration order mirrors the retail .sdata/.sbss
 * split layout (see KPAD.s): .data version string first, then .sdata
 * initialized group, then .sbss zero-init group. */
static char kpad_version_str[] =
    "<< RVL_SDK - KPAD \trelease build: Aug 23 2010 19:48:23 (0x4302_145) >>";
const char* __KPADVersion = kpad_version_str;

f32 lbl_8087EB24 = 1.0f;
Vec2 lbl_8087EB28 = {0.0f, -1.0f};
Vec2 lbl_8087EB30 = {1.0f, 0.0f};
f32 lbl_8087EB38 = 0.2f;
f32 lbl_8087EB3C = 0.05f;
f32 lbl_8087EB40 = 0.07f;
f32 lbl_8087EB44 = 0.06f;
u16 lbl_8087EB48 = 100;
f32 lbl_8087EB4C = 0.05f;
f32 lbl_8087EB50 = 3.0f;
f32 lbl_8087EB54 = 0.04f;
f32 lbl_8087EB58 = 0.9f;
f32 lbl_8087EB5C = 0.9f;
f32 lbl_8087EB60 = 0.9f;
f32 lbl_8087EB64 = 0.7f;
f32 lbl_8087EB68 = 0.1f;
s32 kp_fs_fstick_min = 15;
s32 kp_fs_fstick_max = 71;
s32 kp_cl_stick_min = 60;
s32 kp_cl_stick_max = 308;
s32 kp_cl_trigger_min = 30;
s32 kp_cl_trigger_max = 180;
f32 lbl_8087EB84 = 3.4f;
f32 lbl_8087EB88 = 2.1f;
s32 kp_ex_trigger_max = 0x100;
s32 kp_ex_analog_max = 0x400;
f32 kp_wbc_ave_count = 400.0f;
u8 kp_wbc_wait_count = 200;
f32 lbl_8087EBA4 = 24.0f;

/* Retail .sbss runs lbl_80880194..lbl_808801E0 ascending; this compiler emits
 * file-scope objects in reverse declaration order. */
f32 lbl_808801E0;
f32 lbl_808801DC;
u8 kp_wbc_issued;            // lbl_808801DA
s8 kp_wbc_enabled;           // lbl_808801D9
s8 kp_wbc_setup;             // lbl_808801D8
u16 kp_wbc_tgc_weight_issued; // lbl_808801D6
u8 lbl_808801D5;
u8 lbl_808801D4;
s8 kp_wbc_zero_point_done;   // lbl_808801D3
u8 lbl_808801D2;
u16 kp_wbc_ave_sample_count; // lbl_808801D0
f64 kp_wbc_tgc_weight;
f64 lbl_808801C0;
f64 lbl_808801B8;
f32 lbl_808801B0;
Vec2 lbl_808801A8;
u8 lbl_808801A4;
s32 kp_ex_analog_min;
s32 kp_ex_trigger_min;
s32 kp_stick_clamp_cross;
Vec2 lbl_80880194;

KPADInternal lbl_80828318[4];
f32 lbl_80829D38[3][4];

f64 kp_wbc_ave_sample[4]; // lbl_80829D88
f64 kp_wbc_weight_ave[4]; // lbl_80829D68

extern void WPADSetCallbackByKPAD(s32 callback);
extern s32 WPADControlBLC(s32 chan, u8 command, WPADCallback callback);
extern s32 WBCSetupCalibration(void);
extern s32 WBCGetCalibrationStatus(void);
extern s32 WBCSetZEROPointDummy(void* samples, s32 count);
extern s32 WBCGetBatteryLevel(s32 battery);
extern s32 WBCReadDummy(KPADUnifiedWpadStatus* status, f64* pWeight, s32 count);
extern s32 WBCGetTGCWeightDummy(f64* pTgcWeight, KPADUnifiedWpadStatus* status);
extern u8 fn_80664950(s32 chan);
extern s32 fn_80665B30(s32 chan, u8 command, WPADCallback callback);
void KPADiConnectCallback(s32 chan, s32 result);
void KPADiControlDpdCallback(s32 chan, s32 result);
void fn_80658300(s32 chan, s32 result);
void KPADiSamplingCallback(s32 chan);

// KMPLS.c
extern BOOL fn_80658F30(void);
extern void fn_8065AA50(s32 chan, KPADUnifiedWpadStatus* buffer,
                        KPADUnifiedWpadStatus* extra_buffer, u32 extra_count);
extern void fn_8065AA80(s32 chan, KPADMPStatus* status, s32 index, s32 count,
                        KPADStatus* kpad_status, f64 time);
extern void fn_8065AEB0(void (*callback)(s32 chan, KPADMPStatus* status));

s32 KPADiRead(s32 chan, KPADStatus* status, s32 count, s32* result, s32 param5);
// dead-stripped: declared in revolution/kpad/KPAD.h. Its zero-pulse test
// and +0.5f rounding are the only surviving evidence: the first two .sdata2
// pool entries of this TU (0.0f, 0.5f) precede reset_kpad's constants.
void KPADSetBtnRepeat(s32 chan, f32 delay, f32 pulse) {
    KPADInternal* kp = &lbl_80828318[chan];

    if (pulse != 0.0f) {
        kp->btn_repeat_delay = (u16)(delay + 0.5f);
        kp->btn_repeat_pulse = (u16)(pulse + 0.5f);
    } else {
        kp->btn_repeat_delay = 0;
        kp->btn_repeat_pulse = 0;
    }
}

void reset_kpad(s32 chan) {
    KPADInternal* kp = &lbl_80828318[chan];
    KPADObject* op;
    KPADStatus* sp = &kp->status;
    f32 vv1;

    kp->enable = 0;
    kp->kobj_frame_min_x = -1.0f + lbl_8087EB4C;
    kp->kobj_frame_max_x = 1.0f - lbl_8087EB4C;
    kp->kobj_frame_min_y = -0.75f + lbl_8087EB4C;
    kp->kobj_frame_max_y = 0.75f - lbl_8087EB4C;
    kp->dist_speed_1 = 1.0f / lbl_8087EB54;
    kp->dist_speedM_1 = -1.0f / lbl_8087EB54;
    kp->ah_circle_radius2 = lbl_8087EB40 * lbl_8087EB40;
    kp->unk_634 = lbl_808801E0;
    vv1 = lbl_808801DC;
    kp->unk_630 = vv1;

    sp->hold = sp->trig = sp->release = 0;
    kp->btn_repeat_time = 0;
    kp->btn_repeat_next = kp->btn_repeat_delay;
    kp->status.dpd_valid_fg = 0;
    kp->unk_5ea = 0;

    sp->pos = sp->vec = lbl_808801A8;
    sp->speed = 0.0f;

    sp->horizon.x = kp->acc_horizon.x = kp->obj_horizon.x = 1.0f;
    sp->horizon.y = kp->acc_horizon.y = kp->obj_horizon.y = 0.0f;
    sp->hori_vec = lbl_808801A8;
    sp->hori_speed = 0.0f;

    sp->acc_vertical.x = 1.0f;
    sp->acc_vertical.y = 0.0f;

    sp->dist = kp->dist_init;
    sp->dist_vec = sp->dist_speed = 0.0f;

    kp->sec_dist = sp->dist;
    kp->sec_length = kp->trust_sec_length = vv1 / kp->dist_init;
    kp->sec_nrm = kp->sec_nrm_hori;

    sp->acc.x = sp->acc.z = 0.0f;
    sp->acc.y = -1.0f;
    sp->acc_value = 1.0f;
    sp->acc_speed = 0.0f;
    kp->hard_acc = sp->acc;

    kp->ah_circle_pos = kp->acc_horizon;
    kp->ah_circle_ct_pad = lbl_8087EB48;

    kp->valid_objs = 0;

    op = &kp->kobj_sample[3];
    do {
        op->error_fg = -1;
    } while (--op >= kp->kobj_sample);

    op = &kp->kobj_regular[1];
    do {
        op->error_fg = -1;
    } while (--op >= kp->kobj_regular);

    kp->buf_count = 0;
    kp->unk_641 = 1;
}

void KPADEnableAimingMode(s32 chan) {
    lbl_80828318[chan].center_changed = 1;
    lbl_80828318[chan].aiming_mode = 1;
}

u8 KPADIsEnableAimingMode(s32 chan) {
    return lbl_80828318[chan].aiming_mode;
}

f32 KPADGetSensorHeight(s32 chan) {
    return lbl_80828318[chan].center.y;
}

void calc_button_repeat(KPADInternal* pad, u32 mode, u16 delta) {
    if (pad->status.trig != 0 || pad->status.release != 0) {
        pad->btn_repeat_time = 0;
        pad->btn_repeat_next = pad->btn_repeat_delay;
        if (pad->status.trig != 0) {
            if (pad->btn_repeat_pulse != 0) {
                pad->status.hold |= 0x80000000;
            }
        }
    } else if (pad->status.hold != 0) {
        pad->btn_repeat_time += delta;
        if (pad->btn_repeat_time >= 0x9C40) {
            pad->btn_repeat_time -= 0x9C40;
        }
        if (pad->btn_repeat_time >= pad->btn_repeat_next) {
            pad->status.hold |= 0x80000000;
            pad->btn_repeat_next += pad->btn_repeat_pulse;
            if (pad->btn_repeat_time >= 0x4E20) {
                pad->btn_repeat_time -= 0x4E20;
                pad->btn_repeat_next -= 0x4E20;
            }
        }
    }

    if ((mode - 0x10) <= 3 || mode == 2 || mode == 7) {
        if (pad->status.ex_status.cl.trig != 0 || pad->status.ex_status.cl.release != 0) {
            pad->btn_cl_repeat_time = 0;
            pad->btn_cl_repeat_next = pad->btn_repeat_delay;
            if (pad->status.ex_status.cl.trig != 0) {
                if (pad->btn_repeat_pulse != 0) {
                    pad->status.ex_status.cl.hold |= 0x80000000;
                }
            }
        } else if (pad->status.ex_status.cl.hold != 0) {
            pad->btn_cl_repeat_time += delta;
            if (pad->btn_cl_repeat_time >= 0x9C40) {
                pad->btn_cl_repeat_time -= 0x9C40;
            }
            if (pad->btn_cl_repeat_time >= pad->btn_cl_repeat_next) {
                pad->status.ex_status.cl.hold |= 0x80000000;
                pad->btn_cl_repeat_next += pad->btn_repeat_pulse;
                if (pad->btn_cl_repeat_time >= 0x4E20) {
                    pad->btn_cl_repeat_time -= 0x4E20;
                    pad->btn_cl_repeat_next -= 0x4E20;
                }
            }
        }
    }
}

/* --- remaining catalog stubs (not yet matched) --- */

void read_kpad_button(KPADInternal* kp, u32 mode, u16 delta, u32 buttons, u32 hold,
                      u32 cl_hold) {
    u32 flag;
    u32 old;
    u32 old16;
    u32 diff;

    old = kp->status.hold;
    kp->status.hold = buttons & 0x9FFF;
    old16 = old & 0xFFFF;

    if (mode == 1) {
        flag = (kp->unk_641 != 0) ? -1 : 0;
        kp->status.hold |= (hold & ~flag) & 0x6000;
    }

    diff = kp->status.hold ^ old16;
    kp->status.trig = diff & kp->status.hold;
    kp->status.release = diff & old16;

    if (mode == 2 || (mode - 0x10) <= 1) {
        u32 cl_old16;
        u32 cl_flag;
        u32 cl_diff;

        cl_old16 = kp->status.ex_status.cl.hold & 0xFFFF;
        cl_flag = (kp->unk_641 != 0) ? -1 : 0;
        kp->status.ex_status.cl.hold = (cl_hold & ~cl_flag) & 0xFFFF;
        cl_diff = kp->status.ex_status.cl.hold ^ cl_old16;
        kp->status.ex_status.cl.trig = cl_diff & kp->status.ex_status.cl.hold;
        kp->status.ex_status.cl.release = cl_diff & cl_old16;
    }

    calc_button_repeat(kp, mode, delta);
}

void calc_acc(KPADInternal* kp, f32* acc, f32 acc2) {
    f32 f1, f2, f3;

    f3 = *acc;
    f2 = acc2 - f3;

    if (kp->acc_mode == 0) {
        if (f2 < 0.0f) {
            f1 = -f2;
        } else {
            f1 = f2;
        }

        if (f1 >= kp->acc_play_radius) {
            f1 = 1.0f;
        } else {
            f1 /= kp->acc_play_radius;
            f1 *= f1;
            f1 *= f1;
        }
        f1 *= kp->acc_sensitivity;
        *acc += f1 * f2;
    } else {
        if (f2 < -kp->acc_play_radius) {
            *acc = f3 + kp->acc_sensitivity * (f2 + kp->acc_play_radius);
        } else if (f2 > kp->acc_play_radius) {
            *acc = f3 + kp->acc_sensitivity * (f2 - kp->acc_play_radius);
        }
    }
}

void calc_acc_horizon(KPADInternal* kp) {
    f32 f1, vx, vy, ax, ay;

    f1 = (f32)sqrt(kp->hard_acc.x * kp->hard_acc.x + kp->hard_acc.y * kp->hard_acc.y);
    if (f1 == 0.0f || f1 >= 2.0f) {
        return;
    }
    ax = kp->hard_acc.x / f1;
    ay = kp->hard_acc.y / f1;

    if (f1 > 1.0f) {
        f1 = 2.0f - f1;
    }
    f1 *= f1 * lbl_8087EB3C;

    vx = kp->unk_d4.x * ax + kp->unk_d4.y * ay;
    vy = kp->unk_d4.y * ax - kp->unk_d4.x * ay;
    ax = (vx - kp->acc_horizon.x) * f1 + kp->acc_horizon.x;
    ay = (vy - kp->acc_horizon.y) * f1 + kp->acc_horizon.y;

    f1 = (f32)sqrt(ax * ax + ay * ay);
    if (f1 == 0.0f) {
        return;
    }
    kp->acc_horizon.x = ax / f1;
    kp->acc_horizon.y = ay / f1;

    kp->ah_circle_pos.x += (kp->acc_horizon.x - kp->ah_circle_pos.x) * lbl_8087EB44;
    kp->ah_circle_pos.y += (kp->acc_horizon.y - kp->ah_circle_pos.y) * lbl_8087EB44;

    vx = kp->acc_horizon.x - kp->ah_circle_pos.x;
    vy = kp->acc_horizon.y - kp->ah_circle_pos.y;
    if (vx * vx + vy * vy <= kp->ah_circle_radius2) {
        if (kp->ah_circle_ct_pad != 0) {
            --kp->ah_circle_ct_pad;
        }
    } else {
        kp->ah_circle_ct_pad = lbl_8087EB48;
    }
}

void calc_acc_vertical(KPADInternal* kp) {
    KPADStatus* sp = &kp->status;
    f32 f1, f2, ax, ay;

    ax = (f32)sqrt(f2 = kp->hard_acc.x * kp->hard_acc.x + kp->hard_acc.y * kp->hard_acc.y);
    ay = -kp->hard_acc.z;
    f1 = (f32)sqrt(f2 + ay * ay);
    if (f1 == 0.0f || f1 >= 2.0f) {
        return;
    }
    ax = ax / f1;
    ay /= f1;

    if (f1 > 1.0f) {
        f1 = 2.0f - f1;
    }
    f1 *= f1 * lbl_8087EB3C;

    ax = (ax - sp->acc_vertical.x) * f1 + sp->acc_vertical.x;
    ay = (ay - sp->acc_vertical.y) * f1 + sp->acc_vertical.y;

    f1 = (f32)sqrt(ax * ax + ay * ay);
    if (f1 == 0.0f) {
        return;
    }
    sp->acc_vertical.x = ax / f1;
    sp->acc_vertical.y = ay / f1;
}

static f32 clamp_acc(f32 acc, f32 clamp) {
    if (acc < 0.0f) {
        clamp = -clamp;
        if (acc < clamp) {
            return clamp;
        }
    } else if (acc > clamp) {
        return clamp;
    }
    return acc;
}

void read_kpad_acc(KPADInternal* kp, KPADUnifiedWpadStatus* uwp) {
    KPADStatus* sp = &kp->status;
    Vec t;
    Vec vec;

    switch (uwp->fmt) {
    case 1:
    case 2:
    case 4:
    case 5:
    case 7:
    case 8:
    case 0xB: {
        kp->hard_acc.x = clamp_acc((f32)(s32)(-uwp->u.core.accX) * kp->acc_scale_x, lbl_8087EB84);
        kp->hard_acc.y = clamp_acc((f32)(s32)(-uwp->u.core.accZ) * kp->acc_scale_z, lbl_8087EB84);
        kp->hard_acc.z = clamp_acc((f32)(s32)uwp->u.core.accY * kp->acc_scale_y, lbl_8087EB84);

        vec = sp->acc;
        calc_acc(kp, &sp->acc.x, kp->hard_acc.x);
        calc_acc(kp, &sp->acc.y, kp->hard_acc.y);
        calc_acc(kp, &sp->acc.z, kp->hard_acc.z);
        sp->acc_value =
            (f32)sqrt(sp->acc.x * sp->acc.x + sp->acc.y * sp->acc.y + sp->acc.z * sp->acc.z);

        vec.x -= sp->acc.x;
        vec.y -= sp->acc.y;
        vec.z -= sp->acc.z;
        sp->acc_speed = (f32)sqrt(vec.x * vec.x + vec.y * vec.y + vec.z * vec.z);
        calc_acc_horizon(kp);
        calc_acc_vertical(kp);

        if (uwp->u.core.err == 0 && uwp->u.core.dev == 1) {
            if (uwp->fmt != WPAD_FMT_FS_BTN_ACC && uwp->fmt != WPAD_FMT_FS_BTN_ACC_DPD) {
                break;
            }
            t.x = clamp_acc((f32)(s32)(-uwp->u.fs.fsAccX) * kp->fs_acc_scale_x, lbl_8087EB88);
            t.y = clamp_acc((f32)(s32)(-uwp->u.fs.fsAccZ) * kp->fs_acc_scale_z, lbl_8087EB88);
            t.z = clamp_acc((f32)(s32)uwp->u.fs.fsAccY * kp->fs_acc_scale_y, lbl_8087EB88);

            if (kp->unk_64a != 0) {
                PSMTXMultVec(lbl_80829D38, &t, &t);
            }

            vec = sp->ex_status.fs.acc;
            calc_acc(kp, &sp->ex_status.fs.acc.x, t.x);
            calc_acc(kp, &sp->ex_status.fs.acc.y, t.y);
            calc_acc(kp, &sp->ex_status.fs.acc.z, t.z);
            sp->ex_status.fs.acc_value =
                (f32)sqrt(sp->ex_status.fs.acc.x * sp->ex_status.fs.acc.x +
                          sp->ex_status.fs.acc.y * sp->ex_status.fs.acc.y +
                          sp->ex_status.fs.acc.z * sp->ex_status.fs.acc.z);

            vec.x -= sp->ex_status.fs.acc.x;
            vec.y -= sp->ex_status.fs.acc.y;
            vec.z -= sp->ex_status.fs.acc.z;
            sp->ex_status.fs.acc_speed =
                (f32)sqrt(vec.x * vec.x + vec.y * vec.y + vec.z * vec.z);
        }
        break;
    }
    }
}

s8 select_2obj_first(KPADInternal* kp) {
    KPADObject* op1;
    KPADObject* op2;
    KPADObject* best1;
    KPADObject* best2;
    f32 one;
    f32 best;
    f32 zero;
    f32 d;
    f32 dist;
    f32 inv;
    f32 ny, nx;
    f32 s;
    Vec2 n;

    best = lbl_8087EB58;
    zero = 0.0f;
    one = 1.0f;

    op1 = kp->kobj_sample;
    do {
        if (op1->error_fg != 0) {
            continue;
        }

        op2 = op1 + 1;
        do {
            if (op2->error_fg != 0) {
                continue;
            }

            nx = op2->center.x - op1->center.x;
            ny = op2->center.y - op1->center.y;
            dist = (f32)sqrt(nx * nx + ny * ny);
            inv = one / dist;
            nx *= inv;
            ny *= inv;
            n.x = kp->sec_nrm_hori.x * nx + kp->sec_nrm_hori.y * ny;
            n.y = kp->sec_nrm_hori.y * nx - kp->sec_nrm_hori.x * ny;
            s = kp->unk_630 * inv;
            if (s <= kp->unk_634 || s >= lbl_8087EB50) {
                continue;
            }

            d = kp->acc_horizon.x * n.x + kp->acc_horizon.y * n.y;
            if (d < zero) {
                d = -d;
                if (d > best) {
                    best = d;
                    best1 = op2;
                    best2 = op1;
                }
            } else {
                if (d > best) {
                    best = d;
                    best1 = op1;
                    best2 = op2;
                }
            }
        } while (++op2 <= &kp->kobj_sample[3]);
    } while (++op1 < &kp->kobj_sample[3]);

    if (best == lbl_8087EB58) {
        return 0;
    }

    kp->kobj_regular[0] = *best1;
    kp->kobj_regular[1] = *best2;
    return 2;
}

s8 select_2obj_continue(KPADInternal* kp) {
    KPADObject* op1;
    KPADObject* op2;
    KPADObject* best1;
    KPADObject* best2;
    f32 best = 2.0f;
    f32 d;
    f32 dist;
    f32 inv;
    f32 vx, vy;
    Vec2 nrm;
    s32 neg;

    op1 = kp->kobj_sample;
    do {
        if (op1->error_fg != 0) {
            continue;
        }

        op2 = op1 + 1;
        do {
            if (op2->error_fg != 0) {
                continue;
            }

            vx = op2->center.x - op1->center.x;
            vy = op2->center.y - op1->center.y;
            dist = (f32)sqrt(vx * vx + vy * vy);
            inv = 1.0f / dist;
            nrm.x = vx * inv;
            nrm.y = vy * inv;
            inv *= kp->unk_630;
            if (inv <= kp->unk_634 || inv >= lbl_8087EB50) {
                continue;
            }

            inv -= kp->sec_dist;
            if (inv < 0.0f) {
                inv *= kp->dist_speedM_1;
            } else {
                inv *= kp->dist_speed_1;
            }
            if (inv >= 1.0f) {
                continue;
            }

            d = kp->sec_nrm.x * nrm.x + kp->sec_nrm.y * nrm.y;
            if (d < 0.0f) {
                d = -d;
                neg = 1;
            } else {
                neg = 0;
            }
            if (d <= lbl_8087EB5C) {
                continue;
            }

            inv += (1.0f - d) / (1.0f - lbl_8087EB5C);
            if (inv < best) {
                best = inv;
                if (neg != 0) {
                    best1 = op2;
                    best2 = op1;
                } else {
                    best1 = op1;
                    best2 = op2;
                }
            }
        } while (++op2 <= &kp->kobj_sample[3]);
    } while (++op1 < &kp->kobj_sample[3]);

    if (best == 2.0f) {
        return 0;
    }

    kp->kobj_regular[0] = *best1;
    kp->kobj_regular[1] = *best2;
    return 2;
}

s8 select_1obj_first(KPADInternal* kp) {
    KPADObject* op1;
    f32 vx, vy;
    Vec2 p1, p2;

    vx = kp->sec_nrm_hori.x * kp->acc_horizon.x + kp->sec_nrm_hori.y * kp->acc_horizon.y;
    vy = kp->sec_nrm_hori.y * kp->acc_horizon.x - kp->sec_nrm_hori.x * kp->acc_horizon.y;
    vx *= kp->trust_sec_length;
    vy *= kp->trust_sec_length;

    op1 = kp->kobj_sample;
    do {
        if (op1->error_fg != 0) {
            continue;
        }

        p1.x = op1->center.x - vx;
        p1.y = op1->center.y - vy;
        p2.x = op1->center.x + vx;
        p2.y = op1->center.y + vy;

        if (p1.x <= kp->kobj_frame_min_x || p1.x >= kp->kobj_frame_max_x ||
            p1.y <= kp->kobj_frame_min_y || p1.y >= kp->kobj_frame_max_y) {
            if (p2.x > kp->kobj_frame_min_x && p2.x < kp->kobj_frame_max_x &&
                p2.y > kp->kobj_frame_min_y && p2.y < kp->kobj_frame_max_y) {
                kp->kobj_regular[1] = *op1;
                kp->kobj_regular[0].center = p1;
                kp->kobj_regular[0].error_fg = 0;
                kp->kobj_regular[0].state_fg = -1;
                return -1;
            }
        } else {
            if (p2.x <= kp->kobj_frame_min_x || p2.x >= kp->kobj_frame_max_x ||
                p2.y <= kp->kobj_frame_min_y || p2.y >= kp->kobj_frame_max_y) {
                kp->kobj_regular[0] = *op1;
                kp->kobj_regular[1].center = p2;
                kp->kobj_regular[1].error_fg = 0;
                kp->kobj_regular[1].state_fg = -1;
                return -1;
            }
        }
    } while (++op1 < &kp->kobj_sample[4]);

    return 0;
}

s8 select_1obj_continue(KPADInternal* kp) {
    KPADObject* op1;
    KPADObject* op2;
    KPADObject* rp1;
    KPADObject* rp2;
    f32 f1, vx, vy;
    f32 min = lbl_8087EB68 * lbl_8087EB68;

    op1 = kp->kobj_regular;
    do {
        if (op1->error_fg != 0) {
            continue;
        }
        if (op1->state_fg != 0) {
            continue;
        }

        op2 = kp->kobj_sample;
        do {
            if (op2->error_fg != 0) {
                continue;
            }

            vx = op1->center.x - op2->center.x;
            vy = op1->center.y - op2->center.y;
            f1 = vx * vx + vy * vy;
            if (f1 < min) {
                min = f1;
                rp1 = op1;
                rp2 = op2;
            }
        } while (++op2 < &kp->kobj_sample[4]);
    } while (++op1 < &kp->kobj_regular[2]);

    if (min == lbl_8087EB68 * lbl_8087EB68) {
        return 0;
    }

    *rp1 = *rp2;
    kp->sec_nrm.x = kp->sec_nrm_hori.x * kp->acc_horizon.x + kp->sec_nrm_hori.y * kp->acc_horizon.y;
    kp->sec_nrm.y = kp->sec_nrm_hori.y * kp->acc_horizon.x - kp->sec_nrm_hori.x * kp->acc_horizon.y;

    vx = kp->sec_length * kp->sec_nrm.x;
    vy = kp->sec_length * kp->sec_nrm.y;
    if (rp1 == &kp->kobj_regular[0]) {
        kp->kobj_regular[1].center.x = rp1->center.x + vx;
        kp->kobj_regular[1].center.y = rp1->center.y + vy;
        kp->kobj_regular[1].error_fg = 0;
        kp->kobj_regular[1].state_fg = -1;
    } else {
        kp->kobj_regular[0].center.x = rp1->center.x - vx;
        kp->kobj_regular[0].center.y = rp1->center.y - vy;
        kp->kobj_regular[0].error_fg = 0;
        kp->kobj_regular[0].state_fg = -1;
    }

    if (kp->status.dpd_valid_fg < 0) {
        return -1;
    }
    return 1;
}

void calc_dpd_variable(KPADInternal* kp, s8 valid_fg) {
    KPADStatus* sp = &kp->status;
    f32 f1, f2, dist;
    Vec2 pos, vec;

    if (valid_fg == 0) {
        sp->dpd_valid_fg = 0;
        return;
    }

    pos.x = kp->sec_nrm_hori.x * kp->sec_nrm.x + kp->sec_nrm_hori.y * kp->sec_nrm.y;
    pos.y = kp->sec_nrm_hori.y * kp->sec_nrm.x - kp->sec_nrm_hori.x * kp->sec_nrm.y;

    if (sp->dpd_valid_fg == 0) {
        sp->horizon = pos;
        sp->hori_vec = lbl_808801A8;
        sp->hori_speed = 0.0f;
    } else {
        vec.x = pos.x - sp->horizon.x;
        vec.y = pos.y - sp->horizon.y;
        f1 = (f32)sqrt(vec.x * vec.x + vec.y * vec.y);

        if (kp->hor_mode == 0) {
            if (f1 >= kp->hor_play_radius) {
                f1 = 1.0f;
            } else {
                f1 /= kp->hor_play_radius;
                f1 *= f1;
                f1 *= f1;
            }
            f1 *= kp->hor_sensitivity;
            vec.x = f1 * vec.x + sp->horizon.x;
            vec.y = f1 * vec.y + sp->horizon.y;
            f1 = (f32)sqrt(vec.x * vec.x + vec.y * vec.y);
            vec.x /= f1;
            vec.y /= f1;

            sp->hori_vec.x = vec.x - sp->horizon.x;
            sp->hori_vec.y = vec.y - sp->horizon.y;
            sp->hori_speed = (f32)sqrt(sp->hori_vec.x * sp->hori_vec.x + sp->hori_vec.y * sp->hori_vec.y);

            sp->horizon = vec;
        } else {
            if (f1 > kp->hor_play_radius) {
                f1 = (f1 - kp->hor_play_radius) / f1 * kp->hor_sensitivity;
                vec.x = vec.x * f1 + sp->horizon.x;
                vec.y = vec.y * f1 + sp->horizon.y;
                f1 = (f32)sqrt(vec.x * vec.x + vec.y * vec.y);
                vec.x /= f1;
                vec.y /= f1;

                sp->hori_vec.x = vec.x - sp->horizon.x;
                sp->hori_vec.y = vec.y - sp->horizon.y;
                sp->hori_speed = (f32)sqrt(sp->hori_vec.x * sp->hori_vec.x + sp->hori_vec.y * sp->hori_vec.y);

                sp->horizon = vec;
            } else {
                sp->hori_vec = lbl_808801A8;
                sp->hori_speed = 0.0f;
            }
        }
    }

    dist = kp->unk_630 / kp->sec_length;

    if (sp->dpd_valid_fg == 0) {
        sp->dist = dist;
        sp->dist_vec = 0.0f;
        sp->dist_speed = 0.0f;
    } else {
        f2 = dist - sp->dist;
        if (f2 < 0.0f) {
            f1 = -f2;
        } else {
            f1 = f2;
        }

        if (kp->dist_mode == 0) {
            if (f1 >= kp->dist_play_radius) {
                f1 = 1.0f;
            } else {
                f1 /= kp->dist_play_radius;
                f1 *= f1;
                f1 *= f1;
            }
            f1 *= kp->dist_sensitivity;

            sp->dist_vec = f1 * f2;
            if (sp->dist_vec < 0.0f) {
                sp->dist_speed = -sp->dist_vec;
            } else {
                sp->dist_speed = sp->dist_vec;
            }

            sp->dist += sp->dist_vec;
        } else {
            if (f1 > kp->dist_play_radius) {
                f1 = (f1 - kp->dist_play_radius) / f1 * kp->dist_sensitivity;
                sp->dist_vec = f1 * f2;
                if (sp->dist_vec < 0.0f) {
                    sp->dist_speed = -sp->dist_vec;
                } else {
                    sp->dist_speed = sp->dist_vec;
                }

                sp->dist += sp->dist_vec;
            } else {
                sp->dist_vec = 0.0f;
                sp->dist_speed = 0.0f;
            }
        }
    }

    f1 = kp->sec_nrm.x * kp->sec_nrm_hori.x + kp->sec_nrm.y * kp->sec_nrm_hori.y;
    f2 = -kp->sec_nrm.y * kp->sec_nrm_hori.x + kp->sec_nrm.x * kp->sec_nrm_hori.y;
    pos.x = (kp->kobj_regular[0].center.x + kp->kobj_regular[1].center.x) * 0.5f;
    pos.y = (kp->kobj_regular[0].center.y + kp->kobj_regular[1].center.y) * 0.5f;
    vec.y = f2 * pos.x + f1 * pos.y;
    vec.x = f1 * pos.x - f2 * pos.y;

    vec.y = (kp->center.y - vec.y) * kp->dpd_scale;
    vec.x = (kp->center.x - vec.x) * kp->dpd_scale;
    pos.x = -kp->unk_d4.y * vec.x + kp->unk_d4.x * vec.y;
    pos.y = -kp->unk_d4.x * vec.x - kp->unk_d4.y * vec.y;
    if (sp->dpd_valid_fg == 0) {
        sp->pos = pos;
        sp->vec = lbl_808801A8;
        sp->speed = 0.0f;
    } else {
        vec.x = pos.x - sp->pos.x;
        vec.y = pos.y - sp->pos.y;
        f1 = (f32)sqrt(vec.x * vec.x + vec.y * vec.y);

        if (kp->pos_mode == 0) {
            if (f1 >= kp->pos_play_radius) {
                f1 = 1.0f;
            } else {
                f1 /= kp->pos_play_radius;
                f1 *= f1;
                f1 *= f1;
            }
            f1 *= kp->pos_sensitivity;

            sp->vec.x = f1 * vec.x;
            sp->vec.y = f1 * vec.y;
            sp->speed = (f32)sqrt(sp->vec.y * sp->vec.y + sp->vec.x * sp->vec.x);

            sp->pos.x += sp->vec.x;
            sp->pos.y += sp->vec.y;
        } else {
            if (f1 > kp->pos_play_radius) {
                f1 = (f1 - kp->pos_play_radius) / f1 * kp->pos_sensitivity;
                sp->vec.x = f1 * vec.x;
                sp->vec.y = f1 * vec.y;
                sp->speed = (f32)sqrt(sp->vec.y * sp->vec.y + sp->vec.x * sp->vec.x);

                sp->pos.x += sp->vec.x;
                sp->pos.y += sp->vec.y;
            } else {
                sp->vec = lbl_808801A8;
                sp->speed = 0.0f;
            }
        }
    }

    sp->dpd_valid_fg = valid_fg;
}

void read_kpad_dpd(KPADInternal* kp, KPADUnifiedWpadStatus* uwp) {
    s8 valid_fg;
    KPADObject* op;
    KPADObject* op2;
    KPADObject* end;
    f32 f1, f2, f3;
    u8 fmt;

    fmt = uwp->fmt;

    if (fmt == WPAD_FMT_CORE_BTN_ACC_DPD || fmt == WPAD_FMT_FS_BTN_ACC_DPD ||
        fmt == WPAD_FMT_CLASSIC_BTN_ACC_DPD ||
        (fmt == WPAD_FMT_BTN_ACC_DPD_EXTENDED && kp->dpd_enabled != 0)) {
        DPDObject* wobj_p = &uwp->u.core.obj[3];
        KPADObject* kobj_p = &kp->kobj_sample[3];

        do {
            if (wobj_p->size != 0) {
                // DPD pixels (0..1023 x 0..767) to [-1, 1] x [-0.75, 0.75].
                kobj_p->center.x = (f32)(s32)wobj_p->x * 0.001953125f - 0.99902344f;
                kobj_p->center.y = (f32)(s32)wobj_p->y * 0.001953125f - 0.74902344f;
                kobj_p->error_fg = 0;
                kobj_p->state_fg = 0;
            } else {
                kobj_p->error_fg = -1;
            }
            --wobj_p;
        } while (--kobj_p >= kp->kobj_sample);
    } else {
        op = &kp->kobj_sample[3];
        do {
            op->error_fg = -1;
        } while (--op >= kp->kobj_sample);
    }

    end = &kp->kobj_sample[3];
    op = end;
    do {
        if (op->error_fg >= 0) {
            if (op->center.x <= kp->kobj_frame_min_x || op->center.x >= kp->kobj_frame_max_x ||
                op->center.y <= kp->kobj_frame_min_y || op->center.y >= kp->kobj_frame_max_y) {
                op->error_fg |= 1;
            }
        }
    } while (--op >= kp->kobj_sample);

    op = kp->kobj_sample;
    do {
        if (op->error_fg == 0) {
            op2 = op + 1;
            do {
                if (op2->error_fg == 0 && op->center.x == op2->center.x &&
                    op->center.y == op2->center.y) {
                    op2->error_fg |= 2;
                }
            } while (++op2 <= end);
        }
    } while (++op < end);

    kp->valid_objs = 0;
    op = &kp->kobj_sample[3];
    do {
        if (op->error_fg == 0) {
            kp->valid_objs++;
        }
    } while (--op >= kp->kobj_sample);

    if (!(kp->status.acc_vertical.x <= lbl_8087EB64)) {
        s8 d = kp->status.dpd_valid_fg;
        if (d == 2 || d == -2) {
            if (kp->valid_objs >= 2) {
                if ((valid_fg = select_2obj_continue(kp)) != 0) {
                    goto select_ok;
                }
            }
            if (kp->valid_objs >= 1) {
                if ((valid_fg = select_1obj_continue(kp)) != 0) {
                    goto select_ok;
                }
            }
        } else if (d == 1 || d == -1) {
            if (kp->valid_objs >= 2) {
                if ((valid_fg = select_2obj_first(kp)) != 0) {
                    goto select_ok;
                }
            }
            if (kp->valid_objs >= 1) {
                if ((valid_fg = select_1obj_continue(kp)) != 0) {
                    goto select_ok;
                }
            }
        } else {
            if (kp->valid_objs >= 2) {
                if ((valid_fg = select_2obj_first(kp)) != 0) {
                    goto select_ok;
                }
            }
            if (kp->valid_objs == 1) {
                if ((valid_fg = select_1obj_first(kp)) != 0) {
                    goto select_ok;
                }
            }
        }
    }
    valid_fg = 0;

select_ok:
    if (valid_fg != 0) {
        f32 dx, dy, inv;

        dx = kp->kobj_regular[1].center.x - kp->kobj_regular[0].center.x;
        dy = kp->kobj_regular[1].center.y - kp->kobj_regular[0].center.y;
        f3 = (f32)sqrt(dx * dx + dy * dy);
        inv = 1.0f / f3;
        dx *= inv;
        dy *= inv;
        f1 = kp->unk_630 * inv;

        kp->sec_length = f3;
        kp->sec_nrm.x = dx;
        kp->sec_dist = f1;
        kp->sec_nrm.y = dy;
        kp->obj_horizon.x = kp->sec_nrm_hori.x * dx + kp->sec_nrm_hori.y * dy;
        kp->obj_horizon.y = kp->sec_nrm_hori.y * dx - kp->sec_nrm_hori.x * dy;

        if (kp->ah_circle_ct_pad == 0) {
            f1 = kp->obj_horizon.x * kp->acc_horizon.x + kp->obj_horizon.y * kp->acc_horizon.y;
            if (f1 <= lbl_8087EB60) {
                kp->kobj_regular[1].error_fg = 1;
                kp->kobj_regular[0].error_fg = 1;
                valid_fg = 0;
            }
        }

        if (kp->status.dpd_valid_fg == 2 && valid_fg == 2) {
            if (kp->unk_5ea == 200) {
                kp->trust_sec_length = kp->sec_length;
            } else {
                kp->unk_5ea++;
            }
        } else {
            kp->unk_5ea = 0;
        }
    } else {
        kp->unk_5ea = 0;
    }

    calc_dpd_variable(kp, valid_fg);
}

void clamp_stick_circle(Vec2* out, s32 x, s32 y, s32 min, s32 max) {
    f32 fx = (f32)x;
    f32 fy = (f32)y;
    f32 fmin = (f32)min;
    f32 fmax = (f32)max;
    f32 len = (f32)sqrt(fx * fx + fy * fy);
    f32 s;

    if (len <= fmin) {
        out->y = 0.0f;
        out->x = 0.0f;
    } else if (len >= fmax) {
        out->x = fx / len;
        out->y = fy / len;
    } else {
        s = (len - fmin) / (fmax - fmin);
        s = s / len;
        out->x = fx * s;
        out->y = fy * s;
    }
}

void clamp_stick_cross(Vec2* out, s32 x, s32 y, s32 min, s32 max) {
    f32 d2;
    f32 len;

    if (x < 0) {
        if (-x <= min) {
            out->x = 0.0f;
        } else if (-x >= max) {
            out->x = 1.0f;
        } else {
            out->x = (f32)(-(x + min)) / (f32)(max - min);
        }
        out->x = -out->x;
    } else {
        if (x <= min) {
            out->x = 0.0f;
        } else if (x >= max) {
            out->x = 1.0f;
        } else {
            out->x = (f32)(x - min) / (f32)(max - min);
        }
    }

    if (y < 0) {
        if (-y <= min) {
            out->y = 0.0f;
        } else if (-y >= max) {
            out->y = 1.0f;
        } else {
            out->y = (f32)(-(y + min)) / (f32)(max - min);
        }
        out->y = -out->y;
    } else {
        if (y <= min) {
            out->y = 0.0f;
        } else if (y >= max) {
            out->y = 1.0f;
        } else {
            out->y = (f32)(y - min) / (f32)(max - min);
        }
    }

    d2 = out->x * out->x + out->y * out->y;
    if (d2 > 1.0f) {
        len = (f32)sqrt(d2);
        out->x /= len;
        out->y /= len;
    }
}

/* Inline trigger clamp (no standalone retail symbol). */
static void clamp_trigger(f32* trigger, s32 tr, s32 min, s32 max) {
    if (tr <= min) {
        *trigger = 0.0f;
    } else if (tr >= max) {
        *trigger = 1.0f;
    } else {
        *trigger = (f32)(tr - min) / (f32)(max - min);
    }
}

void read_kpad_ext(KPADInternal* kp, KPADUnifiedWpadStatus* uwp) {
    void (*clamp_stick)(Vec2*, s32, s32, s32, s32);
    KPADEXStatus* ex;
    u8 fmt;

    ex = &kp->status.ex_status;

    clamp_stick = clamp_stick_circle;
    if (kp_stick_clamp_cross != 0) {
        clamp_stick = clamp_stick_cross;
    }

    if (uwp->u.core.dev == WPAD_DEV_FREESTYLE) {
        fmt = uwp->fmt;
        if (fmt >= WPAD_FMT_FS_BTN && fmt <= WPAD_FMT_FS_BTN_ACC_DPD) {
            if (kp->unk_641 != 0) {
                kp->unk_641 = 0;
                ex->fs.stick = lbl_808801A8;
                ex->fs.acc.z = 0.0f;
                ex->fs.acc.x = 0.0f;
                ex->fs.acc.y = -1.0f;
                ex->fs.acc_value = 1.0f;
                ex->fs.acc_speed = 0.0f;
            }
            clamp_stick(&ex->fs.stick, uwp->u.fs.fsStickX, uwp->u.fs.fsStickY, kp_fs_fstick_min,
                        kp_fs_fstick_max);
            return;
        }
    }

    if (uwp->u.core.dev == WPAD_DEV_CLASSIC) {
        fmt = uwp->fmt;
        if (fmt >= WPAD_FMT_CLASSIC_BTN && fmt <= WPAD_FMT_CLASSIC_BTN_ACC_DPD) {
            if (kp->unk_641 != 0) {
                kp->unk_641 = 0;
                ex->cl.hold = 0;
                ex->cl.trig = 0;
                ex->cl.release = 0;
                ex->cl.lstick = lbl_808801A8;
                ex->cl.rstick = lbl_808801A8;
                ex->cl.ltrigger = 0.0f;
                ex->cl.rtrigger = 0.0f;
                kp->btn_cl_repeat_time = 0;
                kp->btn_cl_repeat_next = kp->btn_repeat_delay;
            }
            clamp_stick(&ex->cl.lstick, uwp->u.cl.clLStickX, uwp->u.cl.clLStickY, kp_cl_stick_min,
                        kp_cl_stick_max);
            clamp_stick(&ex->cl.rstick, uwp->u.cl.clRStickX, uwp->u.cl.clRStickY, kp_cl_stick_min,
                        kp_cl_stick_max);
            clamp_trigger(&ex->cl.ltrigger, uwp->u.cl.clTriggerL, kp_cl_trigger_min,
                          kp_cl_trigger_max);
            clamp_trigger(&ex->cl.rtrigger, uwp->u.cl.clTriggerR, kp_cl_trigger_min,
                          kp_cl_trigger_max);
            return;
        }
    }

    if (uwp->u.core.dev == 0x11) { /* TGC */
        fmt = uwp->fmt;
        if (fmt == WPAD_FMT_BTN_ACC_DPD_EXTENDED) {
            if (kp->unk_641 != 0) {
                kp->unk_641 = 0;
                ex->cl.hold = 0;
                ex->cl.trig = 0;
                ex->cl.release = 0;
                ex->cl.lstick = lbl_808801A8;
                ex->cl.rstick = lbl_808801A8;
                ex->cl.ltrigger = 0.0f;
                ex->cl.rtrigger = 0.0f;
                kp->btn_cl_repeat_time = 0;
                kp->btn_cl_repeat_next = kp->btn_repeat_delay;
            }
            clamp_stick(&ex->cl.lstick, uwp->u.cl.clLStickX, uwp->u.cl.clLStickY, kp_cl_stick_min,
                        kp_cl_stick_max);
            clamp_trigger(&ex->cl.rstick.x, uwp->u.cl.clRStickX, kp_ex_analog_min,
                          kp_ex_analog_max);
            clamp_trigger(&ex->cl.rstick.y, uwp->u.cl.clRStickY, kp_ex_analog_min,
                          kp_ex_analog_max);
            clamp_trigger(&ex->cl.ltrigger, uwp->u.cl.clTriggerL, kp_ex_trigger_min,
                          kp_ex_trigger_max);
            clamp_trigger(&ex->cl.rtrigger, uwp->u.cl.clTriggerR, kp_ex_trigger_min,
                          kp_ex_trigger_max);
            return;
        }
    }

    if (uwp->u.core.dev == 0x10) { /* TR */
        fmt = uwp->fmt;
        if (fmt == 0x0A) {
            if (kp->unk_641 != 0) {
                kp->unk_641 = 0;
                ex->cl.hold = 0;
                ex->cl.trig = 0;
                ex->cl.release = 0;
                ex->cl.lstick = lbl_808801A8;
                ex->cl.rstick = lbl_808801A8;
                ex->cl.ltrigger = 0.0f;
                ex->cl.rtrigger = 0.0f;
                kp->btn_cl_repeat_time = 0;
                kp->btn_cl_repeat_next = kp->btn_repeat_delay;
            }
            ex->cl.lstick.x = 0.0f;
            ex->cl.lstick.y = 0.0f;
            ex->cl.rstick.x = 0.0f;
            ex->cl.rstick.y = 0.0f;
            clamp_trigger(&ex->cl.ltrigger, uwp->u.tr.brake, kp_ex_trigger_min,
                          kp_ex_trigger_max);
            clamp_trigger(&ex->cl.rtrigger, uwp->u.tr.mascon, kp_ex_trigger_min,
                          kp_ex_trigger_max);
            return;
        }
    }

    if (uwp->u.core.dev == 3) { /* WBC */
        fmt = uwp->fmt;
        if (fmt == 0x0C) {
            s32 err;
            u16 count;
            s32 i;

            if (kp->unk_641 != 0) {
                kp->unk_641 = 0;
                kp_wbc_zero_point_done = 0;
                kp_wbc_ave_sample_count = 0;
                kp_wbc_tgc_weight_issued = 0;
                kp_wbc_ave_sample[0] = 0.0;
                kp_wbc_weight_ave[0] = 0.0;
                kp_wbc_ave_sample[1] = 0.0;
                kp_wbc_weight_ave[1] = 0.0;
                kp_wbc_ave_sample[2] = 0.0;
                kp_wbc_weight_ave[2] = 0.0;
                kp_wbc_ave_sample[3] = 0.0;
                kp_wbc_weight_ave[3] = 0.0;
            }

            err = WBCGetBatteryLevel(uwp->u.bl.battery);
            if (err == 0) {
                ex->wbc.err = -1;
                return;
            }
            if (kp_wbc_zero_point_done < 3) {
                ex->wbc.err = -2;
                return;
            }
            if ((s8)uwp->u.bl.temp == 0x7F || (s8)uwp->u.bl.temp == -0x80) {
                ex->wbc.err = -3;
                return;
            }

            err = WBCReadDummy(uwp, ex->wbc.sample, 4);
            ex->wbc.err = err;
            if (err >= 0) {
                kp_wbc_weight_ave[0] = (kp_wbc_weight_ave[0] * kp_wbc_ave_count + ex->wbc.sample[0]) /
                                       (1.0f + kp_wbc_ave_count);
                kp_wbc_weight_ave[1] = (kp_wbc_weight_ave[1] * kp_wbc_ave_count + ex->wbc.sample[1]) /
                                       (1.0f + kp_wbc_ave_count);
                kp_wbc_weight_ave[2] = (kp_wbc_weight_ave[2] * kp_wbc_ave_count + ex->wbc.sample[2]) /
                                       (1.0f + kp_wbc_ave_count);
                kp_wbc_weight_ave[3] = (kp_wbc_weight_ave[3] * kp_wbc_ave_count + ex->wbc.sample[3]) /
                                       (1.0f + kp_wbc_ave_count);

                if (kp_wbc_tgc_weight_issued != 0) {
                    count = kp_wbc_ave_sample_count + 1;
                    kp_wbc_ave_sample_count = count;
                    /* Unrolled to match MWCC's unrolled reader loop. */
                    kp_wbc_ave_sample[0] =
                        (kp_wbc_ave_sample[0] * (count - 1) + ex->wbc.sample[0]) / count;
                    kp_wbc_ave_sample[1] =
                        (kp_wbc_ave_sample[1] * (count - 1) + ex->wbc.sample[1]) / count;
                    kp_wbc_ave_sample[2] =
                        (kp_wbc_ave_sample[2] * (count - 1) + ex->wbc.sample[2]) / count;
                    kp_wbc_ave_sample[3] =
                        (kp_wbc_ave_sample[3] * (count - 1) + ex->wbc.sample[3]) / count;
                    if ((f32)kp_wbc_ave_sample_count == kp_wbc_ave_count) {
                        kp_wbc_tgc_weight_issued = 0;
                        err = WBCGetTGCWeightDummy(&kp_wbc_tgc_weight, uwp);
                        ex->wbc.err = err;
                        if (kp_wbc_tgc_weight < -0.5) {
                            ex->wbc.err = -4;
                        }
                    }
                }
            }

            ex->wbc.weight_ave[0] = kp_wbc_weight_ave[0];
            ex->wbc.weight_ave[1] = kp_wbc_weight_ave[1];
            ex->wbc.weight_ave[2] = kp_wbc_weight_ave[2];
            ex->wbc.weight_ave[3] = kp_wbc_weight_ave[3];
            ex->wbc.tgc_weight = kp_wbc_tgc_weight;
            ex->wbc.tgc_weight_issued = kp_wbc_tgc_weight_issued;
        }
    }
}

// Called by fn_80659DF0 for every sample, the oldest first
void fn_80657230(s32 chan, KPADMPStatus* mpls) {
    KPADInternal* kp = &lbl_80828318[chan];

    if (kp->mpls_status != NULL) {
        kp->mpls_status--;
        kp->mpls_status->mpls = *mpls;
    }
}

s32 KPADRead(s32 chan, KPADStatus* status, s32 count) {
    return KPADiRead(chan, status, count, NULL, 0);
}

s32 KPADiRead(s32 chan, KPADStatus* sampling_bufs, s32 length, s32* result, s32 param5) {
    s32 err = WPAD_ERR_OK;
    s32 num = 0;
    KPADInternal* kp = &lbl_80828318[chan];
    KPADStatus saved;

    if (!lbl_808801A4) {
        err = -5;
    } else if (WPADGetStatus() != WPAD_LIB_STATUS_3) {
        err = -3;
    } else {
        BOOL enabled = OSDisableInterrupts();

        if (kp->reading) {
            OSRestoreInterrupts(enabled);
            err = -4;
            goto out;
        }
        kp->reading = TRUE;

        if (WPADProbe(chan, NULL) == WPAD_ERR_NO_CONTROLLER) {
            reset_kpad(chan);

            if (kp->dpd_callback != NULL && kp->dpd_cb_off_sent &&
                !kp->dpd_cb_on_sent) {
                KPADiControlDpdCallback(chan, WPAD_ERR_OK);
            }
            if (kp->mpls_callback != NULL && kp->mpls_cb_pending &&
                !kp->mpls_cb_sent) {
                fn_80658300(chan, WPAD_ERR_OK);
            }

            kp->reading = FALSE;
            OSRestoreInterrupts(enabled);
            err = -2;
            goto out;
        }
        OSRestoreInterrupts(enabled);

        if (kp->enable) {
            kp->status.wpad_err = WPAD_ERR_INVALID;
            reset_kpad(chan);
        }

        saved = sampling_bufs[0];

        if (kp->buf_count != 0 && sampling_bufs != NULL && length != 0) {
            KPADUnifiedWpadStatus* uwp;
            KPADStatus* sp;
            KPADStatus* end;
            u32 count;
            u32 first_tick;
            s32 idx;
            s32 i;
            f64 time;

            enabled = OSDisableInterrupts();

            count = kp->buf_count;
            if (count > length) {
                count = length;
            }
            kp->buf_count = 0;

            // Time since the oldest of the last calls
            first_tick = kp->sampling_tick[0];
            kp->sampling_tick[0] = kp->sampling_tick[1];
            kp->sampling_tick[1] = kp->sampling_tick[2];
            kp->sampling_tick[2] = kp->sampling_tick[3];
            time = (f64)(((s64)kp->sampling_tick[3] + 0x100000000LL - first_tick) & 0xFFFFFFFF) /
                   OS_TIME_SPEED;
            if (time > 0.3) {
                time = 0.3;
            }

            {
                u32 total = count + kp->sampling_count[0];
                kp->sampling_count[0] = kp->sampling_count[1];
                total += kp->sampling_count[1];
                kp->sampling_count[1] = count;
                time /= total;
            }

            num = count;

            idx = kp->buf_idx - count;
            if (idx < 0) {
                idx += kp->kp_ex_count + 16;
            }

            sp = &sampling_bufs[count];
            do {
                if (idx >= 16) {
                    uwp = &kp->kp_ex_ptr[idx - 16];
                } else {
                    uwp = &kp->kp_ex[idx];
                }
                *(KPADUnifiedWpadStatus*)--sp = *uwp;

                if (++idx >= kp->kp_ex_count + 16) {
                    idx = 0;
                }
            } while ((s32)--count > 0);

            OSRestoreInterrupts(enabled);

            i = num;
            end = &sampling_bufs[num];
            sp = end;

            if (kp->unk_64b == 1) {
                do {
                    u32 buttons, hold, cl_hold;

                    sp--;
                    uwp = (KPADUnifiedWpadStatus*)sp;

                    if (kp->status.dev_type != uwp->u.core.dev) {
                        kp->status.dev_type = uwp->u.core.dev;
                        kp->unk_641 = 1;
                    }
                    kp->status.wpad_err = uwp->u.core.err;
                    kp->status.data_format = uwp->fmt;

                    buttons = hold = cl_hold = 0xFFFF;
                    switch (kp->status.wpad_err) {
                    case WPAD_ERR_OK:
                        if (kp->status.dev_type == WPAD_DEV_FREESTYLE) {
                            hold = uwp->u.fs.button;
                            cl_hold = 0;
                        } else if (kp->status.dev_type == WPAD_DEV_CLASSIC ||
                                   (kp->status.dev_type >= WPAD_DEV_TRAIN &&
                                    kp->status.dev_type <= WPAD_DEV_TAIKO)) {
                            cl_hold = uwp->u.cl.clButton;
                            hold = 0;
                        } else if (kp->status.dev_type == WPAD_DEV_MPLS_FREESTYLE &&
                                   (uwp->u.mp.stat & WPAD_MPLS_STAT_64) &&
                                   (uwp->u.mp.stat & WPAD_MPLS_STAT_EXT)) {
                            hold = uwp->u.mp.button;
                            cl_hold = 0;
                        } else if (kp->status.dev_type == WPAD_DEV_MPLS_CLASSIC &&
                                   (uwp->u.mp.stat & WPAD_MPLS_STAT_64) &&
                                   (uwp->u.mp.stat & WPAD_MPLS_STAT_EXT)) {
                            cl_hold = uwp->u.mp.ext.cl.clButton;
                            hold = 0;
                        } else {
                            cl_hold = 0;
                            hold = 0;
                        }
                        // FALLTHROUGH
                    case WPAD_ERR_CORRUPTED:
                    case WPAD_ERR_COMMUNICATION_ERROR:
                        buttons = uwp->u.core.button & 0x9F1F;
                        break;
                    }

                    if (buttons == 0xFFFF) {
                        buttons = kp->status.hold & 0x9F1F;
                    }
                    if (hold == 0xFFFF) {
                        hold = kp->status.hold;
                    }
                    if (cl_hold == 0xFFFF) {
                        cl_hold = kp->status.ex_status.cl.hold;
                    }
                    read_kpad_button(kp, kp->status.dev_type, 1, buttons, hold, cl_hold);

                    switch (uwp->u.core.err) {
                    case WPAD_ERR_OK:
                        read_kpad_ext(kp, uwp);
                        // FALLTHROUGH
                    case WPAD_ERR_CORRUPTED:
                        read_kpad_acc(kp, uwp);
                        read_kpad_dpd(kp, uwp);
                        break;
                    default:
                        if (param5 == 0) {
                            kp->status.dpd_valid_fg = 0;
                        }
                        break;
                    }

                    *sp = kp->status;
                } while (--i > 0);
            } else {
                u32 buttons, hold, cl_hold;
                u32 dev;

                buttons = hold = cl_hold = 0xFFFF;
                do {
                    sp--;
                    uwp = (KPADUnifiedWpadStatus*)sp;

                    if (kp->status.dev_type != uwp->u.core.dev) {
                        kp->status.dev_type = uwp->u.core.dev;
                        kp->unk_641 = 1;
                    }

                    dev = uwp->u.core.dev;
                    switch (uwp->u.core.err) {
                    case WPAD_ERR_OK:
                        if (dev == WPAD_DEV_FREESTYLE) {
                            hold = uwp->u.fs.button;
                            cl_hold = 0;
                        } else if (dev == WPAD_DEV_CLASSIC ||
                                   (dev >= WPAD_DEV_TRAIN && dev <= WPAD_DEV_TAIKO)) {
                            cl_hold = uwp->u.cl.clButton;
                            hold = 0;
                        } else if (dev == WPAD_DEV_MPLS_FREESTYLE &&
                                   (uwp->u.mp.stat & WPAD_MPLS_STAT_64) &&
                                   (uwp->u.mp.stat & WPAD_MPLS_STAT_EXT)) {
                            hold = uwp->u.mp.button;
                            cl_hold = 0;
                        } else if (dev == WPAD_DEV_MPLS_CLASSIC &&
                                   (uwp->u.mp.stat & WPAD_MPLS_STAT_64) &&
                                   (uwp->u.mp.stat & WPAD_MPLS_STAT_EXT)) {
                            cl_hold = uwp->u.mp.ext.cl.clButton;
                            hold = 0;
                        } else {
                            cl_hold = 0;
                            hold = 0;
                        }
                        // FALLTHROUGH
                    case WPAD_ERR_CORRUPTED:
                    case WPAD_ERR_COMMUNICATION_ERROR:
                        buttons = uwp->u.core.button & 0x9F1F;
                        break;
                    }
                } while (--i > 0);

                if (buttons == 0xFFFF) {
                    buttons = kp->status.hold & 0x9F1F;
                }
                if (hold == 0xFFFF) {
                    hold = kp->status.hold;
                }
                if (cl_hold == 0xFFFF) {
                    cl_hold = kp->status.ex_status.cl.hold;
                }
                read_kpad_button(kp, dev, num, buttons, hold, cl_hold);

                i = num;
                sp = end;
                do {
                    sp--;
                    uwp = (KPADUnifiedWpadStatus*)sp;

                    kp->status.wpad_err = uwp->u.core.err;
                    kp->status.data_format = uwp->fmt;

                    switch (kp->status.wpad_err) {
                    case WPAD_ERR_OK:
                        read_kpad_ext(kp, uwp);
                        // FALLTHROUGH
                    case WPAD_ERR_CORRUPTED:
                        read_kpad_acc(kp, uwp);
                        read_kpad_dpd(kp, uwp);
                        break;
                    default:
                        if (param5 == 0) {
                            kp->status.dpd_valid_fg = 0;
                        }
                        break;
                    }

                    *sp = kp->status;
                } while (--i > 0);
            }

            if (fn_80658F30()) {
                KPADStatus status;

                kp->mpls_status = end;
                status.acc = kp->hard_acc;
                status.pos = kp->unk_5d8;
                status.horizon = kp->obj_horizon;
                status.dpd_valid_fg = kp->status.dpd_valid_fg;

                fn_8065AA50(chan, kp->kp_ex, kp->kp_ex_ptr, kp->kp_ex_count);
                fn_8065AEB0(fn_80657230);
                fn_8065AA80(chan, &kp->status.mpls, idx, num, &status, time);
                sampling_bufs[0] = kp->status;
            }
        }

        kp->reading = FALSE;
    }

out:
    if (num == 0) {
        if (err == WPAD_ERR_OK) {
            if (param5) {
                sampling_bufs[0] = saved;
            }
            err = -1;
        } else if (err == -2) {
            if (param5) {
                sampling_bufs[0].dev_type = WPAD_DEV_NOT_FOUND;
                sampling_bufs[0].data_format = WPAD_FMT_CORE_BTN;
                sampling_bufs[0].wpad_err = WPAD_ERR_NO_CONTROLLER;
            }
        }
    }

    if (result != NULL) {
        *result = err;
    }
    return num;
}

// Distance to the corner of the picture of the camera, seen from the center
static inline void calc_dpd_scale(KPADInternal* kp) {
    f32 x = 1.0f;
    f32 y = 0.75f;
    f32 length = sqrt(x * x + y * y);

    if (kp->center.x < 0.0f) {
        x += kp->center.x;
    } else {
        x -= kp->center.x;
    }
    if (kp->center.y < 0.0f) {
        y += kp->center.y;
    } else {
        y -= kp->center.y;
    }

    kp->dpd_scale = length / (x < y ? x : y);
}

void KPADSetObjInterval(f32 interval) {
    BOOL enabled = OSDisableInterrupts();

    lbl_8087EB38 = interval;
    lbl_808801DC = lbl_808801E0 = interval / 0.38386398553848267f;
    OSRestoreInterrupts(enabled);
}

void KPADReset(void) {
    s32 i;

    KPADSetObjInterval(lbl_8087EB38);

    i = KPAD_MAX_CONTROLLERS - 1;
    do {
        if (WPADGetStatus() == WPAD_LIB_STATUS_3) {
            WPADControlMotor(i, WPAD_MOTOR_STOP);
        }
        lbl_80828318[i].enable = TRUE;
    } while (--i >= 0);
}

void KPADInit(void) {
    KPADInitEx(NULL, 0);
}

void KPADInitEx(KPADUnifiedWpadStatus* uwStatus, u32 length) {
    KPADInternal* kp;
    BOOL enabled;
    s32 i;
    s32 k;

    if (lbl_808801A4) {
        return;
    }

    WPADInit();

    enabled = OSDisableInterrupts();
    memset(lbl_80828318, 0, sizeof(lbl_80828318));
    lbl_8087EB50 = 1.0f + WPADGetDpdSensitivity();

    for (i = 0; i < KPAD_MAX_CONTROLLERS; i++) {
        kp = &lbl_80828318[i];

        kp->connect_cb = WPADSetConnectCallback(i, KPADiConnectCallback);
        kp->sampling_cb = WPADSetSamplingCallback(i, KPADiSamplingCallback);

        kp->dpd_enabled = FALSE;
        kp->dpd_request = TRUE;
        kp->dpd_command = WPAD_DPD_DISABLE;
        kp->dpd_cb_off_sent = FALSE;
        kp->dpd_cb_on_sent = TRUE;

        kp->mpls_request = 0;
        kp->mpls_command = 0;
        kp->mpls_busy = FALSE;
        kp->mpls_wait = 3;
        kp->mpls_mode = kp->mpls_next = fn_80664950(i);
        kp->mpls_cb_pending = FALSE;
        kp->mpls_cb_sent = TRUE;

        kp->status.dev_type = WPAD_DEV_NOT_FOUND;
        kp->status.data_format = WPAD_FMT_CORE_BTN;

        kp->dist_init = lbl_8087EB24;
        kp->unk_d4 = lbl_8087EB28;
        kp->sec_nrm_hori = lbl_8087EB30;
        kp->center = lbl_80880194;
        calc_dpd_scale(kp);

        kp->pos_play_radius = kp->hor_play_radius = kp->dist_play_radius =
            kp->acc_play_radius = 0.0f;
        kp->pos_sensitivity = kp->hor_sensitivity = kp->dist_sensitivity =
            kp->acc_sensitivity = 1.0f;
        kp->pos_mode = kp->hor_mode = kp->dist_mode = kp->acc_mode = 0;

        kp->btn_repeat_delay = 40000;
        kp->btn_repeat_pulse = 0;
        kp->btn_repeat_time = 0;
        kp->btn_repeat_next = 40000;
        kp->btn_cl_repeat_time = 0;
        kp->btn_cl_repeat_next = 40000;

        kp->unk_64b = 0;
        kp->center_changed = TRUE;
        kp->aiming_mode = TRUE;
        kp->acc_scale_changed = TRUE;
        kp->unk_64a = 0;

        if (length != 0 && uwStatus != NULL) {
            kp->kp_ex_count = length / KPAD_MAX_CONTROLLERS;
            kp->kp_ex_ptr = &uwStatus[length / KPAD_MAX_CONTROLLERS * i];
        } else {
            kp->kp_ex_count = 0;
            kp->kp_ex_ptr = NULL;
        }

        for (k = 0; k < 16; k++) {
            kp->kp_ex[k].u.core.err = WPAD_ERR_NO_CONTROLLER;
        }
        for (k = 0; k < kp->kp_ex_count; k++) {
            kp->kp_ex_ptr[k].u.core.err = WPAD_ERR_NO_CONTROLLER;
        }
    }

    kp_wbc_issued = FALSE;
    kp_wbc_enabled = 0;
    kp_wbc_ave_sample_count = 0;
    for (i = 0; i < 4; i++) {
        kp_wbc_ave_sample[i] = 0.0;
    }
    kp_wbc_setup = -2;
    kp_wbc_tgc_weight_issued = 0;
    lbl_808801D5 = 1;
    kp_wbc_zero_point_done = 0;

    WPADSetCallbackByKPAD(TRUE);
    KPADReset();

    lbl_80829D38[0][0] = 1.0f;
    lbl_80829D38[0][1] = 0.0f;
    lbl_80829D38[0][2] = 0.0f;
    lbl_80829D38[0][3] = 0.0f;
    lbl_80829D38[1][0] = 0.0f;
    lbl_80829D38[1][1] = (f32)cos(0.017453292f * lbl_8087EBA4);
    lbl_80829D38[1][2] = -sin(0.017453292f * lbl_8087EBA4);
    lbl_80829D38[1][3] = 0.0f;
    lbl_80829D38[2][0] = 0.0f;
    lbl_80829D38[2][1] = (f32)sin(0.017453292f * lbl_8087EBA4);
    lbl_80829D38[2][2] = (f32)cos(0.017453292f * lbl_8087EBA4);
    lbl_80829D38[2][3] = 0.0f;

    lbl_808801A4 = TRUE;
    OSRestoreInterrupts(enabled);
    OSRegisterVersion(__KPADVersion);
}

void KPADiConnectCallback(s32 chan, s32 result) {
    KPADInternal* kp = &lbl_80828318[chan];
    s32 i;

    if (result == WPAD_ERR_OK) {
        kp->last_dev_type = WPAD_DEV_CORE;
        kp->acc_scale_changed = TRUE;

        WPADSetCallbackByKPAD(FALSE);
        WPADSetSamplingCallback(chan, KPADiSamplingCallback);
        WPADSetCallbackByKPAD(TRUE);

        kp->dpd_enabled = FALSE;
        kp->dpd_command = WPAD_DPD_DISABLE;
        kp->dpd_busy = FALSE;

        if (chan == WPAD_CHAN3) {
            kp_wbc_issued = FALSE;
            kp_wbc_enabled = 0;
            if (kp_wbc_zero_point_done != 4) {
                kp_wbc_zero_point_done = 0;
            }
            lbl_808801D5 = 0;
            kp_wbc_setup = -2;
            kp->status.ex_status.wbc.err = -2;
        }

        kp->mpls_busy = FALSE;
        kp->mpls_wait = 1;
        kp->mpls_next = kp->mpls_request;
        kp->mpls_mode = 0;
        kp->mpls_cb_pending = FALSE;
        kp->mpls_cb_sent = TRUE;
    } else {
        for (i = 0; i < 16; i++) {
            kp->kp_ex[i].u.core.err = WPAD_ERR_NO_CONTROLLER;
        }
        for (i = 0; i < kp->kp_ex_count; i++) {
            kp->kp_ex_ptr[i].u.core.err = WPAD_ERR_NO_CONTROLLER;
        }

        KPADiControlDpdCallback(chan, WPAD_ERR_OK);

        if (!kp->mpls_cb_sent && kp->mpls_callback != NULL) {
            kp->mpls_callback(chan, 1);
        }
    }

    if (kp->connect_cb != NULL) {
        kp->connect_cb(chan, result);
    }
}

KPADConnectCallback KPADSetConnectCallback(s32 chan, KPADConnectCallback cb) {
    BOOL enabled = OSDisableInterrupts();
    KPADConnectCallback old = lbl_80828318[chan].connect_cb;

    lbl_80828318[chan].connect_cb = cb;
    OSRestoreInterrupts(enabled);
    return old;
}

void KPADiControlWbcCallback(s32 chan, s32 result) {
    kp_wbc_enabled = result == WPAD_ERR_OK;
    lbl_808801D2 = 0;
    kp_wbc_issued = FALSE;
}

void KPADiUpdateTempWbcCallback(s32 chan, s32 result) {
    if (result == WPAD_ERR_OK) {
        kp_wbc_zero_point_done = 2;
        lbl_808801D4 = 100;
        kp_wbc_ave_sample_count = 0;
    }
    kp_wbc_issued = FALSE;
}

void KPADDisableDPD(s32 chan) {
    lbl_80828318[chan].dpd_request = FALSE;
}

void KPADEnableDPD(s32 chan) {
    lbl_80828318[chan].dpd_request = TRUE;
}

void KPADiControlDpdCallback(s32 chan, s32 result) {
    KPADInternal* kp = &lbl_80828318[chan];

    if (result == WPAD_ERR_OK && kp->dpd_callback != NULL &&
        !kp->dpd_cb_on_sent) {
        kp->dpd_cb_on_sent = TRUE;
        kp->dpd_callback(chan, 1);
        kp->dpd_cb_off_sent = FALSE;
    }

    kp->dpd_enabled = WPADIsDpdEnabled(chan);
    kp->dpd_busy = FALSE;
}

// Result of the change of the MotionPlus mode
void fn_80658300(s32 chan, s32 result) {
    KPADInternal* kp = &lbl_80828318[chan];

    kp->mpls_busy = FALSE;
    kp->mpls_wait = 1;

    if (result == WPAD_ERR_OK) {
        kp->mpls_mode = kp->mpls_command;
    } else {
        if ((result == WPAD_ERR_INVALID || result == WPAD_ERR_TRANSFER) &&
            !kp->mpls_cb_sent && kp->mpls_command != 0 &&
            kp->mpls_command == kp->mpls_next) {
            s32 mpls_result;

            switch (kp->mpls_command) {
            case 5:
                mpls_result = -2;
                break;
            case 7:
                mpls_result = -3;
                break;
            default:
                mpls_result = -1;
                break;
            }

            kp->mpls_cb_sent = FALSE;
            if (kp->mpls_callback != NULL) {
                kp->mpls_callback(chan, mpls_result);
            }
            kp->mpls_cb_pending = TRUE;
        }
        kp->mpls_mode = 0;
    }
}

void KPADiSamplingCallback(s32 chan) {
    // The DPD command and the data format, each for the DPD off and on
    static u8 table[][2] = {
        {WPAD_DPD_DISABLE, WPAD_FMT_CORE_BTN_ACC},
        {WPAD_DPD_STANDARD, WPAD_FMT_CORE_BTN_ACC_DPD},
        {WPAD_DPD_DISABLE, WPAD_FMT_FS_BTN_ACC},
        {WPAD_DPD_BASIC, WPAD_FMT_FS_BTN_ACC_DPD},
        {WPAD_DPD_DISABLE, WPAD_FMT_CLASSIC_BTN_ACC},
        {WPAD_DPD_BASIC, WPAD_FMT_CLASSIC_BTN_ACC_DPD},
        {WPAD_DPD_DISABLE, 11},
        {WPAD_DPD_BASIC, 11},
        {WPAD_DPD_DISABLE, 15},
        {WPAD_DPD_BASIC, 15},
        {WPAD_DPD_DISABLE, WPAD_FMT_WBC_BTN_ACC},
        {WPAD_DPD_DISABLE, WPAD_FMT_WBC_BTN_ACC},
        {WPAD_DPD_DISABLE, WPAD_FMT_TR_BTN_ACC},
        {WPAD_DPD_DISABLE, WPAD_FMT_TR_BTN_ACC},
        {WPAD_DPD_DISABLE, 17},
        {WPAD_DPD_BASIC, 17},
        {WPAD_DPD_DISABLE, 16},
        {WPAD_DPD_BASIC, 16},
        {WPAD_DPD_DISABLE, 19},
        {WPAD_DPD_DISABLE, 19},
        {WPAD_DPD_DISABLE, 20},
        {WPAD_DPD_DISABLE, 20},
    };

    KPADInternal* kp = &lbl_80828318[chan];
    KPADUnifiedWpadStatus* uwp;
    WPADAccGravityUnit unit = {1, 1, 1};
    u32 dev_type;
    u32 idx;
    s32 i;
    u8 dpd_command;
    u8 mpls_mode;

    if (WPADProbe(chan, (s32*)&dev_type) == WPAD_ERR_NO_CONTROLLER) {
        goto out;
    }

    idx = kp->buf_idx;
    if (idx >= kp->kp_ex_count + 16) {
        idx = 0;
    }
    if (idx >= 16) {
        uwp = &kp->kp_ex_ptr[idx - 16];
    } else {
        uwp = &kp->kp_ex[idx];
    }

    WPADRead(chan, &uwp->u.core);
    uwp->fmt = WPADGetDataFormat(chan);

    kp->buf_idx = idx + 1;
    if (kp->buf_count < kp->kp_ex_count + 16) {
        kp->buf_count++;
    }

    kp->sampling_tick[3] = kp->sampling_tick[4];
    kp->sampling_tick[4] = OSGetTick();

    if (dev_type != kp->last_dev_type && dev_type == WPAD_DEV_FREESTYLE) {
        kp->acc_scale_changed = TRUE;
    }

    if (kp->acc_scale_changed) {
        WPADGetAccGravityUnit(chan, WPAD_ACC_GRAVITY_UNIT_CORE, &unit);
        if (unit.x * unit.y * unit.z != 0) {
            kp->acc_scale_x = 1.0f / unit.x;
            kp->acc_scale_y = 1.0f / unit.y;
            kp->acc_scale_z = 1.0f / unit.z;
            kp->acc_scale_changed = FALSE;
        } else {
            kp->acc_scale_z = kp->acc_scale_y = kp->acc_scale_x = 0.01f;
        }

        WPADGetAccGravityUnit(chan, WPAD_ACC_GRAVITY_UNIT_FS, &unit);
        if (unit.x * unit.y * unit.z != 0) {
            kp->fs_acc_scale_x = 1.0f / unit.x;
            kp->fs_acc_scale_y = 1.0f / unit.y;
            kp->fs_acc_scale_z = 1.0f / unit.z;
        } else {
            kp->fs_acc_scale_z = kp->fs_acc_scale_y = kp->fs_acc_scale_x =
                0.005f;
        }
    }

    if (kp->center_changed) {
        f32 height;

        if (kp->aiming_mode) {
            if (WPADGetSensorBarPosition() == WPAD_SENSOR_BAR_TOP) {
                height = 0.2f;
            } else {
                height = -0.2f;
            }
        } else {
            height = 0.0f;
        }

        kp->center.x = 0.0f;
        kp->center.y = -height;
        calc_dpd_scale(kp);
        kp->center_changed = FALSE;
    }

    switch (dev_type) {
    case WPAD_DEV_CORE:
    case WPAD_DEV_FUTURE:
    case WPAD_DEV_NOT_SUPPORTED:
    case WPAD_DEV_UNKNOWN:
        i = 0;
        break;
    case WPAD_DEV_FREESTYLE:
        i = 2;
        break;
    case WPAD_DEV_CLASSIC:
        i = 4;
        break;
    case WPAD_DEV_GUITAR:
        i = 6;
        break;
    case WPAD_DEV_DRUM:
        i = 8;
        break;
    case WPAD_DEV_BALANCE_CHECKER:
        i = 10;
        break;
    case WPAD_DEV_TRAIN:
        i = 12;
        break;
    case WPAD_DEV_TAIKO:
        i = 14;
        break;
    case WPAD_DEV_MPLS:
    case WPAD_DEV_MPLS_FREESTYLE:
    case WPAD_DEV_MPLS_CLASSIC:
    case 250:
        i = 16;
        break;
    case WPAD_DEV_BULK_0:
    case WPAD_DEV_BULK_1:
    case WPAD_DEV_BULK_2:
    case WPAD_DEV_BULK_3:
    case WPAD_DEV_BULK_4:
    case WPAD_DEV_BULK_5:
    case WPAD_DEV_BULK_6:
    case WPAD_DEV_BULK_7:
        i = 18;
        break;
    case WPAD_DEV_29:
        i = 20;
        break;
    default:
        goto out;
    }

    if (kp->dpd_request) {
        i++;
    }

    dpd_command = WPADIsDpdEnabled(chan) ? kp->dpd_command : WPAD_DPD_DISABLE;
    if (dpd_command != table[i][0]) {
        if (kp->dpd_callback != NULL && !kp->dpd_cb_off_sent) {
            kp->dpd_cb_off_sent = TRUE;
            kp->dpd_callback(chan, 0);
            kp->dpd_cb_on_sent = FALSE;
        }
        if (!kp->dpd_busy) {
            kp->dpd_busy = TRUE;
            if (WPADControlDpd(chan, table[i][0], KPADiControlDpdCallback) ==
                WPAD_ERR_OK) {
                kp->dpd_command = table[i][0];
            }
        }
    } else if (uwp->fmt != table[i][1]) {
        WPADSetDataFormat(chan, table[i][1]);
    }

    if (dev_type == WPAD_DEV_BALANCE_CHECKER && !kp_wbc_issued) {
        if (kp_wbc_enabled > 2) {
            if (kp_wbc_zero_point_done == 1) {
                if (WPADControlBLC(chan, 0, KPADiUpdateTempWbcCallback) ==
                    WPAD_ERR_OK) {
                    kp_wbc_issued = TRUE;
                }
            } else if (kp_wbc_zero_point_done == 2) {
                if (lbl_808801D4 == 0) {
                    if (uwp->u.bl.temp == 127 || uwp->u.bl.temp == -128) {
                        kp_wbc_zero_point_done = 1;
                    } else {
                        kp_wbc_zero_point_done = 3;
                        kp_wbc_ave_sample_count = 0;
                    }
                } else {
                    lbl_808801D4--;
                }
            } else if (kp_wbc_zero_point_done == 3 &&
                       uwp->u.bl.err == WPAD_ERR_OK) {
                kp_wbc_ave_sample_count++;
                for (i = 0; i < 4; i++) {
                    kp_wbc_ave_sample[i] =
                        (kp_wbc_ave_sample[i] * (kp_wbc_ave_sample_count - 1) +
                         uwp->u.bl.press[i]) /
                        kp_wbc_ave_sample_count;
                }

                if (kp_wbc_ave_sample_count == kp_wbc_ave_count) {
                    kp_wbc_zero_point_done = 4;
                    kp_wbc_ave_sample_count = 0;
                    WBCReadDummy(uwp, kp_wbc_weight_ave, 4);
                    WBCSetZEROPointDummy(kp_wbc_ave_sample, 4);
                }
            }
        } else if (kp_wbc_enabled == 0) {
            if (WPADControlBLC(chan, 0xAA, KPADiControlWbcCallback) ==
                WPAD_ERR_OK) {
                kp_wbc_issued = TRUE;
            }
        } else if (kp_wbc_enabled == 1) {
            if (lbl_808801D2 < 3) {
                if (WBCSetupCalibration() == 1) {
                    kp_wbc_enabled = 2;
                    lbl_808801D4 = 0;
                } else {
                    lbl_808801D2++;
                }
            } else {
                kp_wbc_enabled = -1;
            }
        } else if (kp_wbc_enabled == 2) {
            if (WBCGetCalibrationStatus()) {
                kp_wbc_enabled = 3;
                lbl_808801D2 = 0;
            } else {
                lbl_808801D4++;
                if (lbl_808801D4 > kp_wbc_wait_count) {
                    kp_wbc_enabled = 1;
                    lbl_808801D2++;
                }
            }
        }
    }

    mpls_mode = fn_80664950(chan);
    if (!kp->mpls_busy) {
        if (kp->mpls_cb_pending && mpls_mode == kp->mpls_mode &&
            mpls_mode == kp->mpls_next) {
            if (kp->mpls_next == kp->mpls_request) {
                kp->mpls_cb_pending = FALSE;
                if (kp->mpls_callback != NULL) {
                    kp->mpls_callback(chan, 1);
                }
                kp->mpls_cb_sent = TRUE;
            } else {
                kp->mpls_next = kp->mpls_request;
            }
        } else if (kp->mpls_wait != 0) {
            kp->mpls_wait--;
            goto out;
        } else {
            kp->mpls_command = kp->mpls_next;
            if (mpls_mode != 0 && mpls_mode != kp->mpls_command) {
                kp->mpls_command = 0;
            }

            if (mpls_mode != kp->mpls_command) {
                if (!kp->mpls_cb_pending) {
                    kp->mpls_mode = 0;
                }
                kp->mpls_busy = TRUE;

                if (!kp->mpls_cb_pending) {
                    kp->mpls_cb_pending = TRUE;
                    if (kp->mpls_callback != NULL) {
                        s32 result;

                        if (mpls_mode != 0 || kp->mpls_next == 0 ||
                            ((kp->last_dev_type < WPAD_DEV_MPLS ||
                              kp->last_dev_type > WPAD_DEV_MPLS_CLASSIC) &&
                             kp->last_dev_type != 250)) {
                            result = 0;
                        } else if (kp->mpls_next == 5) {
                            result = -2;
                        } else if (kp->mpls_next == 7) {
                            result = -3;
                        } else {
                            result = -1;
                        }
                        kp->mpls_callback(chan, result);

                        if (result < 0 && kp->mpls_request == 0) {
                            kp->mpls_next = kp->mpls_request;
                            kp->mpls_command = kp->mpls_request;
                        }
                    }
                    kp->mpls_cb_sent = FALSE;
                }

                fn_80665B30(chan, kp->mpls_command, fn_80658300);
            } else {
                kp->mpls_next = kp->mpls_request;
            }
        }

        if (mpls_mode == 0 && kp->mpls_request == 0) {
            kp->mpls_next = kp->mpls_request;
        }
    }

out:
    kp->last_dev_type = dev_type;
    if (kp->sampling_cb != NULL) {
        kp->sampling_cb(chan);
    }
}
