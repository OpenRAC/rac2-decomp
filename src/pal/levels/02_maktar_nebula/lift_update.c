/* lift_l02_update_pal, the PAL copy of lift_l02_update: the same C, where rename anim_start_blended becomes anim_start_blended_pal; rename hero_l00_set_move_state becomes hero_l00_set_move_state_pal; rename hero_reset_position_and_direction becomes hero_reset_position_and_direction_pal; rename lift_apply_wobble becomes lift_apply_wobble_pal. */
#include "common.h"
#include "pal_units.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "pvars/maktar_nebula_lift.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/hero.h"
#include "game/moby.h"

extern int flag_set_first_pending(struct Moby *moby);
extern void raise_kernel_trap(void);
extern void scale_vector(void *, void *, float);

typedef struct {
    u8 pad0[0x60];
    s32 launch_nodes[2];
    s32 cameras[2];
    u8 pad70[8];
    s32 flag;
    s32 stops[2];
    s32 sound;
    u8 pad88[8];
    Vec4 position;
    Vec4 rotation;
    u8 padB0[12];
    s32 side;
    u8 padC0[12];
    float speed;
} LiftState;
extern u8 g_moby_group_flags[];
extern u8 g_inventory_have_flags[] __attribute__((sda));
extern s32 g_current_map_index[] MACRO_ADDR;
typedef struct {
    Vec4 axes[3];
    Vec4 position;
    u8 pad40[0x30];
    Vec4 rotation;
} LiftNode;
extern LiftNode *g_matrix_l02_record_table MACRO_ADDR;
extern s32 g_frame_l02_counter[] MACRO_ADDR;
extern float g_grab_highlight_level[] MACRO_ADDR;
extern float g_lift_target_speed __attribute__((sda));
extern float g_lift_accel_step __attribute__((sda));
extern Vec4 g_lift_probe_offset __attribute__((sda));
extern float g_lift_sweep_radius[] MACRO_ADDR;
extern char g_str_lift_distance[];
extern u8 g_camera_l02_position[];
extern void anim_start_blended_pal(void *, s32, s32, s32);
extern double __extendsfdf2(float);
extern void STUB_printf(const char *, ...);
extern int hero_l00_set_move_state_pal(s32, s32);
extern s32 coll_sweep_from_object(void *, void *, u32, float, float, float, s32, s32, s32);
extern float StepAngleTowardTarget(float *, s32, float, float);
extern void hero_reset_position_and_direction_pal(void *, void *, s32, s32);
extern void lift_apply_wobble_pal(u8 *);

/*
 * Move between the two lift poses, coordinating the camera and boarding state.
 * -G16 and the qcopy flags are this unit's own; its gp-relative data does not fit -G8.
 * StepAngleTowardTarget returns a float (it ends by calling math_shortest_angle_delta, like its sibling
 * math_approach_with_velocity): the ignored call_value is what orders the yaw loads.
 */
