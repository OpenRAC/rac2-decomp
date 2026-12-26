#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"
#include "globals/moby_definition_entry.h"
#include "structs/collision.h"
#include "structs/camera.h"

typedef struct {
    char pad[0x18];
    char *hit;
    int count;
    Vec4 point, position;
} CameraCollision;

extern MobyDefinitionEntry *g_moby_definition_table;
extern Moby *g_moby_l04_pool;
extern float g_cam_offset_x __attribute__((sda));
extern float g_cam_offset_y __attribute__((sda));
extern float g_cam_offset_z __attribute__((sda));
extern float g_cam_smoothing __attribute__((sda));
extern int g_cam_side_flip __attribute__((sda));
extern int g_cam_boost_timer __attribute__((sda));
extern float g_cam_boost_zoom __attribute__((sda));
extern CollisionHit g_probe_hit;
/* Smooth a player-relative camera offset, then resolve movement collisions.
 * Debug line labels preserve the horizontal scaling division's padding. */
void UpdatePlayerRelativeCameraPosition(Camera *obj) {
    Vec4 old, offset, negative, projection, axis, center, velocity, rotated, delta;
    Moby *entry;
    char *state;
    Moby *hit;
    Vec4 *motion;
    float scale;
    float smoothing;
    old.q = (VecQuad)*(VecQuad *)obj->pos;
    entry = (char *)&g_moby_l04_pool[*(int *)(g_moby_definition_table[obj->def_index].definition + 0x60)];
    state = entry->pvars;
    smoothing = g_cam_smoothing;
    motion = (Vec4 *)(obj->state_buf + 0x70);
    offset.f[0] = g_cam_offset_x;
    offset.f[1] = g_cam_offset_y;
    offset.f[2] = g_cam_offset_z;
    offset.f[3] = 1.0f;
    if (entry->state == 3) {
        offset.f[0] += offset.f[0];
        if (g_cam_side_flip) offset.f[0] = -offset.f[0];
        g_cam_boost_timer = -1;
        offset.f[2] *= 1.5f;
    } else {
        if (g_cam_boost_timer == -1 && (*(int *)(state + 0x278) > 0 || *(int *)(state + 0x338) > 0)) g_cam_boost_timer = 90;
        if (*(int *)(state + 0x278) <= 0 && *(int *)(state + 0x338) <= 0) g_cam_boost_timer = -1;
    }
    FastVecScale(&negative, ((Hero *)&g_hero), -1.0f);
    qcopy(&center, (Vec4 *)g_hero.motion.pos);
    velocity.q = 0;
    velocity.f[2] = 1.0f;
    velocity.f[3] = 1.0f;
    qcopy(&axis, &velocity);
    FastVecCross(&projection, &negative, &velocity);
    vec_scale_to_length(&projection, &projection, 1.0f);
    FastVecCross(&negative, &axis, &projection);
    transform_vector(&rotated, &offset, &negative);
    FastVecSub(&delta, &rotated, (Vec4 *)g_hero.motion.pos);
    lerp_vector(motion, motion, &delta, smoothing);
    velocity.q = (VecQuad)motion->q;
    if (g_cam_boost_timer > 0) {
        if (g_cam_boost_timer >= 76) ApproachValue(&g_cam_boost_zoom, 1.0f, 0.0416666679f);
        else ApproachValue(&g_cam_boost_zoom, 0.0f, 0.0125000011f);
        if (g_cam_boost_zoom > 0) {
            scale = vec_length_xy(&velocity);
            scale = (scale + g_cam_boost_zoom) / scale;
            velocity.f[0] *= scale;
            velocity.f[1] *= scale;
        }
        fast_dec_word_timer(&g_cam_boost_timer);
    }
    FastVecAdd(obj->pos, (Vec4 *)g_hero.motion.pos, &velocity);
    if (CollLine(&old, obj->pos, 4, 0, 0)) {
        hit = g_probe_hit.moby;
        if (!hit || (hit->oclass != MOBY_CLASS_ENEMY_HOVERBIKE && hit->oclass != 0xBBC /* moby class 3004 */ && hit->oclass != 0xA1F /* moby class 2591 */)) {
            FastVecSub(&rotated, (CameraCollision *)&g_probe_hit.point, &old);
            FastVecScale(&velocity, &rotated, 0.95f);
            FastVecAdd(obj->pos, &old, &velocity);
        }
    }
    if (CollLine((Vec4 *)g_hero.motion.pos, obj->pos, 2, 0, 0)) {
        hit = g_probe_hit.moby;
        if (!hit || (hit->oclass != MOBY_CLASS_ENEMY_HOVERBIKE && hit->oclass != 0xBBC /* moby class 3004 */ && hit->oclass != 0xA1F /* moby class 2591 */)) {
            FastVecSub(&rotated, (CameraCollision *)&g_probe_hit.point, (Vec4 *)g_hero.motion.pos);
            FastVecScale(&velocity, &rotated, 0.95f);
            FastVecAdd(obj->pos, (Vec4 *)g_hero.motion.pos, &velocity);
        }
    }
    if (coll_test_point(obj->pos, 4, 0, 0.15f)) {
        hit = g_probe_hit.moby;
        if (!hit || (hit->oclass != MOBY_CLASS_ENEMY_HOVERBIKE && hit->oclass != 0xBBC /* moby class 3004 */)) *(VecQuad *)obj->pos = (VecQuad)g_probe_hit.pushed.q;
    }
}
