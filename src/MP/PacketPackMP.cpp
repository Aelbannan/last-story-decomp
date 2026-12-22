#include "MP/PacketPackMP.h"

#include "std/ios_base/Init.h"

#include "MP/func_player_update_loc.h"
#include "MP/func_player_status.h"
#include "MP/func_player_sync.h"
#include "MP/func_player_update_loc_mot1.h"
#include "MP/func_bullet_register.h"
#include "MP/func_homing_bullet_register.h"
#include "MP/func_gimmick_trigger.h"
#include "MP/func_hit_force.h"
#include "MP/func_explode_fx.h"
#include "MP/func_explode_fx_reliable.h"
#include "MP/func_play_message.h"
#include "MP/func_apply_skill.h"
#include "MP/func_apply_item.h"
#include "MP/func_rule_stage.h"
#include "MP/func_rule_time_limit.h"
#include "MP/func_rule_score_limit.h"
#include "MP/func_rule_gamestart.h"
#include "MP/func_player_ready.h"
#include "MP/func_player_notready.h"
#include "MP/func_player_team.h"
#include "MP/func_player_info.h"
#include "MP/func_player_info_for_host.h"
#include "MP/func_player_info_protector.h"
#include "MP/func_player_info_weapon.h"
#include "MP/func_player_info_status.h"
#include "MP/func_player_load_end.h"
#include "MP/func_player_play_end.h"
#include "MP/func_enemy_status.h"
#include "MP/func_enemy_status_sp.h"
#include "MP/func_enemy_sync.h"
#include "MP/func_enemy_update_loc.h"
#include "MP/func_enemy_update_loc_mot1.h"
#include "MP/func_damaged_enemy_sp.h"
#include "MP/func_player_weapon_temp.h"
#include "MP/func_resolve_team_balance.h"
#include "MP/func_client_update.h"
#include "MP/func_game_start.h"
#include "MP/func_game_end.h"
#include "MP/func_client_timeout.h"
#include "MP/func_game_close.h"
#include "MP/func_game_open.h"
#include "MP/func_rule_player_number.h"
#include "MP/func_bot_on_team.h"
#include "MP/func_ack.h"
#include "MP/func_query_team_request.h"
#include "MP/func_request_character.h"
#include "MP/func_notify_character.h"
#include "MP/func_player_beatable.h"
#include "MP/func_player_life.h"
#include "MP/func_rule_match_type.h"
#include "MP/func_player_warp.h"
#include "MP/func_chat.h"
#include "MP/func_enemy_reinforce.h"
#include "MP/func_player_score.h"
#include "MP/func_player_result_item_id.h"
#include "MP/func_syncallmessage_host.h"
#include "MP/func_syncallmessage_lobby_host.h"
#include "MP/func_sync_dummy.h"
#include "MP/func_sync_complete.h"
#include "MP/func_start_result.h"
#include "MP/func_request_game_start.h"
#include "MP/func_responce_game_start.h"
#include "MP/func_request_time.h"
#include "MP/func_enter_setting.h"

extern "C" void fn_8050E630(MP::PacketPackMP* object, int, const char* format, ...);