void lift_l02_update_pal(Moby *object)
{
    Vec4 old_position;
    Vec4 old_rotation;
    Vec4 delta;
    Vec4 point;
    Vec4 aim;
    Vec4 launch;
    Vec4 rotation;
    MaktarNebulaLiftVars *state = object->pvars;
    s32 side;
    float distance;
    float target;
    s32 i;

    qcopy_nc(&old_position, object->position);
    qcopy_nc(&old_rotation, object->rot);
    switch (object->state) {
    case 0: {
        s32 index;
        object->update_dist = 0xFF;
        state->sound = -1;
        if (state->stops[0] == -1 || state->stops[1] == -1) {
            DeleteMoby(object);
            return;
        }
        if (state->launch_nodes[0] == -1 || state->launch_nodes[1] == -1)
            raise_kernel_trap();
        if (state->cameras[0] == -1 || state->cameras[1] == -1)
            raise_kernel_trap();
        if (state->unk_78 != -1) {
            if (g_inventory_have_flags[0x1E]) {
                DeleteMoby(object);
                return;
            }
            object->collision = 0;
            {
                s16 flags = (object->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
                object->flags = flags;
            }
            moby_set_state(object, 4, -1);
        } else
            moby_set_state(object, 1, -1);
        if (object->next_seq != 2)
            anim_start_blended_pal(object, 2, 0, 1);
        index = state->stops[0];
        qcopy_nc(&state->start_position, &g_matrix_l02_record_table[index].position);
        qcopy_nc(&state->start_rotation, &g_matrix_l02_record_table[index].rotation);
        break;
    }
    case 4:
        if (g_moby_group_flags[state->unk_78 + (g_current_map_index[0] << 4)] & 0x80) {
            scale_vector(&delta, object, 0.0009765625f);
            if (fast_bsphere_check(&delta, 64.0f) == -1) {
                s16 flags = (object->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                object->flags = flags;
                object->collision = object->pclass->collision;
                moby_set_state(object, 1, -1);
            }
        }
        break;
    case 1: {
        LiftNode *record;
        if (state->unk_78 != -1 && g_inventory_have_flags[0x1E]) {
            DeleteMoby(object);
            return;
        }
        if (g_hero.ground_moby == object && g_hero.grounded_frames) {
            FastVecSub(&delta, g_hero.motion.pos, object->position);
            point.q = 0;
            point.f[0] = -1.2f;
            point.f[2] = -0.69f;
            matrix_mul_vec3(&point, &point, object->rot_rows);
            FastVecAdd(&point, &point, object->position);
            FastVecSub(&aim, &point, g_hero.motion.pos);
            distance = vec_length_xy(&aim);
            vec_transform_by_object_or_given((char *)object, (char *)&delta, (char *)&delta, 0);
            if (delta.f[2] < -0.6f) {
                STUB_printf(g_str_lift_distance, __extendsfdf2(distance));
                hero_l00_set_move_state_pal(HERO_STATE_STAND_STILL, 1);
                moby_set_state(object, 2, -1);
            }
        } else if ((g_frame_l02_counter[0] & 0x3F) == 0) {
            float current;
            side = (state->unk_BC + 1) & 1;
            record = &g_matrix_l02_record_table[state->stops[side]];
            distance = vec_distance_xy(g_hero.motion.pos, &record->position);
            record = &g_matrix_l02_record_table[state->stops[state->unk_BC]];
            current = vec_distance_xy(g_hero.motion.pos, &record->position);
            if (distance < current) {
                s32 index;
                state->unk_BC = side;
                index = state->stops[side];
                qcopy_nc(&state->start_position, &g_matrix_l02_record_table[index].position);
                qcopy_nc(&state->start_rotation, &g_matrix_l02_record_table[index].rotation);
                qcopy_nc(object->position, &state->start_position);
                qcopy_nc(object->rot, &state->start_rotation);
            }
        }
        break;
    }
    case 2: {
        LiftNode *record;
        s32 count;
        u32 layer;
        if (g_hero.grounded_frames == 0) {
            cam_set_mode_state(0);
            break;
        }
        if (flag_set_first_pending(object)) {
            SetCamera5Pose(g_camera_l02_position, g_camera_l02_position + 0x10, 1, 0, 0);
            delta.q = 0;
            delta.f[0] = -1.2f;
            delta.f[2] = -0.69f;
            matrix_mul_vec3(&delta, &delta, object->rot_rows);
            FastVecAdd(&delta, &delta, object->position);
            hero_start_target_state(&delta, 0, object->rot[2]);
            g_hero.force_wrench = 1;
            PlayMobySound(1, 0, (char *)object);
            if (object->next_seq)
                anim_start_blended_pal(object, 0, 0, 37);
        }
        ApproachValue(&state->unk_CC, g_lift_target_speed * PAL_SPEED(PER_SEC(1)), g_lift_accel_step * PAL_ACCEL(PER_SEC_SQ(1)));
        vec_scale_to_length(&delta, object->rot_rows, state->unk_CC);
        delta.f[2] = 0.0f;
        FastVecAdd(&state->start_position, &state->start_position, &delta);
        i = 0;
        count = 2;
        layer = 0x10000;
        do {
            qcopy_nc(&point, &g_lift_probe_offset);
            if (i)
                point.f[1] = -point.f[1];
            matrix_mul_vec3(&point, &point, object->rot_rows);
            FastVecAdd(&point, &point, object->position);
            coll_sweep_from_object(object, &point, layer, g_lift_sweep_radius[0], 1.0f, 1.0f, 0, 1, 0);
        } while (++i < count);
        qcopy_nc(&point, g_camera_l02_position);
        point.f[2] += PAL_SPEED(PER_SEC(1));
        qcopy_nc(&aim, (g_camera_l02_position + 0x10));
        distance = vec_distance_xy(&point, g_hero.motion.pos);
        target = fast_arc_tan(distance, g_hero.motion.pos[2] - point.f[2]);
        StepAngleTowardTarget(aim.f + 1, 0, -target, PAL_SPEED(PER_SEC(DEG(45))));
        target = fast_arc_tan(g_hero.motion.pos[0] - point.f[0], g_hero.motion.pos[1] - point.f[1]);
        StepAngleTowardTarget(aim.f + 2, 0, target, PAL_SPEED(PER_SEC(DEG(90))));
        object_copy_vector_to_selected(&point);
        cam_set_state_rotation(&aim);
        {
            u16 previous = object->state_time;
            s32 ticks = previous + 1;
            {
                s16 stored = ticks;
                object->state_time = stored;
            }
            if (previous >= 101)
                ApproachValue(g_grab_highlight_level, 1.0f, PAL_SPEED(PER_SEC(2)));
            else {
                s32 slot;
                VoicePoolRow *sound_record;
                if ((u16)ticks == 37)
                    hero_l00_set_move_state_pal(HERO_STATE_STAND_STILL, 1);
                slot = state->sound;
                sound_record = VOICE_ROW(slot);
                if ((u8 *)sound_record->voice.moby != object || !sound_record->voice.state)
                    state->sound = PlayMobySound(0, 4, (char *)object);
            }
        }
        if (g_grab_highlight_level[0] >= 1.0f) {
            s32 slot;
            hero_l00_set_move_state_pal(HERO_STATE_IDLE, 1);
            slot = state->sound;
            if (slot != -1) {
                VoicePoolRow *sound_record = VOICE_ROW(slot);
                if ((u8 *)sound_record->voice.moby == object && sound_record->voice.state)
                    snd_stop_voice(slot);
            }
            state->sound = -1;
            anim_start_immediate((s8 *)object, 2, 0);
            moby_set_state(object, 3, -1);
            state->unk_BC = (state->unk_BC + 1) & 1;
            {
                s32 index = state->stops[state->unk_BC];
                qcopy_nc(&state->start_position, &g_matrix_l02_record_table[index].position);
                qcopy_nc(&state->start_rotation, &g_matrix_l02_record_table[index].rotation);
            }
            euler_rotation_basis(object->rot_rows, &state->start_rotation);
            record = &g_matrix_l02_record_table[state->launch_nodes[state->unk_BC]];
            FastVecScale(&launch, record, -0.9f);
            FastVecAdd(&launch, &launch, &record->position);
            qcopy_nc(&rotation, (&record->rotation));
            hero_reset_position_and_direction_pal(&launch, &rotation, 0, 1);
            hero_start_target_state(&record->position, 1, record->rotation.f[2]);
            cam_set_mode_state(0);
            cam_reset_entry(state->cameras[state->unk_BC]);
            lift_apply_wobble_pal(object);
        }
        break;
    }
    case 3:
        ApproachValue(g_grab_highlight_level, 0.0f, PAL_SPEED(PER_SEC(2)));
        if (g_grab_highlight_level[0] <= 0.0f) {
            state->unk_CC = 0.0f;
            moby_set_state(object, 1, -1);
        }
        break;
    }
    if (object->in_view)
        lift_apply_wobble_pal(object);
    FastVecSub(&delta, object->position, &old_position);
    moby_ride_from_poses(state->pad_020, &delta, &old_rotation, object->rot);
}
