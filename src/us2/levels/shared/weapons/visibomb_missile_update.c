#include "common.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "units.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/audio.h"
#include "game/collision.h"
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
    float input_x, input_y;
    int unknown20;
    Moby *left_fin, *right_fin;
    int sound;
    int unknown30[5];
    float hover;
    float target_speed;
    int camera;
};
typedef struct {
    Vec4 direction;
    Moby *owner;
    u32 flags;
    u8 kind, response;
    u16 object_class;
    float power;
    int mode;
} DamageRecord;
extern int g_occl_fallback_mode_l00, g_cinematic_phase_flag, g_turret_target_moby_l00, g_spherical_world_l00;
extern int g_visibomb_missile_active __attribute__((sda)), g_pad_device_idle_flag __attribute__((sda));
extern float g_visibomb_pitch_scale __attribute__((sda)), g_visibomb_min_speed __attribute__((sda)), g_visibomb_max_speed __attribute__((sda));
extern float g_visibomb_target_speed_blend __attribute__((sda)), g_visibomb_speed_blend __attribute__((sda));
extern CollisionHit g_collision_hit_l00;
extern CameraSystem g_camera_l00;
extern int g_nearby_mobys_l00[];
extern void tether_release(Moby *, TetherState *), level_restore_lighting(Moby *, int), visibomb_place_flame(Moby *, TetherState *);
extern int cam_follow_update_target_us2(Moby *, Moby *);
extern int moby_find_accepting_table_object(Vec4 *);
extern int coll_process_hit(float, void *, int, Moby *, int);
extern void visibomb_spawn_explosion(Moby *, int);
extern float ref_US2_L00_00392CE0_01;

