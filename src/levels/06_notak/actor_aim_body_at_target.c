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

/* Keeps the actor on the ground and turns its upper body toward the player while it attacks. */
void actor_aim_body_at_target(Moby *moby)
{
    NotakActorAimVars *vars = moby->pvars;
    float ground_height, angle;

    gfx_update_color_fade(moby, (char *)vars + 0x50);
    FastDecTimer((char *)vars + 0x24A);
    if (moby->state_time <= 0xFFFE)
        ++moby->state_time;
    ground_height = coll_probe_ground_height_below(moby->position, 0, 0.5f);
    if (math_fabs(moby->position[2] - ground_height) < 10.0f) {
        math_spring_float_to_goal(&moby->position[2], ground_height, 0.00083333341171965f,
                      0.010000000707805157f, 0.18000000715255737f, (char *)vars + 0x49C);
        if (moby->position[2] < ground_height)
            moby->position[2] = ground_height;
    }
    if (FastDiffRots(moby->rot[2],
                      fast_arc_tan(vars->unk_200 - moby->position[0],
                                    vars->unk_204 - moby->position[1]))
            <= 2.6179940700531006f && (unsigned char)(s8)moby->behavior == 2) {
        angle = fast_subtract_rotations(
            fast_arc_tan(vars->unk_200 - moby->position[0],
                          vars->unk_204 - moby->position[1]),
            moby->rot[2]);
        if (angle > 1.396263599395752f)
            angle = 1.396263599395752f;
        else if (angle < -1.396263599395752f)
            angle = -1.396263599395752f;
        vars->unk_588 = angle * 0.75f;
        vars->unk_508 = angle * 0.4f;
        moby_update_eased_node(moby, (char *)vars + 0x4A0, 1, 0.02f, 0.3f);
        moby_update_eased_node(moby, (char *)vars + 0x520, 2, 0.02f, 0.3f);
        value_set_and_smooth(moby, (char *)vars + 0x4A0, 2.5f, 1, 1);
    }
}
