#include "common.h"
#include "structs/moby.h"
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
typedef struct Object Object;
typedef struct State State;
typedef struct SynthenoidAnim {
    char pad_0[36];
    float scale;
} SynthenoidAnim;
struct State {
    Vec4 vector0;
    Vec4 velocity;
    int timer;
    char pad_24[1];
    u8 count;
    u8 flag;
    s8 slot;
    char pad_28[4];
    int value2c;
    int value30;
    char pad_34[4];
    int index;
    char pad_3c[4];
    int limit;
    char pad_44[2];
    s16 disabled;
    float random0;
    float random1;
    int value50;
    float random2;
    char pad_58[8];
    Vec4 last_position;
};
struct Object {
    char pad_0[16];
    Vec4 position;
    u8 mode;
    char pad_21[2];
    u8 alpha;
    SynthenoidAnim *animation;
    char pad_28[4];
    float scale;
    u8 color;
    char pad_31[1];
    u16 color2;
    u16 flags;
    char pad_36[13];
    u8 anim_id;
    char pad_44[4];
    float anim_speed;
    char pad_4c[20];
    u8 status;
    char pad_61[7];
    State *state;
    char pad_6c[62];
    s16 class_id;
    char pad_ac[20];
    Vec4 axis_x;
    Vec4 axis_y;
    Vec4 axis_z;
    float angle_x;
    float angle_y;
    float angle_z;
};
typedef struct { char pad[0x74]; u8 active; char gap[0x13]; Object *owner; } SynthenoidSlot;
extern int g_current_game_mode_l00 __attribute__((sda));
extern int g_synthenoid_fade_frames __attribute__((sda));
extern int g_synthenoid_state_value __attribute__((sda));
extern unsigned char g_kilonoid_weapon_index[];
extern char g_sound_state[];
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
void synthenoid_update_pal(Object *object)
{
    Vec4 vector, matrix;
    State *state;
    SynthenoidSlot *entry;
    Moby *camera;
    float angle;

    if (!object)
        return;
    state = object->state;
    if (!state)
        return;
    if (g_current_game_mode_l00) {
        state->disabled = 1;
        object->flags |= 0x41;
        return;
    }
    if (state->disabled == 1)
        object->flags &= 0xFFBE;
    if (g_weapon_table_l00[g_kilonoid_weapon_index[0]].level &&
        object->mode != 2 && kilonoid_spawn(g_hero.moby, &object->position)) {
        qzero(&state->velocity);
        state->timer = g_synthenoid_fade_frames;
        if (state->slot != -1) {
            entry = (SynthenoidSlot *)(g_sound_state + state->slot * 112);
            if (entry->owner == object && entry->active)
                snd_stop_voice(state->slot);
        }
        state->slot = -1;
        PlayMobySound(2, 0, object);
        object->mode = 2;
        return;
    }
    object->scale += (object->animation->scale - object->scale) * 0.1f;
    switch (object->mode) {
    case 0: {
        SynthenoidSlot *entry;

        qzero(&state->vector0);
        /* Velocity is disjoint from the scalar state fields written next. */
        qzero_nc(&state->velocity);
        state->flag = 0;
        state->timer = 0;
        if (object->anim_id)
            anim_start_blended_pal(object, 0, 0, 8);
        object->color = 255;
        object->color2 = 255;
        state->count = 0;
        state->value30 = 0;
        state->value2c = PAL_FRAMES(g_synthenoid_state_value);
        qcopy(&state->last_position, g_hero.motion.pos);
        entry = (SynthenoidSlot *)(g_sound_state + state->slot * 112);
        if (entry->owner != object || !entry->active) {
            state->slot = -1;
            if (((SynthenoidSlot *)(g_sound_state - 0x70))->owner != object ||
                !((SynthenoidSlot *)(g_sound_state - 0x70))->active)
                state->slot = PlayMobySound(1, 4, object);
        }
        qzero(&state->velocity);
        state->random0 = math_random_angle();
        state->random1 = math_random_angle();
        state->random2 = math_random_angle();
        state->value50 = 0;
        object->mode = 1;
        break;
    }
    case 1: {
        SynthenoidSlot *entry;

        if ((object->status & 2) && object->anim_id != 1)
            anim_start_blended_pal(object, 1, 0, 10);
        entry = (SynthenoidSlot *)(g_sound_state + state->slot * 112);
        if (entry->owner != object || !entry->active) {
            state->slot = -1;
            if (((SynthenoidSlot *)(g_sound_state - 0x70))->owner != object ||
                !((SynthenoidSlot *)(g_sound_state - 0x70))->active)
                state->slot = PlayMobySound(1, 4, object);
        }
        if (g_hero.state.current != HERO_STATE_BOUNCE_JUMP &&
            vec_dist_squared(&state->last_position, g_hero.motion.pos) > 400.0f) {
            if (g_current_map_index == LEVEL_SIBERIUS && g_hero.ground_moby &&
                (((Object *)g_hero.ground_moby))->class_id == 0x11D9) {
                FastVecSub(&vector, g_hero.motion.pos, &state->last_position);
                FastVecAdd(&object->position, &object->position, &vector);
            } else {
                if (state->slot != -1) {
                    SynthenoidSlot *entry = (SynthenoidSlot *)(g_sound_state + state->slot * 112);
                    if (entry->owner == object && entry->active)
                        snd_stop_voice(state->slot);
                }
                state->slot = -1;
                object->alpha = 128;
                /* These scalar writes do not access the velocity vector. */
                qzero_nc(&state->velocity);
                object->flags &= 0xFDFF;
                if (state->index != -1)
                    g_synthenoid_slots[state->index] = 0;
                DeleteMoby(object);
                return;
            }
        }
        qcopy(&state->last_position, g_hero.motion.pos);
        if (state->timer >= 18 && (object->status & 2)) {
            if (object->anim_id != 1)
                anim_start_blended_pal(object, 1, 0, PAL_FRAMES(math_random_int_range(7, 12)));
            object->anim_speed = math_random_float_range(0.95f, 1.05f);
        }
        if (state->count < state->limit && g_hero.state.control_mode != 22 &&
            g_hero.state.control_mode != HERO_MODE_DYING && !g_hero.vehicle_mode) {
            synthenoid_compute_orbit_point(object, state);
            synthenoid_update_movement_pal_2_l00(object, state);
        } else {
            qzero(&state->velocity);
            state->timer = g_synthenoid_fade_frames;
            if (state->slot != -1) {
                SynthenoidSlot *entry = (SynthenoidSlot *)(g_sound_state + state->slot * 112);
                if (entry->owner == object && entry->active)
                    snd_stop_voice(state->slot);
            }
            state->slot = -1;
            PlayMobySound(2, 0, object);
            object->mode = 2;
        }
        synthenoid_fire_homing_shot_pal(object, state);
        break;
    }
    case 2:
        if (state->slot != -1) {
            SynthenoidSlot *entry = (SynthenoidSlot *)(g_sound_state + state->slot * 112);
            if (entry->owner == object && entry->active)
                snd_stop_voice(state->slot);
        }
        state->slot = -1;
        if (fast_dec_word_timer(&state->timer)) {
            if (state->slot != -1) {
                SynthenoidSlot *entry = (SynthenoidSlot *)(g_sound_state + state->slot * 112);
                if (entry->owner == object && entry->active)
                    snd_stop_voice(state->slot);
            }
            state->slot = -1;
            object->alpha = 128;
            qzero(&state->velocity);
            object->flags &= 0xFDFF;
            if (state->index != -1)
                g_synthenoid_slots[state->index] = 0;
            DeleteMoby(object);
            return;
        }
        matrix.q = 0;
        qcopy(&vector, &object->position);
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
            if (state->timer & 1)
                direction = -direction;
            id = math_random_int_range(g_synthenoid_id_min, g_synthenoid_id_max);
            scale = math_random_float_range(g_synthenoid_scale_min, g_synthenoid_scale_max);
            part_spawn_ground_effect(&vector, id, color, 2, direction, &matrix, 0,
                          scale, 0.001f, g_synthenoid_effect_size * PAL_ACCEL(PER_SEC_SQ(1)));
        }
        object->flags |= 0x200;
        object->alpha -= 128 / g_synthenoid_fade_frames;
        object->angle_z = FastAddRotations(object->angle_z, PAL_SPEED(PER_SEC(DEG(1440))));
        break;
    }
    if (object->mode) {
        if (!g_turret_target_moby_l00) {
            if (g_hero.state.current == HERO_STATE_GRIND) {
                FastVecAdd(&object->position, &object->position, g_hero.motion.resolved_velocity);
            } else {
                FastVecAdd(&vector, &object->position, g_hero.motion.platform_carry);
                math_blend_vector_sine_ease(&object->position, &object->position, &vector, 0.4f);
                lerp_vector(&object->position, &object->position, &vector, 0.625f);
            }
        }
        vec_transform_or_copy(&object->position, &object->position);
        if (!g_spherical_world_l00[0])
            part_queue_ground_shadow(object, 0.3f);
        synthenoid_emit_exhaust_pal(object, state);
    }
    camera = g_hero.moby;
    qcopy(&object->axis_x, camera->rot_rows[0]);
    qcopy(&object->axis_y, camera->rot_rows[1]);
    qcopy(&object->axis_z, camera->rot_rows[2]);
    if (g_hero.state.control_mode == HERO_MODE_GRIND) {
        qcopy(&object->axis_x, camera->rot_rows[1]);
        FastVecScale(&object->axis_y, camera->rot_rows[0], -1.0f);
    }
    angle = object->angle_z;
    if (math_fabs(angle) > 0.00001f) {
        math_build_axis_angle_quat(&vector, &object->axis_z, angle);
        vec_rotate_by_quaternion(&object->axis_x, &object->axis_x, &vector);
        vec_rotate_by_quaternion(&object->axis_y, &object->axis_y, &vector);
    }
    angle = object->angle_y;
    if (math_fabs(angle) > 0.00001f) {
        math_build_axis_angle_quat(&vector, &object->axis_y, angle);
        vec_rotate_by_quaternion(&object->axis_x, &object->axis_x, &vector);
        vec_rotate_by_quaternion(&object->axis_z, &object->axis_z, &vector);
    }
    angle = object->angle_x;
    if (math_fabs(angle) > 0.00001f) {
        math_build_axis_angle_quat(&vector, &object->axis_x, angle);
        vec_rotate_by_quaternion(&object->axis_y, &object->axis_y, &vector);
        vec_rotate_by_quaternion(&object->axis_z, &object->axis_z, &vector);
    }
    object->axis_x.f[3] = object->axis_y.f[3] = object->axis_z.f[3] = 0.0f;
}
