#include "m2c_prelude.h"
#include "../event_script.h"
#include "../../game/player_state.h"
#include "../../battle/battle_display.h"

u8 DivideUnsigned32(u8, s32) asm("func_080ECF00");
s32 ModuloUnsigned32(u8, s32) asm("func_080ECF78");
void LoadZoidIconGraphics(u8, u8, s32, u8) asm("func_0809A4CC");
struct EventBattleIconPositionView *CreateSprite(s32, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_08094484");
void SeekEventCommand(s32, s32, s32) asm("func_080A016C");

s32 EventCreateBattleUnitSpriteAtPosition(s32 script_slot, struct EventBattleUnitSpritePositionCommand **script_cursor) asm("func_080A26A4");

s32 EventCreateBattleUnitSpriteAtPosition(s32 script_slot, struct EventBattleUnitSpritePositionCommand **script_cursor) {
    struct EventBattleUnitSpritePositionCommand *command = *script_cursor;
    u32 sprite_index = command->sprite_index;
    u32 side = DivideUnsigned32(sprite_index, 6);
    u32 unit_slot = ModuloUnsigned32(sprite_index, 6);
    struct EventBattleIconPositionView *unit_sprite;
    u8 size_class;
    s32 flags;
    s32 callback;

    LoadZoidIconGraphics(command->model_id, command->palette_variant, sprite_index << 6, sprite_index);

    size_class = *((const u8 *)(uintptr_t)EVENT_ZOID_BASE_RECORDS_ROM + command->model_id * 56 + 2);
    flags = (3 - ModuloUnsigned32(unit_slot, 3)) << 6;
    if (size_class == ZOID_SIZE_CLASS_DOUBLE_ICON) {
        flags |= 0x00080308;
        callback = 0x080BAE19;
    } else {
        flags |= 0x00000308;
        callback = 0x080BADD5;
    }
    if (command->flip_x != 0) {
        flags |= BATTLE_SPRITE_FLIP_X;
    }

    unit_sprite = CreateSprite(
        0x0821024C,
        0x08210258,
        0,
        0,
        0,
        (s32)(sprite_index << 6),
        (s32)sprite_index,
        flags,
        callback);

    ((u32 *)(uintptr_t)EVENT_BATTLE_UNIT_SPRITES_RAM)[side * 6 + unit_slot] = (u32)(uintptr_t)unit_sprite;

    if (unit_sprite != 0) {
        s32 coord_x = ((s32)command->world_x_high << 8) + command->world_x_low;
        s32 coord_z = ((s32)command->world_z_high << 8) + command->world_z_low;

        if (command->world_x_high & 0x80) {
            coord_x -= 0x10000;
        }
        if (command->world_z_high & 0x80) {
            coord_z -= 0x10000;
        }
        unit_sprite->world_x_fixed8 = coord_x << 8;
        unit_sprite->world_y_fixed8 = 0;
        unit_sprite->world_z_fixed8 = coord_z << 8;
    }

    ((u8 *)(uintptr_t)EVENT_BATTLE_SPRITE_MOTION_RAM)[side * 6 + unit_slot] = 0;

    {
        u8 *unit_rec = (u8 *)0x02034B4C + side * 0x1380 + unit_slot * 0x270;
        unit_rec[0] = command->model_id;
        unit_rec[1] = command->palette_variant;
        *(u16 *)(unit_rec + 4) = 0;
    }

    SeekEventCommand((u8)script_slot, -1, 0);
    return 0;
}
