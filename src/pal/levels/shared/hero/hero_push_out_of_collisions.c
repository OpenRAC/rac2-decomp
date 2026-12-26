/* hero_push_out_of_collisions_pal, the PAL copy of hero_push_out_of_collisions: the same C. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/hero.h"
#include "game/camera.h"

/* Collision query output; the push-out loop reads position, normal and point. */
typedef struct {
    unsigned char pad_0[0x8];
    void *moby;
    unsigned char pad_c[0x4];
    VecQuad point;
    VecQuad position;
    VecQuad normal;
} CollisionView;

extern unsigned char g_collision_view[];

/* Field names follow RAC1's hero collision step (hero_collision.c). */

extern int g_hero_l16_block_flag __attribute__((sda));

extern int coll_test_point(float, void *, int, void *);
extern int coll_capsule(float, void *, int, void *, float);
extern int coll_process_triangles(void *, float);

/* Same body as hero_process_input_command, with this function's own callees. */

int hero_push_out_of_collisions_pal(int mode)
{
    Vec4A previous;
    Vec4A offset, displacement;
    float extent;
    int facingUp, iteration, hit;

    if (g_hero.collision_off_frames) return 1;
    qcopy(&previous, (VecQuad *)g_hero.motion.pos);
    vec_clear_128(&offset);
    if (g_hero.path_constrain_pending) {
        hero_check_timed_condition();
        g_hero.path_constrain_pending = 0;
    }
    facingUp = 0;
    if (FastVecDot((Vec4A *)&g_hero.rot_matrix[8], (Vec4A *)g_hero.gravity_dir) > -0.92f) facingUp = 1;
    switch (g_hero.state.control_mode) {
    case HERO_MODE_SWIM:
        break;
    case HERO_MODE_GRIND:
        vec_clear_128(&offset);
        offset.z = 0.8f;
        matrix_mul_vec3(&offset, &offset, g_hero.moby->rot_rows);
        break;
    default:
        if (g_hero.gravity_mode || g_hero.ground_tilt_timer || facingUp) {
            if (g_hero.vehicle_mode == HERO_AS_GIANT_CLANK) {
                cam_offset_point_in_view_space((VecQuad *)&offset, (VecQuad *)&offset, 5.0f);
            } else if (g_hero.gravity_mode == HERO_GRAVITY_OPPOSITE_GROUND_NORMAL || g_hero.ground_tilt_timer) {
                hero_build_relative_point(&offset.x, 0, 0.0f, 0.0f, 0.6f);
            } else if (g_hero_l16_block_flag) {
                cam_offset_point_in_view_space((VecQuad *)&offset, (VecQuad *)&offset, 0.77f);
            } else {
                hero_build_relative_point(&offset.x, 0, 0.0f, 0.0f, g_hero.capsule_bottom);
            }
        } else {
            offset.z = g_hero.capsule_bottom;
        }
        break;
    }
    FastVecAdd((VecQuad *)g_hero.motion.pos, (VecQuad *)g_hero.motion.pos, &offset);
    for (iteration = 0; iteration < 8; ++iteration) {
        if (g_hero.state.control_mode == HERO_MODE_SWIM) {
            if (!coll_test_point(0.6f, (VecQuad *)g_hero.motion.pos, 0x24, g_hero.moby)) break;
        } else if (g_hero.state.control_mode == HERO_MODE_GRIND) {
            if (!coll_test_point(0.54f, (VecQuad *)g_hero.motion.pos, 0x24, g_hero.moby)) break;
        } else {
            Hero *player = (((Hero *)&g_hero));
            if (player->gravity_mode || facingUp) {
                hit = coll_test_point(player->capsule_radius, player->motion.pos, 0x24, player->moby);
                if (!player->triangles_off_timer)
                    hit |= coll_process_triangles(player->motion.pos, player->capsule_radius);
                if (!hit) break;
            } else {
                extent = player->capsule_top - player->capsule_bottom;
                if (extent < 0.05f) extent = 0.05f;
                hit = coll_capsule(player->capsule_radius, player->motion.pos, 0x24,
                                        player->moby, extent);
                if (!player->triangles_off_timer)
                    hit |= coll_process_triangles(player->motion.pos, player->capsule_radius);
                if (!hit) break;
            }
        }
        qcopy((VecQuad *)g_hero.motion.pos, &((CollisionView *)g_collision_view)->position);
        qcopy((VecQuad *)g_hero.wall_contact_normal, &((CollisionView *)g_collision_view)->normal);
        qcopy((VecQuad *)g_hero.wall_contact_point, &((CollisionView *)g_collision_view)->point);
        g_hero.wall_hit = 1;
        g_hero.coll_hit_moby = ((CollisionView *)g_collision_view)->moby;
    }
    FastVecSub((VecQuad *)g_hero.motion.pos, (VecQuad *)g_hero.motion.pos, &offset);
    FastVecSub(&displacement, (VecQuad *)g_hero.motion.pos, &previous);
    if (FastVecLength(&displacement) > g_hero.capsule_radius * 1.5f) {
        if (mode == 15) {
            if (displacement.x > 512.0f) displacement.x = 512.0f;
            else if (displacement.x < -512.0f) displacement.x = -512.0f;
            if (displacement.y > 512.0f) displacement.y = 512.0f;
            else if (displacement.y < -512.0f) displacement.y = -512.0f;
            if (displacement.z > 512.0f) displacement.z = 512.0f;
            else if (displacement.z < -512.0f) displacement.z = -512.0f;
            vec_scale_to_length(&displacement, &displacement, g_hero.capsule_radius);
            FastVecAdd((VecQuad *)g_hero.motion.pos, &previous, &displacement);
        }
        return -1;
    }
    return 1;
}
