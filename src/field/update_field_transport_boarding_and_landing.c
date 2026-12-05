#include "field_actor.h"

extern struct FieldTransportInteractionStateView gFieldTransportState asm("D_0202ECF4");
extern struct FieldTransportActorView *gPlayerFieldActor asm("D_02032990");

M2C_UNK RequestWindowRefresh() asm("func_080972C8");                            /* extern */
M2C_UNK RunMenuScript(M2C_UNK) asm("func_08098BB4");                     /* extern */
struct FieldTransportActorView *CreateFieldActor(u8, u8, s32, s32, u8, s32, u16, s32) asm("func_080A9D78"); /* extern */
u8 FindFieldActorSlot(s32) asm("func_080A9EF0");                              /* extern */
M2C_UNK RemoveFieldActor(s32) asm("func_080A9F40");                         /* extern */
s32 GetPackedFieldMapCellCollision(s32, s32, s32) asm("func_080AB224");                   /* extern */
M2C_UNK YieldTaskForUpdates(s32) asm("func_080ED17C");                         /* extern */

void UpdateFieldTransportBoardingAndLanding(void) asm("func_0809E22C");

#define PLAYER_ACTOR_PTR() ((struct FieldTransportActorView *)(uintptr_t)*(u32 *)0x02032990)
#define ACTOR_SPRITE(a) ((struct FieldTransportSpriteOffsetView *)(uintptr_t)*(u32 *)((u8 *)(a) + 0x20))

