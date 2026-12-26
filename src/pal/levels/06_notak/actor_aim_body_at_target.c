#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct NotakActorAimVars {
    /* 0x00 */ u8 pad_00[0x200];
    /* 0x200 */ f32 unk_200;
    /* 0x204 */ f32 unk_204;
    /* 0x208 */ u8 pad_208[0x300];
    /* 0x508 */ f32 unk_508;
    /* 0x50C */ u8 pad_50C[0x7C];
    /* 0x588 */ f32 unk_588;
} NotakActorAimVars;

/* func_PAL_L06_004238A0, the PAL copy of func_L06_0041F558: the same C, where the three
   func_002AA3A8 rates are scaled by 1.2f at build time and the two func_002AEC48 rates by
   1.44f at run time. They stay in locals so that the product is not folded. */

extern int FastDecTimer(char *);
extern float fast_arc_tan(float, float);
extern void value_set_and_smooth(char *, char *, float, int, int);
extern void gfx_update_color_fade(char *, char *);
extern float coll_probe_ground_height_below(char *, int, float);
extern float math_fabs(float);
extern float math_spring_float_to_goal(char *, float, float, float, float, char *);
extern float FastDiffRots(float, float);
extern float fast_subtract_rotations(float, float);
extern void moby_update_eased_node(char *, char *, int, float, float);

/* Keeps the actor on the ground and turns its upper body toward the player while it attacks (PAL: 50 Hz timings). */
void actor_aim_body_at_target_pal(Moby *obj)
{
    NotakActorAimVars *state = obj->pvars;
    float height, angle, speed, limit;

    gfx_update_color_fade(obj, (char *)state + 0x50);
    FastDecTimer((char *)state + 0x24A);
    if (obj->state_time <= 0xFFFE)
        ++obj->state_time;
    height = coll_probe_ground_height_below(obj->position, 0, 0.5f);
    if (math_fabs(obj->position[2] - height) < 10.0f) {
        math_spring_float_to_goal(&obj->position[2], height, 0.001f,
                      0.012000001f, 0.21600002f, (char *)state + 0x49C);
        if (obj->position[2] < height)
            obj->position[2] = height;
    }
    if (FastDiffRots(obj->rot[2],
                      fast_arc_tan(state->unk_200 - obj->position[0],
                                    state->unk_204 - obj->position[1]))
            <= 2.6179940700531006f && (unsigned char)(s8)obj->behavior == 2) {
        angle = fast_subtract_rotations(
            fast_arc_tan(state->unk_200 - obj->position[0],
                          state->unk_204 - obj->position[1]),
            obj->rot[2]);
        speed = 0.02f;
        limit = 0.3f;
        if (angle > 1.396263599395752f)
            angle = 1.396263599395752f;
        else if (angle < -1.396263599395752f)
            angle = -1.396263599395752f;
        state->unk_588 = angle * 0.75f;
        state->unk_508 = angle * 0.4f;
        moby_update_eased_node(obj, (char *)state + 0x4A0, 1, speed * 1.44f, limit * 1.44f);
        moby_update_eased_node(obj, (char *)state + 0x520, 2, speed * 1.44f, limit * 1.44f);
        value_set_and_smooth(obj, (char *)state + 0x4A0, 2.5f, 1, 1);
    }
}