namespace MP {

int PacketPackMP::GetMessageIndex(int messageId) {
    switch (messageId) {
    case 0x1016: return 1;
    case 0x1014: return 2;
    case 0x1015: return 3;
    case 0x1017: return 4;
    case 0x1024: return 5;
    case 0x1025: return 58;
    case 0x1027: return 6;
    case 0x102E: return 7;
    case 0x102F: return 8;
    case 0x1049: return 64;
    case 0x1030: return 9;
    case 0x1022: return 10;
    case 0x1021: return 11;
    case 0x1001: return 12;
    case 0x1002: return 13;
    case 0x1003: return 14;
    case 0x1004: return 15;
    case 0x1005: return 16;
    case 0x1006: return 17;
    case 0x1007: return 18;
    case 0x1008: return 19;
    case 0x1009: return 20;
    case 0x100A: return 21;
    case 0x100B: return 22;
    case 0x1010: return 23;
    case 0x1013: return 24;
    case 0x101A: return 25;
    case 0x101B: return 26;
    case 0x101C: return 27;
    case 0x101D: return 28;
    case 0x101E: return 29;
    case 0x1023: return 30;
    case 0x1031: return 31;
    case 0x1032: return 32;
    case 0x6: return 33;
    case 0x8: return 34;
    case 0x9: return 35;
    case 0x10: return 36;
    case 0x13: return 37;
    case 0x14: return 38;
    case 0x1033: return 39;
    case 0x1034: return 40;
    case 0x1035: return 41;
    case 0x1036: return 42;
    case 0x1037: return 43;
    case 0x1038: return 44;
    case 0x1039: return 45;
    case 0x103A: return 46;
    case 0x103B: return 47;
    case 0x103C: return 48;
    case 0x103D: return 49;
    case 0x103E: return 50;
    case 0x103F: return 51;
    case 0x1011: return 52;
    case 0x1012: return 53;
    case 0x1040: return 54;
    case 0x1041: return 55;
    case 0x1042: return 56;
    case 0x1043: return 57;
    case 0x1044: return 59;
    case 0x1045: return 60;
    case 0x1046: return 61;
    case 0x1047: return 62;
    case 0x1048: return 63;
    default:
        break;
    }
    fn_8050E630(this, 0, "invalid messageID\n");
    return 0;
}

atn::net::FuncMessage* PacketPackMP::GetMessage(unsigned char index) {
    static func_player_update_loc sPlayerUpdateLoc;
    static func_player_status sPlayerStatus;
    static func_player_sync sPlayerSync;
    static func_player_update_loc_mot1 sPlayerUpdateLocMot1;
    static func_bullet_register sBulletRegister;
    static func_gimmick_trigger sGimmickTrigger;
    static func_hit_force sHitForce;
    static func_explode_fx sExplodeFx;
    static func_play_message sPlayMessage;
    static func_apply_skill sApplySkill;
    static func_apply_item sApplyItem;
    static func_rule_stage sRuleStage;
    static func_rule_time_limit sRuleTimeLimit;
    static func_rule_score_limit sRuleScoreLimit;
    static func_rule_gamestart sRuleGamestart;
    static func_player_ready sPlayerReady;
    static func_player_notready sPlayerNotready;
    static func_player_team sPlayerTeam;
    static func_player_info sPlayerInfo;
    static func_player_info_protector sPlayerInfoProtector;
    static func_player_info_weapon sPlayerInfoWeapon;
    static func_player_info_status sPlayerInfoStatus;
    static func_player_load_end sPlayerLoadEnd;
    static func_player_play_end sPlayerPlayEnd;
    static func_enemy_status sEnemyStatus;
    static func_enemy_status_sp sEnemyStatusSp;
    static func_enemy_sync sEnemySync;
    static func_enemy_update_loc sEnemyUpdateLoc;
    static func_enemy_update_loc_mot1 sEnemyUpdateLocMot1;
    static func_damaged_enemy_sp sDamagedEnemySp;
    static func_player_weapon_temp sPlayerWeaponTemp;
    static func_resolve_team_balance sResolveTeamBalance;
    static func_client_update sClientUpdate;
    static func_game_start sGameStart;
    static func_game_end sGameEnd;
    static func_client_timeout sClientTimeout;
    static func_game_close sGameClose;
    static func_game_open sGameOpen;
    static func_rule_player_number sRulePlayerNumber;
    static func_bot_on_team sBotOnTeam;
    static func_ack sAck;
    static func_query_team_request sQueryTeamRequest;
    static func_request_character sRequestCharacter;
    static func_player_info_for_host sPlayerInfoForHost;
    static func_notify_character sNotifyCharacter;
    static func_player_beatable sPlayerBeatable;
    static func_player_life sPlayerLife;
    static func_rule_match_type sRuleMatchType;
    static func_player_warp sPlayerWarp;
    static func_chat sChat;
    static func_enemy_reinforce sEnemyReinforce;
    static func_player_score sPlayerScore;
    static func_player_result_item_id sPlayerResultItemId;
    static func_syncallmessage_host sSyncallmessageHost;
    static func_sync_dummy sSyncDummy;
    static func_sync_complete sSyncComplete;
    static func_start_result sStartResult;
    static func_homing_bullet_register sHomingBulletRegister;
    static func_request_game_start sRequestGameStart;
    static func_responce_game_start sResponceGameStart;
    static func_request_time sRequestTime;
    static func_enter_setting sEnterSetting;
    static func_syncallmessage_lobby_host sSyncallmessageLobbyHost;
    static func_explode_fx_reliable sExplodeFxReliable;
    static atn::net::FuncMessage* sMessages[FUNC_MESSAGE_COUNT] = {
        0,
        &sPlayerUpdateLoc,
        &sPlayerStatus,
        &sPlayerSync,
        &sPlayerUpdateLocMot1,
        &sBulletRegister,
        &sGimmickTrigger,
        &sHitForce,
        &sExplodeFx,
        &sPlayMessage,
        &sApplySkill,
        &sApplyItem,
        &sRuleStage,
        &sRuleTimeLimit,
        &sRuleScoreLimit,
        &sRuleGamestart,
        &sPlayerReady,
        &sPlayerNotready,
        &sPlayerTeam,
        &sPlayerInfo,
        &sPlayerInfoProtector,
        &sPlayerInfoWeapon,
        &sPlayerInfoStatus,
        &sPlayerLoadEnd,
        &sPlayerPlayEnd,
        &sEnemyStatus,
        &sEnemyStatusSp,
        &sEnemySync,
        &sEnemyUpdateLoc,
        &sEnemyUpdateLocMot1,
        &sDamagedEnemySp,
        &sPlayerWeaponTemp,
        &sResolveTeamBalance,
        &sClientUpdate,
        &sGameStart,
        &sGameEnd,
        &sClientTimeout,
        &sGameClose,
        &sGameOpen,
        &sRulePlayerNumber,
        &sBotOnTeam,
        &sAck,
        &sQueryTeamRequest,
        &sRequestCharacter,
        &sPlayerInfoForHost,
        &sNotifyCharacter,
        &sPlayerBeatable,
        &sPlayerLife,
        &sRuleMatchType,
        &sPlayerWarp,
        &sChat,
        &sEnemyReinforce,
        &sPlayerScore,
        &sPlayerResultItemId,
        &sSyncallmessageHost,
        &sSyncDummy,
        &sSyncComplete,
        &sStartResult,
        &sHomingBulletRegister,
        &sRequestGameStart,
        &sResponceGameStart,
        &sRequestTime,
        &sEnterSetting,
        &sSyncallmessageLobbyHost,
        &sExplodeFxReliable,
    };

    if (index >= FUNC_MESSAGE_COUNT) {
        index = 0;
    }
    return sMessages[index];
}

}  // namespace MP
