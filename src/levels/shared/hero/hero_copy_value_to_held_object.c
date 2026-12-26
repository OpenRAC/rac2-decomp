#include "include_asm.h"
#include "common.h"
#include "pvars/bot.h"
#include "structs/moby.h"
#include "structs/vector.h"

typedef union { int quad __attribute__((mode(TI))); struct { float x, y, z, w; } f; } HopVector;
/* Player (Ratchet) state block in the level's data, reached through D_L03_00189E20. */
typedef struct {
    HopVector field_0;
    unsigned char pad_10[0x10];
    HopVector field_20;
    unsigned char pad_30[0x68];
    float rot_z;
    unsigned char pad_9C[0x54];
    float vel_x;
    float vel_y;
    unsigned char pad_F8[0x68];
    HopVector field_160;
    unsigned char pad_170[0x4];
    float field_174;
    unsigned char pad_178[0x18];
    HopVector field_190;
    float facing_angle;
    float field_1A4;
    float field_1A8;
    unsigned char pad_1AC[0x4];
    float field_1B0;
    float field_1B4;
    int state_time;
    unsigned char pad_1BC[0x18c];
    short field_348;
    short field_34A;
    unsigned char pad_34C[0x108];
    float field_454;
    unsigned char pad_458[0x18];
    HopVector field_470;
    HopVector field_480;
    unsigned char pad_490[0x4];
    float field_494;
    unsigned char pad_498[0x6];
    unsigned char field_49E;
    unsigned char pad_49F[0xf];
    short field_4AE;
    unsigned char pad_4B0[0xc];
    float field_4BC;
    float field_4C0;
    float field_4C4;
    unsigned char pad_4C8[0xc];
    int field_4D4;
    float field_4D8;
    float field_4DC;
    unsigned char pad_4E0[0x10];
    HopVector field_4F0;
    unsigned char pad_500[0x20];
    float field_520;
    short field_524;
    unsigned char pad_526[0x7];
    unsigned char field_52D;
    unsigned char pad_52E[0x532];
    HopVector field_A60;
    unsigned char pad_A70[0x14];
    float field_A84;
    unsigned char pad_A88[0x1b0];
    float anim_time;
    unsigned char pad_C3C[0x804];
    HopVector field_1440;
    unsigned char pad_1450[0x4];
    short field_1454;
    unsigned char pad_1456[0x2];
    float field_1458;
    unsigned char pad_145C[0xe38];
    int state;
    unsigned char pad_2298[0x4];
    int field_229C;
    unsigned char pad_22A0[0x23];
    unsigned char field_22C3;
    unsigned char pad_22C4[0x1f4];
    float field_24B8;
} HopPlayer;
extern int g_hero_l03_block_flag[] __attribute__((sda));
extern float g_hero_camera_speed_params[] __attribute__((sda));
typedef struct {
    unsigned char pad_0[0x158];
    float angle;
    unsigned char pad_15C[0x214];
    HopVector basis;
} HopSavedState;
extern unsigned char g_hero_l03_state_alias[];
extern void hero_build_move_impulse(float, float);
extern void hero_approach_speed(float, float);
extern void cam_set_view_space_vector_length(float, void *, void *);
extern void cam_offset_point_by_side_direction(void *, void *, float);
extern void hero_steer_heading(float, float, float, int);
extern void hero_approach_velocity(float);
extern float FastVecDot(void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern float FastCos(float);
extern float FastSin(float);
extern void cam_set_view_space_height(float, void *, void *);
extern float FastDiffRots(float, float);
extern float math_approach_with_velocity(float *, float *, int, float, float, float, float);
extern float fast_subtract_rotations(float, float);
extern void hero_start_pose_offset(float, float, float);
extern float cam_get_view_space_vector_length(void *);

/* Object (moby) header: its state pointer and class id. */

/* Particle record returned by func_002BDCE8; its payload follows at 0x20. */
typedef struct {
    unsigned char pad_0[4];
    int mode;
    unsigned char pad_8[2];
    unsigned char alpha;
    unsigned char alpha_copy;
} ParticlePayload;

typedef struct {
    unsigned char pad_0[8];
    unsigned char variation;
    unsigned char pad_9;
    union {
        short duration;
        unsigned char duration_lo;
    } life;
    unsigned char pad_C[0x14];
    ParticlePayload payload;
} Particle;

/* Particle emitter inputs; the two register banks retain their EE argument order. */
extern float g_effect_descriptor_default[] __attribute__((sda));
extern void FastVecAdd(void *, void *, void *);
extern int math_random_int_below(int);
extern void moby_transform_joint_point(void *, int, void *);
extern float FastVecLength(void *);
extern void vec_scale_to_length(void *, void *, float);
extern Particle *SpawnSpinningSparkParticle(void *, float, float, float, int, void *, float, unsigned int, int);


#define MACRO_ADDR __attribute__((section(".sdata")))


extern int func_2B3760(int);

extern unsigned char g_hero_l03_state_block[];

extern int r1_D_L02_0015F04C MACRO_ADDR;

extern int r1_D_L02_00169670[];

extern int func_2EEC20(void *);

extern void func_331270(void *);

extern VecQuad g_default_quad;

extern void func_2EEFB0(void *, void *, void *);

extern void func_2EF020(void *, float);

extern void func_2ECA50(unsigned char *, int, int, int);

extern int g_effect_init_flag __attribute__((sda));

extern float func_2EF158(void *, void *);

extern void func_2B8300(int, int, void *);

extern int func_419B10(void *, void *, int, void *, void *, void *, float, float);

extern void func_32D0F0(void *, int, float);

extern float func_2EF670(float, float);



/* func_L03_002ADC00 is in its dedicated zero-vector profile unit. */

/* Copies a value from the hero into the object the hero is holding, when the hero has one. */
void hero_copy_value_to_held_object(void) {
    unsigned char *hero = g_hero_l03_state_block;

    if (*(short *)(hero + 0x6BC) != 0 && *(int *)(hero + 0x660) == 0)
        *(float *)(*(unsigned char **)(hero + 0x2290) + 0xF4) = *(float *)(hero + 0x6B0);
}


extern float ApproachValue(float *, float, float);
extern float math_spring_float_to_goal(float *, float *, float, float, float, float);
extern float vec_distance_xy(void *, void *);

/* Picks target values for the hero's camera settings from the hero's state, then eases the current values toward them. */
void cam_update_hero_targets(void) {
    switch (g_hero_l03_state_block[0x22B4]) {
    case 0:
        *(float *)(g_hero_l03_state_block + 0x258) = 0.8f;
        *(float *)(g_hero_l03_state_block + 0x25C) = 0.7f;
        *(float *)(g_hero_l03_state_block + 0x260) = 0.449999988079071f;
        break;
    case 1:
        *(float *)(g_hero_l03_state_block + 0x258) = 0.599999964237213f;
        *(float *)(g_hero_l03_state_block + 0x25C) = 0.450000017881394f;
        *(float *)(g_hero_l03_state_block + 0x260) = 0.3f;
        break;
    }
    {
        unsigned char *hero = g_hero_l03_state_block;
        if (*(int *)(hero + 0x229C) == 4) {
            if (*(short *)(hero + 0x4AC) < *(int *)(hero + 0x1B8) && !hero[0x49E])
                *(float *)(hero + 0x25C) = *(float *)(hero + 0x4B8);
        } else if (*(int *)(hero + 0x2294) == 6) {
            *(float *)(hero + 0x25C) = 0.5f;
        } else if (*(int *)(hero + 0x2294) == 4) {
            *(float *)(hero + 0x258) = 0.350000023841858f;
        } else if (*(int *)(hero + 0x2294) == 0x7C) {
            *(float *)(hero + 0x260) = 0.8f;
        }
    }
    if (!g_hero_l03_state_block[0x287] || *(int *)(g_hero_l03_state_block + 0x22A4) == 0x12 ||
        *(int *)(g_hero_l03_state_block + 0x22B0) == 0x12 ||
        (!g_hero_l03_state_block[0x22B4] && *(float *)(g_hero_l03_state_block + 0x254) < 0.53f) ||
        *(int *)(g_hero_l03_state_block + 0x229C) == 0x11 || g_hero_l03_state_block[0x1494] ||
        vec_distance_xy(g_hero_l03_state_block + 0x240, g_hero_l03_state_block + 0x80) > *(float *)(g_hero_l03_state_block + 0x264) * 0.5f) {
        float *values = (float *)(g_hero_l03_state_block + 0x250);
        unsigned char *hero = g_hero_l03_state_block;
        ApproachValue(values, *(float *)(hero + 0x258), 0.02f);
        ApproachValue(values + 1, *(float *)(hero + 0x25C), 0.02f);
        math_spring_float_to_goal(values + 5, values + 6, *(float *)(hero + 0x260), 0.02f, 0.3f, 0.06666667f);
    }
}

/* Per-state airborne steering of the player: velocity, facing and speed targets. */
void HeroUpdateHopVelocity(void) {
    HopVector temp;
    float step, scale;

    if ((*(HopPlayer *)g_hero_l03_state_block).state == 10) {
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy(&(*(HopPlayer *)g_hero_l03_state_block).field_160, &(*(HopPlayer *)g_hero_l03_state_block).field_A60);
        (*(HopPlayer *)g_hero_l03_state_block).field_1B4 = (*(HopPlayer *)g_hero_l03_state_block).field_174;
        return;
    }

    if ((*(HopPlayer *)g_hero_l03_state_block).state == 0x10) {
        if ((*(HopPlayer *)g_hero_l03_state_block).state_time > 0x36)
            ApproachValue(&(*(HopPlayer *)g_hero_l03_state_block).field_520, 0.0069444444961845875f, 0.0019444444915279746f);
        if ((*(HopPlayer *)g_hero_l03_state_block).state_time <= 0x36)
            (*(HopPlayer *)g_hero_l03_state_block).field_1B0 = (*(HopPlayer *)g_hero_l03_state_block).field_454;
        else
            (*(HopPlayer *)g_hero_l03_state_block).field_1B0 = 0.05833333730697632f;
        hero_approach_speed(0.012222222983837128f, 0.0125f);
        cam_set_view_space_vector_length(0.0f, &(*(HopPlayer *)g_hero_l03_state_block).vel_x, &(*(HopPlayer *)g_hero_l03_state_block).vel_x);
        cam_offset_point_by_side_direction(&(*(HopPlayer *)g_hero_l03_state_block).vel_x, &(*(HopPlayer *)g_hero_l03_state_block).vel_x, (*(HopPlayer *)g_hero_l03_state_block).field_1B4);
        return;
    }

    if ((*(HopPlayer *)g_hero_l03_state_block).state == 0x1B) {
        if ((*(HopPlayer *)g_hero_l03_state_block).state_time > 0x28) {
            hero_steer_heading(0.04f, 0.2f, 0.2501639127731323f, 0);
            hero_approach_velocity(0.0055555556900799274f);
        }
        if ((*(HopPlayer *)g_hero_l03_state_block).anim_time >= 13.0f && (*(HopPlayer *)g_hero_l03_state_block).anim_time <= 30.0f) {
            if ((*(HopPlayer *)g_hero_l03_state_block).anim_time > 27.0f)
                ApproachValue(&(*(HopPlayer *)g_hero_l03_state_block).field_4BC, 0.0f, 0.002222222276031971f);
            else
                ApproachValue(&(*(HopPlayer *)g_hero_l03_state_block).field_4BC, 0.03333333507180214f, 0.002222222276031971f);
        }
        temp.f.x = (*(HopPlayer *)g_hero_l03_state_block).field_4BC;
        temp.f.y = 0.0f;
        temp.f.z = FastVecDot(&(*(HopPlayer *)g_hero_l03_state_block).vel_x, &(*(HopPlayer *)g_hero_l03_state_block).field_20);
        matrix_mul_vec3(&(*(HopPlayer *)g_hero_l03_state_block).vel_x, &temp, &(*(HopPlayer *)g_hero_l03_state_block));
        return;
    }

    if ((*(HopPlayer *)g_hero_l03_state_block).state == 0x48) {
        if ((*(HopPlayer *)g_hero_l03_state_block).anim_time >= 5.0f && (*(HopPlayer *)g_hero_l03_state_block).anim_time <= 18.0f) {
            if ((*(HopPlayer *)g_hero_l03_state_block).anim_time > 15.0f)
                ApproachValue(&(*(HopPlayer *)g_hero_l03_state_block).field_4BC, 0.0f, 0.002222222276031971f);
            else
                ApproachValue(&(*(HopPlayer *)g_hero_l03_state_block).field_4BC, 0.02083333395421505f, 0.002222222276031971f);
        }
        temp.f.x = (*(HopPlayer *)g_hero_l03_state_block).field_4BC;
        temp.f.y = 0.0f;
        temp.f.z = FastVecDot(&(*(HopPlayer *)g_hero_l03_state_block).vel_x, &(*(HopPlayer *)g_hero_l03_state_block).field_20);
        matrix_mul_vec3(&(*(HopPlayer *)g_hero_l03_state_block).vel_x, &temp, &(*(HopPlayer *)g_hero_l03_state_block));
        return;
    }

    if ((*(HopPlayer *)g_hero_l03_state_block).state == 0xB) {
        (*(HopPlayer *)g_hero_l03_state_block).facing_angle = (*(HopPlayer *)g_hero_l03_state_block).field_4C4;
        qcopy(&(*(HopPlayer *)g_hero_l03_state_block).field_190, &(*(HopPlayer *)g_hero_l03_state_block).field_480);
        hero_steer_heading(0.04f, 0.2f, 0.116355299949646f, 0);
        if ((*(HopPlayer *)g_hero_l03_state_block).field_4D4 != 3)
            (*(HopPlayer *)g_hero_l03_state_block).field_1B4 = (*(HopPlayer *)g_hero_l03_state_block).field_4D8;
        else
            (*(HopPlayer *)g_hero_l03_state_block).field_1B4 = 0.0f;
        if ((*(HopPlayer *)g_hero_l03_state_block).field_52D) {
            step = (*(HopPlayer *)g_hero_l03_state_block).field_24B8 * 0.0833333358168602f;
            if (step < 0.03333333507180214f)
                step = 0.03333333507180214f;
            ApproachValue(&(*(HopPlayer *)g_hero_l03_state_block).field_4DC, step, 0.010277777910232544f);
            (*(HopPlayer *)g_hero_l03_state_block).field_1B4 = (*(HopPlayer *)g_hero_l03_state_block).field_174;
        } else {
            if ((*(HopPlayer *)g_hero_l03_state_block).field_49E && (*(HopPlayer *)g_hero_l03_state_block).field_4AE <= 11)
                ApproachValue(&(*(HopPlayer *)g_hero_l03_state_block).field_4DC, 0.0f, 0.002222222276031971f);
            else
                ApproachValue(&(*(HopPlayer *)g_hero_l03_state_block).field_4DC, 0.07f, 0.002222222276031971f);
        }
        if (!(*(HopPlayer *)g_hero_l03_state_block).field_22C3) {
            (*(HopPlayer *)g_hero_l03_state_block).vel_x = FastCos((*(HopPlayer *)g_hero_l03_state_block).field_4C0);
            (*(HopPlayer *)g_hero_l03_state_block).vel_x *= (*(HopPlayer *)g_hero_l03_state_block).field_4DC;
            (*(HopPlayer *)g_hero_l03_state_block).vel_y = FastSin((*(HopPlayer *)g_hero_l03_state_block).field_4C0);
            (*(HopPlayer *)g_hero_l03_state_block).vel_y *= (*(HopPlayer *)g_hero_l03_state_block).field_4DC;
        } else {
            cam_set_view_space_vector_length((*(HopPlayer *)g_hero_l03_state_block).field_4DC, &temp, &(*(HopPlayer *)g_hero_l03_state_block).field_470);
            cam_set_view_space_height(0.0f, &temp, &temp);
            cam_set_view_space_vector_length(0.0f, &(*(HopPlayer *)g_hero_l03_state_block).vel_x, &(*(HopPlayer *)g_hero_l03_state_block).vel_x);
            FastVecAdd(&(*(HopPlayer *)g_hero_l03_state_block).vel_x, &(*(HopPlayer *)g_hero_l03_state_block).vel_x, &temp);
        }
        if (!(*(HopPlayer *)g_hero_l03_state_block).field_22C3 && !(*(HopPlayer *)g_hero_l03_state_block).field_52D) {
            scale = (*(HopPlayer *)g_hero_l03_state_block).field_4D8 * FastSin(FastDiffRots((*(HopPlayer *)g_hero_l03_state_block).field_4C4, (*(HopPlayer *)g_hero_l03_state_block).field_4C0));
            (*(HopPlayer *)g_hero_l03_state_block).vel_x += FastCos((*(HopPlayer *)g_hero_l03_state_block).field_4C4) * scale;
            (*(HopPlayer *)g_hero_l03_state_block).vel_y += FastSin((*(HopPlayer *)g_hero_l03_state_block).field_4C4) * scale;
        }
        hero_build_move_impulse(0.7f, 0.0f);
        qcopy(&(*(HopPlayer *)g_hero_l03_state_block).field_160, &(*(HopPlayer *)g_hero_l03_state_block).field_A60);
        return;
    }

    if ((*(HopPlayer *)g_hero_l03_state_block).state == 0x11) {
        (*(HopPlayer *)g_hero_l03_state_block).facing_angle = (*(HopPlayer *)g_hero_l03_state_block).field_4F0.f.w;
        qcopy(&(*(HopPlayer *)g_hero_l03_state_block).field_190, &(*(HopPlayer *)g_hero_l03_state_block).field_4F0);
        if ((*(HopPlayer *)g_hero_l03_state_block).state_time > 9)
            hero_steer_heading(0.041999999433755875f, 0.2f, 0.1978040188550949f, -1);
        if ((*(HopPlayer *)g_hero_l03_state_block).state_time > 8) {
            if (!(*(HopPlayer *)g_hero_l03_state_block).field_348) {
                (*(HopPlayer *)g_hero_l03_state_block).vel_x = FastCos((*(HopPlayer *)g_hero_l03_state_block).facing_angle) * 0.08166667073965073f;
                (*(HopPlayer *)g_hero_l03_state_block).vel_y = FastSin((*(HopPlayer *)g_hero_l03_state_block).facing_angle) * 0.08166667073965073f;
            } else {
                cam_set_view_space_vector_length(0.0f, &(*(HopPlayer *)g_hero_l03_state_block).vel_x, &(*(HopPlayer *)g_hero_l03_state_block).vel_x);
                vec_scale_to_length(&temp, &(*(HopPlayer *)g_hero_l03_state_block).field_190, 0.08166667073965073f);
                FastVecAdd(&(*(HopPlayer *)g_hero_l03_state_block).vel_x, &(*(HopPlayer *)g_hero_l03_state_block).vel_x, &temp);
            }
        }
        (*(HopPlayer *)g_hero_l03_state_block).field_1B4 = (*(HopPlayer *)g_hero_l03_state_block).field_174;
        return;
    }

    if ((*(HopPlayer *)g_hero_l03_state_block).state == 0x81 && !g_hero_l03_block_flag[0]) {
        hero_steer_heading(0.04f, 0.2f, (*(HopPlayer *)g_hero_l03_state_block).field_494, 0);
        (*(HopPlayer *)g_hero_l03_state_block).field_1B4 = 0.0f;
        return;
    }

    if ((*(HopPlayer *)g_hero_l03_state_block).state == 0x2C) {
        float angle = (*(HopPlayer *)g_hero_l03_state_block).rot_z;
        float delta;

        (*(HopPlayer *)g_hero_l03_state_block).field_1A8 = math_approach_with_velocity(&angle, &(*(HopPlayer *)g_hero_l03_state_block).field_1A4, 0, (*(HopPlayer *)g_hero_l03_state_block).facing_angle,
                                             0.017999999225139618f, 0.2f, 0.12217307090759277f);
        delta = fast_subtract_rotations(angle, (*(HopPlayer *)g_hero_l03_state_block).rot_z);
        hero_start_pose_offset(0.0f, 0.0f, delta);
    } else {
        float oldAngle = (*(HopPlayer *)g_hero_l03_state_block).facing_angle;

        qcopy(&temp, &(*(HopPlayer *)g_hero_l03_state_block).field_190);
        if ((*(HopPlayer *)g_hero_l03_state_block).field_1454) {
            (*(HopPlayer *)g_hero_l03_state_block).facing_angle = (*(HopSavedState *)g_hero_l03_state_alias).angle;
            qcopy(&(*(HopPlayer *)g_hero_l03_state_block).field_190, &(*(HopSavedState *)g_hero_l03_state_alias).basis);
        }
        hero_steer_heading(0.04f, 0.2f, (*(HopPlayer *)g_hero_l03_state_block).field_494, 0);
        if ((*(HopPlayer *)g_hero_l03_state_block).field_1454) {
            (*(HopPlayer *)g_hero_l03_state_block).field_1458 = oldAngle;
            qcopy(&(*(HopPlayer *)g_hero_l03_state_block).field_1440, &temp);
            (*(HopPlayer *)g_hero_l03_state_block).facing_angle = oldAngle;
            qcopy(&(*(HopPlayer *)g_hero_l03_state_block).field_190, &(*(HopPlayer *)g_hero_l03_state_block).field_1440);
        }
    }

    hero_build_move_impulse(0.7f, 0.0f);
    qcopy(&(*(HopPlayer *)g_hero_l03_state_block).field_160, &(*(HopPlayer *)g_hero_l03_state_block).field_A60);

    step = 0.0055555556900799274f;
    if ((*(HopPlayer *)g_hero_l03_state_block).field_1B0 < g_hero_camera_speed_params[0] * 0.0033333336468786f) {
        if ((*(HopPlayer *)g_hero_l03_state_block).field_229C == 2) {
            float brake = (*(HopPlayer *)g_hero_l03_state_block).field_A84;
            float angle = cam_get_view_space_vector_length(&(*(HopPlayer *)g_hero_l03_state_block).vel_x);

            ApproachValue(&angle, 0.0f, brake);
            cam_set_view_space_vector_length(angle, &(*(HopPlayer *)g_hero_l03_state_block).vel_x, &(*(HopPlayer *)g_hero_l03_state_block).vel_x);
            return;
        }
        if ((*(HopPlayer *)g_hero_l03_state_block).field_34A)
            step = 0.003055555745959282f;
        else
            step = (*(HopPlayer *)g_hero_l03_state_block).field_524 ? 0.0005555555690079927f : 0.002222222276031971f;
    }

    hero_approach_velocity(step);
}


/* rac1-decomp src/overlays/shared/camera_001FC308.c: func_L02_001FC308 */
/* Adapted from Lombyte (GPL-3.0) for PAL by OpenRAC's tools/port.py: src/overlays/shared/gameplay/camera/001fc008.c, FUN_L02_001fc008. */
/* Remembers an id in a list of up to 16, unless it is already there. */
void register_camera_update_callback(int id) {
    int i;

    if (r1_D_L02_0015F04C < 16) {
        for (i = 0; i < r1_D_L02_0015F04C; i++) {
            if (id == r1_D_L02_00169670[i]) {
                return;
            }
        }
        r1_D_L02_00169670[r1_D_L02_0015F04C++] = id;
    }
}




ASM_FUNC("asm/levels", func_L03_002EFB60);


/* Emits two particle groups scaled by the object's transformed basis length. */
void EmitScaledObjectParticles(Moby *object)
{
    float matrix[16], point[4], velocity[4];
    float weight, radius, energy;
    short type = object->oclass;

    if ((type != 0x2EE /* moby class 750 */ && type != 0xCE0 /* moby class 3296 */) || object == 0)
        return;

    moby_transform_joint_point(object, 0, matrix);
    weight = FastVecLength(matrix) * 0.9746588468551636f;
    if (weight > 1.0f)
        weight = 1.0f;
    energy = weight * 44000.0f + 6000.0f;
    radius = weight * 0.02f + 0.01f;
    vec_scale_to_length(velocity, matrix + 8, weight * -0.025f + -0.025f);

    /* Larger smoke puffs with random spin. */
    {
        int i;
        short duration;
        int mode;
        unsigned char alpha;

        duration = 6;
        mode = 2;
        alpha = 0x50;
        FastVecAdd(point, matrix + 12, velocity);
        i = 1;
        do {
            Particle *particle;
            int spin;

            spin = math_random_int_below(16);
            if (math_random_int_below(2))
                spin = -spin;
            particle = SpawnSpinningSparkParticle(point, radius, 1.0f, 0.75f, spin, g_effect_descriptor_default, energy, 0x503030FF, 0);
            if (particle != 0) {
                ParticlePayload *payload = &particle->payload;

                particle->life.duration = duration;
                payload->mode = mode;
                payload->alpha = alpha;
                payload->alpha_copy = particle->life.duration_lo;
            }
            i--;
        } while (i >= 0);
    }

    energy = weight * 25000.0f + 5000.0f;
    radius = weight * 0.015000000596046448f + 0.01f;
    vec_scale_to_length(velocity, matrix + 8, weight * -0.015000000596046448f + -0.01f);

    /* Smaller, short-lived sparks. */
    {
        short duration;
        int mode;
        unsigned char alpha;

        duration = 2;
        mode = 2;
        alpha = 0x7F;
        FastVecAdd(point, matrix + 12, velocity);
        {
            int j;

            j = 4;
            do {
                Particle *particle;

                particle = SpawnSpinningSparkParticle(point, radius, 1.0f, 1.0f, 16, g_effect_descriptor_default, energy, 0x7FFFFFFF, 0);
                if (particle != 0) {
                    ParticlePayload *payload = &particle->payload;

                    particle->life.duration = duration;
                    particle->variation = math_random_int_below(255);
                    payload->mode = mode;
                    payload->alpha = alpha;
                    payload->alpha_copy = particle->life.duration_lo;
                }
                j--;
            } while (j >= 0);
        }
    }
}


/* func_L03_00329EF0 is defined in L03_002AB5C8-region.c. */


/* func_L03_00339128 is defined in L03_00339128-qcopy.c. */

/* Starts an effect only when the entry is in use and the check on it passes. */
void part_start_effect_if_active(unsigned char *effect) {
    if (*(short *)(effect + 0xA) == -1)
        return;
    if (func_2EEC20(effect + 0xA) == 0)
        return;
    func_331270(effect);
}


/* func_L03_0038AB30 is defined in L03_002AB5C8-ribbon.c (its own loop-pass flags). */

/* func_L03_0038B238 is defined in L03_002AB5C8-g8.c (this unit has no $gp access for it). */


/* Sets up an effect record with the same value in its first four slots and default scales. */
void part_l03_init_effect_record(unsigned char *effect, int param_a, int param_b, int fill_value) {
    unsigned char *record = effect;
    int value = fill_value;

    func_2ECA50(effect, param_a, param_b, 0x80);
    *(int *)(record + 0x4C) = value;
    *(int *)(record + 0x48) = value;
    *(int *)(record + 0x44) = value;
    *(int *)(record + 0x40) = value;
    *(int *)(record + 0x50) = 0;
    *(int *)(record + 0x54) = 0;
    *(int *)(record + 0x58) = 0;
    *(float *)(record + 0x5C) = 1.0f;
    *(float *)(record + 0x60) = 1.0f;
    *(int *)(record + 0x64) = 0;
    *(float *)(record + 0x68) = 1.0f;
    *(float *)(record + 0x6C) = 1.0f;
    *(long long *)(record + 0x70) = 5;
}

extern void vec_average_list(void *, void *, int);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern float (*g_path_l03_entry_table[])[4];

/* Effect state hung off an object: four vertex-table indices, a vertex count and an offset. */
typedef struct {
    unsigned char pad_0[0x28];
    int groups[4];
    int count;
    unsigned char pad_3C[0xA4];
    float offset[4];
} VertexGroupState;

/* Adjusts each vertex of the object's groups relative to a computed centre, then offsets it by the state vector. */
void moby_recenter_group_vertices(Moby *object)
{
    float center[4];
    VertexGroupState *state = (VertexGroupState *)object->pvars;
    float (**table)[4] = g_path_l03_entry_table;
    float (*vertices)[4];
    int i, j;

    for (i = 0; i < 4; i++) {
        vertices = table[state->groups[i]];
        if (vertices != 0) {
            vec_average_list(center, vertices, state->count);
            for (j = 0; j < state->count; j++) {
                FastVecSub(vertices + j + 1, vertices + j + 1, center);
                FastVecAdd(vertices + j + 1, vertices + j + 1, state->offset);
            }
        }
    }
}




/* Fires a trigger on the object when the hero is standing close to it. */
void moby_trigger_when_hero_near(unsigned char *object) {
    unsigned char *hero = g_hero_l03_state_block;

    if (*(unsigned char *)(hero + 0x22B4) == 0)
        if (func_2EF158(hero + 0x80, object + 0x10) < 1.7f)
            func_2B8300(1, 0x3F, object);
}


/* Returns true when the object is in state 1. */
int moby_l03_is_state_one(unsigned char *object) { return object[0x20] == 1; }



float bot_compute_speed_from_turn(unsigned char *);

/* Asks where a bot should go next and moves it that way, returning the result of the check. */
int bot_move_toward_waypoint(Moby *object, int index, int use_extra) {
    BotVars *state = object->pvars;
    float extra = 0.0f;
    float out;
    int result;

    if (use_extra != 0)
        extra = bot_compute_speed_from_turn(object);
    result = func_419B10((void *)state->route, object->position, index, &out, &state->route_start, &state->route_end, extra,
                    state->move.radius);
    func_32D0F0(object, index, out);
    return result;
}

/* func_L03_003C4240 is defined in L03_002AB5C8-g8.c (it reads two $gp constants). */

/* func_L03_003C4368 is defined in L03_003C4368-g8.c. */

/* func_L03_003C4468 is defined in L03_003C4468-flags.c. */

/* func_L03_003C4578 is defined in L03_002AB5C8-g8.c (it reads $gp data). */


/* func_L03_003C4A10 is defined in L03_002AB5C8-g8.c (it reads $gp data). */

extern int fast_dec_word_timer(void *);

extern float math_random_signed_float_range(float, float);

extern float math_random_float_range(float, float);

extern int math_random_int_range(int, int);

extern int math_random_int_below(int);

/* The level's own copy of the object's tilt routine (func_L03_003C4A10), at another address
   in every level that has it. */
extern void ref_L03_003C4BD8_00(unsigned char *, void *);

/* The position the tilt is measured from: a four-float vector in the boot's resident data. */
extern char g_zero_l00_vector[];

/* Every so often picks a new random head tilt for the bot, or makes it look toward a fixed point. */
void bot_update_head_tilt(Moby *object) {
    BotVars *state = object->pvars;
    float tilt_yaw;
    float tilt_pitch;
    int look_at_point;

    if (fast_dec_word_timer(state->unk_384) != 0) {
        if (object->behavior == 2) {
            *(float *)&state->unk_384[4] = math_random_signed_float_range(5.0f, 60.0f) * 0.017453294f;
            *(float *)&state->unk_384[8] = math_random_float_range(-20.0f, 0.0f) * 0.017453294f;
            *(int *)state->unk_384 = math_random_int_range(30, 45);
            *(int *)&state->unk_384[12] = 0;
        } else {
            *(float *)&state->unk_384[4] = math_random_signed_float_range(5.0f, 20.0f) * 0.017453294f;
            *(float *)&state->unk_384[8] = math_random_float_range(-15.0f, 5.0f) * 0.017453294f;
            look_at_point = (math_random_int_below(4) == 0);
            *(int *)&state->unk_384[12] = look_at_point;
            if (look_at_point) {
                *(int *)state->unk_384 = math_random_int_range(180, 300);
            } else {
                *(int *)state->unk_384 = math_random_int_range(60, 120);
            }
        }
    }

    if (*(int *)&state->unk_384[12] != 0) {
        ref_L03_003C4BD8_00(object, g_zero_l00_vector);
    } else {
        tilt_yaw = *(float *)&state->unk_384[8];
        tilt_pitch = *(float *)&state->unk_384[4];
        /* This cc1 emits the two pairs of stores in the opposite order to the source, so the
           pair at 0x324 comes first here to land them at 0x2A4 as the retail has them. */
        state->body_turn.goal[1] = tilt_yaw;
        state->body_turn.goal[2] = tilt_pitch;
        state->head_turn.goal[1] = tilt_yaw;
        state->head_turn.goal[2] = tilt_pitch;
    }
}

/* The level's entity table base, the group count and the table of group id lists (in the
   resident image: the list of group g ends after its first entry with bit 15 set). */
extern unsigned char *g_moby_record_base __attribute__((sda));

extern int g_object_group_count[] __attribute__((sda));

extern unsigned short *g_entity_id_lists[];

/* The part of the object's private state (at +0x68) that these walks read: eight group ids at
   +0x200 and the id of an entity at +0x220. */
typedef struct {
    unsigned char pad0[0x200];
    int ids[8];
    unsigned int ref220;
} L03GroupState;

extern unsigned int moby_get_count_in_state_two(unsigned char *);

extern int route_check_points(unsigned int, void *, void *);

extern float vec_distance_xy(void *, void *);

extern float math_fabs(float);

/* Returns the entity nearest to the object, within 15.0, among its eight groups, that has bit 12
   of its flags at 0x34 set, a value of 5 at 0x46 of the record at 0x24, a height (at 0x18)
   within 1.5 of the object's and that func_L03_00419BD8 accepts, or 0. */
unsigned char *moby_find_nearest_tilt_target(Moby *object) {
    L03GroupState *vars = object->pvars;
    unsigned short *id_list;
    Moby *entity;
    unsigned char *best = 0;
    float best_distance = 15.0f;
    float distance;
    int i;

    for (i = 0; i < 8; i++) {
        for (id_list = g_entity_id_lists[vars->ids[i]];
             (vars->ids[i] & 0xFF) != 0xFF && vars->ids[i] <= g_object_group_count[0] && id_list != 0 &&
             ((short)id_list[-1] >= 0 || id_list == g_entity_id_lists[vars->ids[i]]);
             id_list++) {
            entity = g_moby_record_base + ((*id_list & 0x7FFF) << 8);
            if (entity == 0)
                break;
            if (entity->state == 0xFE)
                continue;
            if (entity->state == 0xFD)
                continue;
            if (entity->flags & 0x1000) {
                if (*(short *)((unsigned char *)entity->pclass + 0x46) == 5) {
                    if (math_fabs(object->position[2] - entity->position[2]) < 1.5f) {
                        if (route_check_points(vars->ref220, object->position, entity->position)) {
                            distance = vec_distance_xy(object->position, entity->position);
                            if (distance < best_distance) {
                                best_distance = distance;
                                best = entity;
                            }
                        }
                    }
                }
            }
        }
    }
    return best;
}

/* Returns the entity of class 0xEF9 nearest to the object, within 15.0, among its eight groups
   (func_L03_004197A8 and func_L03_00419BD8 must both accept it), or 0. */
unsigned char *moby_find_nearest_entity_a(Moby *object) {
    L03GroupState *vars = object->pvars;
    unsigned short *id_list;
    unsigned char *entity;
    unsigned char *best = 0;
    float best_distance = 15.0f;
    float distance;
    int i;

    for (i = 0; i < 8; i++) {
        for (id_list = g_entity_id_lists[vars->ids[i]];
             (vars->ids[i] & 0xFF) != 0xFF && vars->ids[i] <= g_object_group_count[0] && id_list != 0 &&
             ((short)id_list[-1] >= 0 || id_list == g_entity_id_lists[vars->ids[i]]);
             id_list++) {
            entity = g_moby_record_base + ((*id_list & 0x7FFF) << 8);
            if (entity == 0)
                break;
            if (*(short *)(entity + 0xAA) == 0xEF9 /* moby class 3833 */) {
                if (moby_get_count_in_state_two(entity)) {
                    if (route_check_points(vars->ref220, object->position, entity + 0x10)) {
                        distance = vec_distance_xy(object->position, entity + 0x10);
                        if (distance < best_distance) {
                            best_distance = distance;
                            best = entity;
                        }
                    }
                }
            }
        }
    }
    return best;
}

extern unsigned int moby_check_against_stored_value(unsigned char *, unsigned char *);

/* Returns the first entity of class 0x97A, in the object's eight groups, that
   func_L03_003CAAC8 finds near the object or near the player, or 0. The group table is reached
   through a local pointer: with its address computed once outside the loops, the walk's other
   constants (0x97A, 0xFF, the player's address) all fit loop.c's budget for moving invariants
   out of the walk, as in retail. */
unsigned char *moby_find_entity_nearby(Moby *object) {
    L03GroupState *vars = object->pvars;
    unsigned short **group_table = g_entity_id_lists;
    unsigned short *id_list;
    unsigned char *entity;
    int i;

    for (i = 0; i < 8; i++) {
        for (id_list = group_table[vars->ids[i]];
             (vars->ids[i] & 0xFF) != 0xFF && vars->ids[i] <= g_object_group_count[0] && id_list != 0 &&
             ((short)id_list[-1] >= 0 || id_list == group_table[vars->ids[i]]);
             id_list++) {
            entity = g_moby_record_base + ((*id_list & 0x7FFF) << 8);
            if (entity == 0)
                break;
            if (*(short *)(entity + 0xAA) == 0x97A /* moby class 2426 */) {
                if (moby_check_against_stored_value(entity, object->position))
                    return entity;
                if (moby_check_against_stored_value(entity, g_hero_l03_state_block + 0x80))
                    return entity;
            }
        }
    }
    return 0;
}

extern int moby_is_first_state(unsigned char *);

/* Returns the entity of class 0xE87 or 0xE88 in state 1 nearest to the object, within 14.0,
   among its eight groups, or 0. */
unsigned char *moby_find_nearest_entity_b(Moby *object) {
    L03GroupState *vars = object->pvars;
    unsigned short *id_list;
    unsigned char *entity;
    unsigned char *best = 0;
    float best_distance = 14.0f;
    float distance;
    int i;

    for (i = 0; i < 8; i++) {
        for (id_list = g_entity_id_lists[vars->ids[i]];
             (vars->ids[i] & 0xFF) != 0xFF && vars->ids[i] <= g_object_group_count[0] && id_list != 0 &&
             ((short)id_list[-1] >= 0 || id_list == g_entity_id_lists[vars->ids[i]]);
             id_list++) {
            entity = g_moby_record_base + ((*id_list & 0x7FFF) << 8);
            if (entity == 0)
                break;
            if (*(unsigned short *)(entity + 0xAA) == 0xE87 /* moby class 3719 */ || *(unsigned short *)(entity + 0xAA) == 0xE88 /* moby class 3720 */) {
                if (moby_is_first_state(entity)) {
                    distance = vec_distance_xy(object->position, entity + 0x10);
                    if (distance < best_distance) {
                        best_distance = distance;
                        best = entity;
                    }
                }
            }
        }
    }
    return best;
}

extern int moby_is_in_state_one(unsigned char *);

/* Returns the entity of class 0xB10, or of class 0xF4D that func_L03_003CA280 accepts (state 1),
   nearest to the object, within 10.0, among its eight groups (entities in state 0xFE or 0xFD are
   skipped), or 0. The group table goes through a local pointer, as in func_L03_003C5128: that is
   what leaves 0xFE out of loop.c's budget for hoisting the walk's constants, as in retail. */
unsigned char *moby_find_nearest_pickup_target(Moby *object) {
    L03GroupState *vars = object->pvars;
    unsigned short **group_table = g_entity_id_lists;
    unsigned short *id_list;
    Moby *entity;
    unsigned char *best = 0;
    float best_distance = 10.0f;
    float distance;
    int class_id;
    int i;

    for (i = 0; i < 8; i++) {
        for (id_list = group_table[vars->ids[i]];
             (vars->ids[i] & 0xFF) != 0xFF && vars->ids[i] <= g_object_group_count[0] && id_list != 0 &&
             ((short)id_list[-1] >= 0 || id_list == group_table[vars->ids[i]]);
             id_list++) {
            entity = g_moby_record_base + ((*id_list & 0x7FFF) << 8);
            if (entity == 0)
                break;
            if (entity->state == 0xFE)
                continue;
            if (entity->state == 0xFD)
                continue;
            class_id = entity->oclass;
            if (class_id == 0xB10 /* moby class 2832 */ || class_id == 0xF4D /* moby class 3917 */) {
                if (class_id == 0xF4D && moby_is_in_state_one(entity) == 0)
                    continue;
                distance = vec_distance_xy(object->position, entity->position);
                if (distance < best_distance) {
                    best_distance = distance;
                    best = entity;
                }
            }
        }
    }
    return best;
}

extern int coll_test_point(void *, int, void *, float);

extern float coll_probe_ground_height_below(void *, int, float);

extern float fast_vec_dist(void *, void *);

typedef struct {
    unsigned char pad0[0x200];
    int ids[8];
    unsigned int ref220;
    unsigned char pad1[0x354 - 0x224];
    unsigned char *target;
} L03SeekState;

/* Picks the object's target or a nearer reachable entity (type 0x972) from its eight groups,
   then copies that entity's position to a1 (height set by func_002A89A8) and its 0xF0 vector
   to a2. */
void ChooseVisibleGroupTarget(Moby *object, float *out_position, float *out_forward) {
    L03SeekState *vars = object->pvars;
    unsigned char *chosen;
    unsigned char *reachable;
    unsigned char *entity;
    unsigned short *id_list;
    float best_distance;
    float distance;
    float lifted[4] __attribute__((aligned(16)));
    int can_reach;
    int i;

    best_distance = fast_vec_dist(object->position, vars->target + 0x10);
    chosen = vars->target;
    if (route_check_points(vars->ref220, object->position, chosen + 0x10))
        reachable = vars->target;
    else
        reachable = 0;
    for (i = 0; i < 8; i++) {
        for (id_list = g_entity_id_lists[vars->ids[i]];
             (vars->ids[i] & 0xFF) != 0xFF && vars->ids[i] <= g_object_group_count[0] && id_list != 0 &&
             ((short)id_list[-1] >= 0 || id_list == g_entity_id_lists[vars->ids[i]]);
             id_list++) {
            entity = g_moby_record_base + ((*id_list & 0x7FFF) << 8);
            if (entity == 0)
                break;
            if (*(short *)(entity + 0xAA) == 0x972 /* moby class 2418 */) {
                distance = vec_distance_xy(object->position, entity + 0x10);
                if (distance < best_distance) {
                    qcopy(lifted, entity + 0x10);
                    lifted[2] += 1.0f;
                    if (coll_test_point(lifted, 0, object, 0.5f) == 0) {
                        chosen = entity;
                        can_reach = route_check_points(vars->ref220, object->position, entity + 0x10);
                        best_distance = distance;
                        if (can_reach)
                            reachable = chosen;
                    }
                }
            }
        }
    }
    if (reachable)
        chosen = reachable;
    qcopy(out_forward, chosen + 0xF0);
    qcopy_nc(out_position, chosen + 0x10);
    out_position[2] = coll_probe_ground_height_below(out_position, 0, 0.5f);
}


/* func_L03_003C58F0 is defined in L03_002AB5C8-g8.c (it reads the group count through $gp). */

/* Works out a speed-like value from the bot's turn amount, capped, times its count. */
float bot_compute_speed_from_turn(unsigned char *object) {
    BotVars *vars = ((Moby *)object)->pvars;
    float amount = func_2EF670(vars->move.target_distance, 1.5f);
    float count;

    if (amount > 1.4959966f)
        amount = 1.4959966f;
    amount = amount * 0.2f;
    count = (float)vars->side;
    return amount * count;
}
