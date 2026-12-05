#include "m2c_prelude.h"
#include "field_display.h"

extern u16 gFieldMapDimensions[] asm("D_020324A4");
u16 GetFieldBackgroundTile(u8 layer, s32 tile_x, s32 tile_y) asm("func_0809D5F4");

static inline int is_valid_ewram_or_rom(u32 addr) {
    return (addr >= 0x02000000u && addr < 0x02040000u) ||
           (addr >= 0x08000000u && addr < 0x08800000u);
}

u16 GetFieldBackgroundTile(u8 layer, s32 tile_x, s32 tile_y) {
    s16 sx = (s16)(tile_x & 0x1FF);
    s16 sy = (s16)(tile_y & 0x1FF);

    if (*(u16 *)FIELD_CURRENT_MAP_STATE_RAM == 0) {
        if (layer == 1) {
            u32 overlay_x = (u32)(s32)(sx - 0x16C);
            if (overlay_x < 80u && sy > 0x103 && sy <= 0x153) {
                s32 overlay_tile_x = (s32)overlay_x;
                s32 overlay_tile_y = (s32)sy - 0x104;
                u32 *background_metatile_maps = (u32 *)FIELD_METATILE_MAPS_RAM;
                u32 map_addr = background_metatile_maps[1];
                if (!is_valid_ewram_or_rom(map_addr)) {
                    return 0;
                }
                s32 metatile_x = overlay_tile_x >> 1;
                s32 metatile_y = overlay_tile_y >> 1;
                u16 metatile_id = *(u16 *)(uintptr_t)(map_addr + (u32)(metatile_y * 80 + metatile_x * 2));
                s32 cell_offset = ((overlay_tile_x & 1) + ((overlay_tile_y & 1) * 2)) * 2;
                return *(u16 *)(uintptr_t)(FIELD_METATILE_TILES_BUFFER_RAM + (u32)metatile_id * 8u + (u32)cell_offset);
            }
            return 0;
        }
    } else {
        u16 *dimensions = gFieldMapDimensions;
        if (sx < 0 || sy < 0 || (u16)sx >= dimensions[0] || (u16)sy >= dimensions[1]) {
            return 0;
        }
    }

    u32 *layer_metatile_map = (u32 *)((u32)FIELD_METATILE_MAPS_RAM + ((u32)layer << 2));
    u32 map_addr = *layer_metatile_map;
    u32 metatile_tiles_base = *(u32 *)FIELD_METATILE_TILES_RAM;
    if (!is_valid_ewram_or_rom(map_addr) || !is_valid_ewram_or_rom(metatile_tiles_base)) {
        return 0;
    }

    s32 metatile_x = (s32)sx >> 1;
    s32 metatile_y = (s32)sy >> 1;
    u32 stride = (u32)(gFieldMapDimensions[0] >> 1) * 2u;
    u16 metatile_id = *(u16 *)(uintptr_t)(map_addr + (u32)metatile_y * stride + (u32)metatile_x * 2u);
    s32 cell_offset = (((s32)sy & 1) * 2 + ((s32)sx & 1)) * 2;
    return *(u16 *)(uintptr_t)(metatile_tiles_base + (u32)metatile_id * 8u + (u32)cell_offset);
}
