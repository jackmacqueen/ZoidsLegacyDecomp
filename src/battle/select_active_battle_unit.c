#include "m2c_prelude.h"
#include "battle_display.h"

M2C_UNK PlaySong(s32) asm("func_08092E84");                         /* extern */
void *CreateSpriteFromTable(M2C_UNK, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_08094374"); /* extern */
M2C_UNK DestroySprite(void *) asm("func_08094554");                      /* extern */
M2C_UNK ResetMenuKeyRepeat() asm("func_08096F3C");                            /* extern */
M2C_UNK LoadSpriteGraphicsFromTable(M2C_UNK, s32, s32, s32) asm("func_0809AA64");      /* extern */
M2C_UNK StartBattleCameraTransition(s32, u8, s32, s32) asm("func_080BB224");           /* extern */
s32 IsBattleUnitActive(u8, u8) asm("func_080E9D88");                          /* extern */
s32 ModuloSigned32(s32, s32) asm("func_080ECE30");                        /* extern */
s32 DivideUnsigned32(u8, s32) asm("func_080ECF00");                         /* extern */
u8 ModuloUnsigned32(u32, s32) asm("func_080ECF78");                         /* extern */
M2C_UNK YieldTaskForUpdates(s32) asm("func_080ED17C");                         /* extern */

#define CARRY_R0(value) ({ register s32 v asm("r0") = (value); asm volatile("" : "+r"(v)); v; })
#define CARRY_R1(value) ({ register s32 v asm("r1") = (value); asm volatile("" : "+r"(v)); v; })
#define CARRY_R2(value) ({ register s32 v asm("r2") = (value); asm volatile("" : "+r"(v)); v; })
#define CARRY_R3(value) ({ register s32 v asm("r3") = (value); asm volatile("" : "+r"(v)); v; })

enum BattleUnitSelectionResources {
    BATTLE_UNIT_SELECTION_GRAPHICS = 0x087AC9D8,
    BATTLE_UNIT_SELECTION_SPRITES = 0x087AC9E0,
    BATTLE_UNIT_SELECTION_TILE_BASE = 0x360,
    BATTLE_UNIT_SELECTION_PALETTE_BANK = 0xD,
    BATTLE_UNIT_SELECTION_CURSOR_FLAGS = 0x60
};

enum BattleUnitSelectionInput {
    BATTLE_UNIT_SELECTION_KEY_CONFIRM = 0x01,
    BATTLE_UNIT_SELECTION_KEY_CANCEL = 0x02,
    BATTLE_UNIT_SELECTION_KEY_RIGHT = 0x10,
    BATTLE_UNIT_SELECTION_KEY_LEFT = 0x20,
    BATTLE_UNIT_SELECTION_KEY_UP = 0x40,
    BATTLE_UNIT_SELECTION_KEY_DOWN = 0x80,
    BATTLE_UNIT_SELECTION_CONFIRM_SOUND = 0x3E,
    BATTLE_UNIT_SELECTION_CANCEL_SOUND = 0x3F,
    BATTLE_UNIT_SELECTION_MOVE_SOUND = 0x40
};

u8 SelectActiveBattleUnit(s32 side, s32 preferred_unit_slot) asm("func_080C05A8");

u8 SelectActiveBattleUnit(s32 side, s32 preferred_unit_slot) {
    volatile s32 saved_group_boundary;
    s16 next_candidate_signed;
    s32 sprite_scale;
    s16 next_candidate;
    s32 next_group_probe;
    s32 previous_other_group_start;
    s32 next_other_group_start;
    u16 unused_initial_keys;
    u16 unused_next_keys;
    u16 unused_first_group_keys;
    u16 unused_second_group_keys;
    u16 unused_confirmation_keys;
    u8 side_byte;
    u8 slot_within_group;
    u8 initial_active_slot;
    u8 second_group_candidate_byte;
    u8 previous_candidate_byte;
    u8 previous_other_candidate_byte;
    u8 next_other_candidate_byte;
    u8 first_group_paired_slot;
    u8 first_group_candidate_byte;
    u8 second_group_paired_slot;
    u8 next_candidate_byte;
    u8 preferred_unit_slot_byte;
    u8 previous_selected_slot;
    u16 initial_candidate;
    u8 selected_unit_slot;
    void *selected_unit_sprite;
    void *selection_cursor;

    side_byte = side;
    preferred_unit_slot_byte = preferred_unit_slot;
    LoadSpriteGraphicsFromTable(BATTLE_UNIT_SELECTION_GRAPHICS, 0, BATTLE_UNIT_SELECTION_TILE_BASE, BATTLE_UNIT_SELECTION_PALETTE_BANK);
    selection_cursor = CreateSpriteFromTable(BATTLE_UNIT_SELECTION_SPRITES, 0, 0, 0, 0, BATTLE_UNIT_SELECTION_TILE_BASE, BATTLE_UNIT_SELECTION_PALETTE_BANK, BATTLE_UNIT_SELECTION_CURSOR_FLAGS, 0);
    initial_candidate = preferred_unit_slot_byte;
    while ((IsBattleUnitActive(side_byte, initial_active_slot = initial_candidate) << 0x18) == 0) {
        initial_candidate = ModuloSigned32((s16) initial_candidate + 1, 6);
        if ((s16) initial_candidate == preferred_unit_slot_byte) {
            DestroySprite(selection_cursor);
            return BATTLE_UNIT_NOT_SELECTED;
        }
    }
    selected_unit_slot = initial_active_slot;
    StartBattleCameraTransition(2, side_byte, 0, 0);
    ResetMenuKeyRepeat();
selection_input_loop:
        previous_selected_slot = selected_unit_slot;
        {
        u16 keys = *(u16 *)0x03006034;
        if (((BATTLE_UNIT_SELECTION_KEY_UP & keys) && (side_byte == 0)) || ((BATTLE_UNIT_SELECTION_KEY_DOWN & keys) && (side_byte != 0))) {
            slot_within_group = ModuloUnsigned32((u32) selected_unit_slot, 3);
            if (slot_within_group != 0) {
                s16 previous_candidate = (s16)(selected_unit_slot - 1);
                s32 current_group_start = selected_unit_slot - slot_within_group;
                while (previous_candidate >= current_group_start) {
                    previous_candidate_byte = (u8) previous_candidate;
                    if ((IsBattleUnitActive(side_byte, previous_candidate_byte) << 0x18) != 0) {
                        selected_unit_slot = previous_candidate_byte;
                        PlaySong(BATTLE_UNIT_SELECTION_MOVE_SOUND);
                        break;
                    }
                    previous_candidate--;
                }
                if (selected_unit_slot == previous_selected_slot) {
                    s32 count;
                    s16 previous_other_candidate;
                    s32 previous_other_group_boundary;
                    previous_other_group_start = ((u32)selected_unit_slot <= 2U) ? 3 : 0;
                    count = ModuloUnsigned32((u32) selected_unit_slot, 3);
                    previous_other_candidate = (s16)(previous_other_group_start + count - 1);
                    previous_other_group_boundary = previous_other_group_start;
                    while (previous_other_candidate >= previous_other_group_boundary) {
                        previous_other_candidate_byte = (u8) previous_other_candidate;
                        if ((IsBattleUnitActive(side_byte, previous_other_candidate_byte) << 0x18) != 0) {
                            selected_unit_slot = previous_other_candidate_byte;
                            PlaySong(BATTLE_UNIT_SELECTION_MOVE_SOUND);
                            break;
                        }
                        previous_other_candidate--;
                    }
                }
            }
        }
        }
        {
        u16 keys = *(u16 *)0x03006034;
        if ((((BATTLE_UNIT_SELECTION_KEY_UP & keys) && (side_byte != 0)) || ((BATTLE_UNIT_SELECTION_KEY_DOWN & keys) && (side_byte == 0))) && ((u32) ModuloUnsigned32((u32) selected_unit_slot, 3) <= 1U)) {
            s16 current_group_limit;
            next_candidate = selected_unit_slot + 1;
            next_group_probe = selected_unit_slot + 3;
            current_group_limit = (s16)(next_group_probe - ModuloSigned32(next_group_probe, 3));
            while ((s32) (next_candidate_signed = next_candidate) < (s32) current_group_limit) {
                next_candidate_byte = (u8) next_candidate;
                if ((IsBattleUnitActive(side_byte, next_candidate_byte) << 0x18) != 0) {
                    selected_unit_slot = next_candidate_byte;
                    PlaySong(BATTLE_UNIT_SELECTION_MOVE_SOUND);
                    break;
                }
                next_candidate = (s16) (u16) (next_candidate_signed + 1);
            }
            if (selected_unit_slot == previous_selected_slot) {
                s32 count;
                s16 next_other_candidate;
                s32 next_other_group_limit;
                next_other_group_start = ((u32)selected_unit_slot <= 2U) ? 3 : 0;
                count = ModuloUnsigned32((u32) selected_unit_slot, 3);
                next_other_candidate = (s16)(next_other_group_start + count + 1);
                next_other_group_limit = next_other_group_start + 3;
                while (next_other_candidate < next_other_group_limit) {
                    next_other_candidate_byte = (u8) next_other_candidate;
                    if ((IsBattleUnitActive(side_byte, next_other_candidate_byte) << 0x18) != 0) {
                        selected_unit_slot = next_other_candidate_byte;
                        PlaySong(BATTLE_UNIT_SELECTION_MOVE_SOUND);
                        break;
                    }
                    next_other_candidate++;
                }
            }
        }
        }
        {
        u16 keys = *(u16 *)0x03006034;
        if ((((BATTLE_UNIT_SELECTION_KEY_LEFT & keys) && (side_byte == 0)) || ((BATTLE_UNIT_SELECTION_KEY_RIGHT & keys) && (side_byte != 0))) && ((DivideUnsigned32(selected_unit_slot, 3) << 0x18) != 0)) {
            first_group_paired_slot = selected_unit_slot - 3;
            if ((IsBattleUnitActive(side_byte, first_group_paired_slot) << 0x18) != 0) {
                selected_unit_slot = first_group_paired_slot;
                PlaySong(BATTLE_UNIT_SELECTION_MOVE_SOUND);
            } else {
                s16 first_group_candidate = 0;
                while (first_group_candidate <= 2) {
                    first_group_candidate_byte = (u8) first_group_candidate;
                    if ((IsBattleUnitActive(side_byte, first_group_candidate_byte) << 0x18) != 0) {
                        selected_unit_slot = first_group_candidate_byte;
                        PlaySong(BATTLE_UNIT_SELECTION_MOVE_SOUND);
                        break;
                    }
                    first_group_candidate++;
                }
            }
        }
        }
        {
        u16 keys = *(u16 *)0x03006034;
        if ((((BATTLE_UNIT_SELECTION_KEY_LEFT & keys) && (side_byte != 0)) || ((BATTLE_UNIT_SELECTION_KEY_RIGHT & keys) && (side_byte == 0))) && ((DivideUnsigned32(selected_unit_slot, 3) << 0x18) == 0)) {
            second_group_paired_slot = selected_unit_slot + 3;
            if ((IsBattleUnitActive(side_byte, second_group_paired_slot) << 0x18) != 0) {
                selected_unit_slot = second_group_paired_slot;
                PlaySong(BATTLE_UNIT_SELECTION_MOVE_SOUND);
            } else {
                s16 second_group_candidate = 3;
                while (second_group_candidate <= 5) {
                    second_group_candidate_byte = (u8) second_group_candidate;
                    if ((IsBattleUnitActive(side_byte, second_group_candidate_byte) << 0x18) != 0) {
                        selected_unit_slot = second_group_candidate_byte;
                        PlaySong(BATTLE_UNIT_SELECTION_MOVE_SOUND);
                        break;
                    }
                    second_group_candidate++;
                }
            }
        }
        }
        {
        u16 keys = *(u16 *)0x0300000E;
        if (BATTLE_UNIT_SELECTION_KEY_CONFIRM & keys) {
            PlaySong(BATTLE_UNIT_SELECTION_CONFIRM_SOUND);
        } else if (BATTLE_UNIT_SELECTION_KEY_CANCEL & keys) {
            selected_unit_slot = BATTLE_UNIT_NOT_SELECTED;
            PlaySong(BATTLE_UNIT_SELECTION_CANCEL_SOUND);
        } else {
            u32 *battle_unit_sprites = (u32 *)0x02032E8C;
            selected_unit_sprite = (void *)(uintptr_t)battle_unit_sprites[side_byte * 6 + selected_unit_slot];
            BATTLE_SPRITE_FIELD(selection_cursor, u16, x) = (u16) BATTLE_SPRITE_FIELD(selected_unit_sprite, u16, x);
            sprite_scale = *(s16 *)((u8 *)selected_unit_sprite + 12);
            if ((s32) sprite_scale < 0) {
                sprite_scale += 7;
            }
            BATTLE_SPRITE_FIELD(selection_cursor, s16, y) = (s16) (BATTLE_SPRITE_FIELD(selected_unit_sprite, u16, y) - (sprite_scale >> 3));
            YieldTaskForUpdates(1);
            goto selection_input_loop;
        }
        }
    DestroySprite(selection_cursor);
    return selected_unit_slot;
}
