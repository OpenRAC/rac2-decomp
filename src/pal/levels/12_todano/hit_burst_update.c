#include "common.h"
#include "pvars/burst4372.h"
#include "pvars/zone_color_pulse.h"
#include "structs/moby.h"
#include "structs/vector.h"


/* The callee reads component bounds through +0x18 and two-float ranges.
 * Keep the owning allocations incomplete; SDATA describes their measured GP binding. */
extern f32 g_burst_piece_params_a[] SDATA(D_L12_001B1F50);
extern f32 g_burst_piece_params_b[] SDATA(D_L12_001B1F58);
extern f32 g_burst_piece_params_c[] SDATA(D_L12_001B1F60);
extern s32 g_burst_piece_effect_id __attribute__((sda));
extern f32 g_burst_offset_x __attribute__((sda));
extern f32 g_burst_offset_y __attribute__((nosda));
extern f32 g_burst_offset_z __attribute__((nosda));
extern char g_burst_piece_params_d[];

extern void moby_set_state(void *, int, int);
extern void *moby_get_hit(void *, int, int);
extern s32 PlayMobySound(s32, s32, s32);
extern void DeleteMoby(void *);
extern void part_explode_object_into_pieces_pal(void *, void *, void *, void *, int, int, int, int, int, unsigned char, int);
extern void vec_local_offset_to_world(void *, void *, float, float, float);
extern char *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);

/* Waits until the hero hits it, then shows a flash, a burst of sparks and a sound before removing itself. */
void hit_l12_burst_update_pal(Moby *self)
{
    Burst4372Vars *vars = self->pvars;
    f32 pos[4];

    switch (self->state) {
    case 0:
        moby_set_state(self, 1, -1);
        break;
    case 1:
        if (moby_get_hit(self, 0x4010000, 0) != 0 && vars->unbreakable == 0) {
            moby_set_state(self, 2, -1);
            PlayMobySound(0, 0, (s32)self);
        }
        self->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        part_explode_object_into_pieces_pal(self, g_burst_piece_params_c, g_burst_piece_params_b, g_burst_piece_params_a, 0xFFFF, 0,
                          g_burst_piece_effect_id, 0, 1, 0xFF, 0);
        part_explode_object_into_pieces_pal(self, g_burst_piece_params_d, g_burst_piece_params_b, g_burst_piece_params_a, 0xFFFF, 0,
                          g_burst_piece_effect_id, 1, 0x1FE, 0xFF, 0);
        vec_local_offset_to_world(self, pos, g_burst_offset_x, g_burst_offset_y, g_burst_offset_z);
        SpawnExplosion_pal(pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, self->scale * 20.0f, 20.0f,
                      1, 0, 1, 0);
        DeleteMoby(self);
        break;
    }
}


