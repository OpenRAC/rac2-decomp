#include "common.h"
#include "pal_units.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/particles.h"
#include "game/audio.h"
#include "moby_classes.h"
#include "structs/moby.h"

#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/pad.h"
#include "enums/item_id.h"
typedef struct TetherState TetherState;
struct TetherState {
    int unknown00;
    float speed;
    int unknown08[2];
    int timer;
    Moby *attached;
    float inputX, inputY;
    int unknown20;
    Moby *leftFin, *rightFin;
    int sound;
    int unknown30[5];
    float hover;
    float targetSpeed;
    int camera;
};
typedef struct {
    Vec4 direction;
    Moby *owner;
    u32 flags;
    u8 kind, response;
    u16 objectClass;
    float power;
    int mode;
} DamageRecord;
typedef struct {
    int unknown00[6];
    Moby *hit;
    int mesh;
    Vec4 position, unknown30, normal, edgeStart, edgeEnd, tail;
} CollisionResult;
extern int g_visibomb_phase_flag, g_cinematic_phase_flag, g_active_tether_object, g_hero_locked_flag;
extern int g_visibomb_missile_active __attribute__((sda)), g_pad_device_idle_flag __attribute__((sda));
extern float g_visibomb_pitch_scale __attribute__((sda)), g_visibomb_min_speed __attribute__((sda)), g_visibomb_max_speed __attribute__((sda));
extern float g_visibomb_target_speed_blend __attribute__((sda)), g_visibomb_speed_blend __attribute__((sda));
extern CollisionResult g_collision_result;
extern Vec4 g_cam_follow_matrix;
extern int g_area_hit_targets[];
extern void level_start_timed_object_once_pal(void);
extern void tether_release(Moby *, TetherState *), level_restore_lighting(Moby *, int), tether_attach_to_parent_pal(Moby *, TetherState *);
extern int cam_follow_update_target_pal(Moby *, Moby *);
extern int moby_find_accepting_table_object(Vec4 *);
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int,
                         float, float, float, float, int, float, int, int, int, int, int);
extern int coll_process_hit(float, void *, int, Moby *, int);
extern void tether_spawn_impact_effects_pal(Moby *, int);
extern float PH_DF3;

