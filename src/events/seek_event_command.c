#include "m2c_prelude.h"
#include "event_script.h"

extern u8 gEventCommandLengths[];
extern s32 gActiveEventScriptSlot;
extern u8 *gActiveEventScriptCursor;

void SeekEventCommand(u16 script_slot, s32 target_opcode, u8 choice_id)
{
    u32 *cursors32 = (u32 *)0x020314C4;
    u8 *cur = (u8 *)(uintptr_t)cursors32[script_slot];
    u8 *command_lengths;
    u8 nesting[4];
    u8 depth;
    u8 terminators;
    u16 selector_class;
    s32 selector_shifted;
    s32 selector_value;

    if ((s32)script_slot == gActiveEventScriptSlot && gActiveEventScriptCursor != 0) {
        cur = gActiveEventScriptCursor;
    }

    terminators = 0;
    depth = 0;
    selector_shifted = (u32)(u16)target_opcode << 16;
    selector_value = selector_shifted >> 16;
    selector_class = (u32)(selector_shifted + 0xFFF10000) >> 16;
    command_lengths = gEventCommandLengths;
    goto check_selector_class;

decrement_terminators:
    terminators--;

check_selected_opcode:
{
    s32 selected_selector;

    if (selector_value == EVENT_CHOICE_CASE && cur[0] == EVENT_CHOICE_CASE) {
        if (depth == 1) {
            if (cur[1] == choice_id)
                goto done;
        } else if (depth > 0 && --nesting[depth - 1] == 0) {
            depth--;
        }
    }

    selected_selector = selector_shifted >> 16;
    if (selected_selector == EVENT_SCAN_NEXT || cur[0] == selected_selector) {
        if ((u16)(selected_selector - EVENT_BRANCH_TRUE) <= 1)
            goto scan_terminators;
        if (selected_selector != EVENT_CHOICE_CASE)
            goto done;
    }
}

check_selector_class:
    if (selector_class > 1)
        goto check_nesting;

scan_terminators:
    if (cur[0] == EVENT_YES_NO || cur[0] == EVENT_IF_PARTY_RESTRICTION ||
        cur[0] == 0x1A || cur[0] == 0x1B ||
        cur[0] == 0x1C)
        terminators++;

check_nesting:
    if (selector_value == EVENT_CHOICE_CASE && cur[0] == EVENT_CHOICE) {
        nesting[depth] = 0;
        depth++;
    }

    switch (cur[0]) {
    case EVENT_START_SCRIPTS: {
        u32 i;
        u8 count = cur[1];

        cur += 2;
        i = 0;
        while (i < count) {
            cur += 4;
            i++;
        }
        break;
    }
    case EVENT_TEXT:
        cur += 1;
        if (cur[0] != 0) {
            do {
                if (cur[0] == 1)
                    cur += 1;
                else if (cur[0] == 2)
                    cur += 2;
                else if (cur[0] == 0xD && depth != 0)
                    nesting[depth - 1]++;
                cur += 1;
            } while (cur[0] != 0);
        }
        cur += 1;
        break;
    default:
        cur += command_lengths[cur[0]];
        break;
    }

    {
        s32 tail_selector = selector_shifted >> 16;
        if ((u32)(selector_shifted + 0xFFF10000) >> 16 > 1)
            goto check_selected_opcode;
        if (cur[0] != tail_selector)
            goto check_selected_opcode;
        if (terminators == 1)
            goto done;
    }
    goto decrement_terminators;

done:
    cursors32[script_slot] = (u32)(uintptr_t)cur;
    if ((s32)script_slot == gActiveEventScriptSlot) {
        gActiveEventScriptCursor = cur;
    }
}
