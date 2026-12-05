#include "m2c_prelude.h"
#include "../event_script.h"
#include "../../game/player_state.h"
#include "../../game/game_state.h"

extern s32 WriteIndefiniteArticleForItemName(uintptr_t dst, uintptr_t name) asm("func_0809F770");
extern s32 AddOrReactivatePlayerPilot(u8 pilot_id) asm("func_080E6C78");
extern s32 AddPlayerZoid(u8 model_id, u8 pal_var) asm("func_080E5A18");
extern u8 AddTemporaryPlayerZoidWithPilot(u8 model_id, u8 pal_var, u8 pilot_id) asm("func_080E6EEC");
extern s32 AssignZoidToPlayerTeam(s32 team_slot, s32 zoid_slot) asm("func_080E5FA8");
extern void InitializePlayerAuxiliaryPilot(s32 aux_slot, uintptr_t pilot_ptr) asm("func_080E6E04");
extern void RemovePlayerPilot(u8 pilot_slot) asm("func_080E6E98");
extern void RemovePlayerPilotAndTemporaryZoid(u8 pilot_slot) asm("func_080E6F6C");
extern s32 AddPlayerZoidWithPilot(u8 model_id, u8 pal_var, u8 pilot_id) asm("func_080E5C8C");
extern s32 AddEquipmentToInventory(u16 eq_id, s32 qty) asm("func_080E5CE4");
extern s32 AddRecoveryItemsToInventory(u8 item_id, u8 qty) asm("func_080E5D6C");
extern s32 UnlockZoidData(s32 model_id) asm("func_080E5DC4");
extern s32 AddZoidCoresToInventory(u8 core_id, u8 qty) asm("func_080E5E0C");
extern s32 AddPlayerMoney(s32 amount) asm("func_080E5E64");
extern s32 UnlockDeckCommand(u8 cmd_id) asm("func_080E5EBC");
extern void CopyBytes(void *dst, const void *src, s32 len) asm("func_080ED038");
extern void CopyString(uintptr_t dst, uintptr_t src) asm("func_080ED128");
extern u8 CountEncodedTextGlyphs(uintptr_t text) asm("func_08098B58");
extern void FormatNumberText(s32 val, s32 width, s32 flags, uintptr_t dst) asm("func_08098284");
extern void PlayOrContinueSong(s32 song_id) asm("func_08092E74");
extern void PlaySong(s32 song_id) asm("func_08092E84");
extern void StopSong(s32 song_id) asm("func_08092EA0");
extern void DestroySprite(uintptr_t sprite) asm("func_08094554");
extern void RunMenuScript(uintptr_t script_addr) asm("func_08098BB4");
extern void SeekEventCommand(u16 script_slot, s32 target_opcode, u8 choice_id) asm("func_080A016C");

static void show_asset_article_message(const u8 *prefix_rom, u32 prefix_bytes, uintptr_t item_name,
                                       const u8 *suffix_rom, u32 suffix_bytes) {
    u16 *msg = (u16 *)0x02031756u;
    u32 base_len = prefix_bytes / 2u;
    u8 art_len;
    u32 pos;
    u8 name_len;

    CopyBytes(msg, prefix_rom, (s32)prefix_bytes);
    art_len = (u8)WriteIndefiniteArticleForItemName((uintptr_t)(msg + base_len), item_name);
    CopyBytes(msg + base_len + art_len, (const void *)0x08103B0Cu, 3);
    pos = base_len + art_len + 1u;
    msg[pos++] = 0x0201u;
    CopyString((uintptr_t)(msg + pos), item_name);
    name_len = CountEncodedTextGlyphs(item_name);
    pos += name_len;
    msg[pos++] = 1u;
    CopyBytes(msg + pos, suffix_rom, (s32)suffix_bytes);
    *(volatile u32 *)0x0200A888u = 0x02031756u;
    RunMenuScript(0x080177D5u);
}

static void show_asset_named_message(const u8 *prefix_rom, u32 prefix_bytes, u32 prefix_u16s,
                                     uintptr_t item_name, const u8 *suffix_rom, u32 suffix_bytes) {
    u16 *msg = (u16 *)0x02031756u;
    u32 pos = prefix_u16s;
    u8 name_len;

    CopyBytes(msg, prefix_rom, (s32)prefix_bytes);
    msg[pos++] = 0x0201u;
    CopyString((uintptr_t)(msg + pos), item_name);
    name_len = CountEncodedTextGlyphs(item_name);
    pos += name_len;
    msg[pos++] = 1u;
    CopyBytes(msg + pos, suffix_rom, (s32)suffix_bytes);
    *(volatile u32 *)0x0200A888u = 0x02031756u;
    RunMenuScript(0x080177D5u);
}

