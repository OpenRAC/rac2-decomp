#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaAnimPlayVars {
    /* 0x00 */ u8 pad_00[0x27C];
    /* 0x27C */ u32 unk_27C;
} JobaAnimPlayVars;

/* The private data of the object, as far as this file uses it. */
typedef struct JobaSaurBeastVars {
    /* 0x00 */ u8 pad_00[0x27C];
    /* 0x27C */ f32 brake;
    /* 0x280 */ u8 pad_280[0x2A0];
    /* 0x520 */ s32 collision;
    /* 0x524 */ u8 pad_524[0x14];
    /* 0x538 */ f32 unk_538;
    /* 0x53C */ s32 unk_53C;
} JobaSaurBeastVars;

extern void gfx_update_color_fade(u8 *a0, void *a1);

extern int FastDecTimer(void *a0);

extern void anim_start_blended(u8 *a0, u32 a1, u32 a2, u32 a3);

extern void moby_update_eased_node(u8 *a0, void *a1, f32 f12, f32 f13, s32 a2);

extern void value_set_and_smooth(u8 *a0, void *a1, f32 f12, s32 a2, s32 a3);

extern void *g_group_id_lists[];

extern u8 *g_moby_l11_table[] __attribute__((sda));


extern f32 FastCos(f32 a0);

extern f32 FastSin(f32 a0);

extern void FastVecAdd(f32 *a0, f32 *a1, f32 *a2);

extern void saur_beast_draw_beam_quad(u8 *a0, f32 *a1);

extern void saur_beast_draw_beam_quad_overlay(u8 *a0, f32 *a1);



/* func_L11_00425F10 lives in L11_00425F10-g-g8.c (-G8 -g: it reaches level globals
   through $gp and needs the -g line labels before its divisions). */

/* func_L11_004295A0 lives in L11_00425F10-g8.c (it reaches level globals through $gp). */

extern float FastVecLength(void *);
extern void FastVecSub(void *, void *, void *);
extern int ComputeRegionRouteHeading(void *, void *, void *, void *, int, void *, void *, f32, f32);
extern f32 math_approach_target_with_direction_mode(void *, f32, f32, f32, f32, void *, int);
extern f32 FastDiffRots(f32, f32);
extern float math_step_value_toward_target(void *, void *, f32, f32, f32, f32);
extern f32 ApproachValue(f32 *, f32, f32);
extern void vec_scale_to_length(void *, void *, f32);
extern int moby_move_over_ground(void *, void *, void *, f32, f32, f32, f32, int);

/* Same body as func_L04_00450D50, with this function's own callees. */
/* Walks the object toward a target point while turning to face it. Returns 1 once it has arrived or has been stuck too long. */
int saur_beast_walk_to_target(Moby *object, void *target, f32 desiredHeading, f32 speed, f32 stopDistance, f32 margin) {
    f32 delta[4], displacement[4], destination[4];
    f32 angle, frameSpeed = 0.0f;
    JobaSaurBeastVars *data = object->pvars;
    int done = 0;
    f32 distance, acceleration;
    FastVecSub(delta, target, object->position);
    delta[2] = 0.0f;
    distance = FastVecLength(delta);
    acceleration = speed * 0.0008333333535119891f;
    if (stopDistance < distance) {
        int collision = data->collision;
        angle = 0.0f;
        ComputeRegionRouteHeading(object->position, target, &angle, (u8 *)data + 0x320, collision, (u8 *)data + 0x530, (u8 *)data + 0x534, margin, 0.4f);
        math_approach_target_with_direction_mode(&object->rot[2], angle, 0.006981317885220051f, 0.0034906589426100254f, 0.20943954586982727f, &data->brake, 0);
        if (FastDiffRots(object->rot[2], angle) < 0.523598849773407f) {
            math_step_value_toward_target(&frameSpeed, &data->unk_538, distance, acceleration, acceleration, speed * 0.01666666753590107f);
        } else {
            data->unk_538 = 0.0f;
        }
    } else {
        math_approach_target_with_direction_mode(&object->rot[2], desiredHeading, 0.006981317885220051f, 0.2f, 0.20943954586982727f, &data->brake, 0);
        ApproachValue(&data->unk_538, 0.0f, acceleration);
        if (data->unk_538 == 0.0f && FastDiffRots(object->rot[2], desiredHeading) < 0.0872664749622345f) {
            data->brake = 0.0f;
            done = 1;
        }
    }
    vec_scale_to_length(displacement, object->rot_rows, data->unk_538);
    FastVecAdd(destination, displacement, object->position);
    if (!moby_move_over_ground(object, object->position, destination, 0.75f, 0.75f, 0.4f, 0.523598849773407f, 0))
        data->unk_53C += 1;
    if (data->unk_53C >= 30) {
        data->unk_53C = 0;
        done = 1;
    }
    return done;
}

/* Same preparation as func_L11_00431D50 with the class setup on 0x260 and a two-stage
   animation seeded on 0x2A0. */
/* Prepares the object for its next action and starts a short two-part animation. */
void saur_beast_prepare_two_stage_anim(Moby *moby) {
    u8 *vars = moby->pvars;

    gfx_update_color_fade(moby, vars + 0x50);
    FastDecTimer(vars + 0x260);
    FastDecTimer(vars + 0x26);
    if (moby->state_time <= 0xFFFE)
        (moby->state_time)++;
    moby_update_eased_node(moby, vars + 0x2A0, 0.03f, 0.3f, 4);
    value_set_and_smooth(moby, vars + 0x2A0, 3.5f, 4, 1);
}