void UpdateFieldTransportBoardingAndLanding(void) {
    u32 sp10;
    u32 sp14;
    u32 stack_zero;
    struct FieldTransportActorView *temp_r1_3;
    struct FieldTransportActorView *temp_r1_6;
    struct FieldTransportActorView *temp_r2;
    struct FieldTransportActorView *temp_r2_10;
    struct FieldTransportActorView *temp_r2_11;
    struct FieldTransportActorView *temp_r2_12;
    struct FieldTransportActorView *temp_r2_6;
    struct FieldTransportActorView *temp_r2_8;
    struct FieldTransportActorView *temp_r2_9;
    s32 temp_r1_5;
    s32 temp_r2_2;
    s32 temp_r2_3;
    s32 temp_r2_4;
    s32 temp_r2_5;
    s32 top_signed;
    s32 bottom_signed;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    register s32 var_r0_5 asm("r0");
    s32 var_r1_2;
    s32 var_r1_3;
    s32 var_r2;
    register s32 var_r2_2 asm("r2");
    register s32 var_r2_3 asm("r2");
    s32 var_r2_4;
    s32 var_r2_5;
    s8 temp_r4;
    s8 temp_r4_2;
    s8 temp_r4_3;
    s8 var_r1;
    u32 temp_r1;
    u32 bottom_second;
    u32 center_long;
    u32 left_long;
    u32 top_second;
    u32 var_r3_2;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r4_4;
    u8 var_r3;
    u8 var_r3_3;
    u8 var_r4;
    u8 var_r5;
    struct FieldTransportSpriteOffsetView *temp_r1_2;
    struct FieldTransportSpriteOffsetView *temp_r1_4;
    struct FieldTransportSpriteOffsetView *temp_r1_7;
    struct FieldTransportInteractionStateView *var_r6;

    if (gFieldTransportState.active == 0) {
        return;
    }
    temp_r2 = PLAYER_ACTOR_PTR();
    temp_r0 = M2C_FIELD(temp_r2, u8 *, 4);
    if (temp_r0 == FIELD_TRANSPORT_LANDING_ACTOR) {
        if (!(1 & *(u16 *)0x0300000E)) {
            return;
        }
        M2C_FIELD(temp_r2, s32 *, 0) |= 2;
        sp14 = 0;
        var_r1 = 0;
        sp10 = 0;
        var_r3 = (u8) sp10;
        temp_r2_2 = M2C_FIELD(temp_r2, s32 *, 8);
        var_r0 = temp_r2_2;
        if (temp_r2_2 < 0) {
            var_r0 = temp_r2_2 + 0xFFF;
        }
        temp_r2_3 = temp_r2_2 - ((var_r0 >> 0xC) << 0xC);
        if (temp_r2_3 <= 0x7FF) {
            var_r3 = 0xFF;
        } else if (temp_r2_3 > 0x800) {
            var_r1 = 1;
        }
        temp_r2_4 = M2C_FIELD(PLAYER_ACTOR_PTR(), s32 *, 8 + 4);
        var_r0_2 = temp_r2_4;
        if (temp_r2_4 < 0) {
            var_r0_2 = temp_r2_4 + 0xFFF;
        }
        temp_r2_5 = temp_r2_4 - ((var_r0_2 >> 0xC) << 0xC);
        if (temp_r2_5 <= 0x7FF) {
            sp10 = (u32) ((sp10 << 0x18) + 0xFF000000) >> 0x18;
        } else if (temp_r2_5 > 0x800) {
            sp14 = (u32) ((sp14 << 0x18) + 0x01000000) >> 0x18;
        }
        var_r5 = 0;
        left_long = (u32)((s32)(s8)var_r3 << 24);
        var_r4 = left_long >> 0x18;
        if ((s32)left_long <= (s32) (var_r1 << 0x18)) {
            {
                register u32 bottom_seed asm("r0") = sp14 << 0x18;
                register s32 bottom_view asm("r2") =
                    (s32)bottom_seed >> 0x18;

                bottom_signed = bottom_view;
                bottom_second = bottom_seed;
            }
            do {
                var_r3_2 = sp10;
                asm volatile("" : "+r"(var_r3_2));
                top_signed = (s8)var_r3_2;
                center_long = var_r4 << 0x18;
                if ((top_signed <= bottom_signed) && (var_r5 == 0)) {
loop_24:
                    temp_r2_6 = PLAYER_ACTOR_PTR();
                    var_r1_2 = M2C_FIELD(temp_r2_6, s32 *, 8);
                    if (var_r1_2 < 0) {
                        var_r1_2 += 0xFFF;
                    }
                    var_r1_2 >>= 0xC;
                    var_r1_2 += (s32)center_long >> 0x18;
                    var_r2 = M2C_FIELD(temp_r2_6, s32 *, 0xC);
                    if (var_r2 < 0) {
                        var_r2 += 0xFFF;
                    }
                    var_r2 >>= 0xC;
                    temp_r4 = (s8) var_r3_2;
                    if (GetPackedFieldMapCellCollision(0x69, var_r1_2, var_r2 + temp_r4) != 0) {
                        var_r5 = 1;
                    }
                    temp_r0_2 = temp_r4 + 1;
                    var_r3_2 = (u32) temp_r0_2;
                    if (((s32) (temp_r0_2 << 0x18) <= (s32) bottom_second) && (var_r5 == 0)) {
                        goto loop_24;
                    }
                }
                temp_r1 = center_long + 0x01000000;
                var_r4 = (u8) (temp_r1 >> 0x18);
                if ((s32) ((s32) temp_r1 >> 0x18) <= (s32) var_r1) {
                    if (var_r5 == 0) {
                        continue;
                    }
                }
                break;
            } while (1);
        }
        if (var_r5 != 0) {

        } else {
            {
                register u32 left_phase asm("r3") = left_long;
                register s32 left_signed asm("r1");
                register u32 right_phase asm("r2");
                register s32 right_signed asm("r0");

                var_r4 = left_phase >> 0x18;
                left_signed = (s32)left_phase >> 0x18;
                right_phase = (u32)((s32)(s8)var_r1 << 24);
                right_signed = (s32)right_phase >> 24;
                top_second = sp10 << 0x18;
                bottom_second = sp14 << 0x18;
                if (left_signed <= right_signed) {
                do {
                    temp_r2_8 = PLAYER_ACTOR_PTR();
                    var_r1_3 = M2C_FIELD(temp_r2_8, s32 *, 8);
                    if (var_r1_3 < 0) {
                        var_r1_3 += 0xFFF;
                    }
                    var_r1_3 >>= 0xC;
                    temp_r4_2 = (s8) var_r4;
                    var_r1_3 += temp_r4_2;
                    var_r2_2 = M2C_FIELD(temp_r2_8, s32 *, 0xC);
                    if (var_r2_2 < 0) {
                        var_r2_2 += 0xFFF;
                    }
                    var_r2_2 >>= 0xC;
                    if (GetPackedFieldMapCellCollision(0x69, var_r1_3,
                                      (var_r2_2 + ((s32)top_second >> 0x18)) - 1) != 0) {
                        var_r5 |= 1;
                    }
                    temp_r2_9 = PLAYER_ACTOR_PTR();
                    var_r0_3 = M2C_FIELD(temp_r2_9, s32 *, 8);
                    if (var_r0_3 < 0) {
                        var_r0_3 += 0xFFF;
                    }
                    var_r0_3 >>= 0xC;
                    var_r1_3 = var_r0_3 + temp_r4_2;
                    var_r2_3 = M2C_FIELD(temp_r2_9, s32 *, 0xC);
                    if (var_r2_3 < 0) {
                        var_r2_3 += 0xFFF;
                    }
                    var_r2_3 >>= 0xC;
                    if (GetPackedFieldMapCellCollision(0x69, var_r1_3,
                                      var_r2_3 + ((s32)bottom_second >> 0x18) + 1) != 0) {
                        var_r5 |= 2;
                    }
                    temp_r0_3 = temp_r4_2 + 1;
                    var_r4 = temp_r0_3;
                } while ((s32) (s8) temp_r0_3 <= (s32) var_r1);
                }
            }
            var_r3_3 = top_second >> 0x18;
            if ((s32) top_second <= (s32)bottom_second) {
                do {
                    temp_r2_10 = PLAYER_ACTOR_PTR();
                    {
                        register s32 first_x asm("r0");
                        register u32 left_call_phase asm("r4");
                        register s32 left_call_signed asm("r1");

                        first_x = M2C_FIELD(temp_r2_10, s32 *, 8);
                        if (first_x < 0) {
                            first_x += 0xFFF;
                        }
                        first_x >>= 0xC;
                        left_call_phase = left_long;
                        left_call_signed = (s32)left_call_phase >> 0x18;
                        first_x += left_call_signed;
                        var_r1_3 = first_x - 1;
                    }
                    var_r2_4 = M2C_FIELD(temp_r2_10, s32 *, 0xC);
                    if (var_r2_4 < 0) {
                        var_r2_4 += 0xFFF;
                    }
                    var_r2_4 >>= 0xC;
                    temp_r4_3 = (s8) var_r3_3;
                    if (GetPackedFieldMapCellCollision(0x69, var_r1_3, var_r2_4 + temp_r4_3) != 0) {
                        var_r5 |= 4;
                    }
                    temp_r2_11 = PLAYER_ACTOR_PTR();
                    var_r0_5 = M2C_FIELD(temp_r2_11, s32 *, 8);
                    if (var_r0_5 < 0) {
                        var_r0_5 += 0xFFF;
                    }
                    var_r0_5 >>= 0xC;
                    var_r1_3 = var_r0_5 + var_r1 + 1;
                    var_r2_5 = M2C_FIELD(temp_r2_11, s32 *, 0xC);
                    if (var_r2_5 < 0) {
                        var_r2_5 += 0xFFF;
                    }
                    var_r2_5 >>= 0xC;
                    if (GetPackedFieldMapCellCollision(0x69, var_r1_3, var_r2_5 + temp_r4_3) != 0) {
                        var_r5 |= 8;
                    }
                    temp_r0_4 = temp_r4_3 + 1;
                    var_r3_3 = temp_r0_4;
                } while ((s32) (temp_r0_4 << 0x18) <= (s32)bottom_second);
            }
            if (var_r5 != 0xF) {
                var_r5 = 0;
            }
        }
        temp_r2_12 = PLAYER_ACTOR_PTR();
        if (0x40 & M2C_FIELD(temp_r2_12, u8 *, 0x1E)) {
            var_r5 = 1;
        }
        if (var_r5 != 0) {
            goto collision_dialogue;
        }
        if (ACTOR_SPRITE(temp_r2_12)->offset_y != 0) {
            do {
                temp_r1_2 = ACTOR_SPRITE(PLAYER_ACTOR_PTR());
                temp_r1_2->offset_y = (u16)(temp_r1_2->offset_y + 1);
                YieldTaskForUpdates(1);
            } while (ACTOR_SPRITE(PLAYER_ACTOR_PTR())->offset_y != 0);
        }
        *(u8 *)0x020324BA = 1;
        RunMenuScript(0x08017811);
        *(u8 *)0x020324BA = 0;
        RunMenuScript(0x080177F5);
        RequestWindowRefresh();
        YieldTaskForUpdates(1);
        if (*(u8 *)0x0200A882 == 1) {
            register u32 selection asm("r0");

            selection = *(u8 *)0x0200A880;
            if (selection == 1) {
                goto select_kind_1;
            }
            if ((s32)selection > 1) {
                goto select_kind_high;
            }
            if (selection == 0) {
                goto select_kind_0;
            }
            var_r6 = (struct FieldTransportInteractionStateView *)0x0202ECF4;
            goto selected_kind;
select_kind_high:
            if (selection == 2) {
                goto select_kind_2;
            }
            var_r6 = &gFieldTransportState;
            goto selected_kind;
select_kind_0:
            gFieldTransportState.actor_model_id = FIELD_TRANSPORT_GUSTAV_ACTOR;
            var_r6 = &gFieldTransportState;
            goto selected_kind;
select_kind_1:
            gFieldTransportState.actor_model_id = FIELD_TRANSPORT_HOVER_CARGO_ACTOR;
            var_r6 = &gFieldTransportState;
            goto selected_kind;
select_kind_2:
            gFieldTransportState.actor_model_id = FIELD_TRANSPORT_DRAGOON_NEST_ACTOR;
            var_r6 = &gFieldTransportState;
selected_kind:
            temp_r1_3 = PLAYER_ACTOR_PTR();
            stack_zero = 0;
            M2C_FIELD(temp_r1_3, s16 *, 6) = 0xFF;
            M2C_FIELD(var_r6, s32 *, 0x14) = (s32) M2C_FIELD(temp_r1_3, s32 *, 8);
            M2C_FIELD(var_r6, s32 *, 0x18) = (s32) M2C_FIELD(temp_r1_3, s32 *, 0xC);
            M2C_FIELD(var_r6, u8 *, 0x1D) = (u8) M2C_FIELD(temp_r1_3, u8 *, 0x1A);
            *(u32 *)0x02032990 = (u32)(uintptr_t)CreateFieldActor(
                var_r6->actor_model_id, 0, var_r6->parked_world_x_fixed8, var_r6->parked_world_y_fixed8,
                var_r6->parked_direction, stack_zero, stack_zero, stack_zero);
            *(u8 *)0x0203259E = 1U;
            *(s32 *)0x020324A8 = 0;
            return;
        }
        if (ACTOR_SPRITE(PLAYER_ACTOR_PTR())->offset_y > -0x10) {
            do {
                temp_r1_4 = ACTOR_SPRITE(PLAYER_ACTOR_PTR());
                temp_r1_4->offset_y = (u16)(temp_r1_4->offset_y - 1);
                YieldTaskForUpdates(1);
            } while (ACTOR_SPRITE(PLAYER_ACTOR_PTR())->offset_y > -0x10);
        }
        goto block_104;
collision_dialogue:
        *(s8 *)0x020324BA = 1;
        RunMenuScript(0x080177ED);
        RunMenuScript(0x08017896);
        *(s8 *)0x020324BA = 0;
        RunMenuScript(0x080177FA);
        RequestWindowRefresh();
        temp_r2_12 = PLAYER_ACTOR_PTR();
        goto block_105;
    }
    if (temp_r0 == 1) {
        return;
    }
    if (((u32) ((gFieldTransportState.parked_world_x_fixed8 - M2C_FIELD(temp_r2, s32 *, 8)) + 0xFFF) <= 0x1FFEU) && (temp_r1_5 = gFieldTransportState.parked_world_y_fixed8 - M2C_FIELD(temp_r2, s32 *, 0xC), (temp_r1_5 > -0x1000)) && (temp_r1_5 <= 0xFFF)) {
            temp_r4_4 = *(u8 *)0x0203259E;
            if (temp_r4_4 == 0) {
                RemoveFieldActor(0);
                gFieldTransportState.actor_model_id = FIELD_TRANSPORT_LANDING_ACTOR;
                temp_r1_6 = (struct FieldTransportActorView *)
                    ((FindFieldActorSlot(0xD) * 0x48) + (uintptr_t)0x020325A0);
                *(u32 *)0x02032990 = (u32)(uintptr_t)temp_r1_6;
                M2C_FIELD(temp_r1_6, s16 *, 6) = (s16) temp_r4_4;
                if (ACTOR_SPRITE(temp_r1_6)->offset_y > -0x10) {
                    do {
                        temp_r1_7 = ACTOR_SPRITE(PLAYER_ACTOR_PTR());
                        temp_r1_7->offset_y = (u16)(temp_r1_7->offset_y - 1);
                        YieldTaskForUpdates(1);
                    } while (ACTOR_SPRITE(PLAYER_ACTOR_PTR())->offset_y > -0x10);
                }
                goto block_104;
            }
    } else {
        goto out_of_range;
    }
    return;
block_104:
    temp_r2_12 = PLAYER_ACTOR_PTR();
block_105:
    temp_r2_12->flags &= ~2;
    return;
out_of_range:
    *(u8 *)0x0203259E = 0U;
}
