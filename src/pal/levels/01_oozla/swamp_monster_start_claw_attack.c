#include "common.h"
#include "pal_frames.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "structs/moby.h"
#include "pvars/swamp_monster.h"

/* Small data reached through $gp: this is only one instruction at -G8. */
extern int g_swamp_monster_attack_b_value __attribute__((sda));

typedef struct OwnedData {
    char pad0[0x2DC];
    unsigned short f2DC;
} OwnedData;

/* swamp_monster_start_claw_attack_pal, the PAL copy of swamp_monster_start_claw_attack: the same C, with the stored time
 * scaled for 50 Hz. */
void swamp_monster_start_claw_attack_pal(Moby *moby)
{
    Moby *obj = moby;
    OwnedData *vars = obj->pvars;
    int anim_index = (rand() & 1) + 6;
    int blend_frames = math_random_int_range(10, 15);

    moby_set_animation_and_speed(obj, anim_index, 0, blend_frames);
    moby_set_state(obj, 1, 3);
    vars->f2DC = PAL_FRAMES(g_swamp_monster_attack_b_value);
}
