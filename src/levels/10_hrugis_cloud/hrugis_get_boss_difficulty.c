#include "common.h"
#include "structs/flight_motion.h"
#include "structs/cuboid.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "pvars/hrugis_beam.h"
#include "pvars/hrugis_cloud_boss.h"
#include "pvars/mission_target.h"
#include "structs/moby_blocks.h"
#include "structs/moby.h"
#include "pvars/hanging_object.h"
#include "structs/voice.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "pvars/cloud_puff.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/audio.h"
#include "globals/mission_state.h"


/* The instance data of the moby that carries the class 0xF86 mobies. */
typedef struct {
    u8 pad000[0x2F0];
    Manipulator manips[4];      /* 0x2F0: two per side, side 1 first */
} CarrierVars;

/* The instance data of a class 0xF86 moby. */
typedef struct {
    f32 aim[4];                 /* 0x00: aim direction (hanging_object_aim_joints) */
    Moby *parent;               /* 0x10 */
    s32 side;                   /* 0x14 */
    Moby *follower;             /* 0x18: the class 0x134F moby that follows it */
} AttachedVars;

extern CameraSystem g_camera_l10;

extern void SpawnSpaceProjectile(u8 *arg0, u32 flags, s32 a, f32 f0, s32 b, f32 f1, f32 f2, f32 f3, s32 c, s32 d, s32 e);
extern void UpdateAttachedObjectTransform(u8 *arg0);
extern void hanging_object_aim_joints(u8 *arg0);
extern void cloud_puff_init(u8 *arg0);
extern void part_spawn_large_tail_trail(u8 *arg0);
extern void hrugis_init_flying_piece(u8 *arg0);
extern void hrugis_start_timed_effect(u8 *arg0);
extern void moby_l00_update_empty_4(void);

extern MissionState g_level_challenge_state_l10;

#define NOT_SDA __attribute__((section(".data")))

extern void *_impure_ptr NOT_SDA;

/* rac1-decomp src/core/001138A8.c: func_001138A8 */
/* Returns a small number that the boss code uses to scale how fierce the boss is. */
int hrugis_get_boss_difficulty(void) {
    return (int)_impure_ptr;
}

/* Sets up the beam moby: starts it in state 1, always drawn, and scaled up from its class. */
void hrugis_beam_init(Moby *moby) {
    HrugisBeamVars *vars = moby->pvars;
    FlightMotion *hero_info = moby_get_motion_data(moby);

    hero_info->max_health = 2;
    moby_init_spawned_sub_object(moby, 1);
    vars->info.health = 2.0f;
    moby->state = 1;
    moby->update_dist = 0xFF;
    moby->draw_dist = 0x1FF;
    moby->flags = moby->flags | 0x100;
    moby->scale = moby->pclass->scale * 4.1f;
    hero_info->shows_marker = 0;
    moby->flags = moby->flags & 0xEFFF;
}

/* Sets up the Hrugis boss: starts it in state 1, always drawn, and resets its bobbing
   speeds, carried objects and timers. */
void hrugis_boss_init(Moby *moby) {
    HrugisCloudBossVars *vars = moby->pvars;

    *(s32 *)((u8 *)moby_get_motion_data(moby) + 0x148) = 0x1E;
    moby_init_spawned_sub_object(moby, 1);
    vars->info.health = 30.0f;
    moby->state = 1;
    moby->update_dist = 0xFF;
    moby->draw_dist = 0x1FF;
    vars->unk_2BC = math_random_angle();
    vars->unk_2B8 = moby->position[2];
    vars->list_2C0 = 0;
    vars->list_2C4 = 0;
    vars->childpos = 0;
    moby->scale = moby->pclass->scale * 6.4f;
    vars->fire_delay = 0x21C;
    vars->unk_2D0 = 0;
    vars->unk_2CC = 0;
    moby->parts_left = 0xFF;
}

