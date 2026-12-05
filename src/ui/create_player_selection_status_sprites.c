#include "player_selection.h"

void *CreateSprite(s32, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_08094484");

extern u32 gPlayerSelectionTeamMarkerSprites[] asm("D_02032A88");
extern u32 gPlayerSelectionNewMarkerSprites[] asm("D_02032AA8");

void CreatePlayerSelectionStatusSprites(s32 visible_rows, s32 marker_column, s32 first_row) asm("func_080ACA8C");

void CreatePlayerSelectionStatusSprites(s32 visible_rows, s32 marker_column, s32 first_row)
{
    u32 visible_row_count;
    u32 visible_row;
    register s32 palette_bank asm("r9");
    register s32 zero asm("r8");
    register s32 team_marker_x_shifted16 asm("sl");
    volatile s32 reserve0;
    volatile s32 reserve1;
    volatile s32 reserve2;
    volatile s32 reserve3;
    volatile s32 reserve4;
    volatile s32 first_row_unsigned;
    volatile s32 new_marker_x_shifted16;

    asm volatile("" : "=m"(reserve0), "=m"(reserve1), "=m"(reserve2),
                       "=m"(reserve3), "=m"(reserve4));

    visible_rows <<= 24;
    visible_row_count = (u32)visible_rows >> 24;
    marker_column <<= 16;
    marker_column = (u32)marker_column >> 16;
    first_row <<= 16;
    first_row_unsigned = (u32)first_row >> 16;
    visible_row = 0;

    if (visible_row < visible_row_count) {
        {
            register s32 signed_marker_column asm("r1") = marker_column;

            signed_marker_column <<= 16;
            signed_marker_column >>= 16;
            marker_column = signed_marker_column;
        }
        palette_bank = PLAYER_SELECTION_MARKER_PALETTE;
        zero = visible_row;
        new_marker_x_shifted16 = (marker_column - 1) << 19;
        team_marker_x_shifted16 = marker_column << 19;
        do {
            s32 marker_y_pixels;
            s32 team_marker_x = team_marker_x_shifted16 >> 16;
            s32 new_marker_x = new_marker_x_shifted16 >> 16;

            marker_y_pixels = (s16)(((s32)(first_row_unsigned << 16) >> 13) + (visible_row << 4));
            gPlayerSelectionTeamMarkerSprites[visible_row] = (u32)(uintptr_t)CreateSprite(
                PLAYER_SELECTION_TEAM_MARKER_FRAMES_ROM,
                PLAYER_SELECTION_TEAM_MARKER_ANIMATIONS_ROM,
                0,
                team_marker_x,
                marker_y_pixels,
                PLAYER_SELECTION_TEAM_MARKER_TILE_OFFSET,
                palette_bank,
                PLAYER_SELECTION_TEAM_MARKER_FLAGS,
                zero);
            gPlayerSelectionNewMarkerSprites[visible_row] = (u32)(uintptr_t)CreateSprite(
                PLAYER_SELECTION_NEW_MARKER_FRAMES_ROM,
                PLAYER_SELECTION_NEW_MARKER_ANIMATIONS_ROM,
                0,
                new_marker_x,
                marker_y_pixels,
                PLAYER_SELECTION_NEW_MARKER_TILE_OFFSET,
                palette_bank,
                PLAYER_SELECTION_NEW_MARKER_FLAGS,
                zero);
            visible_row = (u8)(visible_row + 1);
        } while (visible_row < visible_row_count);
    }
}