/* Finds the Joba Tribesman and the other group member in the object's id list and alerts them; the tribesman also counts a kill when this object's health is gone. */
void MarkGroupClassCF5CF6Members(u8 *object) {
    void *list;
    u16 *id_ptr;
    Moby *record;
    u8 *owner;
    u8 *base;

    if (object[0x21] == 0xFF)
        return;
    list = g_group_id_lists[object[0x21]];
    object = *(u8 **)(object + 0x68);
    if (list == 0)
        return;
    base = g_moby_l11_table[0];
    id_ptr = list;
    do {
        record = base + ((*id_ptr & 0x7FFF) << 8);
        if ((s8)record->state >= 0 && record->oclass == 0xCF6 /* moby class 3318 */) {
            owner = record->pvars;
            *(u16 *)(owner + 0x266) = 1;
            (*(u32 *)(owner + 0x560))++;
        }
        if ((s8)record->state >= 0 && record->oclass == MOBY_CLASS_JOBA_TRIBESMAN) {
            owner = record->pvars;
            *(u16 *)(owner + 0x266) = 1;
            (*(u32 *)(owner + 0x560))++;
            if (*(f32 *)(object + 0x20) <= 0.0f)
                (*(u32 *)(owner + 0x584))++;
        }
    } while (*(s16 *)id_ptr++ >= 0);
}

extern char g_camera_l11_position[];
extern float func_002A7878_range(float, float) __asm__("func_002A7878");
extern int math_random_int_below(int);
extern float math_random_signed_float_range(float, float);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, int, float);
extern int FloatToInt(float);

/* Emits paired particles with opposite spin and randomized velocities. */
void part_l11_spawn_paired_sparks(float *pos, int count) {
    float velocity[4], origin[4], direction[4], axis[4], offset[4];
    float size, angle;
    int i;
    int sign;
    char *particle;
    FastVecSub(direction, (float *)g_camera_l11_position, pos);
    vec_scale_to_length((char *)offset, (char *)direction, 0.3f);
    direction[2] = 0;
    axis[0] = 0;
    axis[1] = 0;
    axis[2] = 1.0f;
    axis[3] = 1.0f;
    for (i = 0; i < count; i++) {
        size = func_002A7878_range(0.5f, 2.0f);
        sign = math_random_int_below(2);
        if (!sign) sign--;
        angle = func_002A7878_range(-1.0471977f, 1.0471977f);
        math_apply_axis_rotation_to_quat(velocity, direction, axis, angle);
        vec_scale_to_length((char *)velocity, (char *)velocity, func_002A7878_range(0.05f, 3.0f) * 0.0166666675f);
        velocity[2] = func_002A7878_range(1.0f, 5.0f) * 0.0166666675f;
        FastVecAdd(origin, pos, offset);
        pos[0] += math_random_signed_float_range(0, 0.15f);
        pos[1] += math_random_signed_float_range(0, 0.15f);
        pos[2] += math_random_signed_float_range(0, 0.15f);
        particle = part_spawn_ground_effect(origin, 60, size * 0.1f, size, 0x7F207F7F, 0, sign, velocity, 0, 0.002f);
        if (particle) particle[9] = FloatToInt(4.0f) + 0x70;
        particle = part_spawn_ground_effect(origin, 60, size * 0.07f, size * 0.7f, 0x7F7F7F7F, 1, -sign, velocity, 0, 0.002f);
        if (particle) particle[9] = FloatToInt(4.0f) + 0x70;
    }
}


/* Applies the class setup to this object and its owner, or to this object alone when they
   are the same. */
void anim_play_on_self_and_owner(Moby *moby, u32 self_anim, u32 owner_anim, u32 anim_arg2, u32 anim_arg3) {
    JobaAnimPlayVars *vars = moby->pvars;

    if (vars->unk_27C != 0) {
        anim_start_blended(moby, self_anim, anim_arg2, anim_arg3);
        anim_start_blended((u8 *)vars->unk_27C, owner_anim, anim_arg2, anim_arg3);
    } else if (moby->next_seq != self_anim) {
        anim_start_blended(moby, self_anim, anim_arg2, anim_arg3);
    }
}


/* func_L11_00431860 lives in L11_00431860-g8.c. */

/* Runs the class setup on the sub-record, unmarks two state halfwords and steps the timer. */
void saur_beast_step_timer_clear_flags(Moby *moby) {
    u8 *vars = moby->pvars;

    gfx_update_color_fade(moby, vars + 0x50);
    FastDecTimer(vars + 0x270);
    FastDecTimer(vars + 0x272);
    if (moby->state_time <= 0xFFFE)
        (moby->state_time)++;
}

/* func_L11_00431DB0 lives in L11_00425F10-g8.c (it reaches D_L11_001B359C
   through $gp). */

/* Builds the object's follow vector from the renderer's position, offsets its height and
   hands it to the two transform helpers. */
void saur_beast_draw_beam(u8 *moby) {
    Moby *self = moby;
    u8 *vars = self->pvars;
    Moby *owner = *(u8 **)(vars + 0x27C);
    u8 *owner_vars;
    f32 follow_pos[3];
    f32 offset[3];

    if (owner == 0)
        return;
    owner_vars = owner->pvars;
    moby_transform_joint_to_world(*(u32 *)(owner_vars + 0x278), 0, follow_pos);
    offset[0] = FastCos(self->rot[2]) * 0.1f;
    offset[1] = FastSin(self->rot[2]) * 0.1f;
    offset[2] = 0.0f;
    FastVecAdd(follow_pos, follow_pos, offset);
    follow_pos[2] = follow_pos[2] - 0.05f;
    saur_beast_draw_beam_quad(self, follow_pos);
    saur_beast_draw_beam_quad_overlay(self, follow_pos);
}

