#include "common.h"
#include "units.h"
#include "pal_frames.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/audio.h"
#include "vector_math.h"
/* enemy_fire_projectile_along_aim_pal, the PAL copy of enemy_fire_projectile_along_aim: the same C, where rename yeedil_boss_compute_shot_launch becomes yeedil_boss_compute_shot_launch_pal; rename yeedil_projectile_spawn becomes yeedil_projectile_spawn_pal; scale math_random_int_range(0x12C, 0x258). */
#include "pvars/yeedil_boss.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern unsigned int g_group_l20_member_table __attribute__((sda));

/* Counts the objects of a group whose state byte (object + 0x20) is neither 6 nor negative.
   g_group_l20_id_lists holds a list of 16-bit object ids per group; the low 15 bits of an id index
   the 0x100-byte object records at g_group_l20_member_table, and the last id of a list has its top bit
   set. The guards on the group and its list come before the walk and again after each record,
   as in group_count_live_members. The bound g_group_count does not change in the loop, so cc1 hoists
   its repeated test into a register known to be zero, which the loop still tests (retail's
   `daddu $t0,$zero,$zero` and `bnez $t0`). */
extern int coll_sweep_from_object(char *, char *, int, int, float, float, float, int,
                          int);
/* yeedil_boss_start_jump reads four constants through $gp: its near miss is in
   nonmatching/levels/func_L20_004424A0.c and belongs in the -G8 sibling. */

extern int coll_sweep_from_object(char *, char *, int, int, float, float, float, int,
                          int);


/* yeedil_boss_place_group_member reads a global through $gp: its near miss is in
   nonmatching/levels/func_L20_004431E0.c and belongs in the -G8 sibling. */

extern unsigned int g_group_l20_member_table __attribute__((sda));
extern void yeedil_boss_compute_shot_launch_pal(char *, char *, char *, float *);
extern char *yeedil_projectile_spawn_pal(char *, char *, char *, float, int, float);

/* Fires a new projectile along the enemy aim with a random lifetime. (PAL: 50 Hz timings) */
char *enemy_fire_projectile_along_aim_pal(Moby *moby) {
    YeedilBossVars *state = moby->pvars;
    VecQuad position;
    VecQuad velocity;
    float aim_angle;
    float spread;
    int frames;

    aim_angle = DEG(60);
    yeedil_boss_compute_shot_launch_pal(moby, (char *)&position, (char *)&velocity, &aim_angle);
    spread = aim_angle;
    frames = PAL_FRAMES(math_random_int_range(0x12C, 0x258));
    return yeedil_projectile_spawn_pal(moby, (char *)&position, (char *)&velocity, spread, frames, (float)state->info.attack_damage[1]);
}

/* The level's own jump table (the label of the data blob at 0x002B5960). */


extern unsigned char g_moby_group_flags[];
/* The five behaviours the object's state byte selects; the table in the level's data
   holds the address of each. */
/* The level's own jump table (the label of the data blob at 0x002B5980). */


extern unsigned char g_moby_group_flags[];

/* The five behaviours the object's state byte selects; the table in the level's data
   holds the address of each. */
/* debris_l20_spawn_piece reaches four globals through $gp: its near miss is in
   nonmatching/levels/func_L20_00448A18.c and belongs in the -G8 sibling. */
