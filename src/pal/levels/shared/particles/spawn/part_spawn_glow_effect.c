#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u32 w4;
    u8 b8;
    u8 b9;
    u16 s_a;
    f32 f_c;
    VecQuad v10;
} ObjectView;
extern int *g_part_tex_glow_effect_table;

/* Allocates the 0x46 record, copies the caller's sixteen-byte block into it and
   fills its flag bytes, its tag word and its two level-derived fields. */
ObjectView *part_spawn_glow_effect_pal(char *src1, int index, f32 value)
{
    Particle *o = part_alloc(0x46);

    if (o != 0) {
        *(VecQuad *)o->position = *(VecQuad *)src1;
        o->color = 0x5A404040;
        o->draw_range = FloatToInt(1.0f) + 0x20;
        o->blend = 0x44;
        o->shape = 1;
        o->texture = *((unsigned char *)g_part_tex_glow_effect_table + index);
        o->spin = FloatToInt(value * 40.743664f) - 0x20;
        o->size = 105000.0f;
        o->timer = 0x64;
    }
    return (ObjectView *)o;
}
