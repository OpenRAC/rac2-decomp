#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct HomingFollowerVars {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ f32 unk_30[4];
    /* 0x40 */ u8 pad_40[0x1C];
    /* 0x5C */ u32 unk_5C;
    /* 0x60 */ u8 pad_60[0x80];
    /* 0xE0 */ s32 unk_E0;
} HomingFollowerVars;

typedef int Quadword __attribute__((mode(TI)));
extern float FastVecDot(void *, void *);
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void moby_set_state(void *, int, int);
extern int moby_transform_point_and_rotation_by_parent(void *, void *, void *, void *, void *, void *);
extern void mat_combine_and_store(void *, void *, void *, void *);
extern int moby_is_state_two(char *);
extern char *g_homing_follower_check_moby_base __attribute__((sda));
extern char *g_homing_follower_parent_moby_base;
extern float g_homing_follower_free_speed __attribute__((sda));
extern float g_homing_follower_free_side_speed __attribute__((sda));

/* Per-state step of a homing object: state 0 starts it, state 1 steers it by the thing it
   follows (or just turns it) and then spins a short delay loop. */
void homing_follower_update_pal(Moby *moby) {
    HomingFollowerVars *vars = moby->pvars;
    float to_target[4];
    float forward[4];
    float side_vel[4];
    float dot;
    int i;

    switch (moby->state) {
    case 0:
        vars->unk_5C |= 4;
        moby->parts_left = 3;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (vars->unk_E0 == -1 ||
            moby_is_state_two(g_homing_follower_check_moby_base + (vars->unk_E0 << 8)) == 0) {
            vec_scale_to_length(vars->unk_30, moby->rot_rows[1], -(g_homing_follower_free_speed * 0.020000001f));
            moby->anim_speed = g_homing_follower_free_side_speed;
        } else {
            moby_transform_point_and_rotation_by_parent(moby, g_homing_follower_parent_moby_base + (vars->unk_E0 << 8), moby->position,
                          moby->rot, to_target, forward);
            to_target[2] = 0.0f;
            FastVecSub(side_vel, to_target, moby->position);
            *(Quadword *)to_target = *(Quadword *)side_vel;
            to_target[2] = 0.0f;
            forward[0] = FastCos(moby->rot[2] + 4.7123895f);
            forward[1] = FastSin(moby->rot[2] + 4.7123895f);
            forward[2] = 0.0f;
            dot = FastVecDot(to_target, forward);
            side_vel[0] = FastCos(moby->rot[2]) * dot * 0.1f;
            side_vel[1] = FastSin(moby->rot[2]) * dot * 0.1f;
            side_vel[2] = 0.0f;
            mat_combine_and_store((char *)vars + 0x20, side_vel, moby->rot, moby->rot);
            moby->anim_speed = dot * 49.999996f;
        }
        i = 6;
        while (--i >= 0)
            ;
        break;
    }
}
