#include "common.h"
#include "units.h"
#include "game/math.h"
#include "vector_math.h"

#include "pvars/thrown_burst.h"
#include "structs/moby.h"
#include "game/render.h"
#include "game/hero.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 *unk_24;
} PartUpdateOrbitingSparksSparkPos;

/* The private data of the object, as far as this file uses it. */
typedef struct DrawObjectSpriteEffectsVars {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ u8 pad_48[0x10];
    /* 0x58 */ s32 alpha;
} DrawObjectSpriteEffectsVars;

extern char g_spark_records[];

/* Moves the owner's spark records around it and frees each one after it has turned a full circle. */
void part_update_orbiting_sparks_pal(Moby *owner)
{
    int table_addr = (int)g_spark_records;
    char *spark_pos = (char *)(table_addr + 0x10);
    char *spark_aux = (char *)(table_addr + 0x20);
    int left = 99;
    char *spark_base = (char *)table_addr;
    ThrownBurstVars *vars = owner->pvars;
    do {
        if (((PartUpdateOrbitingSparksSparkPos *)spark_pos)->unk_24 == owner) {
            matrix_mul_vec3(spark_pos, spark_base, owner->rot_rows);
            vec_scale_to_length((float *)spark_aux, (float *)spark_pos, 1.0f);
            FastVecAdd(spark_pos, spark_pos, owner->position);
            ((PartUpdateOrbitingSparksSparkPos *)spark_pos)->unk_20 += 0.75398237f;
            if (((PartUpdateOrbitingSparksSparkPos *)spark_pos)->unk_20 >= 2 * PI) {
                *(int *)(spark_pos + 0x24) = 0;
                --vars->player;
            }
        }
        spark_base += 0x40;
        spark_aux += 0x40;
        spark_pos += 0x40;
    } while (--left >= 0);
}

/* Draws the glow, sparkle and particle effects of the object. */
void DrawObjectSpriteEffects_pal(Moby *obj)
{
    DrawObjectSpriteEffectsVars *data;
    float fadeRatio;
    char *pos;

    data = obj->pvars;
    if ((unsigned char)(obj->state - 2) < 2) {
        pos = (char *)data + 0x30;
        fadeRatio = IntToFloat(data->unk_44) / IntToFloat(0x11);
        gfx_draw_facing_sprite(pos, 0x204080, data->alpha,
                       math_ease_out_quad(1.0f - fadeRatio) * 0.75f, (char *)0x2E, 1,
                       (char *)data + 0x20, 0.0f);
    }
    DrawParticleGlows(obj);
    gfx_draw_facing_sprite_near_cam(obj->position, 0x7F7F7F, math_random_int_range(0x20, 0x40), 0.125f, 0.0f, 0xB, 2, 0.3f);
    gfx_draw_facing_sprite_near_cam(obj->position, 0x103080, math_random_int_range(0x20, 0x40), 0.225f, 0.0f, 0xB, 2, 0.31f);
    DrawAndReleaseObjectParticles(obj);
}