u32 EventUpdatePlayerAssetsAndRoster(u8 script_slot, u8 **cursor) asm("func_080A3A40");

u32 EventUpdatePlayerAssetsAndRoster(u8 script_slot, u8 **cursor) {
    const u8 *cmd = *cursor;
    u8 op = cmd[0];
    u8 bgm = *(volatile u8 *)0x02030667u;
    u32 *portrait = (u32 *)0x02031744u;

    StopSong(bgm);
    PlaySong(EVENT_PLAYER_ASSET_SOUND);
    *(volatile u8 *)FIELD_EVENT_ACTIVE_RAM = 1u;

    if (*portrait != 0u) {
        DestroySprite(*portrait);
        *portrait = 0u;
    }
    if (*(volatile u32 *)0x02021690u != GAME_MODE_BATTLE_SCENE || *(volatile u8 *)0x02031748u != 0u) {
        if (*(volatile u8 *)0x02030666u != 0u) {
            if (*(volatile u8 *)0x02030666u == 1u) {
                RunMenuScript(0x080177F5u);
            }
        }
        RunMenuScript(0x080177EDu);
        *(volatile u8 *)0x02030666u = 2u;
    }

    switch (op) {
    case 0x66:
    case 0x67: {
        u8 z_slot = (u8)AddPlayerZoid(cmd[1], cmd[2]);
        uintptr_t name;
        if (op == 0x67 && z_slot != 0u) {
            u16 *flags = (u16 *)(0x020218E8u + (u32)z_slot * 0x70u + 4u);
            *flags |= 0x20u;
        }
        name = *(const u32 *)(0x087EDD54u + (u32)cmd[1] * 4u);
        show_asset_article_message((const u8 *)0x08103AF4u, 23, name,
                                   (const u8 *)0x08103B10u, 12);
        break;
    }
    case 0x68:
    case 0x69: {
        uintptr_t zname;
        if (op == 0x68) {
            AddPlayerZoidWithPilot(cmd[1], cmd[2], cmd[3]);
        } else {
            u8 z_slot = (u8)AddPlayerZoid(cmd[1], cmd[2]);
            u8 p_slot = (u8)AddOrReactivatePlayerPilot(cmd[3]);
            if (z_slot != 0u && p_slot != 0u) {
                u8 *zoid = (u8 *)(0x020218E8u + (u32)z_slot * 0x70u);
                u8 *pilot = (u8 *)(0x020218E4u + 0x5A90u + ((u32)p_slot << 6));
                zoid[2] = p_slot;
                *(u16 *)(zoid + 4) |= 0x20u;
                pilot[1] = z_slot;
            }
        }
        zname = *(const u32 *)(0x087EDD54u + (u32)cmd[1] * 4u);
        show_asset_article_message((const u8 *)0x08103AF4u, 23, zname,
                                   (const u8 *)0x08103B10u, 12);
        break;
    }
    case 0x6A:
        AddOrReactivatePlayerPilot(cmd[1]);
        break;
    case 0x6B: {
        const u8 *pilots = (const u8 *)0x02027378u;
        u8 s;
        for (s = 1; s <= 0x34u; s++) {
            if (pilots[(u32)s << 6] == cmd[1]) {
                RemovePlayerPilot(s);
                break;
            }
        }
        break;
    }
    case 0x6C:
    case 0x6D: {
        u8 z_slot = AddTemporaryPlayerZoidWithPilot(cmd[1], cmd[2], cmd[3]);
        if (op == 0x6D && z_slot != 0u) {
            const u8 *team = (const u8 *)(0x020218E4u + 0x690Cu);
            u8 t;
            for (t = 0; t < 6u; t++) {
                if (team[t] == 0u) {
                    AssignZoidToPlayerTeam(t, z_slot);
                    break;
                }
            }
        }
        break;
    }
    case 0x6E: {
        const u8 *pilots = (const u8 *)0x02027378u;
        u8 s;
        for (s = 1; s <= 0x34u; s++) {
            if (pilots[(u32)s << 6] == cmd[1]) {
                RemovePlayerPilotAndTemporaryZoid(s);
                break;
            }
        }
        break;
    }
    case 0x6F: {
        const u8 *pilots = (const u8 *)0x02027378u;
        u8 s;
        for (s = 1; s <= 0x34u; s++) {
            if (pilots[(u32)s << 6] == cmd[1]) {
                InitializePlayerAuxiliaryPilot(1, 0x02027378u + ((u32)s << 6));
                break;
            }
        }
        break;
    }
    case 0x70: {
        uintptr_t name = *(const u32 *)(0x087EE170u + (u32)cmd[1] * 4u);
        show_asset_article_message((const u8 *)0x08103AF4u, 23, name,
                                   (const u8 *)0x08103BE4u, 16);
        if ((AddEquipmentToInventory(cmd[1], 1) & 0xFF) == 0) {
            CopyBytes((void *)0x02031756u, (const void *)0x08103BF4u, 51);
            *(volatile u32 *)0x0200A888u = 0x02031756u;
            RunMenuScript(0x080177D5u);
        }
        break;
    }
    case 0x71: {
        uintptr_t name = *(const u32 *)(0x087EEE10u + (u32)cmd[1] * 4u);
        show_asset_article_message((const u8 *)0x08103AF4u, 23, name,
                                   (const u8 *)0x08103C28u, 13);
        if ((AddRecoveryItemsToInventory(cmd[1], 1) & 0xFF) == 0) {
            CopyBytes((void *)0x02031756u, (const void *)0x08103BF4u, 51);
            *(volatile u32 *)0x0200A888u = 0x02031756u;
            RunMenuScript(0x080177D5u);
        }
        break;
    }
    case 0x72: {
        uintptr_t name = *(const u32 *)(0x087EDD54u + (u32)cmd[1] * 4u);
        show_asset_named_message((const u8 *)0x08103C38u, 31, 15, name,
                                 (const u8 *)0x08103C58u, 12);
        if ((UnlockZoidData(cmd[1]) & 0xFF) == 0) {
            CopyBytes((void *)0x02031756u, (const void *)0x08103C64u, 45);
            *(volatile u32 *)0x0200A888u = 0x02031756u;
            RunMenuScript(0x080177D5u);
        }
        break;
    }
    case 0x73: {
        uintptr_t name = *(const u32 *)(0x087EEE60u + (u32)cmd[1] * 4u);
        show_asset_named_message((const u8 *)0x08103C38u, 31, 15, name,
                                 (const u8 *)0x08103C94u, 14);
        if ((AddZoidCoresToInventory(cmd[1], 1) & 0xFF) == 0) {
            CopyBytes((void *)0x02031756u, (const void *)0x08103BF4u, 51);
            *(volatile u32 *)0x0200A888u = 0x02031756u;
            RunMenuScript(0x080177D5u);
        }
        break;
    }
    case 0x74: {
        uintptr_t name = *(const u32 *)(0x087EF130u + (u32)cmd[1] * 4u);
        show_asset_named_message((const u8 *)0x08103CA4u, 33, 16, name,
                                 (const u8 *)0x08103CC8u, 29);
        if ((UnlockDeckCommand(cmd[1]) & 0xFF) == 0) {
            CopyBytes((void *)0x02031756u, (const void *)0x08103CE8u, 45);
            *(volatile u32 *)0x0200A888u = 0x02031756u;
            RunMenuScript(0x080177D5u);
        }
        break;
    }
    case 0x75: {
        u16 *msg = (u16 *)0x02031756u;
        s32 amount = (s32)cmd[1] * 100;
        u8 nlen;
        CopyBytes(msg, (const void *)0x08103AF4u, 23);
        msg[11] = 0x0201u;
        FormatNumberText(amount, 7, 0, 0x02031756u + 24u);
        nlen = CountEncodedTextGlyphs(0x02031756u + 24u);
        CopyBytes(msg + 12 + nlen, (const void *)0x08103D18u, 5);
        msg[13 + nlen] = 1u;
        msg[14 + nlen] = 0u;
        *(volatile u32 *)0x0200A888u = 0x02031756u;
        RunMenuScript(0x080177D5u);
        AddPlayerMoney(amount);
        break;
    }
    default:
        break;
    }

    StopSong(0x5B);
    PlayOrContinueSong(bgm);
    SeekEventCommand(script_slot, -1, 0);
    return 0;
}
