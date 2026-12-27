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
#include "game/particles.h"

extern int moby_move_to_target_temp_limits_pal(unsigned char *, void *, int, float, float, float);
extern void moby_push_toward_target_any(void *, void *);
extern float g_turn_move_accel __attribute__((sda));
extern float g_turn_move_speed __attribute__((sda));

/* Turns the object with its state: it stops when the state has no time left, otherwise it
   spreads the turn over the frame and lets the state and the object react to it. */
void moby_turn_toward_move_direction_pal(Moby *object) {
    BotVars *vars = object->pvars;
    Moby *target;
    float turnValue;
    float length;

    turnValue = FastVecLength(vars->move.velocity);
    if (turnValue <= 0.0f)
        return;
    length = FastVecLength((float *)vars->move.velocity);
    if (length > PAL_SPEED(PER_SEC(1))) {
        turnValue = fast_arc_tan(vars->move.velocity[0], vars->move.velocity[1]);
        turnValue = FastAddRotations(turnValue, PI);
        moby_start_effect_from_entry(object, turnValue);
    }
    moby_move_to_target_temp_limits_pal(object, object->position, 0x10, object->rot[2],
                        g_turn_move_speed * PAL_SPEED(PER_SEC(1)),
                        g_turn_move_accel * PAL_ACCEL(PER_SEC_SQ(1)));
    route_lookup_node_index((void *)vars->route, object->position, &vars->route_start);
    target = (void *)vars->move.wall_moby;
    if (target != 0) {
        if (target->oclass == MOBY_CLASS_BRIDGEBOT || target->oclass == MOBY_CLASS_BOT ||
            target->oclass == MOBY_CLASS_GADGEBOT)
            moby_push_toward_target_any((unsigned char *)vars->move.wall_moby, object->position);
    }
}

extern float g_moby_push_scale_l03 __attribute__((sda));
extern float g_moby_push_clamp __attribute__((sda));

/* Pushes the object toward a target point by adding a scaled offset to its drift velocity. (PAL: 50 Hz scaling) */
void moby_push_toward_target_pal(Moby *object, void *target)
{
    float delta[4];
    BotVars *state;
    MobyRide *attachment;
    if (object->state != BOT_WAITS && object->state != BOT_STANDS)
        return;
    state = object->pvars;
    if ((void *)state->move.ground_moby != 0) {
        attachment = (u8 *)moby_get_ride(state->move.ground_moby);
        if ((unsigned char *)attachment != 0 && 0.002f < math_fabs(attachment->step[2]))
            return;
    }
    FastVecSub(delta, object->position, target);
    delta[2] = 0.0f;
    vec_scale_to_length(delta, delta, (g_moby_push_scale_l03 + g_moby_push_scale_l03) * PAL_ACCEL(PER_SEC_SQ(1)));
    FastVecAdd(state->move.velocity, state->move.velocity, delta);
    vec_clamp_length(state->move.velocity, g_moby_push_clamp * PAL_SPEED(PER_SEC(1)));
}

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
void moby_pulse_tint_pal(Moby *moby) {
    BotVars *vars = moby->pvars;
    int tint_colors[2];
    float phase_step;
    float new_phase;
    float wave;
    unsigned short *entry;
    Moby *other;
    unsigned int kind;

    if (moby->in_view != 0) {
        kind = moby->behavior;
        switch (kind) {
        case 1:
        case 7:
                    tint_colors[0] = g_pulse_tint_kind_1_7_color_a;
                    tint_colors[1] = g_pulse_tint_kind_1_7_color_b[0];
                    phase_step = g_pulse_tint_kind_1_7_speed * PAL_SPEED(DEG_PER_SEC(1));
                    goto join;
        case 8:
                    tint_colors[0] = g_pulse_tint_kind_2_8_color_a;
                    tint_colors[1] = g_pulse_tint_kind_2_8_color_b[0];
                    phase_step = g_pulse_tint_kind_8_speed * PAL_SPEED(DEG_PER_SEC(1));
                    goto join;
        case 2:
                    tint_colors[0] = g_pulse_tint_kind_2_8_color_a;
                    tint_colors[1] = g_pulse_tint_kind_2_8_color_b[0];
                    phase_step = g_pulse_tint_kind_2_6_speed * PAL_SPEED(DEG_PER_SEC(1));
                    goto join;
        case 3:
                    tint_colors[0] = g_pulse_tint_kind_3_color_a;
                    tint_colors[1] = g_pulse_tint_kind_3_color_b[0];
                    phase_step = g_pulse_tint_kind_2_6_speed * PAL_SPEED(DEG_PER_SEC(1));
                    goto join;
        case 4:
                    tint_colors[0] = g_pulse_tint_kind_4_color_a;
                    tint_colors[1] = g_pulse_tint_kind_4_color_b[0];
                    phase_step = g_pulse_tint_kind_2_6_speed * PAL_SPEED(DEG_PER_SEC(1));
                    goto join;
        case 5:
                    tint_colors[0] = g_pulse_tint_kind_5_color_a;
                    tint_colors[1] = g_pulse_tint_kind_5_color_b[0];
                    phase_step = g_pulse_tint_kind_2_6_speed * PAL_SPEED(DEG_PER_SEC(1));
                    goto join;
        case 6:
                    tint_colors[0] = g_pulse_tint_kind_6_color_a;
                    tint_colors[1] = g_pulse_tint_kind_6_color_b[0];
                    phase_step = g_pulse_tint_kind_2_6_speed * PAL_SPEED(DEG_PER_SEC(1));
                    goto join;
        case 0:
        default:
                    tint_colors[0] = g_pulse_tint_default_color_a;
                    tint_colors[1] = g_pulse_tint_default_color_b[0];
                    phase_step = g_pulse_tint_default_speed * PAL_SPEED(DEG_PER_SEC(1));
            join:
                    new_phase = FastAddRotations(vars->phase, phase_step);
                    vars->phase = new_phase;
                    wave = FastSin(new_phase);
                    moby->glow_color = FastTweenColor(tint_colors[0], tint_colors[1], wave * 0.5f + 0.5f);
                    if (vars->stamp != g_pulse_tint_frame_counter) {
                        for (entry = g_pulse_tint_group_id_lists[moby->group];
                             moby->group != 0xFF && moby->group <= g_pulse_tint_group_count && entry != 0 &&
                             ((entry != 0 && (short)entry[-1] >= 0) || entry == g_pulse_tint_group_id_lists[moby->group]);
                             entry++) {
                            other = (Moby *)(g_pulse_tint_moby_base[0] + ((*entry & 0x7FFF) << 8));
                            if (other == 0)
                                break;
                            ((BotVars *)other->pvars)->stamp = g_pulse_tint_frame_counter;
                        }
                        gfx_add_draw_callback_first(part_spawn_at_attachment_points, moby);
                    }
    }
}
}