/* Changes how fast the boss sways: faster while in state 1, slower while in state 2. */
void hrugis_update_sway_speed(Moby *moby) {
    HrugisCloudBossVars *vars = moby->pvars;

    switch (moby->state) {
    case 1:
        vars->unk_2CC = vars->unk_2CC + DEG_PER_SEC_SQ(8);
        vars->unk_2D0 = vars->unk_2D0 + DEG_PER_SEC_SQ(8);
        if (vars->unk_2CC > PER_SEC(DEG(80)))
            vars->unk_2CC = PER_SEC(DEG(80));
        if (vars->unk_2D0 > PER_SEC(DEG(40)))
            vars->unk_2D0 = PER_SEC(DEG(40));
        break;
    case 2:
        vars->unk_2CC = vars->unk_2CC - 5.8177648e-05f;
        vars->unk_2D0 = vars->unk_2D0 - 5.8177648e-05f;
        if (vars->unk_2CC < 0.0f)
            vars->unk_2CC = 0.0f;
        if (vars->unk_2D0 < 0.0f)
            vars->unk_2D0 = 0.0f;
        break;
    }
}

/* Update of a hanging object carried by the boss. It copies the position of its parent and
   aims its joints at the target when the boss is active. */
void hanging_object_update(Moby *moby) {
    HangingObjectVars *vars = moby->pvars;
    u32 state = moby->state;
    s32 joint_a, joint_b, joint_c;
    FlightMotion *hero_info;

    switch (state) {
    case 0:
        moby->state = 1;
        /* fall through */
    case 1:
        get_moby_color(vars->parent, &joint_a, &joint_b, &joint_c);
        set_moby_color(moby, joint_a, joint_b, joint_c);
        break;
    default:
        return;
    }
    UpdateAttachedObjectTransform(moby);
    hero_info = (u8 *)moby_get_motion_data(vars->parent);
    if (hero_info->target != 0)
        hanging_object_aim_joints(moby);
}

/* Creates the class 0xF86 moby that hangs from parent on the given side, with a class
   0x134F moby following it. The parent's two manipulators for that side take the new
   moby's joint 0 and 1 positions, made local (joint 1 relative to joint 0) and in model
   units, and are attached to those joints. Returns the new moby, or 0. */
Moby *SpawnAttachedObject(Moby *parent, s32 side)
{
    CarrierVars *parentVars = parent->pvars;
    Moby *moby = CreateMoby(MOBY_CLASS_HANGING_OBJECT);
    AttachedVars *vars;
    Manipulator *first;
    Manipulator *second;
    MobyClass *mclass;

    if (moby != 0) {
        vars = moby->pvars;
        moby->update_dist = 0xFF;
        moby->draw_dist = 0x1FF;
        moby->flags |= 0x100;
        vars->parent = parent;
        vars->side = side;
        mclass = moby->pclass;
        moby->scale = mclass->scale * 0.8f;
        ((f32 *)mclass->seqs[0])[3] = 18855.0f;
        mclass->bsphere[3] = 18855.0f;
        set_identity_rotation_rows(moby->rot_rows);

        if (side) {
            first = parentVars->manips;
            second = &parentVars->manips[1];
        } else {
            first = &parentVars->manips[2];
            second = &parentVars->manips[3];
        }
        moby_transform_joint_to_world(moby, 0, first->offset.f);
        moby_transform_joint_to_world(moby, 1, second->offset.f);
        FastVecSub(first->offset.f, first->offset.f, moby->position);
        FastVecSub(second->offset.f, second->offset.f, moby->position);
        FastVecSub(second->offset.f, second->offset.f, first->offset.f);
        FastVecScale(first->offset.f, first->offset.f, (1.0f / moby->scale) * 1024.0f);
        FastVecScale(second->offset.f, second->offset.f, (1.0f / moby->scale) * 1024.0f);
        AttachManipulator(moby, 0, first);
        AttachManipulator(moby, 1, second);
        first->offset.f[3] = 1.0f;
        first->blend = 1.0f;
        first->absolute = 1;
        second->offset.f[3] = 1.0f;
        second->blend = 1.0f;
        second->absolute = 1;

        UpdateAttachedObjectTransform(moby);
        refresh_moby_spatial_bounds(moby);
        vec_clear_128(vars->aim);
        vars->aim[0] = 1.0f;

        vars->follower = CreateMoby(0x134F /* moby class 4943 */);
        if (vars->follower != 0) {
            MobyClass *followerClass = vars->follower->pclass;

            ((f32 *)followerClass->seqs[0])[3] = 18855.0f;
            followerClass->bsphere[3] = 18855.0f;
            vars->follower->update_dist = 0xFF;
            vars->follower->draw_dist = 0x1FF;
            vars->follower->flags |= 0x100;
            vars->follower->scale = 16.0f;
        }
    }
    return moby;
}

/* Copies the parent's position and turn onto this object, then onto the object that
   follows it. */
