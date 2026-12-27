#include "common.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "pvars/synthenoid.h"
#include "structs/voice.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/particles.h"
#include "vector_math.h"

#include "enums/level.h"
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/weapons.h"
extern int g_current_game_mode_l00 __attribute__((sda));
extern int g_synthenoid_fade_frames __attribute__((sda));
extern int g_synthenoid_state_value __attribute__((sda));
extern unsigned char g_kilonoid_weapon_index[];
extern int g_current_map_index __attribute__((sda));
extern int g_spherical_world_l00[] MACRO_ADDR;
extern int g_turret_target_moby_l00 __attribute__((sda));
extern int g_synthenoid_slots[4] __attribute__((sda));
extern int g_synthenoid_id_min __attribute__((sda)), g_synthenoid_id_max __attribute__((sda));
extern float g_synthenoid_random_offset __attribute__((sda)), g_synthenoid_scale_min __attribute__((sda));
extern float g_synthenoid_scale_max __attribute__((sda)), g_synthenoid_effect_size __attribute__((sda));
extern int g_synthenoid_color_alpha __attribute__((sda));
extern char *kilonoid_spawn(void *, void *);
extern void anim_start_blended_pal(void *, int, int,int);
extern void synthenoid_update_movement_pal_2_l00(void *, void *);
extern void synthenoid_fire_homing_shot_pal(void *, void *);
extern void synthenoid_emit_exhaust_pal(void *, void *);
extern void math_blend_vector_sine_ease(void *, void *,void *, float);
extern void *part_spawn_ground_effect(void *, int, int,int, int, void *, int,float, float,float);

/* Update the three object states, emit fading particles, and orient the object
 * from the camera basis and its three stored angles. */
