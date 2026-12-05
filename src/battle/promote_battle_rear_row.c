#include "m2c_prelude.h"
#include "combinations/battle_combination.h"

extern void StartBattleCameraTransition(s32, s32, s32, s32) asm("func_080BB224");
extern s32 IsBattleCameraTransitionComplete(void) asm("func_080BB654");
extern s32 IsBattleUnitActive(s32, s32) asm("func_080E9D88");
extern void CopyBytes(void *, const void *, u32) asm("func_080ED038");
extern void YieldTaskForUpdates(s32) asm("func_080ED17C");
extern u32 gBattleUnitSprites[] asm("D_02032E8C");
extern u32 gBattleUnitGaugeSprites[] asm("D_02032EBC");
extern u8 gBattleUnitSpriteMotionStates[] asm("D_02032EEC");
extern u8 gBattleUnitRecordSwapScratch[] asm("D_02032FE4");
extern u32 gBattleUnitSpriteSwapScratch asm("D_02033E84");
extern u32 gBattleGaugeSpriteSwapScratch asm("D_02033E9C");

struct BattleRearRowPromotionFrame {
    u32 remap_turn_order;
    u32 side_sprite_byte_offset;
    u32 rear_motion_byte_offset;
    u32 side_times_two;
    u32 next_side;
    u32 next_rear_unit_slot;
    union {
        u32 destination_sprite_byte_offset;
        uintptr_t motion_flag_address;
    } scratch;
};

void PromoteBattleRearRow(u8 remap_turn_order) asm("func_080C577C");

