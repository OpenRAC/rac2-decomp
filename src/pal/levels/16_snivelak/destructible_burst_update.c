#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DestructibleBurstUpdateVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 timer;
} DestructibleBurstUpdateVars;

extern char g_destructible_burst_params_c[8] __attribute__((sda));
extern char g_destructible_burst_params_b[8] __attribute__((sda));
extern char g_destructible_burst_params_a[8] __attribute__((sda));
extern s32 g_destructible_burst_group_bit __attribute__((sda));
typedef struct { f32 x, y, z, w; } BurstPoint;
extern BurstPoint g_destructible_burst_points[];
extern s32 fast_dec_word_timer(char *);
extern void moby_set_state(char *, s32, s32);
extern void *moby_get_hit(char *, u32, s32);
extern void part_explode_object_into_pieces_pal(char *, char *, char *, char *, s32, s32, s32, s32, s32, s32, s32);
extern void vec_local_offset_to_world(char *, char *, f32, f32, f32);
extern char *SpawnExplosion_pal(char *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32);
extern void DeleteMoby(char *);

/* Alternates its hit color, then emits the three configured destruction bursts. */
void destructible_burst_update_pal(Moby *moby) {
    char pos[16];
    DestructibleBurstUpdateVars *state = moby->pvars;
    s32 i;
    switch (moby->state) {
    case 0:
        moby->flags |= MOBY_GLOWS;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (fast_dec_word_timer(&state->timer)) {
            if (moby->glow_color & 1)
                moby->glow_color = 0x7F60800E;
            else moby->glow_color = 0x7F4C6C01;
            state->timer = 2;
        }
        if (moby_get_hit(moby, 0x04010000, 0) && *(s32 *)state == 0)
            moby_set_state(moby, 2, -1);
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        part_explode_object_into_pieces_pal(moby, g_destructible_burst_params_c, g_destructible_burst_params_b, g_destructible_burst_params_a, 65535, 0, g_destructible_burst_group_bit, 0, 65535, 255, 0);
        for (i = 0; i < 3; i++) {
            vec_local_offset_to_world(moby, pos, g_destructible_burst_points[i].x, g_destructible_burst_points[i].y, g_destructible_burst_points[i].z);
            SpawnExplosion_pal(pos, 0, 12, 12, 12, 12, 12, 0, 1, 0, 0, 0, moby->scale, 20.0f);
        }
        if (g_destructible_burst_group_bit >= 0) {
            moby->parts_left = (1 << g_destructible_burst_group_bit) | 0x8000;
            moby_set_state(moby, 3, -1);
        } else DeleteMoby(moby);
        break;
    }
}