void synthenoid_update_pal(Moby *object)
{
    Vec4 vector, matrix;
    SynthenoidVars *vars;
    VoicePoolRow *entry;
    Moby *camera;
    float angle;

    if (!object)
        return;
    vars = object->pvars;
    if (!vars)
        return;
    if (g_current_game_mode_l00) {
        vars->is_hidden = 1;
        object->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        return;
    }
    if (vars->is_hidden == 1)
        object->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
    if (g_weapon_table_l00[g_kilonoid_weapon_index[0]].level &&
        object->state != 2 && kilonoid_spawn(g_hero.moby, object->position)) {
        qzero(vars->velocity);
        vars->fade_frames = g_synthenoid_fade_frames;
        if (vars->sound_slot != -1) {
            entry = VOICE_ROW(vars->sound_slot);
            if (entry->voice.moby == object && entry->voice.state)
                snd_stop_voice(vars->sound_slot);
        }
        vars->sound_slot = -1;
        PlayMobySound(2, 0, object);
        object->state = 2;
        return;
    }
    object->scale += (object->pclass->scale - object->scale) * 0.1f;
    switch (object->state) {
    case 0: {
        VoicePoolRow *entry;

        qzero(vars->goal);
        /* Velocity is disjoint from the scalar state fields written next. */
        qzero_nc(vars->velocity);
        vars->stuck_frames = 0;
        vars->fade_frames = 0;
        if (object->next_seq)
            anim_start_blended_pal(object, 0, 0, 8);
        object->update_dist = 255;
        object->draw_dist = 255;
        vars->shots = 0;
        vars->turn_velocity[0] = 0;
        vars->unk_2C = PAL_FRAMES(g_synthenoid_state_value);
        qcopy(vars->hero_position, g_hero.motion.pos);
        entry = VOICE_ROW(vars->sound_slot);
        if (entry->voice.moby != object || !entry->voice.state) {
            vars->sound_slot = -1;
            if (((VoicePoolRow *)((char *)&g_sound_state - sizeof(SoundVoice)))->voice.moby != object ||
                !((VoicePoolRow *)((char *)&g_sound_state - sizeof(SoundVoice)))->voice.state)
                vars->sound_slot = PlayMobySound(1, 4, object);
        }
        qzero(vars->velocity);
        vars->wobble_angle_a = math_random_angle();
        vars->wobble_angle_b = math_random_angle();
        vars->bob_angle = math_random_angle();
        vars->bob_height = 0;
        object->state = 1;
        break;
    }
    case 1: {
        VoicePoolRow *entry;

        if ((object->anim_flags & MOBY_ANIM_ENDED) && object->next_seq != 1)
            anim_start_blended_pal(object, 1, 0, 10);
        entry = VOICE_ROW(vars->sound_slot);
        if (entry->voice.moby != object || !entry->voice.state) {
            vars->sound_slot = -1;
            if (((VoicePoolRow *)((char *)&g_sound_state - sizeof(SoundVoice)))->voice.moby != object ||
                !((VoicePoolRow *)((char *)&g_sound_state - sizeof(SoundVoice)))->voice.state)
                vars->sound_slot = PlayMobySound(1, 4, object);
        }
        if (g_hero.state.current != HERO_STATE_BOUNCE_JUMP &&
            vec_dist_squared(vars->hero_position, g_hero.motion.pos) > 400.0f) {
            if (g_current_map_index == LEVEL_SIBERIUS && g_hero.ground_moby &&
                g_hero.ground_moby->oclass == MOBY_CLASS_SIBERIUS_SHIP) {
                FastVecSub(&vector, g_hero.motion.pos, vars->hero_position);
                FastVecAdd(object->position, object->position, &vector);
            } else {
                if (vars->sound_slot != -1) {
                    VoicePoolRow *entry = VOICE_ROW(vars->sound_slot);
                    if (entry->voice.moby == object && entry->voice.state)
                        snd_stop_voice(vars->sound_slot);
                }
                vars->sound_slot = -1;
                object->alpha = 128;
                /* These scalar writes do not access the velocity vector. */
                qzero_nc(vars->velocity);
                object->flags &= ~MOBY_BLENDS_ADD;
                if (vars->slot != -1)
                    g_synthenoid_slots[vars->slot] = 0;
                DeleteMoby(object);
                return;
            }
        }
        qcopy(vars->hero_position, g_hero.motion.pos);
        if (vars->fade_frames >= 18 && (object->anim_flags & MOBY_ANIM_ENDED)) {
            if (object->next_seq != 1)
                anim_start_blended_pal(object, 1, 0, PAL_FRAMES(math_random_int_range(7, 12)));
            object->anim_speed = math_random_float_range(0.95f, 1.05f);
        }
        if (vars->shots < vars->max_shots && g_hero.state.control_mode != 22 &&
            g_hero.state.control_mode != HERO_MODE_DYING && !g_hero.vehicle_mode) {
            synthenoid_compute_orbit_point(object, vars);
            synthenoid_update_movement_pal_2_l00(object, vars);
        } else {
            qzero(vars->velocity);
            vars->fade_frames = g_synthenoid_fade_frames;
            if (vars->sound_slot != -1) {
                VoicePoolRow *entry = VOICE_ROW(vars->sound_slot);
                if (entry->voice.moby == object && entry->voice.state)
                    snd_stop_voice(vars->sound_slot);
            }
            vars->sound_slot = -1;
            PlayMobySound(2, 0, object);
            object->state = 2;
        }
        synthenoid_fire_homing_shot_pal(object, vars);
        break;
    }
    case 2:
        if (vars->sound_slot != -1) {
            VoicePoolRow *entry = VOICE_ROW(vars->sound_slot);
            if (entry->voice.moby == object && entry->voice.state)
                snd_stop_voice(vars->sound_slot);
        }
        vars->sound_slot = -1;
        if (fast_dec_word_timer(&vars->fade_frames)) {
            if (vars->sound_slot != -1) {
                VoicePoolRow *entry = VOICE_ROW(vars->sound_slot);
                if (entry->voice.moby == object && entry->voice.state)
                    snd_stop_voice(vars->sound_slot);
            }
            vars->sound_slot = -1;
            object->alpha = 128;
            qzero(vars->velocity);
            object->flags &= ~MOBY_BLENDS_ADD;
            if (vars->slot != -1)
                g_synthenoid_slots[vars->slot] = 0;
            DeleteMoby(object);
            return;
        }
        matrix.q = 0;
        qcopy(&vector, object->position);
        vec_add_random_offset(&vector, g_synthenoid_random_offset);
        {
            int red = (rand() + 0x30) & 0x3F;
            int green = (rand() + 0x20) & 0x3F;
            int blue = rand() & 0x2F;
            int color;
            int direction;
            int id;
            float scale;

            red |= green << 8;
            red |= blue << 16;
            color = red | (g_synthenoid_color_alpha << 24);
            direction = rand() % 2;
            if (vars->fade_frames & 1)
                direction = -direction;
            id = math_random_int_range(g_synthenoid_id_min, g_synthenoid_id_max);
            scale = math_random_float_range(g_synthenoid_scale_min, g_synthenoid_scale_max);
            part_spawn_ground_effect(&vector, id, color, 2, direction, &matrix, 0,
                          scale, 0.001f, g_synthenoid_effect_size * PAL_ACCEL(PER_SEC_SQ(1)));
        }
        object->flags |= MOBY_BLENDS_ADD;
        object->alpha -= 128 / g_synthenoid_fade_frames;
        object->rot[2] = FastAddRotations(object->rot[2], PAL_SPEED(PER_SEC(DEG(1440))));
        break;
    }
    if (object->state) {
        if (!g_turret_target_moby_l00) {
            if (g_hero.state.current == HERO_STATE_GRIND) {
                FastVecAdd(object->position, object->position, g_hero.motion.resolved_velocity);
            } else {
                FastVecAdd(&vector, object->position, g_hero.motion.platform_carry);
                math_blend_vector_sine_ease(object->position, object->position, &vector, 0.4f);
                lerp_vector(object->position, object->position, &vector, 0.625f);
            }
        }
        vec_transform_or_copy(object->position, object->position);
        if (!g_spherical_world_l00[0])
            part_queue_ground_shadow(object, 0.3f);
        synthenoid_emit_exhaust_pal(object, vars);
    }
    camera = g_hero.moby;
    qcopy(object->rot_rows[0], camera->rot_rows[0]);
    qcopy(object->rot_rows[1], camera->rot_rows[1]);
    qcopy(object->rot_rows[2], camera->rot_rows[2]);
    if (g_hero.state.control_mode == HERO_MODE_GRIND) {
        qcopy(object->rot_rows[0], camera->rot_rows[1]);
        FastVecScale(object->rot_rows[1], camera->rot_rows[0], -1.0f);
    }
    angle = object->rot[2];
    if (math_fabs(angle) > 0.00001f) {
        math_build_axis_angle_quat(&vector, object->rot_rows[2], angle);
        vec_rotate_by_quaternion(object->rot_rows[0], object->rot_rows[0], &vector);
        vec_rotate_by_quaternion(object->rot_rows[1], object->rot_rows[1], &vector);
    }
    angle = object->rot[1];
    if (math_fabs(angle) > 0.00001f) {
        math_build_axis_angle_quat(&vector, object->rot_rows[1], angle);
        vec_rotate_by_quaternion(object->rot_rows[0], object->rot_rows[0], &vector);
        vec_rotate_by_quaternion(object->rot_rows[2], object->rot_rows[2], &vector);
    }
    angle = object->rot[0];
    if (math_fabs(angle) > 0.00001f) {
        math_build_axis_angle_quat(&vector, object->rot_rows[0], angle);
        vec_rotate_by_quaternion(object->rot_rows[1], object->rot_rows[1], &vector);
        vec_rotate_by_quaternion(object->rot_rows[2], object->rot_rows[2], &vector);
    }
    object->rot_rows[0][3] = object->rot_rows[1][3] = object->rot_rows[2][3] = 0.0f;
}
