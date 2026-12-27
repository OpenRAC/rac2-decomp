#include "common.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/collision.h"
#include "vector_math.h"
#include "moby_classes.h"
#include "globals/moby_definition_entry.h"
#include "structs/collision.h"
#include "structs/camera.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hero/update_player_relative_camera_position.h"

typedef struct {
    /* 0x000 */ u8 pad_000[0x278];
    /* 0x278 */ s32 unk_278;
    /* 0x27C */ u8 pad_27C[0xBC];
    /* 0x338 */ s32 unk_338;
} PlayerRelativeCameraPositionVars;

extern CameraDef *g_camera_defs_l04;
extern Moby *g_moby_pool_start_l04;
extern float g_cam_offset_x __attribute__((sda));
extern float g_cam_offset_y __attribute__((sda));
extern float g_cam_offset_z __attribute__((sda));
extern float g_cam_smoothing __attribute__((sda));
extern int g_cam_side_flip __attribute__((sda));
extern int g_cam_boost_timer __attribute__((sda));
extern float g_cam_boost_zoom __attribute__((sda));
extern CollisionHit g_collision_hit_l04;

/* Smooth a player-relative camera offset, then resolve movement collisions.
 * Debug line labels preserve the horizontal scaling division's padding. */
void UpdatePlayerRelativeCameraPosition_pal(Camera *obj) {
    Vec4 old, offset, negative, projection, axis, center, velocity, rotated, delta;
    Moby *entry;
    PlayerRelativeCameraPositionVars *state;
    Moby *hit;
    Vec4 *motion;
    float scale;
    float smoothing;
    old.q = (VecQuad)*(VecQuad *)obj->pos;
    entry = (char *)&g_moby_pool_start_l04[((RegionCameraInfo *)g_camera_defs_l04[obj->def_index].info)->moby];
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
        if (g_cam_boost_timer == -1 && (state->unk_278 > 0 || state->unk_338 > 0)) g_cam_boost_timer = 75;
        if (state->unk_278 <= 0 && state->unk_338 <= 0) g_cam_boost_timer = -1;
    }
    FastVecScale(&negative, ((Hero *)&g_hero), -1.0f);
    qcopy(&center, g_hero.motion.pos);
    velocity.q = 0;
    velocity.f[2] = 1.0f;
    velocity.f[3] = 1.0f;
    qcopy(&axis, &velocity);
    FastVecCross(&projection, &negative, &velocity);
    vec_scale_to_length(&projection, &projection, 1.0f);
    FastVecCross(&negative, &axis, &projection);
    transform_vector(&rotated, &offset, &negative);
    FastVecSub(&delta, &rotated, g_hero.motion.pos);
    lerp_vector(motion, motion, &delta, smoothing);
    velocity.q = (VecQuad)motion->q;
    if (g_cam_boost_timer > 0) {
        if (g_cam_boost_timer >= 63) ApproachValue(&g_cam_boost_zoom, 1.0f, PAL_SPEED(PER_SEC(2.5f)));
        else ApproachValue(&g_cam_boost_zoom, 0.0f, 0.015000001f);
        if (g_cam_boost_zoom > 0) {
            scale = vec_length_xy(&velocity);
            scale = (scale + g_cam_boost_zoom) / scale;
            velocity.f[0] *= scale;
            velocity.f[1] *= scale;
        }
        fast_dec_word_timer(&g_cam_boost_timer);
    }
    FastVecAdd(obj->pos, g_hero.motion.pos, &velocity);
    if (CollLine(&old, obj->pos, 4, 0, 0)) {
        hit = g_collision_hit_l04.moby;
        if (!hit || (hit->oclass != MOBY_CLASS_ENEMY_HOVERBIKE && hit->oclass != MOBY_CLASS_HOVERBIKE_RACE && hit->oclass != MOBY_CLASS_PATH_FOLLOWER)) {
            FastVecSub(&rotated, &g_collision_hit_l04.point, &old);
            FastVecScale(&velocity, &rotated, 0.95f);
            FastVecAdd(obj->pos, &old, &velocity);
        }
    }
    if (CollLine(g_hero.motion.pos, obj->pos, 2, 0, 0)) {
        hit = g_collision_hit_l04.moby;
        if (!hit || (hit->oclass != MOBY_CLASS_ENEMY_HOVERBIKE && hit->oclass != MOBY_CLASS_HOVERBIKE_RACE && hit->oclass != MOBY_CLASS_PATH_FOLLOWER)) {
            FastVecSub(&rotated, &g_collision_hit_l04.point, g_hero.motion.pos);
            FastVecScale(&velocity, &rotated, 0.95f);
            FastVecAdd(obj->pos, g_hero.motion.pos, &velocity);
        }
    }
    if (coll_test_point(obj->pos, 4, 0, 0.15f)) {
        hit = g_collision_hit_l04.moby;
        if (!hit || (hit->oclass != MOBY_CLASS_ENEMY_HOVERBIKE && hit->oclass != MOBY_CLASS_HOVERBIKE_RACE)) *(VecQuad *)obj->pos = (VecQuad)g_collision_hit_l04.pushed.q;
    }
}
