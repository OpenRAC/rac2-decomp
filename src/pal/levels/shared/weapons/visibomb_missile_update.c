#include "include_asm.h"

#include "common.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/pad.h"
#include "enums/item_id.h"
typedef struct TetherState TetherState;
typedef struct {
    u8 pad00[0x10];
    Vec4 position;
    u8 pad20[4];
    struct { u8 pad00[0x46]; s16 kind; } *owner;
    u8 pad28[0xC];
    u16 flags;
    u8 pad36[0x32];
    TetherState *state;
    u8 pad6C[0x3E];
    s16 objectClass;
    u8 padAC[0x10];
    u8 hit;
    u8 padBD[3];
    Vec4 right, up, forward;
    float pitch, yaw, roll;
} Moby;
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
extern PadState g_pad_state;
extern SoundVoices g_sound_state;
extern u8 g_item_slot_to_record[];
extern int g_visibomb_phase_flag, g_cinematic_phase_flag, g_active_tether_object, g_hero_locked_flag;
extern int g_visibomb_missile_active __attribute__((sda)), g_pad_device_idle_flag __attribute__((sda));
extern float g_visibomb_pitch_scale __attribute__((sda)), g_visibomb_min_speed __attribute__((sda)), g_visibomb_max_speed __attribute__((sda));
extern float g_visibomb_target_speed_blend __attribute__((sda)), g_visibomb_speed_blend __attribute__((sda));
extern CollisionResult g_collision_result;
extern Vec4 g_cam_follow_matrix;
extern WeaponRow g_weapon_l00_table[];
extern int g_area_hit_targets[];
extern void level_start_timed_object_once_pal(void);
extern int ForceClaimNotice(int, void *, int);
extern void tether_release(Moby *, TetherState *), level_restore_lighting(Moby *, int), tether_attach_to_parent_pal(Moby *, TetherState *);
extern int cam_follow_update_target_pal(Moby *, Moby *);
extern int FloatToInt(float), snd_set_voice_pitch_bend(int, int);
extern float math_fabs(float), fast_subtract_rotations(float, float), coll_probe_ground_height_below(void *, int, float), ApproachValue(float *, float, float), fast_arc_tan(float, float);
extern void math_build_axis_angle_quat(void *, void *, float), vec_rotate_by_quaternion(void *, void *, void *), part_steer_effect_direction(int, void *, void *), part_queue_ground_shadow(Moby *, float);
extern void FastVecScale(void *, void *, float), vec_build_spherical_offset(float *, float, float, float), FastVecAdd(void *, void *, void *), vec_transform_or_copy(void *, void *);
extern void build_axis_rotation_quaternion(void *, int, float), vec_set_length_xy(void *, void *, float);
extern int moby_find_accepting_table_object(Vec4 *), CollLine(void *, void *, int, Moby *, DamageRecord *);
extern void FastVecSub(void *, void *, void *), vec_scale_to_length(void *, void *, float), reflect_vector(void *, void *, void *), snd_stop_voice(int);
extern void SpawnExplosionEffects_pal(void *, void *, void *, float, float, int, int, int,
                         float, float, float, float, int, float, int, int, int, int, int);
extern int coll_process_hit(float, void *, int, Moby *, int);
extern void moby_queue_knockback_for_nodes(void *, Vec4 *, int *, int, int, int, int, int, float, float, float);
extern void vec_add_random_offset(float *, float), tether_spawn_impact_effects_pal(Moby *, int), gravity_get_up_direction(Vec4 *, Vec4 *, int), FastVecCross(void *, void *, void *);
extern float PH_DF3;

