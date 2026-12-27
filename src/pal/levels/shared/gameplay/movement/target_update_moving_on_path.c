#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "pvars/moving_target.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/particles.h"
#include "game/audio.h"

extern unsigned int g_moby_group_lists_l02[];
extern Moby *g_moby_pool_start_l02;
extern int g_moby_group_count_l02 __attribute__((sda));
extern int g_destroyed_target_count;
extern float g_target_spin_rate __attribute__((sda));
extern float g_explode_piece_params_a[2] __attribute__((sda));
extern float g_explode_piece_params_b[2] __attribute__((sda));
extern float g_explode_piece_params_c[2] __attribute__((sda));
extern int g_explode_color __attribute__((sda));
extern void part_explode_object_into_pieces_pal(void *a0, void *a1, void *a2, void *a3, int t0, int t1, int t2, int t3,
                              int s0, int s1, int s2);
extern void SpawnExplosionEffects_pal(void *a0, float f12, void *a1, float f13, void *a2, float f14, int a3,
                          float f15, int t0, int t1, float f16, float f17, int t2, float f18,
                          int t3, int s0, int s1, int s2, int s3);
extern void update_lamp_glow_effects_pal(void *e);
extern void blinking_lamp_update_pal(void *e);

/* Walks the group's entity list: each one moves along the path object (path_sample_position), turns its
   angle and advances its phase; a hit by the player while it is active switches it off and spawns
   the debris (part_explode_object_into_pieces_pal, SpawnExplosionEffects_pal); a live one tilts toward its turning speed
   (ApproachValue) and runs the level's two update calls. */
void target_update_moving_on_path_pal(unsigned char *group_owner) {
    unsigned char *path_vars = *(unsigned char **)(group_owner + 0x68);
    int *path = *(int **)(path_vars + 0x60);
    float range = (float)*path;
    float step = *(float *)(path_vars + 0x14);
    int seg = *(short *)(path_vars + 0x70);
    float rate = g_target_spin_rate * PAL_SPEED(DEG_PER_SEC(1));
    unsigned short *list;
    Moby *moby;
    MovingTargetVars *moby_vars;
    float prev;
    float height;

    list = (unsigned short *)g_moby_group_lists_l02[group_owner[0x21]];
    while (group_owner[0x21] != 0xFF && group_owner[0x21] <= g_moby_group_count_l02 && list != 0 &&
           ((list != 0 && (short)list[-1] >= 0) || list == (unsigned short *)g_moby_group_lists_l02[group_owner[0x21]])) {
        moby = &g_moby_pool_start_l02[*list & 0x7FFF];
        if (moby == 0)
            break;
        moby_vars = moby->pvars;
        prev = moby->rot[2];
        height = moby_vars->height + moby_vars->bob_height * FastSin(moby_vars->bob_angle);
        if (range <= height)
            height -= range;
        else if (height < 0.0f)
            height += range;
        path_sample_position(path, seg, moby->position, moby->rot, 0, height);
        moby_vars->swing_angle = FastAddRotations(moby_vars->swing_angle, moby_vars->swing_speed);
        moby->position[2] += FastSin(moby_vars->swing_angle);
        moby_vars->height += step;
        if (range <= moby_vars->height)
            moby_vars->height -= range;
        moby_vars->bob_angle = FastAddRotations(moby_vars->bob_angle, moby_vars->bob_speed);
        if (moby_get_hit(moby, 0x4010000, 0) != 0) {
            if (moby->in_view != 0) {
                Vec4 dir;
                float pos[4] __attribute__((aligned(16)));

                ((Moby *)moby)->in_view = 0;
                ((Moby *)moby)->flags |= 1;
                ((Moby *)moby)->collision = 0;
                g_destroyed_target_count++;
                part_explode_object_into_pieces_pal(moby, g_explode_piece_params_a, g_explode_piece_params_b, g_explode_piece_params_c, 0x3F, 2,
                                  g_explode_color, 0, 0xFFFF, 0xFF, 0);
                dir.q = 0;
                dir.f[2] = 0.060000002f;
                moby_compute_local_point(moby, pos, 0.0f, 0.0f, 0.0f);
                if (moby->oclass == MOBY_CLASS_LAMP_CONTROLLER_7)
                    PlayMobySound(0, 0, moby);
                if (moby->oclass == MOBY_CLASS_LAMP_CONTROLLER_9)
                    PlayMobySound(0, 0, moby);
                if (moby->oclass == MOBY_CLASS_LAMP_CONTROLLER_3)
                    PlayMobySound(1, 0, moby);
                if (moby->oclass == MOBY_CLASS_LAMP_CONTROLLER_2)
                    PlayMobySound(1, 0, moby);
                SpawnExplosionEffects_pal(moby, 0.0f, &dir, 0.0f, pos, 5.0f, 0x23, 2.5f, 8, 0x10, 0.0f, 3.0f, -1,
                              15.0f, 1, 10, -1, 0, 0x810001);
            }
        }
        moby->hit_slot = MOBY_NO_HIT;
        if (moby->in_view != 0) {
            if ((moby->flags ^ 1) & 1) {
                height = -fast_subtract_rotations(moby->rot[2], prev) * 50.0f;
                if (DEG(45) < height)
                    height = DEG(45);
                if (height < -DEG(45))
                    height = -DEG(45);
                ApproachValue(moby->rot, height, rate);
                if (moby_vars->is_hit != 0)
                    update_lamp_glow_effects_pal(moby);
                blinking_lamp_update_pal(moby);
            }
        }
        refresh_moby_spatial_bounds(moby);
        list++;
    }
}
