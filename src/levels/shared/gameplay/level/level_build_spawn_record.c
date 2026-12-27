#include "common.h"
#include "moby_classes.h"
#include "structs/vector.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "structs/moby.h"

/* the second object: four sixteen-byte blocks and the words that follow them */
typedef struct {
    VecQuad field00;
    VecQuad field10;
    VecQuad field20;
    VecQuad field30;
    u32 field40;
    u32 field44;
    u32 field48;
    u32 field4C;
    u32 field50;
    u32 field54;
    u32 field58;
    f32 field5C;
} L04Target;

/* the level's own object: the blocks the spawner copies into */
typedef struct {
    u8  pad00[0x10];
    VecQuad field10;
    u8  pad20[0x11];
    u8  field31;
    u8  pad32[2];
    u16 field34;
    u8  pad36[0x98 - 0x36];
    u32 field98;
    u8  pad9C[0xC0 - 0x9C];
    u8  padC0[0x30];
    VecQuad fieldF0;
} L04Level;

/* Builds the level's spawn record: the caller's blocks are copied into the
   level's object and into the one the spawner allocated, and the colour and
   the scale are computed from what the engine's helpers return. */
void *level_build_spawn_record(void *levelObj, void *block0, void *block1, void *block2, void *block3, void *block5,
                       s32 divisor, void *userPtr, u32 userValue) {
    Moby *newObject = (Moby *)(u32)CreateMoby(MOBY_CLASS_SPARK_BURST);
    L04Level *lv = (L04Level *)levelObj;
    L04Target *targetBlock;
    u32 red, green, blue;
    u32 packed;

    if ((u32)newObject != 0) {
        lv->field10 = *(VecQuad *)block2;
        lv->fieldF0 = *(VecQuad *)block5;
        euler_rotation_basis((f32 *)((u8 *)lv + 0xC0), (f32 *)((u8 *)lv + 0xF0));
        newObject->parent = (u32)levelObj;
        newObject->update_dist = 0xFF;
        *(VecQuad *)newObject->position = lv->field10;
        targetBlock = (L04Target *)(u32)newObject->pvars;
        targetBlock->field48 = (u32)levelObj;
        targetBlock->field50 = lv->field34;
        targetBlock->field00 = *(VecQuad *)block0;
        targetBlock->field20 = *(VecQuad *)block2;
        targetBlock->field10 = *(VecQuad *)block1;
        targetBlock->field30 = *(VecQuad *)block3;
        targetBlock->field40 = (u32)userPtr;
        targetBlock->field44 = userValue;
        targetBlock->field5C = 1.0f / IntToFloat(divisor);
        get_moby_color(levelObj, (s32 *)&red, (s32 *)&green, (s32 *)&blue);
        packed = (green << 8) + 0x80000000;
        targetBlock->field54 = (blue << 16) + packed + red;
        lv->field98 = 0;
        lv->field31 = 0;
        lv->field34 = (u16)(lv->field34 | 0x103);
    }
    return (u32)newObject;
}
