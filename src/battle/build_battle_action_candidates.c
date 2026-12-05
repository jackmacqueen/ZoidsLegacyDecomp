#include "m2c_prelude.h"
#include "battle.h"

u8 FindBattleEffect(u8, u8, s32) asm("func_080BF464");
s32 TestBattleRuleFlag(s32) asm("func_080E6664");

void BuildBattleActionCandidates(void) asm("func_080CA238");

void BuildBattleActionCandidates(void) {
    register u32 equipment_slot asm("r8");
    u8 *equipment_action;
    register u32 next_equipment_slot asm("r6");
    register s32 reserve_r4 asm("r4");
    register s32 reserve_r5 asm("r5");
    register u32 effect_slot asm("r2");

#define SET_NEXT() (next_equipment_slot = equipment_slot + 1)

    asm volatile("" : "=r"(reserve_r4), "=r"(reserve_r5) : : "r7");
    *(u8 *)0x0203EFA8 = 0;
    equipment_slot = 0;

loop:
    {
    register u32 stride asm("r0") = 0xA8C;
    register u32 record_offset asm("r2") = equipment_slot;

    record_offset *= stride;
    {
    register u32 selection_state_base asm("r1") = 0x02034B4C;
    register u32 action_count_offset asm("r3") = 0xA1AF;
    register u32 action_count_address asm("r0");
    register u32 action_index asm("r1");
    uintptr_t action_offset;
    u8 *record_base;
    u32 record_base_offset;
    u8 *action_cache_base;
    u32 equipment_flags;
    u32 command_bit;
    u8 *battle_state_base;
    action_count_address = selection_state_base + action_count_offset;
    action_index = *(u8 *)(uintptr_t)action_count_address;
    action_offset = action_index << 3;
    action_offset -= action_index;
    action_offset <<= 5;
    action_offset += action_index;
    action_offset <<= 2;
    record_base = (u8 *)0x02034B4C;
    record_base_offset = 0x27C8;
    action_cache_base = record_base + record_base_offset;
    action_offset += (uintptr_t)action_cache_base;
    equipment_action = (u8 *)(record_offset + action_offset);

    ((u8 *)0x0203EFA9)[*(u8 *)0x0203EFA8] = 0;
    equipment_flags = BATTLE_ACTION_FIELD(equipment_action, u16, flags);
    command_bit = 1;
    command_bit &= equipment_flags;
    battle_state_base = record_base;

    if (command_bit == 0) {
        {
        register u8 *other asm("r2");
        if (battle_state_base[0x27BE] == 0x10) {
            goto type_10;
        }
        other = (u8 *)0x0203730B;
        asm volatile("" : "+r"(other));
        if (*other != 0x10) {
            goto after_type_10;
        }
type_10:
        {
            register u32 masked asm("r1") = BATTLE_ACTION_FIELD(equipment_action, u32, attributes);
            register u32 mask asm("r0") = WEAPON_MELEE;
            masked &= mask;
            SET_NEXT();
            if (masked != 0) {
                goto next;
            }
        }
after_type_10:
        ;
        }
        {
        register u8 *other asm("r4");
        register u32 filter_offset asm("r3") = 0x27BE;
        register u32 filter_value asm("r0");
        filter_value = battle_state_base[0x27BE];
        if (filter_value == 0x11) {
            goto type_11;
        }
        other = (u8 *)0x0203730B;
        asm volatile("" : "+r"(other));
        if (*other != 0x11) {
            goto after_type_11;
        }
type_11:
        {
            register u32 masked asm("r1") = BATTLE_ACTION_FIELD(equipment_action, u32, attributes);
            register u32 mask asm("r0") = WEAPON_MELEE;
            masked &= mask;
            SET_NEXT();
            if (masked == 0) {
                goto next;
            }
        }
after_type_11:
        ;
        }
        {
        register u8 *other asm("r2");
        register u32 filter_offset asm("r1") = 0x27BE;
        register u32 filter_value asm("r0");
        filter_value = battle_state_base[0x27BE];
        if (filter_value == 0x17) {
            goto type_17;
        }
        other = (u8 *)0x0203730B;
        asm volatile("" : "+r"(other));
        if (*other != 0x17) {
            goto after_type_17;
        }
type_17:
        {
            register u32 masked asm("r1") = BATTLE_ACTION_FIELD(equipment_action, u32, attributes);
            register u32 mask asm("r0") = WEAPON_LASER | WEAPON_PARTICLE;
            masked &= mask;
            SET_NEXT();
            if (masked != 0) {
                goto next;
            }
        }
after_type_17:
        asm volatile("" : "+r"(battle_state_base));
        }
        if ((TestBattleRuleFlag(BATTLE_RULE_MELEE_ONLY) << 24) != 0) {
            register u32 masked asm("r1") = BATTLE_ACTION_FIELD(equipment_action, u32, attributes);
            register u32 mask asm("r0") = WEAPON_MELEE;
            masked &= mask;
            SET_NEXT();
            if (masked == 0) {
                goto next;
            }
        }
        if ((TestBattleRuleFlag(BATTLE_RULE_NO_MELEE) << 24) != 0) {
            register u32 masked asm("r1") = BATTLE_ACTION_FIELD(equipment_action, u32, attributes);
            register u32 mask asm("r0") = WEAPON_MELEE;
            masked &= mask;
            SET_NEXT();
            if (masked != 0) {
                goto next;
            }
        }
    } else {
        if ((TestBattleRuleFlag(BATTLE_RULE_NO_RECOVERY) << 24) != 0) {
            register u32 type asm("r0") = equipment_action[4];
            type -= 0x10;
            SET_NEXT();
            if (type <= 2) {
                goto next;
            }
        }
        if ((TestBattleRuleFlag(0x16) << 24) != 0) {
            register u32 type asm("r0") = equipment_action[4];
            SET_NEXT();
            if (type == 0x15) {
                goto next;
            }
        }
    }
    }
    }

    if ((TestBattleRuleFlag(BATTLE_RULE_EQUIPMENT_SLOTS_4_TO_7_ONLY) << 24) != 0) {
        register u32 compare_index asm("r3");
        SET_NEXT();
        compare_index = equipment_slot;
        asm volatile("" : "+r"(compare_index));
        if (compare_index <= 3) {
            goto next;
        }
    }

    {
    register u32 equipment_flags asm("r1") = BATTLE_ACTION_FIELD(equipment_action, u16, flags);
    register u32 masked asm("r0") = 1;
    masked &= equipment_flags;
    SET_NEXT();
    if (masked == 0) {
        goto collect;
    }
    }

    {
    u32 flags = BATTLE_ACTION_FIELD(equipment_action, u32, attributes);
    u8 type = BATTLE_ACTION_FIELD(equipment_action, u8, attributes);
    if (type == 0x14) {
        u8 *base = (u8 *)0x02034B4C;
        u32 arg0 = base[0x27A4];
        {
        register u8 *arg1_ptr asm("r2") = (u8 *)0x020372F1;
        register u32 arg1 asm("r1");
        register u32 mode asm("r2");
        asm volatile("" : "+r"(arg1_ptr));
        arg1 = *arg1_ptr;
        mode = BATTLE_EFFECT_ENERGY_SHIELD;
        if (FindBattleEffect(arg0, arg1, mode) != 0xFF) {
            goto next;
        }
        }
        goto collect;
    }
    if (type == 0x15) {
        u8 *base = (u8 *)0x02034B4C;
        u32 arg0 = base[0x27A4];
        {
        register u8 *arg1_ptr asm("r5") = (u8 *)0x020372F1;
        register u32 arg1 asm("r1");
        asm volatile("" : "+r"(arg1_ptr));
        arg1 = *arg1_ptr;
        if (FindBattleEffect(arg0, arg1, 0x1C) != 0xFF) {
            goto next;
        }
        }
        goto collect;
    }

    if (flags & 0x40000000) {
        u8 *search_base;
        u32 member_offset;
        u32 member_value;
        u32 team_offset;
        u32 team_value;
        u32 team_work;
        effect_slot = 0;
        search_base = (u8 *)0x02034B4C;
        member_value = search_base[0x27A5];
        team_work = (member_value << 2) + member_value;
        team_work <<= 3;
        team_work -= member_value;
        member_offset = team_work << 4;
        team_value = search_base[0x27A4];
        team_work = (team_value << 2) + team_value;
        team_work <<= 3;
        team_work -= team_value;
        team_offset = team_work << 7;
search_flagged:
        {
            u32 entry_offset = effect_slot * 0xC;
            u32 address = entry_offset + member_offset + team_offset;
            u8 *entry = search_base + address;
            if (*(u16 *)(entry + 0xE8) != 0) {
                u32 flag_value = *(u32 *)(search_base + address + 0xE4);
                if ((flag_value & 0x40000000) != 0) {
                    goto search_done;
                }
            }
        }
        {
            register u32 next_slot asm("r0") = effect_slot + 1;
            next_slot <<= 24;
            effect_slot = next_slot >> 24;
        }
        if (effect_slot <= 0x1F) {
            goto search_flagged;
        }
    } else {
        u8 *search_base;
        u32 member_offset;
        u32 member_value;
        u32 team_offset;
        u32 team_value;
        u32 team_work;
        effect_slot = 0;
        search_base = (u8 *)0x02034B4C;
        member_value = search_base[0x27A5];
        team_work = (member_value << 2) + member_value;
        team_work <<= 3;
        team_work -= member_value;
        member_offset = team_work << 4;
        team_value = search_base[0x27A4];
        team_work = (team_value << 2) + team_value;
        team_work <<= 3;
        team_work -= team_value;
        team_offset = team_work << 7;
search_index:
        {
            uintptr_t entry_offset = effect_slot * 0xC + member_offset + team_offset + (uintptr_t)search_base;
            u16 value = *(u16 *)(entry_offset + 0xE8);
            if (value != 0) {
                u32 extracted = (value & 0xF00u) >> 8;
                if (extracted == equipment_slot) {
                    goto search_done;
                }
            }
        }
        {
            register u32 next_slot asm("r0") = effect_slot + 1;
            next_slot <<= 24;
            effect_slot = next_slot >> 24;
        }
        if (effect_slot <= 0x1F) {
            goto search_index;
        }
    }

search_done:
    if (effect_slot <= 0x1F) {
        goto next;
    }
    }

collect:
    {
    u32 target_choice_count = BATTLE_ACTION_FIELD(equipment_action, u8, target_choice_count);
    u8 *out_count_ptr = (u8 *)0x0203EFA8;
    u8 *counts_base = (u8 *)0x0203EFA9;
    if (target_choice_count != 0) {
        u32 target_choice = 0;
        u8 *slots_base = (u8 *)0x0203EF78;
        do {
            u8 *choice_entry = equipment_action + target_choice * 0x94;
            if (*(choice_entry + 0xC) != 0) {
                u32 candidate_index = *out_count_ptr;
                u8 *count_ptr = counts_base + candidate_index;
                slots_base[candidate_index * 6 + *count_ptr] = (u8)target_choice;
                (*count_ptr)++;
            }
            target_choice = (u8)(target_choice + 1);
        } while (target_choice <= 5);
    }

    {
        u32 candidate_index = *out_count_ptr;
        if (counts_base[candidate_index] != 0) {
            ((u8 *)0x0203EF70)[candidate_index] = (u8)equipment_slot;
            (*out_count_ptr)++;
        }
    }
    }

next:
    {
    register u32 normalized_index asm("r0") = next_equipment_slot;
    normalized_index <<= 24;
    normalized_index >>= 24;
    equipment_slot = normalized_index;
    if (normalized_index <= 7) {
        goto loop;
    }
    }
    asm volatile("" : : : "r9", "sl");
#undef SET_NEXT
}
