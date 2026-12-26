#include "common.h"
#include "structs/hero.h"


/* -G8 is required for the movement-mode flag at D_001A8FF0. */
extern char g_collision_quad[];
extern int g_hero_height_zone_active MACRO_ADDR;
extern void vec_clear_128(void *);
extern void hero_check_timed_condition(void);
extern float FastVecDot(void *, void *);
extern void cam_offset_point_in_view_space(void *, void *, float);
extern void hero_build_relative_point(void *, int, float, float, float);
extern void FastVecAdd(void *, void *, void *);
/* EE argument banks retain radius/height in F12/F13 and position/mask/object
   in A0/A1/A2. */
extern int coll_test_point(float, void *, int, int);
extern int func_L00_002E0200(float, float, void *, int, int);
extern int coll_process_triangles(float, void *);
extern void FastVecSub(void *, void *, void *);
extern float FastVecLength(void *);
extern void vec_scale_to_length(void *, void *, float);

/* Moves the hero by a step derived from its control mode and pushes it out of
   anything it hits, up to eight times; returns 1 when the net move is small, -1
   when it exceeds the hero's radius (clamping it first when reason is 15). */
int ResolveHeroPositionCollisions(int reason)
{
    float old[4] __attribute__((aligned(16)));
    float move[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    int grounded;
    int n;
    int hit;

    if (g_hero.collision_off_frames)
        return 1;

    qcopy(old, g_hero.motion.pos);
    vec_clear_128(move);
    if (g_hero.path_constrain_pending) {
        hero_check_timed_condition();
        g_hero.path_constrain_pending = 0;
    }

    grounded = 0;
    if (FastVecDot(&g_hero.rot_matrix[8], g_hero.gravity_dir) > -0.92f)
        grounded = 1;

    if (g_hero.state.control_mode != HERO_MODE_SWIM) {
        if (g_hero.gravity_mode || g_hero.ground_tilt_timer || grounded) {
            if (g_hero.vehicle_mode == HERO_AS_GIANT_CLANK) {
                cam_offset_point_in_view_space(move, move, 5.0f);
            } else if (g_hero.gravity_mode == HERO_GRAVITY_OPPOSITE_GROUND_NORMAL || g_hero.ground_tilt_timer) {
                hero_build_relative_point(move, 0, 0.0f, 0.0f, 0.6f);
            } else if (g_hero_height_zone_active) {
                cam_offset_point_in_view_space(move, move, 0.77f);
            } else {
                hero_build_relative_point(move, 0, 0.0f, 0.0f, g_hero.capsule_bottom);
            }
        } else {
            move[2] = g_hero.capsule_bottom;
        }
    }
    FastVecAdd(g_hero.motion.pos, g_hero.motion.pos, move);

    for (n = 0; n < 8; n++) {
        if (g_hero.state.control_mode == HERO_MODE_SWIM) {
            if (!coll_test_point(0.6f, &g_hero.motion, 0x24, (s32)g_hero.moby))
                break;
        } else {
            if (g_hero.gravity_mode || grounded) {
                hit = coll_test_point(g_hero.capsule_radius, &g_hero.motion, 0x24,
                                    (s32)g_hero.moby) |
                      (g_hero.triangles_off_timer ? 0 : coll_process_triangles(g_hero.capsule_radius,
                                                           &g_hero.motion));
            } else {
                float height = g_hero.capsule_top - g_hero.capsule_bottom;

                if (height < 0.05f)
                    height = 0.05f;
                hit = func_L00_002E0200(g_hero.capsule_radius, height, &g_hero.motion, 0x24,
                                        (s32)g_hero.moby) |
                      (g_hero.triangles_off_timer ? 0 : coll_process_triangles(g_hero.capsule_radius,
                                                           &g_hero.motion));
            }
            if (!hit)
                break;
        }

        {
            char *collision = g_collision_quad;

            qcopy(g_hero.motion.pos, collision);
            qcopy(g_hero.wall_contact_normal, collision + 0x10);
            qcopy(g_hero.wall_contact_point, collision - 0x10);
            g_hero.wall_hit = 1;
            *(s32 *)&g_hero.coll_hit_moby = *(s32 *)(collision - 0x18);
        }
    }

    FastVecSub(g_hero.motion.pos, g_hero.motion.pos, move);
    FastVecSub(delta, g_hero.motion.pos, old);
    if (FastVecLength(delta) > g_hero.capsule_radius * 1.5f) {
        if (reason == 15) {
            if (delta[0] > 512.0f)
                delta[0] = 512.0f;
            else if (delta[0] < -512.0f)
                delta[0] = -512.0f;
            if (delta[1] > 512.0f)
                delta[1] = 512.0f;
            else if (delta[1] < -512.0f)
                delta[1] = -512.0f;
            if (delta[2] > 512.0f)
                delta[2] = 512.0f;
            else if (delta[2] < -512.0f)
                delta[2] = -512.0f;
            vec_scale_to_length(delta, delta, g_hero.capsule_radius);
            FastVecAdd(g_hero.motion.pos, old, delta);
        }
        return -1;
    }
    return 1;
}
