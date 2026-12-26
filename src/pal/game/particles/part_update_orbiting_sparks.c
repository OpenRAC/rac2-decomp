#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PartVars {
    /* 0x00 */ u8 pad_00[0x48];
    /* 0x48 */ s32 unk_48;
} PartVars;

/* The private data of the object, as far as this file uses it. */
typedef struct DrawObjectSpriteEffectsVars {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ u8 pad_48[0x10];
    /* 0x58 */ s32 alpha;
} DrawObjectSpriteEffectsVars;

extern void vec_scale_to_length(float *, float *, float);
extern char g_spark_records[];
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);

/* Moves the owner's spark records around it and frees each one after it has turned a full circle. */
void part_update_orbiting_sparks_pal(Moby *owner)
{
    int address = (int)g_spark_records;
    char *position = (char *)(address + 0x10);
    char *other = (char *)(address + 0x20);
    int remaining = 99;
    char *base = (char *)address;
    PartVars *data = owner->pvars;
    do {
        if (*(char **)(position + 0x24) == owner) {
            matrix_mul_vec3(position, base, owner->rot_rows);
            vec_scale_to_length((float *)other, (float *)position, 1.0f);
            FastVecAdd(position, position, owner->position);
            *(float *)(position + 0x20) += 0.75398237f;
            if (*(float *)(position + 0x20) >= 6.2831854820251465f) {
                *(int *)(position + 0x24) = 0;
                --data->unk_48;
            }
        }
        base += 0x40;
        other += 0x40;
        position += 0x40;
    } while (--remaining >= 0);
}


extern float IntToFloat(int);
extern float math_ease_out_quad(float);
extern int math_random_int_range(int, int);
extern void DrawParticleGlows(char *);
extern void gfx_draw_facing_sprite(char *, int, int, float, char *, int, char *, float);
extern void gfx_draw_facing_sprite_near_cam(char *, int, int, float, float, int, int, float);
extern void DrawAndReleaseObjectParticles(char *);

/* Draws the glow, sparkle and particle effects of the object. */
void DrawObjectSpriteEffects_pal(Moby *obj)
{
    DrawObjectSpriteEffectsVars *data;
    float fraction;
    char *position;

    data = obj->pvars;
    if ((unsigned char)(obj->state - 2) < 2) {
        position = (char *)data + 0x30;
        fraction = IntToFloat(data->unk_44) / IntToFloat(0x11);
        gfx_draw_facing_sprite(position, 0x204080, data->alpha,
                       math_ease_out_quad(1.0f - fraction) * 0.75f, (char *)0x2E, 1,
                       (char *)data + 0x20, 0.0f);
    }
    DrawParticleGlows(obj);
    gfx_draw_facing_sprite_near_cam(obj->position, 0x7F7F7F, math_random_int_range(0x20, 0x40), 0.125f, 0.0f, 0xB, 2, 0.3f);
    gfx_draw_facing_sprite_near_cam(obj->position, 0x103080, math_random_int_range(0x20, 0x40), 0.225f, 0.0f, 0xB, 2, 0.31f);
    DrawAndReleaseObjectParticles(obj);
}

