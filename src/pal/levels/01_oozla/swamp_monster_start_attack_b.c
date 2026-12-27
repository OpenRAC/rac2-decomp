#include "common.h"
#include "pvars/swamp_monster.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "vector_math.h"

/* Small data reached through $gp: these are only one instruction at -G8. */
extern int g_swamp_monster_attack_b_value __attribute__((sda));
extern int g_swamp_monster_attack_c_value __attribute__((sda));
extern int g_swamp_monster_grab_value __attribute__((sda));

/* swamp_monster_start_attack_b_pal, the PAL copy of swamp_monster_start_attack_b: the same C, with the stored time
 * scaled for 50 Hz. */
void swamp_monster_start_attack_b_pal(Moby *moby)
{
    Moby *obj = moby;
    SwampMonsterVars *vars = obj->pvars;
    int blend_frames = math_random_int_range(7, 12);

    moby_set_animation_and_speed(obj, 8, 0, blend_frames);
    moby_set_state(obj, 3, 3);
    vars->near_attack_delay = PAL_FRAMES(g_swamp_monster_attack_b_value);
}

typedef struct L01_003C07C8_OWNED {
    char pad0[0x2DA];
    unsigned short f2DA;
} L01_003C07C8_OWNED;

typedef struct L01_003C07C8_OBJ {
    char pad0[0x68];
    L01_003C07C8_OWNED *f68;
} L01_003C07C8_OBJ;

/* swamp_monster_start_attack_c_pal, the PAL copy of swamp_monster_start_attack_c: the same C, with the stored time
 * scaled for 50 Hz. */
void swamp_monster_start_attack_c_pal(Moby *moby)
{
    L01_003C07C8_OBJ *obj = moby;
    L01_003C07C8_OWNED *vars = obj->f68;
    int blend_frames = math_random_int_range(9, 11);

    moby_set_animation_and_speed(obj, 13, 0, blend_frames);
    moby_set_state(obj, 2, 3);
    vars->f2DA = PAL_FRAMES(g_swamp_monster_attack_c_value);
}

/* swamp_monster_start_grab_attack_pal, the PAL copy of swamp_monster_start_grab_attack: the same C, with the stored time
 * scaled for 50 Hz. */
void swamp_monster_start_grab_attack_pal(Moby *moby)
{
    Moby *obj = moby;
    SwampMonsterVars *vars = obj->pvars;
    int blend_frames = math_random_int_range(7, 11);

    moby_set_animation_and_speed(obj, 14, 0, blend_frames);
    moby_set_state(obj, 4, 3);
    obj->ray_collision = obj->ray_collision | 0x30;
    vars->attack_delay = PAL_FRAMES(g_swamp_monster_grab_value);
}
