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

typedef struct TargetVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0x48];
    /* 0x60 */ void *unk_60;
    /* 0x64 */ u8 pad_64[0xC];
    /* 0x70 */ s16 seg;
} TargetVars;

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
void target_update_moving_on_path_pal(Moby *moby) {
    TargetVars *vars = moby->pvars;
    int *path = vars->unk_60;
    float range = (float)*path;
    float step = vars->unk_14;
    int seg = vars->seg;
    float rate = g_target_spin_rate * PAL_SPEED(DEG_PER_SEC(1));
    unsigned short *q;
    Moby *target;
    MovingTargetVars *targetVars;
    float prev;
    float h;

    q = (unsigned short *)g_moby_group_lists_l02[moby->group];
    while (moby->group != MOBY_NO_GROUP && moby->group <= g_moby_group_count_l02 && q != 0 &&
           ((q != 0 && (short)q[-1] >= 0) || q == (unsigned short *)g_moby_group_lists_l02[moby->group])) {
        target = &g_moby_pool_start_l02[*q & 0x7FFF];
        if (target == 0)
            break;
        targetVars = target->pvars;
        prev = target->rot[2];
        h = targetVars->height + targetVars->bob_height * FastSin(targetVars->bob_angle);
        if (range <= h)
            h -= range;
        else if (h < 0.0f)
            h += range;
        path_sample_position(path, seg, target->position, target->rot, 0, h);
        targetVars->swing_angle = FastAddRotations(targetVars->swing_angle, targetVars->swing_speed);
        target->position[2] += FastSin(targetVars->swing_angle);
        targetVars->height += step;
        if (range <= targetVars->height)
            targetVars->height -= range;
        targetVars->bob_angle = FastAddRotations(targetVars->bob_angle, targetVars->bob_speed);
        if (moby_get_hit(target, 0x4010000, 0) != 0) {
            if (target->in_view != 0) {
                Vec4 dir;
                float pos[4] __attribute__((aligned(16)));

                ((Moby *)target)->in_view = 0;
                ((Moby *)target)->flags |= 1;
                ((Moby *)target)->collision = 0;
                g_destroyed_target_count++;
                part_explode_object_into_pieces_pal(target, g_explode_piece_params_a, g_explode_piece_params_b, g_explode_piece_params_c, 0x3F, 2,
                                  g_explode_color, 0, 0xFFFF, 0xFF, 0);
                dir.q = 0;
                dir.f[2] = 0.060000002f;
                moby_compute_local_point(target, pos, 0.0f, 0.0f, 0.0f);
                if (target->oclass == MOBY_CLASS_LAMP_CONTROLLER_7)
                    PlayMobySound(0, 0, target);
                if (target->oclass == MOBY_CLASS_LAMP_CONTROLLER_9)
                    PlayMobySound(0, 0, target);
                if (target->oclass == MOBY_CLASS_LAMP_CONTROLLER_3)
                    PlayMobySound(1, 0, target);
                if (target->oclass == MOBY_CLASS_LAMP_CONTROLLER_2)
                    PlayMobySound(1, 0, target);
                SpawnExplosionEffects_pal(target, 0.0f, &dir, 0.0f, pos, 5.0f, 0x23, 2.5f, 8, 0x10, 0.0f, 3.0f, -1,
                              15.0f, 1, 10, -1, 0, 0x810001);
            }
        }
        target->hit_slot = MOBY_NO_HIT;
        if (target->in_view != 0) {
            if ((target->flags ^ 1) & 1) {
                h = -fast_subtract_rotations(target->rot[2], prev) * 50.0f;
                if (DEG(45) < h)
                    h = DEG(45);
                if (h < -DEG(45))
                    h = -DEG(45);
                ApproachValue(target->rot, h, rate);
                if (targetVars->is_hit != 0)
                    update_lamp_glow_effects_pal(target);
                blinking_lamp_update_pal(target);
            }
        }
        refresh_moby_spatial_bounds(target);
        q++;
    }
}
