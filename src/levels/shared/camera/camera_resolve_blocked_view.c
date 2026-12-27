#include "common.h"
#include "structs/hero.h"
#include "structs/collision.h"
#include "vector_math.h"
#include "game/hero.h"
#include "game/camera.h"


/* Camera_ResolveBlockedView needs -G8 (it reads g_spherical_world_l01 through $gp), so it has this unit of its own.
   Its counterpart in RAC1 is Camera_ResolveBlockedView (src/overlays/l02_aridia/hero_movement.c). */


extern CollisionHit g_collision_hit_l01;
extern int g_spherical_world_l01 MACRO_ADDR;

extern int coll_test_point(float, void *, int, struct Moby *);
extern int coll_capsule(float, void *, int, struct Moby *, float);
extern int coll_process_triangles(void *, float);

/* Moves the hero by this frame's offset and resolves it against the collision up to eight
   times, taking each hit's position, normal and point. Returns 1 when the hero did not move
   much further than its radius, else -1; for mode 0xF the excess is clamped to 512 a side
   and put back along the offset. */
int Camera_ResolveBlockedView(int arg)
{
    float old[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    int steep, i, hit;

    if (g_hero.collision_off_frames)
        return 1;
    qcopy(old, g_hero.motion.pos);
    vec_clear_128(offset);
    if (g_hero.path_constrain_pending) {
        hero_check_timed_condition();
        g_hero.path_constrain_pending = 0;
    }
    steep = 0;
    if (FastVecDot((&g_hero.rot_matrix[8]), g_hero.gravity_dir) > -0.92f)
        steep = 1;
    if (g_hero.state.control_mode != HERO_MODE_SWIM) {
        if (g_hero.gravity_mode || g_hero.ground_tilt_timer || steep) {
            if (g_hero.vehicle_mode == HERO_AS_GIANT_CLANK)
                cam_offset_point_in_view_space(offset, offset, 5.0f);
            else if (g_hero.gravity_mode == HERO_GRAVITY_OPPOSITE_GROUND_NORMAL || g_hero.ground_tilt_timer)
                hero_build_relative_point(offset, 0, 0.0f, 0.0f, 0.6f);
            else if (g_spherical_world_l01)
                cam_offset_point_in_view_space(offset, offset, 0.77f);
            else
                hero_build_relative_point(offset, 0, 0.0f, 0.0f, g_hero.capsule_bottom);
        } else {
            offset[2] = g_hero.capsule_bottom;
        }
    }
    FastVecAdd(g_hero.motion.pos, g_hero.motion.pos, offset);
    for (i = 0; i < 8; i++) {
        HeroMotion *pos;

        if (g_hero.gravity_mode || steep) {
            pos = (&g_hero.motion);
            hit = coll_test_point(g_hero.capsule_radius, pos, 0x324, g_hero.moby);
            if (!g_hero.triangles_off_timer)
                hit |= coll_process_triangles(pos, g_hero.capsule_radius);
        } else {
            float h = g_hero.capsule_top - g_hero.capsule_bottom;

            if (h < 0.05f)
                h = 0.05f;
            pos = (&g_hero.motion);
            hit = coll_capsule(g_hero.capsule_radius, pos, 0x324, g_hero.moby, h);
            if (!g_hero.triangles_off_timer)
                hit |= coll_process_triangles(pos, g_hero.capsule_radius);
        }
        if (!hit)
            break;
        qcopy(g_hero.motion.pos, g_collision_hit_l01.pushed.f);
        qcopy(g_hero.wall_contact_normal, g_collision_hit_l01.normal.f);
        qcopy(g_hero.wall_contact_point, g_collision_hit_l01.point.f);
        g_hero.wall_hit = 1;
        g_hero.coll_hit_moby = g_collision_hit_l01.moby;
    }
    FastVecSub(g_hero.motion.pos, g_hero.motion.pos, offset);
    FastVecSub(delta, g_hero.motion.pos, old);
    {
        float length = FastVecLength(delta);

        if (g_hero.capsule_radius * 1.5f < length) {
            if (arg == 0xF) {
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
    }
    return 1;
}
