#include "common.h"
#include "pvars/endako_path_actor.h"
#include "pvars/scripted_light.h"
#include "structs/moby.h"
#include "pvars/endako_boss.h"

/* The private data of the object, as far as this file uses it. */
typedef struct EndakoEntityPrepareVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x72];
    /* 0x98 */ u16 unk_98;
    /* 0x9A */ u8 pad_9A[0x96];
    /* 0x130 */ f32 move_speed_130;
    /* 0x134 */ f32 move_speed_134;
    /* 0x138 */ f32 turn_speed;
    /* 0x13C */ u8 pad_13C[0x148];
    /* 0x284 */ s32 unk_284;
    /* 0x288 */ u8 pad_288[0xB4];
    /* 0x33C */ f32 unk_33C;
} EndakoEntityPrepareVars;

/* These bodies reach D_L03_001B2A1C with `lw $a2,0x3A2C($gp)`, which only a
 * -G8 unit emits; the same symbol is reached with an absolute `lui`/`lw` pair
 * inside func_L03_003F66D8 and func_L03_0041D128, so those stay in the -G0 file. */
extern u8 *g_moby_record_base __attribute__((sda));

/* The two words the entity's state is chosen by, both reached through $gp. */
extern s32 g_endako_boss_forced_behaviour __attribute__((sda));
extern u32 g_endako_boss_initial_timer __attribute__((sda));

extern void moby_set_state(void *entity, int a, int b);
extern int math_random_int_below(int id);

/* The engine's particle and light helpers, called with the level's own copies. */
extern int fast_dec_word_timer(void *target);
extern int FastDecTimer(void *target);
extern void moby_update_eased_node(void *entity, void *target, int a, float f0, float f1);
extern void vec_transform_by_object_or_given(void *entity, void *out, void *target, int a);
extern u8 *SpawnSpinningSparkParticle(void *p, float f0, float f1, float f2, int z, void *local,
                         float f3, int v, int t);
extern int FloatToInt(float f);
extern void value_set_and_smooth(void *entity, float *target, float f, int a, int b);

/* The level's own float, reached through $gp. */
extern float g_particle_fire_blend_scale __attribute__((sda));

/* Two more of the level's floats, at +0x2C10 and +0x2C14 from $gp. */
extern f32 g_robot_speed_scale __attribute__((sda));
extern f32 g_robot_turn_scale __attribute__((sda));

extern void hero_copy_field_to_moby(u8 *a0);
extern s32 flag_is_third_pending_set();
extern void moby_set_flag_bit(unsigned char *entity, int enabled);

/* What the engine builds a particle from: two words, then two floats. */
typedef struct {
    s32 a;
    s32 b;
    f32 c;
    f32 d;
} ParticleSetup;

/* The stream table itself is `lui $v0,0x20 ; addiu $v0,$v0,-0x4A60` (absolute). */
extern u8 *g_entity_id_lists[];

/* Picks the entity's next behaviour.  A global word chooses it when it is not
 * negative; else the state's own counters do, each one running down as it is
 * used.  Every behaviour sets up its timers and calls. */
void boss_choose_next_behaviour(Moby *moby) {
    EndakoBossVars *vars = moby->pvars;
    s32 choice;

    if (g_endako_boss_forced_behaviour >= 0) {
        choice = g_endako_boss_forced_behaviour;
    } else if (vars->attack_skips_2 != 0) {
        vars->attack_skips_2--;
        choice = 1;
    } else if (vars->attack_skips != 0) {
        vars->attack_skips--;
        choice = 0;
    } else if (vars->attack_skips_3 != 0) {
        vars->attack_skips_3--;
        choice = 2;
    } else {
        choice = math_random_int_below(vars->attack_choices + 1);
    }

    switch (choice) {
    case 0:
        moby_set_state(moby, 7, 3);
        if (vars->attack_choices >= 2) {
            vars->left_speed = 0.6981318f;
            vars->right_speed = -0.6981318f;
        } else if (math_random_int_below(2) != 0) {
            vars->left_speed = 0.6981318f;
        } else {
            vars->right_speed = -0.6981318f;
        }
        vars->attack_skips_3 = 1;
        break;
    case 1:
        vars->timer_2E4 = 300;
        moby_set_state(moby, 9, 4);
        vars->attack_skips = math_random_int_below(2) + 1;
        break;
    case 2:
        vars->timer_2E4 = g_endako_boss_initial_timer;
        moby_set_state(moby, 12, 5);
        vars->attack_skips = 1;
        break;
    }
}

