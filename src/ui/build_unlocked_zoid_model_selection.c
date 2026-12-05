#include "player_selection.h"

extern u8 gZoidModelSelectionIds[] asm("D_0203237A");

void BuildUnlockedZoidModelSelection(u8 recipe_filter_mode) asm("func_080B65E4");

void BuildUnlockedZoidModelSelection(u8 recipe_filter_mode) {
    struct ZoidBaseRecordView *const sort_records = (struct ZoidBaseRecordView *)0x087AFCC4;
    u8 *const count = (u8 *)0x02032411;
    const u32 *unlocked_model_flags = (const u32 *)0x02021858;
    s16 index;

    *count = 0;
    for (index = 1; index <= 151; index++) {
        if ((unlocked_model_flags[index / 32] & (1u << (index % 32))) != 0) {
            struct ZoidShopRecordView *record = &((struct ZoidShopRecordView *)0x087B1E04)[index];

            if (recipe_filter_mode == UNLOCKED_ZOID_RECIPES_ALL ||
                (recipe_filter_mode == UNLOCKED_ZOID_RECIPES_SINGLE_MODEL && record->base_model_or_series_id != 200 &&
                 record->base_model_or_series_id != 201) ||
                (recipe_filter_mode == UNLOCKED_ZOID_RECIPES_SERIES && (u8)(record->base_model_or_series_id + 56) <= 1)) {
                gZoidModelSelectionIds[*count] = (u8)index;
                (*count)++;
            }
        }
    }

    for (index = 0; index < *count; index++) {
        u8 current = gZoidModelSelectionIds[index];
        struct ZoidBaseRecordView *current_record = &sort_records[current];
        s16 previous = (s16)(index - 1);

        while (previous >= 0) {
            u8 earlier = gZoidModelSelectionIds[previous];
            struct ZoidBaseRecordView *earlier_record = &sort_records[earlier];
            u32 current_key = current_record->movement_flags & 63u;
            u32 earlier_key = earlier_record->movement_flags & 63u;

            if (current_key < earlier_key ||
                (current_key == earlier_key && current_record->data01 < earlier_record->data01)) {
                gZoidModelSelectionIds[previous + 1] = earlier;
                previous--;
            } else {
                break;
            }
        }
        gZoidModelSelectionIds[previous + 1] = current;
    }
}