/* Updates the flying tether's steering, sweep collision, impact burst and attached pieces. */
void visibomb_missile_update_pal(Moby *actor) {
    Vec4 previous, blast, blast_normal, velocity, contact_edge, scratch;
    DamageRecord damage;
    TetherState *state = actor->state;
    Moby *mount, *ignore;
    VoicePoolRow *sound;
    float desired_speed, angle, turn, height, roll, yaw;
    Vec4 *fin;
    int timer, player_hit = 0, i, hits;
    blast.q = 0; blast_normal.q = 0;
    blast.f[2] = 0.16000001f; blast_normal.f[2] = 1;
    g_visibomb_phase_flag = 1; g_visibomb_missile_active = 1;
    level_start_timed_object_once_pal(); g_cinematic_phase_flag = 1; ForceClaimNotice(6, 0, 1);
    timer = --state->timer;
    if (timer < -82 || g_hero.state.current == HERO_STATE_HURT || g_hero.state.current == HERO_STATE_DYING || g_hero.state.current == HERO_STATE_STAND_STILL ||
        g_hero.state.control_mode == HERO_MODE_FALL || g_hero.state.control_mode == HERO_MODE_JUMP || g_hero.state.control_mode == HERO_MODE_LEDGE || g_hero.state.control_mode > 12 ||
        g_hero.state.control_mode == HERO_MODE_HURT || g_hero.state.control_mode == HERO_MODE_PUSHBACK || g_hero.state.control_mode == HERO_MODE_SLIDE || g_hero.state.control_mode == HERO_MODE_GLIDE ||
        g_hero.state.current == HERO_STATE_APPROACH_TARGET_POSE || !g_hero.grounded_frames ||
        ((mount = (void *)g_hero.ground_moby) && (mount->objectClass == 0x13E || mount->objectClass == 0x46F)) || g_pad_device_idle_flag) {
        tether_release(actor, state); return;
    }
    if (timer < 0) {
        if (g_active_tether_object) { tether_release(actor, state); g_hero.move_lock_timer = 10; return; }
        if (state->attached) cam_follow_update_target_pal(state->attached, actor);
        level_restore_lighting(actor, 0); tether_attach_to_parent_pal(actor, state); return;
    }
    desired_speed = g_visibomb_min_speed * 0.020000001f;
    if (g_pad_state.held & PAD_CROSS) desired_speed = g_visibomb_max_speed * 0.020000001f;
    state->targetSpeed += (desired_speed - state->targetSpeed) * g_visibomb_target_speed_blend;
    state->speed += (state->targetSpeed - state->speed) * g_visibomb_speed_blend;
    if (state->speed > g_visibomb_max_speed * 0.020000001f) state->speed = g_visibomb_max_speed * 0.020000001f;
    snd_set_voice_pitch_bend(state->sound, FloatToInt((state->targetSpeed - (g_visibomb_min_speed * 0.020000001f) /
                      (g_visibomb_max_speed * 0.020000001f - g_visibomb_min_speed * 0.020000001f)) * g_visibomb_pitch_scale));
    if ((u32)(state->timer - 1) < 0x9BF) {
        float stick_x = g_hero.stick_x, stick_y = g_hero.stick_y;
        state->inputX += (stick_x - state->inputX) * 0.120000005f;
        state->inputY += (stick_y - state->inputY) * 0.120000005f;
        if (g_hero_locked_flag) {
            actor->pitch = (state->inputX - actor->pitch) * 0.072000004f;
            actor->yaw = state->inputY * 0.014726217f;
            actor->roll = state->inputX * 0.014726217f;
            if (math_fabs(actor->roll) > 0.00001f) {
                math_build_axis_angle_quat(&scratch, &actor->forward, -actor->roll);
                vec_rotate_by_quaternion(&actor->right, &actor->right, &scratch); vec_rotate_by_quaternion(&actor->up, &actor->up, &scratch);
            }
            if (math_fabs(actor->yaw) > 0.00001f) {
                math_build_axis_angle_quat(&scratch, &actor->up, -actor->yaw);
                vec_rotate_by_quaternion(&actor->right, &actor->right, &scratch); vec_rotate_by_quaternion(&actor->forward, &actor->forward, &scratch);
            }
            if (math_fabs(actor->pitch) > 0.00001f) {
                math_build_axis_angle_quat(&scratch, &actor->right, actor->pitch);
                vec_rotate_by_quaternion(&actor->up, &actor->up, &scratch); vec_rotate_by_quaternion(&actor->forward, &actor->forward, &scratch);
            }
            part_steer_effect_direction(state->camera, &actor->right, 0);
        } else {
            actor->pitch += (state->inputX - actor->pitch) * 0.072000004f;
            angle = fast_subtract_rotations(actor->yaw, state->inputY * 0.014726217f);
            actor->yaw = angle;
            if (angle >= 1.5707964f) actor->yaw = 1.5697963f;
            else if (angle <= -1.5707964f) actor->yaw = -1.5697963f;
            actor->roll = fast_subtract_rotations(actor->roll, state->inputX * 0.014726217f);
            part_queue_ground_shadow(actor, 0.2f);
        }
    }
    if (g_hero_locked_flag) FastVecScale(&velocity, &actor->right, state->speed);
    else vec_build_spherical_offset(velocity.f, state->speed, actor->roll, -actor->yaw);
    qcopy(&previous, &actor->position);
    FastVecAdd(&actor->position, &actor->position, velocity.f); vec_transform_or_copy(&actor->position, &actor->position);
    if (state->timer >= 0x993) {
        height = coll_probe_ground_height_below(&actor->position, 0, 0.5f) + state->hover;
        if (actor->position.f[2] < height && (!g_collision_result.hit ||
            (g_collision_result.hit->owner && g_collision_result.hit->owner->kind == 5))) {
            turn = fast_arc_tan(state->speed, ApproachValue(&actor->position.f[2], height, 0.120000005f));
            if (turn > 0.031415932f) turn = 0.031415932f;
            actor->yaw -= turn;
        }
    }
    if (actor->position.f[0] < 4.5f || actor->position.f[0] > 1018.5f || actor->position.f[1] < 4.5f ||
        actor->position.f[1] > 1018.5f || actor->position.f[2] < 4.5f || actor->position.f[2] > 1018.5f) {
        tether_release(actor, state); return;
    }
    tether_attach_to_parent_pal(actor, state);
    build_axis_rotation_quaternion(&state->leftFin->position, 1,
                  -(state->inputY * 0.5f + math_fabs(state->inputX * 0.33333334f) + (state->inputX - actor->pitch) * 1.1f) * 0.7f);
    fin = &state->rightFin->position;
    roll = (state->inputY * 0.5f + math_fabs(state->inputX * 0.33333334f));
    build_axis_rotation_quaternion(fin, 1, ((state->inputX - actor->pitch) * 1.1f - roll) * 0.7f);
    damage.flags = 0x830000; damage.direction.q = (VecQuad)velocity.q; damage.owner = actor;
    damage.mode = 1; damage.power = (&g_weapon_l00_table[g_item_slot_to_record[ITEM_VISIBOMB]])->damage;
    vec_set_length_xy(&damage.direction, &damage.direction, 1);
    damage.kind = 3; damage.direction.f[3] = 5627.925f;
    damage.objectClass = actor->objectClass; damage.direction.f[2] = 1; damage.response = 2;
    ignore = actor;
    if (state->timer > 0x99C) ignore = (void *)g_hero.moby;
    if (moby_find_accepting_table_object(&actor->position)) {
        actor->hit = 2;
        qcopy(&contact_edge, &g_cam_follow_matrix);
        scratch.q = 0; scratch.f[2] = 1; scratch.f[3] = 1;
        reflect_vector(&blast, &velocity, &scratch); vec_scale_to_length(&blast, &blast, 0.040000003f);
        vec_scale_to_length(&blast_normal, &scratch, 1);
        if (state->sound != -1) {
            sound = VOICE_ROW(state->sound);
            if (sound->voice.moby == actor && sound->voice.state) snd_stop_voice(state->sound);
        }
        state->sound = -1;
    } else if (CollLine(&previous, &actor->position, 0, ignore, &damage)) {
        CollisionResult *col = &g_collision_result;
        Moby *hit = col->hit;
        if (hit) {
            if (hit == (void *)g_hero.moby) player_hit = 1;
            actor->hit = 2;
            qcopy(&actor->position, &col->position);
            FastVecSub(&contact_edge, &col->edgeStart, &col->edgeEnd);
            vec_scale_to_length(&contact_edge, &contact_edge, 1);
            reflect_vector(&blast, &velocity, &col->normal); vec_scale_to_length(&blast, &blast, 0.040000003f);
            vec_scale_to_length(&blast_normal, &col->normal, 1);
            if (state->sound != -1) {
                sound = VOICE_ROW(state->sound);
                if (sound->voice.moby == actor && sound->voice.state) snd_stop_voice(state->sound);
            }
            state->sound = -1;
        } else if (col->mesh > 0) {
            actor->hit = 1; qcopy(&actor->position, &col->position);
            FastVecSub(&contact_edge, &col->edgeStart, &col->edgeEnd);
            vec_scale_to_length(&contact_edge, &contact_edge, 1);
            reflect_vector(&blast, &velocity, &col->normal); vec_scale_to_length(&blast, &blast, 0.040000003f);
            vec_scale_to_length(&blast_normal, &col->normal, 1);
            if (state->sound != -1) {
                sound = VOICE_ROW(state->sound);
                if (sound->voice.moby == actor && sound->voice.state) snd_stop_voice(state->sound);
            }
            state->sound = -1;
        }
    } else if (!state->timer) { tether_release(actor, state); return; }
after_rebound:
    if (state->timer < 0x992 && (g_pad_state.pressed & PAD_CIRCLE)) {
        actor->hit = 1;
        if (state->sound != -1) {
            sound = VOICE_ROW(state->sound);
            if (sound->voice.moby == actor && sound->voice.state) snd_stop_voice(state->sound);
        }
        state->sound = -1;
    }
    if (actor->hit) {
        if (!player_hit) {
            SpawnExplosionEffects_pal(actor, &blast, 0, 0, 0, 10, 3, 16, 4, 2, 0, 1, 1, 20, 1, 1, -1, 0, 0x810001);
            hits = coll_process_hit(4, &actor->position, 16, actor, 0);
            scratch.q = (VecQuad)actor->position.q;
            moby_queue_knockback_for_nodes(actor, &scratch, g_area_hit_targets, hits, 0, 0x830000, 3, 2,
                          (&g_weapon_l00_table[g_item_slot_to_record[ITEM_VISIBOMB]])->damage, 1, 1);
        }
        actor->flags |= 1; state->speed = 0.024f;
        state->inputX *= 0.01f;
        if (state->timer >= 0x9AC) state->timer = -83;
        else state->timer = -1;
        qcopy(&scratch, &actor->position);
        for (i = 4; i >= 0; --i) {
            qcopy(&actor->position, &scratch); vec_add_random_offset(actor->position.f, 1.5f); tether_spawn_impact_effects_pal(actor, 1);
            qcopy(&actor->position, &scratch);
        }
        velocity.f[0] = 0; actor->hit = 0;
    }
    if (state->attached) cam_follow_update_target_pal(state->attached, actor);
    if (!g_hero_locked_flag) return;
    gravity_get_up_direction(&actor->position, &actor->forward, 1);
    FastVecCross(&scratch, &actor->right, &actor->forward); vec_scale_to_length(&actor->up, &scratch, 1);
    FastVecCross(&actor->forward, &actor->up, &actor->right);
    actor->right.f[3] = actor->up.f[3] = actor->forward.f[3] = 0;
}