void UpdateAttachedObjectTransform(u8 *moby)
{
    HangingObjectVars *vars = ((Moby *)moby)->pvars;
    u8 *follower;
    s32 mode = vars->mode;
    f32 axis[4];
    f32 matrix[12];

    if (mode != 0) {
        if (mode == 1) {
            Moby *parent = vars->parent;
            qcopy(moby + 0xC0, parent->rot_rows[0]);
            qcopy(moby + 0xD0, parent->rot_rows[1]);
            qcopy(moby + 0xE0, parent->rot_rows[2]);
            qcopy(moby + 0x10, parent->position);
        }
    } else {
        Moby *parent = vars->parent;
        FastVecScale(axis, parent->rot_rows[0], FastSin(PI / 2));
        axis[3] = FastCos(PI / 2);
        quaternion_to_rotation_basis(axis, matrix);
        multiply_matrix3x3(moby + 0xC0, matrix, (u8 *)vars->parent + 0xC0);
        qcopy(moby + 0x10, (u8 *)vars->parent + 0x10);
    }
    follower = vars->follower;
    if (follower != 0) {
        qcopy(follower + 0xC0, moby + 0xC0);
        qcopy(follower + 0xD0, moby + 0xD0);
        qcopy(follower + 0xE0, moby + 0xE0);
        qcopy(follower + 0x10, moby + 0x10);
    }
}

/* Turns the two joints of a hanging object so they point at the target, or at the hero when
   the target is too far away. */
void hanging_object_aim_joints(u8 *moby) {
    HangingObjectVars *state = ((Moby *)moby)->pvars;
    f32 x_axis[4] __attribute__((aligned(16)));
    f32 y_axis[4] __attribute__((aligned(16)));
    f32 z_axis[4] __attribute__((aligned(16)));
    f32 quat_a[4] __attribute__((aligned(16)));
    f32 quat_b[4] __attribute__((aligned(16)));
    f32 matrix_a[16] __attribute__((aligned(16)));
    f32 matrix_b[16] __attribute__((aligned(16)));
    f32 aim_dir[4] __attribute__((aligned(16)));
    f32 temp[4] __attribute__((aligned(16)));
    FlightMotion *hero_info;
    u8 *manip_a, *manip_b;
    f32 angle, dot_value;
    *(VecQuad *)x_axis = 0; *(VecQuad *)y_axis = 0; *(VecQuad *)z_axis = 0;
    *(VecQuad *)quat_a = 0; *(VecQuad *)quat_b = 0;
    x_axis[0]=1.0f; y_axis[2]=1.0f; z_axis[1]=1.0f; quat_a[2]=1.0f; quat_b[1]=1.0f;
    hero_info = (u8 *)moby_get_motion_data(state->parent);
    if (state->mode) {
        manip_a = ((Moby *)state->parent)->pvars + 0x2F0;
        manip_b = ((Moby *)state->parent)->pvars + 0x330;
    } else {
        manip_a = ((Moby *)state->parent)->pvars + 0x370;
        manip_b = ((Moby *)state->parent)->pvars + 0x3B0;
    }
    matrix_mul_vec3(x_axis,x_axis,moby+0xC0);
    matrix_mul_vec3(y_axis,y_axis,moby+0xC0);
    matrix_mul_vec3(z_axis,z_axis,moby+0xC0);
    moby_transform_joint_point(moby,0,matrix_a);
    moby_transform_joint_point(moby,1,matrix_b);
    if (fast_vec_dist(matrix_a+12, (u8 *)hero_info->target+0x10) <= 24.0f)
        qcopy(aim_dir, state);
    else {
        FastVecSub(aim_dir,g_camera_l10.pos,(u8 *)(matrix_a+12));
        qcopy(state, aim_dir);
    }
    dot_value = FastVecDot(aim_dir,y_axis);
    FastVecScale(temp,y_axis,dot_value);
    FastVecSub(aim_dir,aim_dir,temp);
    vec_scale_to_length(aim_dir,aim_dir,1.0f);
    angle = ((PI / 2)-FastArcSin(FastVecDot(x_axis,aim_dir)))*0.5f;
    if (FastVecDot(aim_dir,z_axis)>0.0f) angle=-angle;
    FastVecScale(manip_a+0x10,quat_a,FastSin(angle));
    *(f32 *)(manip_a+0x1C)=FastCos(angle);
    FastVecSub(aim_dir,g_camera_l10.pos,(u8 *)(matrix_b+12));
    dot_value = FastVecDot(aim_dir,y_axis);
    FastVecScale(temp,y_axis,dot_value);
    FastVecSub(aim_dir,aim_dir,temp);
    vec_scale_to_length(aim_dir,x_axis,FastVecLength(aim_dir));
    FastVecAdd(aim_dir,temp,aim_dir);
    vec_scale_to_length(aim_dir,aim_dir,1.0f);
    dot_value=FastVecDot(aim_dir,y_axis);
    if(dot_value<=-0.3f) dot_value=-0.3f;
    else if(dot_value>0.3f) dot_value=0.3f;
    angle=((PI / 2)-FastArcSin(dot_value))*0.5f;
    FastVecScale(manip_b+0x10,quat_b,-FastSin(angle));
    *(f32 *)(manip_b+0x1C)=FastCos(angle);
}

