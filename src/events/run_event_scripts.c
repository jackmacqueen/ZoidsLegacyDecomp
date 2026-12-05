#include "m2c_prelude.h"
#include "../game/game_state.h"
#include "event_script.h"

extern u32 gEventCommandHandlers[];

extern void DestroySprite(void *) asm("func_08094554");
extern void RunMenuScript(s32) asm("func_08098BB4");
extern void YieldTaskForUpdates(s32) asm("func_080ED17C");
extern s32 CallFunctionR2(s32, void *, void *) asm("func_080ECD64");

s32 gActiveEventScriptSlot = -1;
u8 *gActiveEventScriptCursor = 0;

void RunEventScripts(void)
{
    *(u8 *)0x020316F7 = 0;

    {
        u32 script_slot;

again:
        script_slot = 0;
loop:
        {
            u32 *script_cursors = (u32 *)0x020314C4;
            u32 *command_handlers = gEventCommandHandlers;
            u32 handler_addr;
            u8 handler_result;
            u8 opcode;

            if (script_cursors[script_slot] != 0) {
retry:
                gActiveEventScriptSlot = (s32)script_slot;
                gActiveEventScriptCursor = (u8 *)(uintptr_t)script_cursors[script_slot];
                opcode = *gActiveEventScriptCursor;
                handler_addr = command_handlers[opcode];
                if (opcode == EVENT_CHANGE_MAP) {
                    CallFunctionR2((s32)script_slot, &gActiveEventScriptCursor, (void *)(uintptr_t)handler_addr);
                    script_cursors[script_slot] = (u32)(uintptr_t)gActiveEventScriptCursor;
                    gActiveEventScriptSlot = -1;
                    gActiveEventScriptCursor = 0;
                    return;
                }
                handler_result = (u8)CallFunctionR2((s32)script_slot, &gActiveEventScriptCursor, (void *)(uintptr_t)handler_addr);
                script_cursors[script_slot] = (u32)(uintptr_t)gActiveEventScriptCursor;
                gActiveEventScriptSlot = -1;
                gActiveEventScriptCursor = 0;
                opcode = (script_cursors[script_slot] != 0) ? *(u8 *)(uintptr_t)script_cursors[script_slot] : 0;
                if (opcode == EVENT_END || opcode == EVENT_RESTART ||
                    (opcode == 0xC && *(u8 *)0x020316F6 != 0) ||
                    opcode == EVENT_WAIT_FRAMES || opcode == 0x35 || opcode == EVENT_ITEM_SHOP ||
                    opcode == EVENT_WEAPON_SHOP || opcode == EVENT_ARMOR_SHOP || opcode == 0x49 ||
                    opcode == 0x85 || opcode == 0x8E || opcode == 0x90 ||
                    opcode == 0x84) {
                    if (*(s32 *)0x02021690 != GAME_MODE_BATTLE_SCENE) {
                        u32 *object = (u32 *)0x02031744;
                        if (*object != 0) {
                            DestroySprite((void *)(uintptr_t)*object);
                            *object = 0;
                        }
                        {
                            u8 *state = (u8 *)0x02030666;
                            if (*state == 0) {
                                goto skip_message;
                            }
                            if (*state == 1) {
                                RunMenuScript(0x080177F5);
                            } else {
                                RunMenuScript(0x080177FA);
                            }
                            RunMenuScript(0x080177FD);
                            *(u8 *)0x02030666 = 0;
skip_message:
                            ;
                        }
                    }
                }
                if (handler_result == EVENT_CONTINUE) {
                    goto retry;
                }
            }
        }
        script_slot++;
        if (script_slot < EVENT_SCRIPT_SLOT_COUNT) {
            goto loop;
        }
    }
    YieldTaskForUpdates(1);
    goto again;
}