/* Walks the entity's stream, storing 1 at +0x2D6 of every record whose halfword
 * at +0xAA is 0xFFC.  Twin of func_L01_003B5290 (same file layout, level 1). */
void sweeper_bot_mark_stream(Moby *moby) {
    u8 *id_list;
    u8 *id_cursor;
    u8 *moby_table;

    if (moby->group == MOBY_NO_GROUP)
        return;
    id_list = g_entity_id_lists[moby->group];
    if (id_list == 0)
        return;
    id_cursor = id_list;
    moby_table = g_moby_record_base;
    for (;;) {
        Moby *record = moby_table + ((*(unsigned short *)id_cursor & 0x7FFF) << 8);

        if ((signed char)record->state >= 0) {
            if (record->oclass == MOBY_CLASS_MEGACORP_SWEEPER_BOT) {
                *(short *)(record->pvars + 0x2D6) = 1;
            }
        }
        if (*(short *)id_cursor < 0)
            break;
        id_cursor += 2;
    }
}

/* Sets the flag at vars+0x336 and sets vars+0x330 to 240, then sets the same flag on every live
   rivet bot in the moby's id list. */
void rivet_bot_mark_stream(Moby *moby) {
    EndakoPathActorVars *vars = moby->pvars;
    u8 *id_list;
    u8 *id_cursor;
    u8 *moby_table;

    vars->was_hit = 1;
    vars->look_delay = 0xF0;
    if (moby->group == MOBY_NO_GROUP)
        return;
    id_list = g_entity_id_lists[moby->group];
    if (id_list == 0)
        return;
    id_cursor = id_list;
    moby_table = g_moby_record_base;
    for (;;) {
        Moby *record = moby_table + ((*(unsigned short *)id_cursor & 0x7FFF) << 8);

        if ((signed char)record->state >= 0) {
            if (record->oclass == MOBY_CLASS_MEGACORP_RIVET_BOT) {
                *(short *)(record->pvars + 0x336) = 1;
            }
        }
        if (*(short *)id_cursor < 0)
            break;
        id_cursor += 2;
    }
}

/* Sets the entity's two blend channels up, then fires two particles: the engine builds
 * each one from the state's direction, a random count and a colour, and the caller fills
 * the record's own fields in.  The two blocks fill the FIRST particle's header again, and
 * the second one keeps its own pointer to the sub-record: both are the original's own
 * wording, and the compiler's schedule depends on it. */
void part_fire_blend_particles(Moby *moby) {
    EndakoPathActorVars *vars = moby->pvars;
    float buf[4];
    ParticleSetup setup;
    float spawn_pos[4];
    u16 timer;
    s32 spin;
    f32 f;
    u8 *particle;
    u8 *particle2;
    u8 *particle_data;
    u8 *particle2_data;

    fast_dec_word_timer(&vars->attack_delay);
    FastDecTimer(&vars->look_delay);
    FastDecTimer(&vars->timer);
    moby_update_eased_node(moby, &vars->joint0_turn, 0, 0.03f, 0.3f);
    moby_update_eased_node(moby, &vars->joint1_turn, 1, 0.03f, 0.3f);
    timer = moby->state_time;
    if (timer <= 0xFFFE)
        moby->state_time = timer + 1;
    vec_transform_by_object_or_given(moby, buf, vars->move.velocity, 0);
    f = buf[1] * g_particle_fire_blend_scale;
    moby->rot[0] = f;
    /* The four words the engine reads the particle's setup from, in the order the
     * original stores them. */
    setup.a = 0;
    setup.c = -0.02f;
    setup.d = 1.0f;
    setup.b = 0;
    spin = math_random_int_below(16);
    if (math_random_int_below(2))
        spin = -spin;
    moby_transform_joint_to_world(moby, 4, spawn_pos);
    spawn_pos[2] += 0.1f;
    particle = SpawnSpinningSparkParticle(spawn_pos, 0.1f, 1.0f, 0.9f, spin, &setup,
                             105000.0f, 0xDF204080, 0);
    if (particle != 0) {
        particle_data = particle + 0x20;
        *(u16 *)(particle + 0xA) = 5;
        particle[9] = FloatToInt(4.0f) + 0x70;
        *(u32 *)(particle_data + 4) = 2;
        particle_data[0xA] = 0xDF;
        particle_data[0xB] = particle[0xA];
    }
    particle2 = SpawnSpinningSparkParticle(spawn_pos, 0.1f, 1.0f, 0.9f, spin, &setup,
                              105000.0f, 0xDF204080, 0);
    particle2_data = particle2;
    if (particle2_data != 0) {
        *(u16 *)(particle + 0xA) = 5;
        particle2_data += 0x20;
        particle[9] = FloatToInt(4.0f) + 0x70;
        *(u32 *)(particle2_data + 4) = 2;
        particle2_data[0xA] = 0xDF;
        particle2_data[0xB] = particle[0xA];
    }
    if (moby->in_view != 0)
        value_set_and_smooth(moby, (float *)(&vars->joint5_turn), 2.5f, 5, 1);
}