/* Moves the Visibomb missile each frame (US2 copy of visibomb_missile_update): steers it from the stick, sweeps for hits, bursts on impact and drives the attached fins. */
void visibomb_missile_update_us2(Moby *missile) {
    Vec4 prev_position, blast, blast_normal, velocity, contact_edge, temp;
    DamageRecord damage;
    TetherState *state = missile->pvars;
    Moby *mount, *ignore;
    VoicePoolRow *sound;
    float desired_speed, angle, turn, height, roll, yaw;
    Vec4 *fin;
    int timer, player_hit = 0, i, hits;
    blast.q = 0; blast_normal.q = 0;
    blast.f[2] = PER_SEC(8); blast_normal.f[2] = 1;
    g_occl_fallback_mode_l00 = 1; g_visibomb_missile_active = 1;
    level_start_timed_object_once(); g_cinematic_phase_flag = 1; ForceClaimNotice(6, 0, 1);
    timer = --state->timer;
    if (timer < -99 || g_hero.state.current == HERO_STATE_HURT || g_hero.state.current == HERO_STATE_DYING || g_hero.state.current == HERO_STATE_STAND_STILL ||
        g_hero.state.control_mode == HERO_MODE_FALL || g_hero.state.control_mode == HERO_MODE_JUMP || g_hero.state.control_mode == HERO_MODE_LEDGE || g_hero.state.control_mode > 12 ||
        g_hero.state.control_mode == HERO_MODE_HURT || g_hero.state.control_mode == HERO_MODE_PUSHBACK || g_hero.state.control_mode == HERO_MODE_SLIDE || g_hero.state.control_mode == HERO_MODE_GLIDE ||
        g_hero.state.current == HERO_STATE_APPROACH_TARGET_POSE || ref_US2_L00_00392CE0_01 > 0.0f || !g_hero.grounded_frames ||
        ((mount = g_hero.ground_moby) && (mount->oclass == MOBY_CLASS_TELEPORTER_3 || mount->oclass == MOBY_CLASS_TELEPORTER)) || g_pad_device_idle_flag) {
        tether_release(missile, state); return;
    }
    if (timer < 0) {
        if (g_turret_target_moby_l00) { tether_release(missile, state); g_hero.move_lock_timer = 12; return; }
        if (state->attached) cam_follow_update_target_us2(state->attached, missile);
        level_restore_lighting(missile, 0); visibomb_place_flame(missile, state); return;
    }
    desired_speed = g_visibomb_min_speed * PER_SEC(1);
    if (g_pad_state.held & PAD_CROSS) desired_speed = g_visibomb_max_speed * PER_SEC(1);
    state->target_speed += (desired_speed - state->target_speed) * g_visibomb_target_speed_blend;
    state->speed += (state->target_speed - state->speed) * g_visibomb_speed_blend;
    if (state->speed > g_visibomb_max_speed * PER_SEC(1)) state->speed = g_visibomb_max_speed * PER_SEC(1);
    snd_set_voice_pitch_bend(state->sound, FloatToInt((state->target_speed - (g_visibomb_min_speed * PER_SEC(1)) /
                      (g_visibomb_max_speed * PER_SEC(1) - g_visibomb_min_speed * PER_SEC(1))) * g_visibomb_pitch_scale));
    if ((u32)(state->timer - 1) < 0xBB2) {
        float stick_x = g_hero.stick_x, stick_y = g_hero.stick_y;
        state->input_x += (stick_x - state->input_x) * 0.1f;
        state->input_y += (stick_y - state->input_y) * 0.1f;
        if (g_spherical_world_l00) {
            missile->rot[0] = (state->input_x - missile->rot[0]) * 0.06f;
            missile->rot[1] = state->input_y * 0.012271847f;
            missile->rot[2] = state->input_x * 0.012271847f;
            if (math_fabs(missile->rot[2]) > 0.00001f) {
                math_build_axis_angle_quat(&temp, missile->rot_rows[2], -missile->rot[2]);
                vec_rotate_by_quaternion(missile->rot_rows[0], missile->rot_rows[0], &temp); vec_rotate_by_quaternion(missile->rot_rows[1], missile->rot_rows[1], &temp);
            }
            if (math_fabs(missile->rot[1]) > 0.00001f) {
                math_build_axis_angle_quat(&temp, missile->rot_rows[1], -missile->rot[1]);
                vec_rotate_by_quaternion(missile->rot_rows[0], missile->rot_rows[0], &temp); vec_rotate_by_quaternion(missile->rot_rows[2], missile->rot_rows[2], &temp);
            }
            if (math_fabs(missile->rot[0]) > 0.00001f) {
                math_build_axis_angle_quat(&temp, missile->rot_rows[0], missile->rot[0]);
                vec_rotate_by_quaternion(missile->rot_rows[1], missile->rot_rows[1], &temp); vec_rotate_by_quaternion(missile->rot_rows[2], missile->rot_rows[2], &temp);
            }
            part_steer_effect_direction(state->camera, missile->rot_rows[0], 0);
        } else {
            missile->rot[0] += (state->input_x - missile->rot[0]) * 0.06f;
            angle = fast_subtract_rotations(missile->rot[1], state->input_y * 0.012271847f);
            missile->rot[1] = angle;
            if (angle >= PI / 2) missile->rot[1] = 1.5697963f;
            else if (angle <= -(PI / 2)) missile->rot[1] = -1.5697963f;
            missile->rot[2] = fast_subtract_rotations(missile->rot[2], state->input_x * 0.012271847f);
            part_queue_ground_shadow(missile, 0.2f);
        }
    }
    if (g_spherical_world_l00) FastVecScale(&velocity, missile->rot_rows[0], state->speed);
    else vec_build_spherical_offset(velocity.f, state->speed, missile->rot[2], -missile->rot[1]);
    qcopy(&prev_position, missile->position);
    FastVecAdd(missile->position, missile->position, velocity.f); vec_transform_or_copy(missile->position, missile->position);
    if (state->timer >= 0xB7D) {
        height = coll_probe_ground_height_below(missile->position, 0, 0.5f) + state->hover;
        if (missile->position[2] < height && (!(Moby *)g_collision_hit_l00.moby ||
            (((Moby *)g_collision_hit_l00.moby)->pclass && *(s16 *)((char *)((Moby *)g_collision_hit_l00.moby)->pclass + 0x46) == 5))) {
            turn = fast_arc_tan(state->speed, ApproachValue(&missile->position[2], height, PER_SEC(6)));
            if (turn > PER_SEC(DEG(90))) turn = PER_SEC(DEG(90));
            missile->rot[1] -= turn;
        }
    }
    if (missile->position[0] < 4.5f || missile->position[0] > 1018.5f || missile->position[1] < 4.5f ||
        missile->position[1] > 1018.5f || missile->position[2] < 4.5f || missile->position[2] > 1018.5f) {
        tether_release(missile, state); return;
    }
    visibomb_place_flame(missile, state);
    build_axis_rotation_quaternion(state->left_fin->position, 1,
                  -(state->input_y * 0.5f + math_fabs(state->input_x * PER_SEC(20)) + (state->input_x - missile->rot[0]) * 1.1f) * 0.7f);
    fin = state->right_fin->position;
    roll = (state->input_y * 0.5f + math_fabs(state->input_x * PER_SEC(20)));
    build_axis_rotation_quaternion(fin, 1, ((state->input_x - missile->rot[0]) * 1.1f - roll) * 0.7f);
    damage.flags = 0x830000; damage.direction.q = (VecQuad)velocity.q; damage.owner = missile;
    damage.mode = 1; damage.power = (&g_weapon_table_l00[g_item_slot_to_record[ITEM_VISIBOMB]])->damage;
    vec_set_length_xy(&damage.direction, &damage.direction, 1);
    damage.kind = 3; damage.direction.f[3] = 5627.925f;
    damage.object_class = missile->oclass; damage.direction.f[2] = 1; damage.response = 2;
    ignore = missile;
    if (state->timer > 0xB90) ignore = (void *)g_hero.moby;
    if (moby_find_accepting_table_object(missile->position)) {
        missile->command = 2;
        qcopy(&contact_edge, g_camera_l00.matrix[0]);
        temp.q = 0; temp.f[2] = 1; temp.f[3] = 1;
        reflect_vector(&blast, &velocity, &temp); vec_scale_to_length(&blast, &blast, PER_SEC(2));
        vec_scale_to_length(&blast_normal, &temp, 1);
        if (state->sound != -1) {
            sound = VOICE_ROW(state->sound);
            if (sound->voice.moby == missile && sound->voice.state) snd_stop_voice(state->sound);
        }
        state->sound = -1;
    } else if (CollLine(&prev_position, missile->position, 0, ignore, &damage)) {
        Moby *hit = (Moby *)g_collision_hit_l00.moby;
        if (hit) {
            if (hit == g_hero.moby) player_hit = 1;
            missile->command = 2;
            qcopy(missile->position, g_collision_hit_l00.point.i);
            FastVecSub(&contact_edge, g_collision_hit_l00.corner_0.i, g_collision_hit_l00.corner_1.i);
            vec_scale_to_length(&contact_edge, &contact_edge, 1);
            reflect_vector(&blast, &velocity, g_collision_hit_l00.normal.i); vec_scale_to_length(&blast, &blast, PER_SEC(2));
            vec_scale_to_length(&blast_normal, g_collision_hit_l00.normal.i, 1);
            if (state->sound != -1) {
                sound = VOICE_ROW(state->sound);
                if (sound->voice.moby == missile && sound->voice.state) snd_stop_voice(state->sound);
            }
            state->sound = -1;
        } else if (g_collision_hit_l00.surface > 0) {
            missile->command = 1; qcopy(missile->position, g_collision_hit_l00.point.i);
            FastVecSub(&contact_edge, g_collision_hit_l00.corner_0.i, g_collision_hit_l00.corner_1.i);
            vec_scale_to_length(&contact_edge, &contact_edge, 1);
            reflect_vector(&blast, &velocity, g_collision_hit_l00.normal.i); vec_scale_to_length(&blast, &blast, PER_SEC(2));
            vec_scale_to_length(&blast_normal, g_collision_hit_l00.normal.i, 1);
            if (state->sound != -1) {
                sound = VOICE_ROW(state->sound);
                if (sound->voice.moby == missile && sound->voice.state) snd_stop_voice(state->sound);
            }
            state->sound = -1;
        }
    } else if (!state->timer) { tether_release(missile, state); return; }
after_rebound:
    if (state->timer < 0xB7C && (g_pad_state.pressed & PAD_CIRCLE)) {
        missile->command = 1;
        if (state->sound != -1) {
            sound = VOICE_ROW(state->sound);
            if (sound->voice.moby == missile && sound->voice.state) snd_stop_voice(state->sound);
        }
        state->sound = -1;
    }
    if (missile->command) {
        if (!player_hit) {
            SpawnExplosionEffects(missile, &blast, 0, 0, 0, 10, 3, 16, 4, 2, 0, 1, 1, 20, 1, 1, -1, 0, 0x810001);
            hits = coll_process_hit(4, missile->position, 16, missile, 0);
            temp.q = (VecQuad)*(VecQuad *)missile->position;
            moby_queue_knockback_for_nodes(missile, &temp, g_nearby_mobys_l00, hits, 0, 0x830000, 3, 2,
                          (&g_weapon_table_l00[g_item_slot_to_record[ITEM_VISIBOMB]])->damage, 1, 1);
        }
        missile->flags |= 1; state->speed = 0.02f;
        state->input_x *= 0.01f;
        if (state->timer >= 0xB9B) state->timer = -100;
        else state->timer = -1;
        qcopy(&temp, missile->position);
        for (i = 4; i >= 0; --i) {
            qcopy(missile->position, &temp); vec_add_random_offset(missile->position, 1.5f); visibomb_spawn_explosion(missile, 1);
            qcopy(missile->position, &temp);
        }
        velocity.f[0] = 0; missile->command = 0;
    }
    if (state->attached) cam_follow_update_target_us2(state->attached, missile);
    if (!g_spherical_world_l00) return;
    gravity_get_up_direction(missile->position, missile->rot_rows[2], 1);
    FastVecCross(&temp, missile->rot_rows[0], missile->rot_rows[2]); vec_scale_to_length(missile->rot_rows[1], &temp, 1);
    FastVecCross(missile->rot_rows[2], missile->rot_rows[1], missile->rot_rows[0]);
    missile->rot_rows[0][3] = missile->rot_rows[1][3] = missile->rot_rows[2][3] = 0;
}
