#include "player_selection.h"

extern void SetWindowTextPosition(s32, s32, s32) asm("func_080981D0");
extern void PrintWindowTextAt(const void *, s32, s32, s32, s32) asm("func_080981F0");
extern void PrintWindowText(const void *, s32, s32) asm("func_08098248");
extern void PrintWindowNumberAt(s32, s32, s32, s32, s32, s32, s32) asm("func_0809844C");
extern u8 CountEncodedTextGlyphs(const void *) asm("func_08098B58");
extern void CopyBytes(void *, const void *, s32) asm("func_080ED038");
extern void CopyString(void *, const void *) asm("func_080ED128");

extern u8 gPlayerSelectionTextBuffer[] asm("D_02030564");
extern u8 gPlayerSelectionSpaceText[] asm("D_081061C4");
extern u32 gZoidNameTable[];
extern u32 gZoidCoreNameTable[] asm("D_087EEE60");

void DrawZoidDevelopmentRequirements(struct ZoidDevelopmentRequirementView *requirements, s32 window_id) asm("func_080AC87C");

void DrawZoidDevelopmentRequirements(struct ZoidDevelopmentRequirementView *requirements, s32 window_id)
{
    struct ZoidDevelopmentRequirementView *recipe = requirements;
    register u32 saved_window_id asm("r5");
    register u32 padding_column asm("r4");
    const void *core_or_blank_text;

    window_id <<= 24;
    saved_window_id = (u32)window_id >> 24;
    SetWindowTextPosition(saved_window_id, 0, 2);

    {
        u32 base_model_or_series_id = ((const u8 *)recipe)[0];

        if (base_model_or_series_id <= ZOID_DEVELOPMENT_LAST_BASE_MODEL) {
            CopyString(gPlayerSelectionTextBuffer, (const void *)(uintptr_t)gZoidNameTable[base_model_or_series_id]);
        } else {
            switch (base_model_or_series_id) {
            case ZOID_DEVELOPMENT_LIGER_ZERO_SERIES:
                CopyBytes(gPlayerSelectionTextBuffer, (const void *)ZOID_DEVELOPMENT_LIGER_ZERO_SERIES_TEXT_ROM, 0x1B);
                break;
            case ZOID_DEVELOPMENT_FURY_SERIES:
                CopyBytes(gPlayerSelectionTextBuffer, (const void *)ZOID_DEVELOPMENT_FURY_SERIES_TEXT_ROM, 0x17);
                break;
            }
        }
    }

    {
        register u32 glyph_count asm("r0") = CountEncodedTextGlyphs(gPlayerSelectionTextBuffer);
        register u32 name_columns asm("r1");
        register u32 padding_columns asm("r0");

        glyph_count <<= 24;
        name_columns = glyph_count >> 24;
        padding_column = 0;
        padding_columns = ZOID_DEVELOPMENT_NAME_COLUMNS - name_columns;
        if (padding_column < padding_columns) {
            register u32 padding_column_count asm("r6") = padding_columns;

            do {
                PrintWindowText(gPlayerSelectionSpaceText, 0, saved_window_id);
                padding_column++;
            } while (padding_column < padding_column_count);
        }
    }
    PrintWindowText(gPlayerSelectionTextBuffer, 0, saved_window_id);
    SetWindowTextPosition(saved_window_id, 0, 6);

    if ((*(u32 *)recipe & 0xFFFF00) == 0) {
        core_or_blank_text = (const void *)ZOID_DEVELOPMENT_NO_CORE_TEXT_ROM;
        goto draw_text;
    }

    {
        u32 first_core = ((const u8 *)recipe)[1];

        if (first_core != 0) {
        {
            u32 name_columns = (u8)CountEncodedTextGlyphs((const void *)(uintptr_t)gZoidCoreNameTable[first_core]);
            u32 padding_columns = ZOID_DEVELOPMENT_NAME_COLUMNS - name_columns;
            padding_column = 0;
            if (padding_column < padding_columns) {
                do {
                    PrintWindowText(gPlayerSelectionSpaceText, 0, saved_window_id);
                    padding_column++;
                } while (padding_column < padding_columns);
            }
        }
        {
            PrintWindowText((const void *)(uintptr_t)gZoidCoreNameTable[first_core], 0, saved_window_id);
            SetWindowTextPosition(saved_window_id, 0, 8);

        {
            u32 second_core = ((const u8 *)recipe)[2];

            if (second_core != 0) {
            {
                u32 name_columns = (u8)CountEncodedTextGlyphs((const void *)(uintptr_t)gZoidCoreNameTable[second_core]);
                u32 padding_columns = ZOID_DEVELOPMENT_NAME_COLUMNS - name_columns;
                padding_column = 0;
                if (padding_column < padding_columns) {
                    do {
                        PrintWindowText(gPlayerSelectionSpaceText, 0, saved_window_id);
                        padding_column++;
                    } while (padding_column < padding_columns);
                }
            }
                {
                    core_or_blank_text = (const void *)(uintptr_t)gZoidCoreNameTable[second_core];
                }
            } else {
                core_or_blank_text = (const void *)ZOID_DEVELOPMENT_BLANK_LINE_TEXT_ROM;
            }
        }
        }

draw_text:
        PrintWindowText(core_or_blank_text, 0, saved_window_id);
    } else {
        {
            u32 second_core = ((const u8 *)recipe)[2];
            u32 name_columns = (u8)CountEncodedTextGlyphs((const void *)(uintptr_t)gZoidCoreNameTable[second_core]);
            u32 padding_columns = ZOID_DEVELOPMENT_NAME_COLUMNS - name_columns;
            padding_column = 0;
            if (padding_column < padding_columns) {
                do {
                    PrintWindowText(gPlayerSelectionSpaceText, 0, saved_window_id);
                    padding_column++;
                } while (padding_column < padding_columns);
            }
        }
        {
            u32 second_core = ((const u8 *)recipe)[2];
            PrintWindowText((const void *)(uintptr_t)gZoidCoreNameTable[second_core], 0, saved_window_id);
        }
        PrintWindowTextAt((const void *)ZOID_DEVELOPMENT_BLANK_LINE_TEXT_ROM, 0, saved_window_id, 0, 8);
    }
    }

    PrintWindowNumberAt(recipe->development_price, 7, 0, 2, saved_window_id, 5, 0xA);
    {
        u32 base_model_or_series_id = ((const u8 *)recipe)[0];

        if ((u8)(base_model_or_series_id + 0x38) <= 1) {
        PrintWindowTextAt((const void *)ZOID_DEVELOPMENT_CAU_ONLY_TEXT_ROM, 1, saved_window_id, 0, 0xC);
        } else {
        PrintWindowTextAt((const void *)ZOID_DEVELOPMENT_BLANK_LINE_TEXT_ROM, 1, saved_window_id, 0, 0xC);
        }
    }
}