void PromoteBattleRearRow(u8 remap_turn_order)
{
    volatile struct BattleRearRowPromotionFrame frame;
    register u32 side asm("sl");

    frame.remap_turn_order = remap_turn_order;
    side = 0;
    do {
        u32 unit_slot = 0;

        {
            register u32 next_side asm("r1") = side;

            next_side += 1;
            frame.next_side = next_side;
        }
        while (unit_slot <= BATTLE_ACTIVE_UNIT_COUNT / 2 - 1 && (IsBattleUnitActive(side, unit_slot) << 24) == 0) {
            register u32 next asm("r0") = unit_slot + 1;

            next <<= 24;
            unit_slot = next >> 24;
        }
        if (unit_slot == BATTLE_ACTIVE_UNIT_COUNT / 2) {
            StartBattleCameraTransition(2, side, 0, 0);
            {
                register u32 side_times_two asm("r2") = side;

                asm volatile("" : "+r"(side_times_two));
                side_times_two <<= 1;
                frame.side_times_two = side_times_two;
            }
            while ((IsBattleCameraTransitionComplete() << 24) == 0) {
                YieldTaskForUpdates(1);
            }

            unit_slot = BATTLE_ACTIVE_UNIT_COUNT / 2;
            {
                u32 value = frame.side_times_two + side;

                register u32 side_sprite_offset asm("r4") = value << 3;

                frame.side_sprite_byte_offset = side_sprite_offset;
                frame.rear_motion_byte_offset = (value << 1) - 3;
            }
promote_rear_unit:
            {
                register s32 rear_unit_active asm("r0") = IsBattleUnitActive(side, unit_slot);

                rear_unit_active <<= 24;
                {
                    register u32 next_index asm("r1") = unit_slot + 1;

                    frame.next_rear_unit_slot = next_index;
                }
                if (rear_unit_active == 0) {
                    goto next_rear_unit;
                }
                {
                    register u32 front_unit_slot asm("r9");
                    register u32 front_unit_slot_seed asm("r2");
                    register u32 player_side_check asm("r4");
                    register u32 side_unit_record_offset asm("r5");
                    register u32 rear_unit_record_offset asm("r6");
                    register u32 rear_slot_times_four asm("r4");
                    register u32 rear_sprite_byte_offset asm("r8");

                    front_unit_slot_seed = unit_slot;
                    front_unit_slot_seed -= BATTLE_ACTIVE_UNIT_COUNT / 2;
                    asm volatile("" : "+r"(front_unit_slot_seed));
                    front_unit_slot = front_unit_slot_seed;
                    player_side_check = side;
                    asm volatile("" : "+r"(player_side_check));

                    if (player_side_check == 0) {
                        u8 *base = (u8 *)(0x02034B4C + BATTLE_COMBINATION_OFFSET(current_unit_original_party_slots));
                        u8 *source_byte = base + unit_slot;
                        u8 *destination_byte = base + front_unit_slot;
                        u8 tmp = *source_byte;

                        *(u8 *)0x02033EB4 = tmp;
                        *source_byte = *destination_byte;
                        *destination_byte = *(u8 *)0x02033EB4;
                    }

                    rear_slot_times_four = unit_slot << 2;
                    rear_sprite_byte_offset = rear_slot_times_four;
                    rear_unit_record_offset = rear_slot_times_four + unit_slot;
                    rear_unit_record_offset <<= 3;
                    rear_unit_record_offset -= unit_slot;
                    rear_unit_record_offset <<= 4;
                    {
                        register u32 current_side asm("r0") = side;

                        side_unit_record_offset = current_side << 2;
                        side_unit_record_offset += side;
                        side_unit_record_offset <<= 3;
                        side_unit_record_offset -= current_side;
                        side_unit_record_offset <<= 7;
                    }
                    rear_unit_record_offset += side_unit_record_offset;
                    {
                        u8 *rear_unit_record_ptr = (u8 *)0x02034B4C + rear_unit_record_offset;
                        CopyBytes(gBattleUnitRecordSwapScratch, rear_unit_record_ptr, 156 << 2);
                        {
                            u32 front_slot_carrier = front_unit_slot;
                            u32 front_sprite_byte_offset = front_slot_carrier << 2;
                            u32 front_unit_record_offset = front_sprite_byte_offset + front_slot_carrier;
                            u8 *front_unit_record_ptr;

                            front_unit_record_offset <<= 3;
                            front_unit_record_offset -= front_slot_carrier;
                            front_unit_record_offset <<= 4;
                            front_unit_record_offset += side_unit_record_offset;
                            front_unit_record_ptr = (u8 *)0x02034B4C + front_unit_record_offset;
                            frame.scratch.destination_sprite_byte_offset = front_sprite_byte_offset;
                            CopyBytes(rear_unit_record_ptr, front_unit_record_ptr, 156 << 2);
                            CopyBytes(front_unit_record_ptr, gBattleUnitRecordSwapScratch, 156 << 2);
                        }

                        {
                            u8 *base = (u8 *)gBattleUnitSprites;
                            u32 slot_offset = frame.side_sprite_byte_offset;
                            u32 *first;
                            u32 *second;
                            u32 second_offset;

                            rear_sprite_byte_offset += slot_offset;
                            first = (u32 *)(base + rear_sprite_byte_offset);
                            gBattleUnitSpriteSwapScratch = *first;
                            second_offset = frame.scratch.destination_sprite_byte_offset + frame.side_sprite_byte_offset;
                            second = (u32 *)(base + second_offset);
                            *first = *second;
                            *second = gBattleUnitSpriteSwapScratch;

                            {
                                u8 *second_base = (u8 *)gBattleUnitGaugeSprites;
                                u32 *first_view = (u32 *)(second_base + rear_sprite_byte_offset);
                                u32 *second_view = (u32 *)(second_base + second_offset);

                                gBattleGaugeSpriteSwapScratch = *first_view;
                                *first_view = *second_view;
                                *second_view = gBattleGaugeSpriteSwapScratch;
                            }
                        }
                    }

                    if (frame.remap_turn_order != 0) {
                        u32 scan = 0;
                        u8 *first = (u8 *)(0x02034B4C + BATTLE_TURN_ORDER_OFFSET(entries[0].side));
                        u8 *second = first + 1;

                        do {
                            u32 off = scan << 1;
                            if (first[off] == side && second[off] == unit_slot) {
                                second[off] = (u8)front_unit_slot;
                            }
                            scan = (u8)(scan + 1);
                        } while (scan <= BATTLE_TURN_ORDER_ENTRY_COUNT - 1);
                    }
                    {
                        u8 *base = gBattleUnitSpriteMotionStates;
                        u32 offset = frame.rear_motion_byte_offset;
                        base[unit_slot + offset] = 1;
                    }
                }
next_rear_unit:
                {
                    register u32 saved_index asm("r4") = frame.next_rear_unit_slot;
                    register u32 normalized asm("r0") = saved_index << 24;

                    unit_slot = normalized >> 24;
                }
                if (unit_slot > BATTLE_ACTIVE_UNIT_COUNT - 1) {
                    goto wait_for_promoted_units;
                }
                goto promote_rear_unit;
            }
wait_for_promoted_units:

            {
                u8 *states = (u8 *)gBattleUnitSprites;
                u8 *flags = gBattleUnitSpriteMotionStates;
                u32 base_index = frame.side_times_two + side;
                u8 *flag = flags + (base_index << 1);
                u32 *state = (u32 *)(states + (base_index << 3));

wait_for_row_motion:
                frame.scratch.motion_flag_address = (uintptr_t)flag;
                YieldTaskForUpdates(1);
                unit_slot = 0;
                flag = (u8 *)frame.scratch.motion_flag_address;
                if (*state != 0 && *flag != 0) {
                    goto front_unit_motion_found;
                }

find_moving_front_unit:
                unit_slot = (u8)(unit_slot + 1);
                if (unit_slot > BATTLE_ACTIVE_UNIT_COUNT / 2 - 1) {
                    goto next_battle_side;
                }
                {
                    u32 current_base = frame.side_times_two + side;
                    u32 value = *(u32 *)(states + (current_base << 3) + (unit_slot << 2));
                    if (value == 0) {
                        goto find_moving_front_unit;
                    }
                    if (flags[(current_base << 1) + unit_slot] == 0) {
                        goto find_moving_front_unit;
                    }
                }

front_unit_motion_found:
                if (unit_slot <= BATTLE_ACTIVE_UNIT_COUNT / 2 - 1) {
                    goto wait_for_row_motion;
                }
            }
        }
next_battle_side:
        {
            register u32 next_side asm("r1") = frame.next_side;
            register u32 normalized asm("r0") = next_side << 24;

            side = normalized >> 24;
        }
    } while (side <= BATTLE_SIDE_COUNT - 1);
}
