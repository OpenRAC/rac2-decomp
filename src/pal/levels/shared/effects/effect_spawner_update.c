#include "include_asm.h"
#include "common.h"
#include "pvars/effect_spawner4769.h"
#include "structs/moby.h"
extern f32 g_puff_fall_speed_range[2];
extern f32 g_puff_size_a __attribute__((sda));
extern f32 g_puff_size_b;
extern s32 g_puff_color_a __attribute__((sda));
extern s32 g_puff_color_b;
extern s32 g_puff_life_min_a __attribute__((sda));
extern s32 g_puff_life_max_a;
extern s32 g_puff_life_min_b;
extern s32 g_puff_life_max_b;
extern s32 g_puff_extra_count __attribute__((sda));
extern void moby_set_state(u8 *moby, u8 a1, s32 a2);
extern void *moby_get_hit(char *moby, int a1, int a2);
extern int PlayMobySound(int index, int a1, char *a2);
extern void part_explode_object_into_pieces(void *moby, void *a1, void *a2, void *a3, int a4, int a5,
                               int a6, int a7, int a8, u8 a9, int a10);
extern void DeleteMoby(void *object);
extern f32 g_l07_spawner_piece_lifetime_range[2] __attribute__((sda));
extern f32 g_l07_spawner_piece_size_range[2] __attribute__((sda));
extern f32 g_l07_spawner_piece_velocity_range[2] __attribute__((sda));

/* The state byte at 0x20 picks the path: 0 clears the moby list of class 1, 1 asks the
   spawner and marks the object, 2 replaces the moby and runs the level's setup. */
void effect_l07_spawner_update_pal(u8 *moby)
{
    Moby *spawner = moby;
    EffectSpawner4769Vars *vars = spawner->pvars;

    switch (spawner->state) {
    case 0:
        moby_set_state(spawner, 1, -1);
        break;
    case 1:
        if (moby_get_hit(spawner, 0x04010000, 0) == 0)
            goto done;
        if (vars->is_blocked != 0)
            goto done;
        moby_set_state(spawner, 2, -1);
    done:
        spawner->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        PlayMobySound(0, 0, spawner);
        part_explode_object_into_pieces(spawner, g_l07_spawner_piece_velocity_range, g_l07_spawner_piece_size_range,
                          g_l07_spawner_piece_lifetime_range, 0xFFFF, 0, -1, 0, 0xFFFF, 0xFF, 0);
        DeleteMoby(spawner);
        break;
    }
}
