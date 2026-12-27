#include "common.h"
#include "structs/moby_blocks.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "pvars/bot.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/render.h"

extern void ref_L03_003C4240_00(unsigned char *, float);
extern void ref_L03_003C4240_01(unsigned char *, void *, int, float, float, float);
extern int ref_L03_003C4240_02(void *, void *, void *);
extern void ref_L03_003C4240_03(void *, void *);
extern float g_turn_move_accel __attribute__((sda));
extern float g_turn_move_speed __attribute__((sda));

/* Turns the object with its state: it stops when the state has no time left, otherwise it
   spreads the turn over the frame and lets the state and the object react to it. */
void moby_turn_toward_move_direction_pal(Moby *object) {
    BotVars *state = object->pvars;
    Moby *target;
    float value;
    float length;

    value = FastVecLength((float *)state->move.velocity);
    if (value <= 0.0f)
        return;
    length = FastVecLength((float *)state->move.velocity);
    if (length > PAL_SPEED(PER_SEC(1))) {
        value = fast_arc_tan(state->move.velocity[0], state->move.velocity[1]);
        value = FastAddRotations(value, PI);
        ref_L03_003C4240_00(object, value);
    }
    ref_L03_003C4240_01(object, object->position, 0x10, object->rot[2],
                        g_turn_move_speed * PAL_SPEED(PER_SEC(1)),
                        g_turn_move_accel * PAL_ACCEL(PER_SEC_SQ(1)));
    ref_L03_003C4240_02((void *)state->route, object->position, &state->route_start);
    target = state->move.wall_moby;
    if (target != 0) {
        if (target->oclass == MOBY_CLASS_BRIDGEBOT || target->oclass == MOBY_CLASS_BOT ||
            target->oclass == MOBY_CLASS_GADGEBOT)
            ref_L03_003C4240_03((unsigned char *)state->move.wall_moby, object->position);
    }
}

extern float g_moby_l03_push_scale __attribute__((sda));
extern float g_moby_push_clamp __attribute__((sda));

/* Pushes the object toward a target point by adding a scaled offset to its drift velocity. (PAL: 50 Hz scaling) */
void moby_push_toward_target_pal(Moby *object, void *target)
{
    float delta[4];
    BotVars *state;
    MobyRide *attachment;
    if (object->state != 4 && object->state != 2)
        return;
    state = object->pvars;
    if ((void *)state->move.ground_moby != 0) {
        attachment = (u8 *)moby_get_ride(state->move.ground_moby);
        if ((unsigned char *)attachment != 0 && 0.002f < math_fabs(attachment->step[2]))
            return;
    }
    FastVecSub(delta, object->position, target);
    delta[2] = 0.0f;
    vec_scale_to_length(delta, delta, (g_moby_l03_push_scale + g_moby_l03_push_scale) * PAL_ACCEL(PER_SEC_SQ(1)));
    FastVecAdd(state->move.velocity, state->move.velocity, delta);
    vec_clamp_length(state->move.velocity, g_moby_push_clamp * PAL_SPEED(PER_SEC(1)));
}

extern void part_spawn_at_attachment_points(unsigned char *);
extern int g_pulse_tint_kind_1_7_color_a __attribute__((sda));
extern int g_pulse_tint_kind_1_7_color_b[3] __attribute__((sda));
extern float g_pulse_tint_kind_1_7_speed __attribute__((sda));
extern int g_pulse_tint_kind_2_8_color_a __attribute__((sda));
extern int g_pulse_tint_kind_2_8_color_b[3] __attribute__((sda));
extern float g_pulse_tint_kind_8_speed __attribute__((sda));
extern float g_pulse_tint_kind_2_6_speed __attribute__((sda));
extern int g_pulse_tint_kind_3_color_a __attribute__((sda));
extern int g_pulse_tint_kind_3_color_b[3] __attribute__((sda));
extern int g_pulse_tint_kind_4_color_a __attribute__((sda));
extern int g_pulse_tint_kind_4_color_b[3] __attribute__((sda));
extern int g_pulse_tint_kind_5_color_a __attribute__((sda));
extern int g_pulse_tint_kind_5_color_b[3] __attribute__((sda));
extern int g_pulse_tint_kind_6_color_a __attribute__((sda));
extern int g_pulse_tint_kind_6_color_b[3] __attribute__((sda));
extern int g_pulse_tint_default_color_a __attribute__((sda));
extern int g_pulse_tint_default_color_b[3] __attribute__((sda));
extern float g_pulse_tint_default_speed __attribute__((sda));
extern int g_pulse_tint_frame_counter;
extern unsigned short *g_pulse_tint_group_id_lists[];
extern int g_pulse_tint_group_count __attribute__((sda));
extern unsigned char *g_pulse_tint_moby_base[3] __attribute__((sda));

