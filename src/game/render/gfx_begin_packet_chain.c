#include "common.h"
#include "units.h"
#include "structs/gs_packet.h"
#include "structs/particle.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"


/* The private data of the object, as far as this file uses it. */
typedef struct PartSpawnVars {
    /* 0x00 */ u8 pad_00[0x41];
    /* 0x41 */ u8 color;
} PartSpawnVars;

extern volatile unsigned int * volatile g_dma_packet_cursor;
extern void *F00300910_D_001B22A8 __attribute__((sda));
extern unsigned char g_packet_chain_end_marker __attribute__((sda));

/* Starts a new graphics packet chain and remembers where it begins. */
void gfx_begin_packet_chain(void)
{
    g_dma_packet_cursor[0] = DMA_REF(3);
    g_dma_packet_cursor[1] = (unsigned int)&g_packet_chain_end_marker;
    g_dma_packet_cursor[2] = 0;
    g_dma_packet_cursor[3] = VIF_DIRECT(3);
    F00300910_D_001B22A8 = (void *)(g_dma_packet_cursor + 4);
}


extern s32 g_trail_puff_random_limit __attribute__((sda));
extern s32 g_trail_puff_effect_id SDATA(D_001AE900);
extern s32 g_ground_effect_spread __attribute__((sda));
extern float g_ground_effect_params[] SDATA(D_001AE920);
extern s32 g_ground_effect_size __attribute__((sda));
extern float g_trail_puff_lifetime SDATA(D_001AE8F0);
extern float g_trail_puff_rise_speed SDATA(D_001AE8E8);
extern s32 D_001AE900_blk[] __asm__("D_001AE900") MACRO_ADDR;
extern float D_001AE920_blk[] __asm__("D_001AE920") MACRO_ADDR;
extern float D_001AE8E8_blk[] __asm__("D_001AE8E8") MACRO_ADDR;
extern float D_001AE8F0_blk[] __asm__("D_001AE8F0") MACRO_ADDR;
extern char g_default_effect_vector[16] __attribute__((sda));
extern u8 *g_particle_texture_pointers[];
extern s32 g_game_time[4] __attribute__((sda));

extern void *part_spawn_ground_effect(char *, s32, float, float, s32, s32, s32, char *, float, s32);
extern char *part_spawn_fading(char *, s32, s32, s32, s32, s32, s32, float);
extern void *part_spawn_hero_relative(void *, void *, int, float, unsigned char, unsigned char, int);

/* Spawns the object's trail puff; when not suppressed and flag one of the resident word is set it also emits the tinted streak. */
void part_spawn_trail_puff(Moby *obj, s32 quiet)
{
    Vec4 zero;
    Vec4 vec;
    PartSpawnVars *rec = obj->pvars;
    Particle *puff;
    char *pos;
    s32 tint, color;

    qzero(&zero);
    if (math_random_int_below(g_trail_puff_random_limit) == 0)
        part_spawn_ground_effect(obj->position, g_ground_effect_size, g_ground_effect_params[0], D_001AE920_blk[1], D_001AE900_blk[1], 2, math_random_int_below(1) ? -g_ground_effect_spread : g_ground_effect_spread, g_default_effect_vector, 0.0f, 0);
    pos = obj->position;
    puff = part_spawn_fading(pos, g_trail_puff_effect_id, rec->color, 0, 0, 2, 0, g_trail_puff_lifetime);
    if (puff != 0)
        puff->texture = *g_particle_texture_pointers[0x98E];
    if (quiet == 0 && (g_game_time[0] & 1)) {
        vec_random_direction(&vec, 0.0f, 0.05f);
        FastVecAdd(&vec, &vec, pos);
        zero.f[2] = -(math_random_float_range(g_trail_puff_rise_speed, D_001AE8E8_blk[1]) * PER_SEC(1));
        tint = math_random_int_range(D_001AE900_blk[5], D_001AE900_blk[6]);
        color = FastTweenColor(D_001AE900_blk[2], D_001AE900_blk[3], math_random_float_range(0.0f, 1.0f));
        part_spawn_hero_relative(&vec, &zero, color, D_001AE8F0_blk[2], tint, math_random_int_below(0xFF), 0);
    }
}