/* If the moby is in state 9, vars+0x284 is not -1 and flag_is_third_pending_set() is false,
   resets its movement values and collision pointer and returns 1; otherwise returns 0. */
s32 entity_prepare_shot(Moby *moby) {
    EndakoEntityPrepareVars *vars = moby->pvars;
    f32 turn_speed;
    f32 move_speed;
    s32 v0;

    if (vars->unk_284 == -1) return 0;
    if (moby->state != 9) return 0;

    if (flag_is_third_pending_set() == 0) {
        moby->hit_slot = MOBY_NO_HIT;
        move_speed = g_robot_speed_scale * 0.00027777778450399637f;
        turn_speed = g_robot_turn_scale * 0.016666668f;
        v0 = vars->unk_24;
        vars->unk_98 = 0;
        vars->turn_speed = turn_speed;
        vars->unk_33C = 6.0f;
        vars->move_speed_134 = move_speed;
        vars->move_speed_130 = move_speed;
        vars->unk_20 = (f32)v0;
        moby->hit_slot = MOBY_NO_HIT;
        moby->collision = moby->pclass->collision;
        hero_copy_field_to_moby(moby);
        moby_set_flag_bit(moby, 1);
        return 1;
    }
    return 0;
}

/* The level's own runtime block: two counters the engine writes and the two
 * pointers it keeps. */
typedef struct {
    u8 pad00[0x30];
    s32 field30;
    s32 field34;
    u8 pad38[0x158];
    u8 *field190;
    u8 *field194;
} L03Block;

extern L03Block g_endako_state;

/* The level's mode word, reached through $gp. */
extern s32 g_hero_l03_mode __attribute__((sda));

extern void func_3133D0(u8 *a0, s32 a1, s32 a2, s32 a3);
extern s32 func_3240F0(u8 *a0);
extern void func_324138(u8 *a0, s32 a1);

/* Per-frame update of a scripted light moby: when the level is in mode 2 it flashes a colour and follows a timed cutscene step. */
void scripted_light_update(Moby *moby) {
    ScriptedLightVars *vars = moby->pvars;
    s32 old_ticks, ticks, cycle_start, phase;
    s32 red, green, blue;

    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        moby->state = 1;
        return;
    case 1: {
        s32 mode = g_hero_l03_mode;

        if (mode == 2) {
            if (g_endako_state.field30 == 5) {
                if (g_endako_state.field34 < 10) {
                    *(u16 *)(g_endako_state.field194 + 0x7C) = 0x3F;
                }
            }
            if (g_endako_state.field30 == 7) {
                u8 *light = g_endako_state.field190;
                if (g_endako_state.field34 >= 0x427) {
                    if (g_endako_state.field34 < 0x471) {
                        old_ticks = vars->ticks;
                        ticks = old_ticks + 1;
                        vars->ticks = ticks;
                        cycle_start = (ticks > -1) ? ticks : old_ticks + 4;
                        cycle_start = (cycle_start >> 2) << 2;
                        phase = ticks - cycle_start;
                        if (phase < 3) {
                            red = 0;
                            green = 0;
                            blue = 0;
                        } else {
                            red = 0xB0;
                            green = 0xB0;
                            blue = 0xF0;
                        }
                        func_3133D0(light, red, green, blue);
                        return;
                    }
                }
                if (g_endako_state.field34 < 0x44C) {
                    vars->color = func_3240F0(light);
                } else {
                    func_324138(light, vars->color);
                }
            }
        }
        return;
    }
    }
}