/* Updates the flying tether's steering, sweep collision, impact burst and attached pieces. */
void visibomb_missile_update_pal(Moby *actor) {
    Vec4 previous, blast, blast_normal, velocity, contact_edge, scratch;
    DamageRecord damage;
    TetherState *state = actor->pvars;
    Moby *mount, *ignore;
    VoicePoolRow *sound;
    float desired_speed, angle, turn, height, roll, yaw;
    Vec4 *fin;
    int timer, player_hit = 0, i, hits;
    blast.q = 0; blast_normal.q = 0;
    blast.f[2] = PAL_SPEED(PER_SEC(8)); blast_normal.f[2] = 1;
    g_visibomb_phase_flag = 1; g_visibomb_missile_active = 1;
    level_start_timed_object_once_pal(); g_cinematic_phase_flag = 1; ForceClaimNotice(6, 0, 1);
    timer = --state->timer;
    if (timer < -82 || g_hero.state.current == HERO_STATE_HURT || g_hero.state.current == HERO_STATE_DYING || g_hero.state.current == HERO_STATE_STAND_STILL ||
        g_hero.state.control_mode == HERO_MODE_FALL || g_hero.state.control_mode == HERO_MODE_JUMP || g_hero.state.control_mode == HERO_MODE_LEDGE || g_hero.state.control_mode > 12 ||
        g_hero.state.control_mode == HERO_MODE_HURT || g_hero.state.control_mode == HERO_MODE_PUSHBACK || g_hero.state.control_mode == HERO_MODE_SLIDE || g_hero.state.control_mode == HERO_MODE_GLIDE ||
        g_hero.state.current == HERO_STATE_APPROACH_TARGET_POSE || !g_hero.grounded_frames ||
        ((mount = g_hero.ground_moby) && (mount->oclass == 0x13E || mount->oclass == MOBY_CLASS_TELEPORTER)) || g_pad_device_idle_flag) {
        tether_release(actor, state); return;
    }
    if (timer < 0) {
        if (g_active_tether_object) { tether_release(actor, state); g_hero.move_lock_timer = 10; return; }
        if (state->attached) cam_follow_update_target_pal(state->attached, actor);
        level_restore_lighting(actor, 0); tether_attach_to_parent_pal(actor, state); return;
    }
    desired_speed = g_visibomb_min_speed * PAL_SPEED(PER_SEC(1));
    if (g_pad_state.held & PAD_CROSS) desired_speed = g_visibomb_max_speed * PAL_SPEED(PER_SEC(1));
    state->targetSpeed += (desired_speed - state->targetSpeed) * g_visibomb_target_speed_blend;
    state->speed += (state->targetSpeed - state->speed) * g_visibomb_speed_blend;
    if (state->speed > g_visibomb_max_speed * PAL_SPEED(PER_SEC(1))) state->speed = g_visibomb_max_speed * PAL_SPEED(PER_SEC(1));
    snd_set_voice_pitch_bend(state->sound, FloatToInt((state->targetSpeed - (g_visibomb_min_speed * PAL_SPEED(PER_SEC(1))) /
                      (g_visibomb_max_speed * PAL_SPEED(PER_SEC(1)) - g_visibomb_min_speed * PAL_SPEED(PER_SEC(1)))) * g_visibomb_pitch_scale));
    if ((u32)(state->timer - 1) < 0x9BF) {
        float stick_x = g_hero.stick_x, stick_y = g_hero.stick_y;
        state->inputX += (stick_x - state->inputX) * PAL_SPEED(0.1f);
        state->inputY += (stick_y - state->inputY) * PAL_SPEED(0.1f);
        if (g_hero_locked_flag) {
            actor->rot[0] = (state->inputX - actor->rot[0]) * PAL_SPEED(0.06f);
            actor->rot[1] = state->inputY * PAL_SPEED(0.012271847f);
            actor->rot[2] = state->inputX * PAL_SPEED(0.012271847f);
            if (math_fabs(actor->rot[2]) > 0.00001f) {
                math_build_axis_angle_quat(&scratch, actor->rot_rows[2], -actor->rot[2]);
                vec_rotate_by_quaternion(actor->rot_rows[0], actor->rot_rows[0], &scratch); vec_rotate_by_quaternion(actor->rot_rows[1], actor->rot_rows[1], &scratch);
            }
            if (math_fabs(actor->rot[1]) > 0.00001f) {
                math_build_axis_angle_quat(&scratch, actor->rot_rows[1], -actor->rot[1]);
                vec_rotate_by_quaternion(actor->rot_rows[0], actor->rot_rows[0], &scratch); vec_rotate_by_quaternion(actor->rot_rows[2], actor->rot_rows[2], &scratch);
            }
            if (math_fabs(actor->rot[0]) > 0.00001f) {
                math_build_axis_angle_quat(&scratch, actor->rot_rows[0], actor->rot[0]);
                vec_rotate_by_quaternion(actor->rot_rows[1], actor->rot_rows[1], &scratch); vec_rotate_by_quaternion(actor->rot_rows[2], actor->rot_rows[2], &scratch);
            }
            part_steer_effect_direction(state->camera, actor->rot_rows[0], 0);
        } else {
            actor->rot[0] += (state->inputX - actor->rot[0]) * PAL_SPEED(0.06f);
            angle = fast_subtract_rotations(actor->rot[1], state->inputY * PAL_SPEED(0.012271847f));
            actor->rot[1] = angle;
            if (angle >= (PI / 2)) actor->rot[1] = 1.5697963f;
            else if (angle <= -(PI / 2)) actor->rot[1] = -1.5697963f;
            actor->rot[2] = fast_subtract_rotations(actor->rot[2], state->inputX * PAL_SPEED(0.012271847f));
            part_queue_ground_shadow(actor, 0.2f);
        }
    }
    if (g_hero_locked_flag) FastVecScale(&velocity, actor->rot_rows[0], state->speed);
    else vec_build_spherical_offset(velocity.f, state->speed, actor->rot[2], -actor->rot[1]);
    qcopy(&previous, actor->position);
    FastVecAdd(actor->position, actor->position, velocity.f); vec_transform_or_copy(actor->position, actor->position);
    if (state->timer >= 0x993) {
        height = coll_probe_ground_height_below(actor->position, 0, 0.5f) + state->hover;
        if (actor->position[2] < height && (!g_collision_result.hit ||
            (g_collision_result.hit->pclass && *(s16 *)((char *)g_collision_result.hit->pclass + 0x46) == 5))) {
            turn = fast_arc_tan(state->speed, ApproachValue(&actor->position[2], height, 0.120000005f));
            if (turn > PAL_SPEED(PER_SEC(DEG(90)))) turn = PAL_SPEED(PER_SEC(DEG(90)));
            actor->rot[1] -= turn;
        }
    }
    if (actor->position[0] < 4.5f || actor->position[0] > 1018.5f || actor->position[1] < 4.5f ||
        actor->position[1] > 1018.5f || actor->position[2] < 4.5f || actor->position[2] > 1018.5f) {
        tether_release(actor, state); return;
    }
    tether_attach_to_parent_pal(actor, state);
    build_axis_rotation_quaternion(state->leftFin->position, 1,
                  -(state->inputY * 0.5f + math_fabs(state->inputX * PER_SEC(20)) + (state->inputX - actor->rot[0]) * 1.1f) * 0.7f);
    fin = state->rightFin->position;
    roll = (state->inputY * 0.5f + math_fabs(state->inputX * PER_SEC(20)));
    build_axis_rotation_quaternion(fin, 1, ((state->inputX - actor->rot[0]) * 1.1f - roll) * 0.7f);
    damage.flags = 0x830000; damage.direction.q = (VecQuad)velocity.q; damage.owner = actor;
    damage.mode = 1; damage.power = (&g_weapon_l00_table[g_item_slot_to_record[ITEM_VISIBOMB]])->damage;
    vec_set_length_xy(&damage.direction, &damage.direction, 1);
    damage.kind = 3; damage.direction.f[3] = 5627.925f;
    damage.objectClass = actor->oclass; damage.direction.f[2] = 1; damage.response = 2;
    ignore = actor;
    if (state->timer > 0x99C) ignore = (void *)g_hero.moby;
    if (moby_find_accepting_table_object(actor->position)) {
        actor->command = 2;
        qcopy(&contact_edge, &g_cam_follow_matrix);
        scratch.q = 0; scratch.f[2] = 1; scratch.f[3] = 1;
        reflect_vector(&blast, &velocity, &scratch); vec_scale_to_length(&blast, &blast, PAL_SPEED(PER_SEC(2)));
        vec_scale_to_length(&blast_normal, &scratch, 1);
        if (state->sound != -1) {
            sound = VOICE_ROW(state->sound);
            if (sound->voice.moby == actor && sound->voice.state) snd_stop_voice(state->sound);
        }
        state->sound = -1;
    } else if (CollLine(&previous, actor->position, 0, ignore, &damage)) {
        Moby *hit = g_collision_result.hit;
        if (hit) {
            if (hit == g_hero.moby) player_hit = 1;
            actor->command = 2;
            qcopy(actor->position, &g_collision_result.position);
            FastVecSub(&contact_edge, &g_collision_result.edgeStart, &g_collision_result.edgeEnd);
            vec_scale_to_length(&contact_edge, &contact_edge, 1);
            reflect_vector(&blast, &velocity, &g_collision_result.normal); vec_scale_to_length(&blast, &blast, PAL_SPEED(PER_SEC(2)));
            vec_scale_to_length(&blast_normal, &g_collision_result.normal, 1);
            if (state->sound != -1) {
                sound = VOICE_ROW(state->sound);
                if (sound->voice.moby == actor && sound->voice.state) snd_stop_voice(state->sound);
            }
            state->sound = -1;
        } else if (g_collision_result.mesh > 0) {
            actor->command = 1; qcopy(actor->position, &g_collision_result.position);
            FastVecSub(&contact_edge, &g_collision_result.edgeStart, &g_collision_result.edgeEnd);
            vec_scale_to_length(&contact_edge, &contact_edge, 1);
            reflect_vector(&blast, &velocity, &g_collision_result.normal); vec_scale_to_length(&blast, &blast, PAL_SPEED(PER_SEC(2)));
            vec_scale_to_length(&blast_normal, &g_collision_result.normal, 1);
            if (state->sound != -1) {
                sound = VOICE_ROW(state->sound);
                if (sound->voice.moby == actor && sound->voice.state) snd_stop_voice(state->sound);
            }
            state->sound = -1;
        }
    } else if (!state->timer) { tether_release(actor, state); return; }
after_rebound:
    if (state->timer < 0x992 && (g_pad_state.pressed & PAD_CIRCLE)) {
        actor->command = 1;
        if (state->sound != -1) {
            sound = VOICE_ROW(state->sound);
            if (sound->voice.moby == actor && sound->voice.state) snd_stop_voice(state->sound);
        }
        state->sound = -1;
    }
    if (actor->command) {
        if (!player_hit) {
            SpawnExplosionEffects_pal(actor, &blast, 0, 0, 0, 10, 3, 16, 4, 2, 0, 1, 1, 20, 1, 1, -1, 0, 0x810001);
            hits = coll_process_hit(4, actor->position, 16, actor, 0);
            scratch.q = (VecQuad)*(VecQuad *)actor->position;
            moby_queue_knockback_for_nodes(actor, &scratch, g_area_hit_targets, hits, 0, 0x830000, 3, 2,
                          (&g_weapon_l00_table[g_item_slot_to_record[ITEM_VISIBOMB]])->damage, 1, 1);
        }
        actor->flags |= 1; state->speed = PAL_SPEED(0.02f);
        state->inputX *= 0.01f;
        if (state->timer >= 0x9AC) state->timer = -83;
        else state->timer = -1;
        qcopy(&scratch, actor->position);
        for (i = 4; i >= 0; --i) {
            qcopy(actor->position, &scratch); vec_add_random_offset(actor->position, 1.5f); tether_spawn_impact_effects_pal(actor, 1);
            qcopy(actor->position, &scratch);
        }
        velocity.f[0] = 0; actor->command = 0;
    }
    if (state->attached) cam_follow_update_target_pal(state->attached, actor);
    if (!g_hero_locked_flag) return;
    gravity_get_up_direction(actor->position, actor->rot_rows[2], 1);
    FastVecCross(&scratch, actor->rot_rows[0], actor->rot_rows[2]); vec_scale_to_length(actor->rot_rows[1], &scratch, 1);
    FastVecCross(actor->rot_rows[2], actor->rot_rows[1], actor->rot_rows[0]);
    actor->rot_rows[0][3] = actor->rot_rows[1][3] = actor->rot_rows[2][3] = 0;
}
