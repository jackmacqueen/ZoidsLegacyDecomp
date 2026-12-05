#include "m2c_prelude.h"
#include "../game/player_state.h"

#define NULL ((void *)0)

struct ZoidLigerModelListView {
    u8 pad[0x1A];
    u8 first_model_id;
};


s32 DoesPlayerTeamMeetBattleRule(s32 rule_id_arg) asm("func_080E60B0");

s32 DoesPlayerTeamMeetBattleRule(s32 rule_id_arg) {
    u32 rule_id = (u8)rule_id_arg;
    u32 rule_case_index = rule_id - 1;
    const u8 *player_state = (const u8 *)0x020218E4;
    const u8 *team_slots = player_state + PLAYER_STATE_OFFSET(team_zoid_slots);
    const u8 *model_lists = (const u8 *)0x087A5810;
    u32 i;
    u32 j;

    switch (rule_case_index) {
    case BATTLE_RULE_UP_TO_ONE_ZOID - 1:
    case BATTLE_RULE_UP_TO_TWO_ZOIDS - 1:
    case BATTLE_RULE_UP_TO_THREE_ZOIDS - 1:
    case BATTLE_RULE_UP_TO_FOUR_ZOIDS - 1:
    case BATTLE_RULE_EXACTLY_TWO_ZOIDS - 1: {
        u8 team_zoid_count = 0;
        for (i = 0; i < PLAYER_TEAM_SLOT_COUNT; i++) {
            if (team_slots[i] != 0) {
                team_zoid_count += 1;
            }
        }
        switch (rule_case_index) {
        case BATTLE_RULE_UP_TO_ONE_ZOID - 1:
            return (team_zoid_count <= 1U) ? 1 : 0;
        case BATTLE_RULE_UP_TO_TWO_ZOIDS - 1:
            return (team_zoid_count <= 2U) ? 1 : 0;
        case BATTLE_RULE_UP_TO_THREE_ZOIDS - 1:
            return (team_zoid_count <= 3U) ? 1 : 0;
        case BATTLE_RULE_UP_TO_FOUR_ZOIDS - 1:
            return (team_zoid_count <= 4U) ? 1 : 0;
        case BATTLE_RULE_EXACTLY_TWO_ZOIDS - 1:
            return (team_zoid_count == 2U) ? 1 : 0;
        default:
            return 1;
        }
    }
    case BATTLE_RULE_SIZE_S_ONLY - 1: {
        for (i = 0; i < PLAYER_TEAM_SLOT_COUNT; i++) {
            u8 slot = team_slots[i];
            if (slot != 0 && player_state[(slot * 0x70) + PLAYER_STATE_OFFSET(zoids[0].size_class)] != 0) {
                return 0;
            }
        }
        return 1;
    }
    case BATTLE_RULE_UP_TO_SIZE_M - 1: {
        for (i = 0; i < PLAYER_TEAM_SLOT_COUNT; i++) {
            u8 slot = team_slots[i];
            if (slot != 0 && player_state[(slot * 0x70) + PLAYER_STATE_OFFSET(zoids[0].size_class)] > 1U) {
                return 0;
            }
        }
        return 1;
    }
    case BATTLE_RULE_SIZE_M_ONLY - 1: {
        for (i = 0; i < PLAYER_TEAM_SLOT_COUNT; i++) {
            u8 slot = team_slots[i];
            if (slot != 0 && player_state[(slot * 0x70) + PLAYER_STATE_OFFSET(zoids[0].size_class)] != 1) {
                return 0;
            }
        }
        return 1;
    }
    case BATTLE_RULE_UP_TO_SIZE_L - 1: {
        for (i = 0; i < PLAYER_TEAM_SLOT_COUNT; i++) {
            u8 slot = team_slots[i];
            if (slot != 0 && player_state[(slot * 0x70) + PLAYER_STATE_OFFSET(zoids[0].size_class)] > 2U) {
                return 0;
            }
        }
        return 1;
    }
    case BATTLE_RULE_AT_LEAST_ONE_SIZE_L_OR_LARGER - 1: {
        for (i = 0; i < PLAYER_TEAM_SLOT_COUNT; i++) {
            u8 slot = team_slots[i];
            if (slot != 0 && player_state[(slot * 0x70) + PLAYER_STATE_OFFSET(zoids[0].size_class)] > 1U) {
                return 1;
            }
        }
        return 0;
    }
    case BATTLE_RULE_AT_LEAST_ONE_SIZE_XL_OR_LARGER - 1: {
        for (i = 0; i < PLAYER_TEAM_SLOT_COUNT; i++) {
            u8 slot = team_slots[i];
            if (slot != 0 && player_state[(slot * 0x70) + PLAYER_STATE_OFFSET(zoids[0].size_class)] > 2U) {
                return 1;
            }
        }
        return 0;
    }
    case BATTLE_RULE_NO_FLYING_ZOIDS - 1: {
        for (i = 0; i < PLAYER_TEAM_SLOT_COUNT; i++) {
            u8 slot = team_slots[i];
            if (slot != 0 && (player_state[(slot * 0x70) + 0x3A] & ZOID_MOVEMENT_FLYING) != 0) {
                return 0;
            }
        }
        return 1;
    }
    case BATTLE_RULE_FLYING_ZOIDS_ONLY - 1: {
        for (i = 0; i < PLAYER_TEAM_SLOT_COUNT; i++) {
            u8 slot = team_slots[i];
            if (slot != 0 && (player_state[(slot * 0x70) + 0x3A] & ZOID_MOVEMENT_FLYING) == 0) {
                return 0;
            }
        }
        return 1;
    }
    case BATTLE_RULE_LIGER_MODELS_ONLY - 1: {
        const u8 *liger_list = model_lists + 0x1A;
        for (i = 0; i < PLAYER_TEAM_SLOT_COUNT; i++) {
            u8 slot = team_slots[i];
            if (slot != 0) {
                u8 model_id = player_state[(slot * 0x70) + PLAYER_STATE_OFFSET(zoids[0].model_id)];
                j = 0;
                while (j <= 0x19U && model_id != liger_list[j]) {
                    j++;
                }
                if (j == 0x1A) {
                    return 0;
                }
            }
        }
        return 1;
    }
    case BATTLE_RULE_TIGER_MODELS_ONLY - 1: {
        const u8 *tiger_list = model_lists + 0x9C;
        for (i = 0; i < PLAYER_TEAM_SLOT_COUNT; i++) {
            u8 slot = team_slots[i];
            if (slot != 0) {
                u8 model_id = player_state[(slot * 0x70) + PLAYER_STATE_OFFSET(zoids[0].model_id)];
                j = 0;
                while (j <= 0x19U && model_id != tiger_list[j]) {
                    j++;
                }
                if (j == 0x1A) {
                    return 0;
                }
            }
        }
        return 1;
    }
    case BATTLE_RULE_WOLF_MODELS_ONLY - 1: {
        const u8 *wolf_list = model_lists + 0xB6;
        for (i = 0; i < PLAYER_TEAM_SLOT_COUNT; i++) {
            u8 slot = team_slots[i];
            if (slot != 0) {
                u8 model_id = player_state[(slot * 0x70) + PLAYER_STATE_OFFSET(zoids[0].model_id)];
                j = 0;
                while (j <= 0x19U && model_id != wolf_list[j]) {
                    j++;
                }
                if (j == 0x1A) {
                    return 0;
                }
            }
        }
        return 1;
    }
    case BATTLE_RULE_LIGER_TIGER_OR_WOLF_MODELS_ONLY - 1: {
        const u8 *liger_list = model_lists + 0x1A;
        const u8 *tiger_list = model_lists + 0x9C;
        const u8 *wolf_list = model_lists + 0xB6;
        for (i = 0; i < PLAYER_TEAM_SLOT_COUNT; i++) {
            u8 slot = team_slots[i];
            if (slot != 0) {
                u8 model_id = player_state[(slot * 0x70) + PLAYER_STATE_OFFSET(zoids[0].model_id)];
                j = 0;
                while (j <= 0x19U && model_id != liger_list[j] && model_id != tiger_list[j] && model_id != wolf_list[j]) {
                    j++;
                }
                if (j == 0x1A) {
                    return 0;
                }
            }
        }
        return 1;
    }
    default:
        return 1;
    }
}