/* Update step of the cloud object: the state byte at +0x20 picks the step (0 re-arms the
   object and queues its effect, 1 spawns it), and the object's own record in the shared
   table g_sound_state is then looked up before its effect of kind 0xF8D is created. */
void cloud_puff_update(u8 *moby) {
    Moby *self = moby;
    CloudPuffVars *vars = self->pvars;
    u8 state_byte = self->state;
    VoicePoolRow *record;

    switch (state_byte) {
    case 0:
        self->update_dist = 0xFF;
        if (state_get_stored_pointer_value() == 0)
            return;
        cloud_puff_init(self);
        if (vars->is_active != 0)
            level_append_object(self, (s32)moby_l00_update_empty_4, 0, 0);
        break;
    case 1:
        moby_process_collision_hit(self, 0, 1, 1);
        part_spawn_large_tail_trail(self);
        break;
    }
    record = VOICE_ROW(vars->sound);
    if ((u8 *)record->voice.moby == self && record->voice.state != VOICE_FREE)
        return;
    vars->sound = snd_play_from_class_bank(0, 6, self, 0xF8D);
}

/* Sets the cloud puff up: the builder's record gets state 2, the effect is
   started, the object's own state and flags are written and its timer is set. */
/* Sets up the cloud puff: starts it in state 1, always drawn, and gives it a small size. */
void cloud_puff_init(u8 *moby) {
    u8 *vars = ((Moby *)moby)->pvars;
    FlightMotion *hero_info = moby_get_motion_data(moby);

    hero_info->max_health = 2;
    moby_init_spawned_sub_object(moby, 1);
    *(s32 *)(vars + 0x268) = -1;
    *(f32 *)(vars + 0x180) = 2.0f;
    moby[0x20] = 1;
    moby[0x30] = 0xFF;
    ((Moby *)moby)->draw_dist = 0x1FF;
    ((Moby *)moby)->flags |= 0x100;
    ((Moby *)moby)->scale = 0.16f;
}

/* Stops the object's sound effect if it is still playing, and forgets it. */
void snd_stop_moby_effect(Moby *moby) {
    MissionTargetVars *vars = moby->pvars;
    s32 effect_id = vars->effect_id;

    if (effect_id != -1) {

        if (g_sound_state.voices[effect_id].moby == moby && g_sound_state.voices[effect_id].state != 0)
            snd_stop_voice(effect_id);
    }
    vars->effect_id = -1;
}

extern Cuboid *g_spheres_alt __attribute__((sda));

/* Sets up a small flying piece: puts it at a random spot around the chosen marker. */
void hrugis_init_flying_piece(u8 *moby) {
    MissionTargetVars *vars = ((Moby *)moby)->pvars;
    Cuboid *spot;
    f32 distance, angle_a, angle_b;

    moby[0x20] = 1;
    ((Moby *)moby)->flags |= 0x100;
    *(s32 *)((u8 *)moby_get_motion_data(moby) + 0x148) = 10;
    moby_init_spawned_sub_object(moby, 1);
    spot = &g_spheres_alt[g_level_challenge_state_l10.idx];
    vars->effect_id = -1;
    vars->info.health = 10.0f;
    vars->sound = 0;
    ((Moby *)moby)->scale = 0.04f;
    distance = math_random_float_range(0.0f, spot->axes[0][0]);
    angle_a = math_random_angle();
    angle_b = math_random_angle();
    vec_build_spherical_offset(moby + 0x10, distance, angle_a, angle_b);
    FastVecAdd(moby + 0x10, spot->position, moby + 0x10);
}

