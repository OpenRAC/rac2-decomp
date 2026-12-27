#include "common.h"
#include "pal_units.h"
#include "vector_math.h"


#include "pvars/fuse.h"
#include "structs/moby.h"
typedef float Vector[4];
extern void fuse_tick_explode_pal(u8 *);
extern void moby_set_state(u8 *, u8, s32);
extern s32 moby_enters_state(u8 *);
extern void anim_start_blended_pal(void *, int, int, int);
extern void swing_update_yaw(s8 *, f32);
extern int PlayMobySound(int, int, char *);
extern u8 *spark_shot_spawn_pal(void *, void *, void *, s32);
extern f32 g_turret_yaw_rate __attribute__((sda));
extern s32 g_turret_period __attribute__((sda));
extern Vector g_turret_muzzle_offset_l07 __attribute__((sda));
extern f32 g_turret_shot_speed_l07 __attribute__((sda));
extern s32 g_level_frame_count_l07 __attribute__((nosda));

/* Advances the dormant entity through initialization and its firing state. */
void siberius_turret_update_pal(u8 *moby)
{
    FuseVars *vars;
    Vector position, velocity;
    if (((Moby *)moby)->state == 1) return;
    vars = ((Moby *)moby)->pvars;
    fuse_tick_explode_pal(moby);
    switch (((Moby *)moby)->state) {
    case 0:
        vars->start_z = ((Moby *)moby)->position[2];
        vars->start_yaw = ((Moby *)moby)->rot[2];
        ((Moby *)moby)->collision = 0;
        ((Moby *)moby)->flags = (((Moby *)moby)->flags | 0x41) & 0xEFFF;
        moby_set_state(moby, 1, -1);
        break;
    case 2:
        if (moby_enters_state(moby)) {
            ((Moby *)moby)->flags = (((Moby *)moby)->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
            ((Moby *)moby)->collision = (((Moby *)moby)->pclass)->collision;
            if (((Moby *)moby)->next_seq) anim_start_blended_pal(moby, 0, 0, 1);
        }
        if (((Moby *)moby)->anim_flags & MOBY_ANIM_ENDED) {
            if (((Moby *)moby)->next_seq != 1) anim_start_blended_pal(moby, 1, 0, 1);
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3: {
        s32 period, tick;
        swing_update_yaw((s8 *)moby, g_turret_yaw_rate * PAL_SPEED(DEG_PER_SEC(1)));
        period = g_turret_period;
        tick = g_level_frame_count_l07;
        if (tick % period == 0) {
            matrix_mul_vec3(position, g_turret_muzzle_offset_l07, ((Moby *)moby)->rot_rows);
            FastVecAdd(position, position, ((Moby *)moby)->position);
            vec_scale_to_length(velocity, ((Moby *)moby)->rot_rows, g_turret_shot_speed_l07 * PAL_SPEED(PER_SEC(1)));
            PlayMobySound(0, 0, moby);
            spark_shot_spawn_pal(moby, position, velocity, vars->info.damage);
        }
        break;
    }
    }
}
