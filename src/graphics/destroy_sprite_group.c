#include "m2c_prelude.h"
struct SpriteGroup { s32 flags; s32 reserved[2]; u32 sprites[32]; };
void DestroySprite(s32 *) asm("func_08094554");
void DestroySpriteGroup(struct SpriteGroup *group) asm("func_08095114");
void DestroySpriteGroup(struct SpriteGroup *group) {
    u8 sprite_index; s32 *sprite;
    group->flags &= ~1;
    sprite_index = 0;
    do {
        sprite = (s32 *)(uintptr_t)group->sprites[sprite_index];
        if ((sprite != 0) && (*sprite & 1)) {
            DestroySprite(sprite);
        }
        sprite_index += 1;
    } while ((u32) sprite_index <= 0x1FU);
}