/* Per object kind (object->kind: 1 and 7, 8, 2..6, else) it picks a pair of ids and a scale, turns
   the object's phase (the float at 0x35C of its state) by that scale, stores the result of
   FastTweenColor on the pair in object->tint, and, when the state's stamp is not the frame counter,
   stamps the counter into the state of every entity of its group and registers
   part_spawn_at_attachment_points for the object with gfx_add_draw_callback_first. */
void moby_pulse_tint_pal(Moby *object) {
    BotVars *state = object->pvars;
    int pair[2];
    float scale;
    float angle;
    float wave;
    unsigned short *id_list;
    Moby *other;
    unsigned int kind;

    if (object->in_view != 0) {
        kind = object->behavior;
        switch (kind) {
        case 1:
        case 7:
                    pair[0] = g_pulse_tint_kind_1_7_color_a;
                    pair[1] = g_pulse_tint_kind_1_7_color_b[0];
                    scale = g_pulse_tint_kind_1_7_speed * PAL_SPEED(DEG_PER_SEC(1));
                    goto join;
        case 8:
                    pair[0] = g_pulse_tint_kind_2_8_color_a;
                    pair[1] = g_pulse_tint_kind_2_8_color_b[0];
                    scale = g_pulse_tint_kind_8_speed * PAL_SPEED(DEG_PER_SEC(1));
                    goto join;
        case 2:
                    pair[0] = g_pulse_tint_kind_2_8_color_a;
                    pair[1] = g_pulse_tint_kind_2_8_color_b[0];
                    scale = g_pulse_tint_kind_2_6_speed * PAL_SPEED(DEG_PER_SEC(1));
                    goto join;
        case 3:
                    pair[0] = g_pulse_tint_kind_3_color_a;
                    pair[1] = g_pulse_tint_kind_3_color_b[0];
                    scale = g_pulse_tint_kind_2_6_speed * PAL_SPEED(DEG_PER_SEC(1));
                    goto join;
        case 4:
                    pair[0] = g_pulse_tint_kind_4_color_a;
                    pair[1] = g_pulse_tint_kind_4_color_b[0];
                    scale = g_pulse_tint_kind_2_6_speed * PAL_SPEED(DEG_PER_SEC(1));
                    goto join;
        case 5:
                    pair[0] = g_pulse_tint_kind_5_color_a;
                    pair[1] = g_pulse_tint_kind_5_color_b[0];
                    scale = g_pulse_tint_kind_2_6_speed * PAL_SPEED(DEG_PER_SEC(1));
                    goto join;
        case 6:
                    pair[0] = g_pulse_tint_kind_6_color_a;
                    pair[1] = g_pulse_tint_kind_6_color_b[0];
                    scale = g_pulse_tint_kind_2_6_speed * PAL_SPEED(DEG_PER_SEC(1));
                    goto join;
        case 0:
        default:
                    pair[0] = g_pulse_tint_default_color_a;
                    pair[1] = g_pulse_tint_default_color_b[0];
                    scale = g_pulse_tint_default_speed * PAL_SPEED(DEG_PER_SEC(1));
            join:
                    angle = FastAddRotations(state->phase, scale);
                    state->phase = angle;
                    wave = FastSin(angle);
                    object->glow_color = FastTweenColor(pair[0], pair[1], wave * 0.5f + 0.5f);
                    if (state->stamp != g_pulse_tint_frame_counter) {
                        for (id_list = g_pulse_tint_group_id_lists[object->group];
                             object->group != 0xFF && object->group <= g_pulse_tint_group_count && id_list != 0 &&
                             ((id_list != 0 && (short)id_list[-1] >= 0) || id_list == g_pulse_tint_group_id_lists[object->group]);
                             id_list++) {
                            other = (Moby *)(g_pulse_tint_moby_base[0] + ((*id_list & 0x7FFF) << 8));
                            if (other == 0)
                                break;
                            ((BotVars *)other->pvars)->stamp = g_pulse_tint_frame_counter;
                        }
                        gfx_add_draw_callback_first(part_spawn_at_attachment_points, object);
                    }
    }
}
}
