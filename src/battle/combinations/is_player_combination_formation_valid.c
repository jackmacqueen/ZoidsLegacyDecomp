#include "m2c_prelude.h"
#include "battle_combination.h"

M2C_UNK jtbl_080C10C4();                            /* static */

s32 IsPlayerCombinationFormationValid(s32 recipe_id, s32 first_unit_slot) asm("func_080C1070");

s32 IsPlayerCombinationFormationValid(s32 recipe_id, s32 first_unit_slot) {
    const u8 *formation_table = (const u8 *)BATTLE_COMBINATION_FORMATION_TABLE_ROM;
    const u8 *player_state = (const u8 *)0x020218E4;
    const u8 *team_slots = (const u8 *)0x020281F0;
    u8 matched_recipe_models[6];
    u8 recipe_byte = (u8)recipe_id;
    u8 first_slot = (u8)first_unit_slot;
    u32 recipe_offset = (u32)recipe_byte * 7U;
    u8 formation_mode = formation_table[recipe_offset];
    const u8 *recipe_models = formation_table + recipe_offset + 1U;
    u32 i;
    u32 g;
    u32 c;
    u32 m;

    for (i = 0; i < 6U; i++) {
        matched_recipe_models[i] = 0;
    }

    switch ((u32)formation_mode) {
    case BATTLE_COMBINATION_CONSECUTIVE_COMPONENTS: {
        c = 0;
        while (recipe_models[c] != 0) {
            u8 slot = team_slots[first_slot + c];
            u8 model_id;
            if (slot == 0) {
                return 0;
            }
            model_id = player_state[(slot * sizeof(struct PlayerZoidRecordView)) + PLAYER_STATE_OFFSET(zoids[0].model_id)];
            for (m = 0; m < 6U && recipe_models[m] != 0; m++) {
                if (model_id == recipe_models[m]) {
                    if (matched_recipe_models[m] != 0) {
                        return 0;
                    }
                    matched_recipe_models[m] = 1;
                    break;
                }
            }
            if (m == 6U || recipe_models[m] == 0) {
                return 0;
            }
            c++;
            if (c > 2U) {
                break;
            }
        }
        return 1;
    }
    case BATTLE_COMBINATION_FRONT_REAR_PAIR: {
        for (g = 0; g <= 1U; g++) {
            u8 slot = team_slots[first_slot + g * 3U];
            if (slot != 0) {
                u8 model_id = player_state[(slot * sizeof(struct PlayerZoidRecordView)) + PLAYER_STATE_OFFSET(zoids[0].model_id)];
                if (model_id != recipe_models[g]) {
                    return 0;
                }
            }
        }
        return 1;
    }
    case BATTLE_COMBINATION_TWO_BY_TWO_COMPONENTS: {
        for (g = 0; g <= 1U; g++) {
            for (c = 0; c <= 1U; c++) {
                u8 slot = team_slots[first_slot + g * 3U + c];
                u8 model_id;
                if (slot == 0) {
                    return 0;
                }
                model_id = player_state[(slot * sizeof(struct PlayerZoidRecordView)) + PLAYER_STATE_OFFSET(zoids[0].model_id)];
                for (m = 0; m < 6U && recipe_models[m] != 0; m++) {
                    if (model_id == recipe_models[m]) {
                        if (matched_recipe_models[m] != 0) {
                            return 0;
                        }
                        matched_recipe_models[m] = 1;
                        break;
                    }
                }
                if (m == 6U || recipe_models[m] == 0) {
                    return 0;
                }
            }
        }
        return 1;
    }
    case BATTLE_COMBINATION_HOST_AND_REAR_COMPONENTS: {
        u8 host_slot;
        u8 host_model;
        if (first_slot <= 2U) {
            return 0;
        }
        host_slot = team_slots[1];
        if (host_slot == 0) {
            return 0;
        }
        host_model = player_state[(host_slot * sizeof(struct PlayerZoidRecordView)) + 4U];
        if (host_model != recipe_models[0]) {
            return 0;
        }
        for (c = first_slot; c >= 3U; c--) {
            u8 slot = team_slots[c];
            if (slot != 0) {
                u8 model_id = player_state[(slot * sizeof(struct PlayerZoidRecordView)) + 4U];
                for (m = 1U; m <= 4U; m++) {
                    if (model_id == recipe_models[m]) {
                        matched_recipe_models[m] = 1;
                        break;
                    }
                }
                if (m == 5U && c == first_slot) {
                    return 0;
                }
            } else if (c == first_slot) {
                return 0;
            }
        }
        if (matched_recipe_models[1] != 0 && matched_recipe_models[2] != 0) {
            return 1;
        }
        if (matched_recipe_models[3] != 0 || matched_recipe_models[4] != 0) {
            return 1;
        }
        return 0;
    }
    case BATTLE_COMBINATION_ALL_SIX_COMPONENTS: {
        for (g = 0; g <= 1U; g++) {
            for (c = 0; c <= 2U; c++) {
                u8 slot = team_slots[first_slot + g * 3U + c];
                u8 model_id;
                if (slot == 0) {
                    return 0;
                }
                model_id = player_state[(slot * sizeof(struct PlayerZoidRecordView)) + 4U];
                for (m = 0; m < 6U; m++) {
                    if (model_id == recipe_models[m]) {
                        if (matched_recipe_models[m] != 0) {
                            return 0;
                        }
                        matched_recipe_models[m] = 1;
                        break;
                    }
                }
                if (m == 6U) {
                    return 0;
                }
            }
        }
        return 1;
    }
    default:
        return recipe_id;
    }
}
