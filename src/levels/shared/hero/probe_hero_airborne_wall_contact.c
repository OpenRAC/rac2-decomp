/* Related hero layout and prediction flow adapted from OpenRAC/rac1-decomp
 * src/overlays/shared/hero_idle_and_animation.c (GPL-3.0). */

#include "common.h"
#include "structs/hero.h"

typedef int Quadword __attribute__((mode(TI)));
typedef union { Quadword q; float f[4]; } Vector;
typedef struct { float x; float y; float z; } ContactVector3;
typedef struct {
    unsigned char pad0[0x18];
    unsigned char *object;
    unsigned char pad1c[4];
    Vector point;
    unsigned char pad30[0x10];
    Vector normal;
} WallContactHit;
extern WallContactHit g_collision_result;
extern float cam_get_view_space_height(char *);
extern void cam_set_view_space_height(Quadword *, Quadword *, float);
extern void cam_set_view_space_vector_length(char *, int, float);
extern void hero_apply_mode_transform_reversed(ContactVector3 *, ContactVector3 *, float);
extern void FastVecAdd(void *, void *, void *);
extern int hero_find_ledge_grab(void *, void *, void *);
extern int hero_test_reach_blend(float *, float, float);
extern char *moby_get_private_value_2(unsigned char *);
/* EE argument banks: a0 = output, a1 = flag, f12/f13/f14 = scale/angle/height.
 * The floating arguments retain their order independently of the integer bank. */
extern void hero_build_relative_offset(float *output, float scale, float angle, float height, int flag);
extern int CollLine(void *, void *, unsigned int, void *, void *);
extern int GetCollHitMaterial(void);
extern float cam_get_view_space_angle(void *);
extern void transform_vector(void *, void *, void *);
extern float fast_arc_tan(float, float);
extern float FastDiffRots(float, float);
extern float vec_distance_xy(void *, void *);
/* Predict the next ledge contact, then validate the two obstruction probes. */
void ProbeHeroAirborneWallContact(void)
{
    Vector predicted, probeEnd, localNormal;
    unsigned char *state;
    int contact;
    int ticks;
    float steps;
    float height, distance, angle, limit;

    if (g_hero.ground_distance < 0.4f) return;
    if (cam_get_view_space_height((char *)&g_hero + 0xF0) < -0.3333333432674408f || g_hero.gravity_mode) return;
    if (g_hero.ledge_found) {
        g_hero.wall_jump_window = 0;
        return;
    }
    qcopy(&predicted, g_hero.motion.pos);
    ticks = 20;
    qcopy(&probeEnd, g_hero.motion.displacement);
    steps = (float)ticks;
    cam_set_view_space_height(&probeEnd.q, &probeEnd.q, 0.0f);
    cam_set_view_space_vector_length((char *)&probeEnd, (int)&probeEnd, steps);
    FastVecAdd(&predicted, &predicted, &probeEnd);
    distance = cam_get_view_space_height(g_hero.motion.velocity);
    distance = distance * steps - g_hero.jump_gravity * steps * steps * 0.5f;
    hero_apply_mode_transform_reversed((ContactVector3 *)&predicted,
                     (ContactVector3 *)&predicted, distance);
    if (hero_find_ledge_grab(&predicted, g_hero.motion.rot, 0)) {
        g_hero.wall_jump_window = 0;
        g_hero.ledge_ahead_timer = 0x16;
        return;
    }
    if (!hero_test_reach_blend(0, 0.3f, 1.0f)) return;
    state = 0;
    if (g_collision_result.object) state = (unsigned char *)moby_get_private_value_2(g_collision_result.object);
    height = 1.7f;
    if (state && (*(unsigned int *)(state + 0x3C) & 0x20)) height = 0.5f;
    else if (g_hero.state.current != HERO_STATE_WALL_JUMP && (!g_hero.wall_is_moby || g_hero.wall_is_crate)) height = 3.0f;
    hero_build_relative_offset(predicted.f, 0.0f, 0.0f, height, 1);
    hero_build_relative_offset(probeEnd.f, g_hero.capsule_radius + 1.4f, 0.0f, height, 1);
    if (!CollLine(&predicted, &probeEnd, 2, 0, 0)) return;
    contact = GetCollHitMaterial();
    if (contact == 10 || contact == 12) return;
    g_hero.unk_294 = g_collision_result.object;
    angle = cam_get_view_space_angle(&g_collision_result.normal);
    if (angle < 1.3089970350265503f) return;
    transform_vector(&localNormal, &g_collision_result.normal, g_hero.inv_rot_matrix);
    angle = fast_arc_tan(localNormal.f[0], localNormal.f[1]);
    angle = FastDiffRots(angle, 3.1415927410125732f);
    if (0.8726646900177002f < angle) return;
    limit = g_hero.state.current == HERO_STATE_WALL_JUMP ? 0.95f : 0.72f;
    hero_build_relative_offset(predicted.f, 0.0f, 0.0f, 0.2f, 1);
    hero_build_relative_offset(probeEnd.f, g_hero.capsule_radius + 1.4f, 0.0f, 0.2f, 1);
    if (!CollLine(&predicted, &probeEnd, 2, 0, 0)) return;
    distance = vec_distance_xy(&g_collision_result.point, &predicted);
    if (limit < distance) return;
    *(Quadword *)g_hero.wall_plane = g_collision_result.normal.q;
    g_hero.wall_plane[3] = fast_arc_tan(g_collision_result.normal.f[0], g_collision_result.normal.f[1]);
    if (g_hero.state.control_mode != HERO_MODE_JUMP && g_hero.state.prev_control_mode != HERO_MODE_JUMP && g_hero.state.prev2_control_mode != HERO_MODE_JUMP) return;
    if (g_hero.wall_jump_used && FastDiffRots(g_hero.wall_jump_plane[3], g_hero.wall_plane[3]) < 2.967060089111328f) return;
    g_hero.low_wall_jumps = 0;
    if (contact == 15) g_hero.low_wall_jumps = 1;
    else if (g_hero.wall_jump_count) return;
    if (g_hero.state.current == HERO_STATE_WALL_JUMP)
        g_hero.wall_jump_window = 7;
    else
        g_hero.wall_jump_window = 6;
}
