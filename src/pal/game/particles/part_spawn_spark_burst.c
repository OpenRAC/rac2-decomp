#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PartSpawn2Vars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 size;
} PartSpawn2Vars;

extern float math_random_angle(void);
extern void gfx_draw_glow_sprite(char *a, int b, float e, char *c, float f, int d, int g);

/* Spawns a burst of glowing sparks at the object. */
void part_spawn_spark_burst_pal(Moby *moby)
{
    char *position;
    PartSpawn2Vars *data;
    char *alpha;
    float scale;
    float roll;

    position = moby->position;
    data = moby->pvars;
    VU1_addGSregister(0x47, 0x53001UL);
    spark_update_owned_slots(moby);
    glow_ring_emit_beams(moby);

    scale = data->size;
    scale = scale * 0.5f;
    alpha = math_random_int_range(80, 96);
    roll = math_random_angle();
    gfx_draw_glow_sprite(position, 0x103080, scale, alpha, roll, 49, 2);

    scale = data->size;
    scale = scale * 0.3f;
    alpha = math_random_int_range(80, 96);
    roll = math_random_angle();
    gfx_draw_glow_sprite(position, 0xFFFFFF, scale, alpha, roll, 49, 2);

    scale = data->size;
    scale = scale * 0.7f;
    alpha = math_random_int_range(8, 22);
    roll = math_random_angle();
    gfx_draw_glow_sprite(position, 0x803010, scale, alpha, roll, 11, 2);

    scale = data->size;
    scale = scale * 0.45f;
    alpha = math_random_int_range(32, 64);
    roll = math_random_angle();
    gfx_draw_glow_sprite(position, 0x803010, scale, alpha, roll, 11, 2);

    VU1_addGSregister(0x47, 0x5360bUL);
}