/* arms one timed effect slot and records it in the state word, skipping out while the
   object is inactive */
void hrugis_start_timed_effect(u8 *moby) {
    MissionTargetVars *vars = ((Moby *)moby)->pvars;
    FlightMotion *hero_info = moby_get_motion_data(moby);
    if (hero_info == 0) return;
    if (hero_info->target == 0) return;
    if (vars->sound != 0) return;
    SpawnSpaceProjectile(moby, 0x60000080, 1, 0.8f, 0, 2.0f, 1.0f, 1.3f, 0, -1, 0);
    if (math_random_int_below(3) != 0) {
        snd_play_from_class_bank(1, 0, moby, 0xF8E);
    }
    vars->sound = 0x1E;
}

extern u32 g_moby_group_lists_l10[];
extern u8 *g_tie_matrix_table[] __attribute__((sda));

/* Sets every moby in the group to state 2. */
void hrugis_set_group_states(u8 *group)
{
    u32 id_list = g_moby_group_lists_l10[group[0x21]];
    s16 *id_ptr;
    u8 *member;

    if (id_list == 0) {
        return;
    }
    id_ptr = (s16 *)id_list;
    do {
        member = g_tie_matrix_table[0] + (((*(u16 *)id_ptr & 0x7FFF) << 8));
        *(member + 0x20) = 2;
    } while (*id_ptr++ >= 0);
}

/* Does nothing. */
void hrugis_empty_func(void)
{
}

extern void pulsing_light_init(u8 *arg0);
extern void pulsing_light_draw_group_glows(u8 *arg0);
extern void moby_noop_callback(void);
extern s32 level_get_pending_value(void);

/* State 0 waits for state_get_stored_pointer_value, then sets the object up (with an optional
   callback pair); state 1 sets flag 0x1000 only in level 10 while
   level_get_pending_value is 2, advances the phase at +0x268 by pi/30 and pulses the
   colour at +0x78 with it.  g_current_map_index is the current level number. */
extern void pulsing_light_init(u8 *arg0);
extern void moby_noop_callback(void);
extern void pulsing_light_draw_group_glows(u8 *arg0);
extern s32 g_current_map_index[] __attribute__((sda));

/* Update of the pulsing light: sets it up once loading is ready, then pulses its color between
   dim grey and white. Probably hidden on level 10 while level_get_pending_value returns 2. */
void pulsing_l10_light_update(Moby *moby) {
    u8 *pvars = moby->pvars;
    f32 phase;
    FlightMotion *moby_data;
    s32 level;

    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        if (state_get_stored_pointer_value() != 0) {
            pulsing_light_init(moby);
            if (*(s32 *)(pvars + 0x264) != 0) {
                level_append_object(moby, (s32)moby_noop_callback, (s32)pulsing_light_draw_group_glows, 0);
            }
            *(f32 *)(pvars + 0x268) = math_random_angle();
        }
        break;
    case 1:
        moby_data = moby_get_motion_data(moby);
        level = g_current_map_index[0];
        moby_data->shows_marker = 0;
        if (level == LEVEL_HRUGIS_CLOUD && level_get_pending_value() == 2) {
            moby->flags |= 0x1000;
        } else {
            moby->flags &= 0xEFFF;
        }
        moby_process_collision_hit(moby, 0, 0, 0);
        phase = FastAddRotations(*(f32 *)(pvars + 0x268), PER_SEC(DEG(360)));
        *(f32 *)(pvars + 0x268) = phase;
        moby->glow_color = FastTweenColor(0x20202020, -1, (FastCos(phase) + 1.0f) * 0.5f);
        break;
    }
}

/* Sets up the pulsing light: starts it in state 1, always drawn, and scaled from its class. */
void pulsing_light_init(u8 *moby) {
    u8 *vars = ((Moby *)moby)->pvars;
    FlightMotion *hero_info = moby_get_motion_data(moby);

    hero_info->max_health = 1;
    moby_init_spawned_sub_object(moby, 1);
    hero_info->shows_marker = 0;
    *(f32 *)(vars + 0x180) = 1.0f;
    moby[0x30] = 0xFF;
    moby[0x20] = 1;
    ((Moby *)moby)->draw_dist = 0x1FF;
    ((Moby *)moby)->flags |= 0x100;
    ((Moby *)moby)->scale = ((Moby *)moby)->pclass->scale * 4.1f;
}
