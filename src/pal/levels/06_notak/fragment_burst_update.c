#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/audio.h"
#include "vector_math.h"

#include "pvars/fragment_burst.h"
#include "structs/moby.h"
#include "structs/impact.h"
extern void part_spawn_debris_mask_pal(char *, int, void *, int, float, float, float, float);
extern void part_spawn_scaled_bolts_pal(char *, int, float);

/* Waits until hit, then bursts into fragments and removes itself. */
void fragment_burst_update_pal(Moby *moby)
{
    FragmentBurstVars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        moby->flags |= 0x800;
        moby_set_state((char *)moby, 1, -1);
        break;
    case 1:
        if (moby_get_hit((char *)moby, 0x4010000, 0) != 0) {
            if (vars->has_burst == 0) {
                moby_set_state((char *)moby, 2, -1);
            }
        }
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case 2: {
        char impulse[16];

        FastVecScale(impulse, (char *)moby->rot_rows[1], -PAL_SPEED(PER_SEC(2)));
        part_spawn_debris_mask_pal((char *)moby, 3, impulse, 0xFF, 3.0f, 6.0f, 3.0f, 6.0f);
        PlayMobySound(0, 0, (char *)moby);
        part_spawn_scaled_bolts_pal((char *)moby, 1, 0.0f);
        DeleteMoby((char *)moby);
        break;
    }
    }
}

extern void SpawnExplosionEffects_pal(void *, void *, int, int, int, int, int, int, int, int, int, int,
                          float, float, float, float, float, float, float);
extern char *cam_moby_create_pal(char *, int, int, int, char *, char *, float *, int, float, float);
extern void flying_fragment_update_pal(unsigned char *);

/* Looks up the object bound to the given flags; unless the hit object's own field says
   0xFE5, it starts a smoke emitter, spawns one particle with the level's own callback
   and six more in a loop, then clears the object's byte at 0xA8. */
void debris_burst_on_hit_pal(Moby *moby)
{
    Impact *hit;
    char *piece;
    float local[3];
    int i;

    hit = moby_get_hit(moby, 0x4010001, 0);
    if (hit != 0 && *(short *)(*(char **)(&hit->source) + 0xAA) != 0xFE5) {
        PlayMobySound(0, 0, moby);
        SpawnExplosionEffects_pal(moby, moby->position, 0, 10, 3, 9, -1, 1, 1, -1, 0, 0x810001,
                      0.0f, 0.0f, 4.0f, 2.0f, 9.0f, 0.0f, 15.0f);
        vec_random_direction(local, PAL_SPEED(PER_SEC(2)), PAL_SPEED(PER_SEC(4)));
        local[2] = math_fabs(local[2]);
        piece = cam_moby_create_pal(moby, 1, moby->oclass, 6, moby->position, moby->rot,
                          local, 1, math_random_signed_float_range(20.0f, 45.0f), 15.0f);
        if (piece != 0) {
            *(void (**)(void))(piece + 0x64) = (void (*)(void))flying_fragment_update_pal;
        }
        for (i = 0; i < 6; i++) {
            vec_random_direction(local, 0.120000005f, 0.24000001f);
            local[2] = math_fabs(local[2]);
            cam_moby_create_pal(moby, 2, moby->oclass, i, moby->position, moby->rot,
                          local, 0xFF, math_random_signed_float_range(20.0f, 45.0f),
                          math_random_float_range(15.0f, 25.0f));
        }
        PlayMobySound(1, 0, moby);
        part_spawn_scaled_bolts_pal(moby, 1, 0.0f);
        DeleteMoby(moby);
    }
    moby->hit_slot = MOBY_NO_HIT;
}
