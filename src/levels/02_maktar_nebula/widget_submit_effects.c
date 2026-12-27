#include "common.h"
#include "enums/progress_flag.h"
#include "structs/moby_blocks.h"
#include "structs/level_chunks.h"
#include "moby_classes.h"
#include "pvars/effect_spawner2724.h"
#include "pvars/slot.h"
#include "pvars/trigger2647.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/render.h"
#include "game/collision.h"

/* The private data of the object, as far as this file uses it. */
typedef struct WidgetVars {
    /* 0x000 */ u8 pad_000[0x2A0];
    /* 0x2A0 */ f32 trail_positions[4][4];
    /* 0x2E0 */ u8 pad_2E0[0xC0];
    /* 0x3A0 */ f32 trail_rotations[4][4];
    /* 0x3E0 */ u8 pad_3E0[0xF0];
    /* 0x4D0 */ s32 unk_4D0;
    /* 0x4D4 */ s32 unk_4D4;
    /* 0x4D8 */ f32 unk_4D8;
} WidgetVars;

extern int g_boss_rising_particle_count __attribute__((sda));

extern void part_spawn_rising();


extern char g_widget_effect_params[4] __attribute__((sda));

extern int g_widget_effect_arg_a __attribute__((sda));

extern int g_widget_effect_arg_b;


/* Hands the actor's four widget slots to the effect scheduler. */
void widget_submit_effects(Moby *moby) {
    WidgetVars *vars = moby->pvars;

    part_draw_trail_ribbon(g_widget_effect_params, 4, vars->trail_positions[0], vars->trail_rotations[0],
                vars->unk_4D4, vars->unk_4D0, g_widget_effect_arg_a,
                g_widget_effect_arg_b, vars->unk_4D8);
}

/* Rebuild the four widget descriptions from the resident template. */
void boss_rebuild_joint_widgets(char *moby) {
    char buffer[16];

    moby_transform_joint_to_world(moby, 2, buffer);
    part_spawn_rising(buffer, g_boss_rising_particle_count);
    moby_transform_joint_to_world(moby, 4, buffer);
    part_spawn_rising(buffer, g_boss_rising_particle_count);
    moby_transform_joint_to_world(moby, 8, buffer);
    part_spawn_rising(buffer, g_boss_rising_particle_count);
    moby_transform_joint_to_world(moby, 6, buffer);
    part_spawn_rising(buffer, g_boss_rising_particle_count);
}

/* The entity array's base: `sda` with a size over 8 bytes gives the bare-symbol load, which the
   assembler expands to retail's one-register `lui`/`lw` pair instead of a $gp access. */
extern Moby *g_moby_pool_start_l02[3] __attribute__((sda));

extern int g_moby_group_count_l02 __attribute__((sda));

extern unsigned short *g_moby_group_lists_l02[];

/* For each entity of the object's group that has class 0xAB0, sets its state byte (+0x20) from
   the first word of its private data: 1 gives 6, 2 gives 7, anything else 3. */
void group_set_moby_states_from_mode(Moby *moby) {
    unsigned short *groupEntry;
    Moby *entity;

    if (moby->group == 0xFF)
        return;
    groupEntry = g_moby_group_lists_l02[moby->group];
    while (moby->group != 0xFF && moby->group <= g_moby_group_count_l02 && groupEntry != 0 &&
           ((groupEntry != 0 && (short)groupEntry[-1] >= 0) || groupEntry == g_moby_group_lists_l02[moby->group])) {
        entity = &g_moby_pool_start_l02[0][*groupEntry & 0x7FFF];
        if (entity == 0)
            break;
        if (entity->oclass == MOBY_CLASS_SWING_PLATFORM) {
            int kind = *((int *)entity->pvars);

            entity->state = (kind == 1) ? 6 : ((kind == 2) ? 7 : 3);
        }
        groupEntry++;
    }
}

/* 0 when an entity of the object's group has class 0xAB0 and a state byte (+0x20) other than
   6 or 7, else 1. */
int group_are_mobys_settled(Moby *moby) {
    unsigned short *groupEntry;
    Moby *entity;

    if (moby->group == 0xFF)
        return 1;
    groupEntry = g_moby_group_lists_l02[moby->group];
    while (moby->group != 0xFF && moby->group <= g_moby_group_count_l02 && groupEntry != 0 &&
           ((groupEntry != 0 && (short)groupEntry[-1] >= 0) || groupEntry == g_moby_group_lists_l02[moby->group])) {
        entity = &g_moby_pool_start_l02[0][*groupEntry & 0x7FFF];
        if (entity == 0)
            break;
        groupEntry++;
        if (entity->oclass == MOBY_CLASS_SWING_PLATFORM && (unsigned char)(entity->state - 6) >= 2)
            return 0;
    }
    return 1;
}

extern int g_moby_group_count_l02 __attribute__((sda));

/* The word g_moby_pool_start_l02, read here through $gp; the walks above reach it as a bare symbol. */
extern Moby *D_L02_001B359C_gp;

extern unsigned short *g_moby_group_lists_l02[];


/* For every entity of the object's group, copies the word at +0x10 of its +0x24 record into
   its word at +0x98. */
void group_reset_moby_hit_points(Moby *moby) {
    unsigned short *groupEntry;
    Moby *entity;

    for (groupEntry = g_moby_group_lists_l02[moby->group];
         moby->group != 0xFF && moby->group <= g_moby_group_count_l02 && groupEntry != 0 &&
         ((groupEntry != 0 && (short)groupEntry[-1] >= 0) || groupEntry == g_moby_group_lists_l02[moby->group]);
         groupEntry++) {
        entity = &D_L02_001B359C_gp[*groupEntry & 0x7FFF];
        if (entity == 0)
            break;
        entity->collision = entity->pclass->collision;
    }
}

/* Walks the entities of the actor's group (g_moby_group_lists_l02[actor[0x21]], ids masked with 0x7FFF,
   0x100-byte records at g_moby_pool_start_l02, the list ends after an id with bit 15 set). Each entity
   of class 0xAAF has its effect (moby_get_ride) handed to moby_ride_from_poses; the result says whether
   one of them is the entity g_hero tracks at +0x33C while its flag at +0x340 is set.

   The loop condition tests p twice, the second time as the guard of the p[-1] read, as a list
   macro written on top of a pointer check produces. That second test is what makes retail's
   loop: its `||` leaves a label in the exit test, so jump.c keeps the test at the bottom instead
   of copying it in front of the loop (retail enters with `b test`); GCSE's %hi copy then lands
   after the loop note, which makes loop.c skip the loop (no hoisted constants) and the
   scheduler leave the copy last (the delay slot of `b test`); the loop depth puts that copy in
   $s3 and a1 in $s4. CSE removes the repeated test afterwards. Without it the test is copied in
   front of the loop and the function grows to 364 bytes. */
int group_update_effect_mobys(Moby *moby, void *effectArg) {
    int result = 0;
    unsigned short *groupEntry;
    Moby *entity;

    for (groupEntry = g_moby_group_lists_l02[moby->group];
         moby->group != 0xFF && moby->group <= g_moby_group_count_l02 && groupEntry != 0 &&
         ((groupEntry != 0 && (short)groupEntry[-1] >= 0) || groupEntry == g_moby_group_lists_l02[moby->group]);
         groupEntry++) {
        entity = &D_L02_001B359C_gp[*groupEntry & 0x7FFF];
        if (entity == 0)
            break;
        if (entity->oclass == MOBY_CLASS_ACTOR_PREPARED) {
            MobyRide *effect;

            if (entity == g_hero.ground_moby) {
                if (g_hero.grounded_frames != 0)
                    result = 1;
            }
            effect = (void *)moby_get_ride(entity);
            if ((void *)effect != 0)
                moby_ride_from_poses(effect, effectArg, moby->rot, moby->rot);
        }
    }
    return result;
}

extern unsigned char g_game_flag_table[0x100];


extern int g_player_stats;

/* The six weights, read through $gp: `sda` with a size of at most 8 bytes, indexed past it. */
extern int g_slot_machine_prize_weights[2] __attribute__((sda));

extern char g_str_slot_roll[];

extern char g_str_slot_mode[];

extern void STUB_printf(const char *, ...);


/* Rolls the state's mode (+0x5C) against the six weights, turns mode 4 into 1 when the two
   reference words agree and mode 5 into 1 while the counter at g_game_flag_table[PROGRESS_SLOT_MACHINE_PLAYS] is under 4,
   copies it into the three slots at +0x90, and for mode 0 rolls three values from 1 to 5 until
   they are not all the same. The jump pass peels the loop's first test in front of it; the unit
   is built with -frac2-gcse-unsplit-edges (config/cflags.txt), so the two high halves gcse hoists
   sit above that copy as in retail. */
void slot_machine_roll_result(Moby *moby) {
    SlotVars *vars = moby->pvars;
    int roll;
    int i;
    int mode;

    roll = math_random_int_below(1000);
    STUB_printf(g_str_slot_roll, roll);
    vars->mode_5C = 0;
    for (i = 0; i < 6; i++) {
        roll -= g_slot_machine_prize_weights[i];
        if (roll < 0) {
            vars->mode_5C = i;
            break;
        }
    }
    if (vars->mode_5C == 4) {
        if (g_hero.health.hp == g_player_stats)
            vars->mode_5C = 1;
    }
    if (g_game_flag_table[PROGRESS_SLOT_MACHINE_PLAYS] < 4) {
        if (vars->mode_5C == 5)
            vars->mode_5C = 1;
    }
    mode = vars->mode_5C;
    vars->wanted_symbols[0] = vars->wanted_symbols[1] = vars->wanted_symbols[2] = mode;
    STUB_printf(g_str_slot_mode, mode);
    if (vars->mode_5C == 0) {
        int thirdRoll;

        vars->wanted_symbols[0] = math_random_int_range(1, 5);
        vars->wanted_symbols[1] = math_random_int_range(1, 5);
        do {
            thirdRoll = math_random_int_range(1, 5);
            vars->wanted_symbols[2] = thirdRoll;
        } while (vars->wanted_symbols[0] == vars->wanted_symbols[1] &&
                 vars->wanted_symbols[0] == thirdRoll);
    }
}

extern unsigned char g_has_heli_pack;
extern void hero_trigger_spawn_effect(void);

/* Per-frame update for moby class 2647. It sets itself up once, then keeps checking the hero for a special trigger. */
void trigger_update_l02(Moby *moby) {
    Trigger2647Vars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        if (g_has_heli_pack == 0)
            g_hero.pack_disabled = 1;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        hero_trigger_spawn_effect();
        if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index))
            g_hero.ledge_camera_timer = 5;
        break;
    }
}

/* g_level_chunks_l02 is read as the first word of a larger object: cc1 then splits the address and
   retail's `lui $v0` / `lw $v1,%lo($v0)` come out in two registers, where a one-word extern is a bare
   symbol that gas expands in one. */
extern LevelChunks g_level_chunks_l02;

extern int g_hovering_object_count;

extern int g_effect_spawner_last_frame;

extern int g_level_frame_count_l02;

extern int g_spawner_explode_param __attribute__((sda));

extern float g_piece_explode_param_c __attribute__((sda));

extern float g_piece_explode_param_b __attribute__((sda));

extern float g_piece_explode_param_a __attribute__((sda));


extern void DrawRotatingObjectGroupEffects();


extern char *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, int, float);

/* Per-frame update for moby class 2724. One step of an actor, by its state byte (+0x20). State 0 marks the actor (+0x30), moves it to
   state 1 and lowers the counter g_hovering_object_count when its private word is set. Unless
   g_level_chunks_l02 is 1, state 1 registers the callback DrawRotatingObjectGroupEffects once per value of
   g_level_frame_count_l02 and, when moby_get_hit finds something and the private word is clear, lowers
   the counter and moves to state 2; it always ends by setting the byte at +0xA8. State 2 starts
   the effects and moves to state 3, which sets the half-word at +0x7C. */
void effect_spawner_update_l02(Moby *moby) {
    int stateByte = moby->state;
    EffectSpawner2724Vars *vars = moby->pvars;

    switch (stateByte) {
    case 0:
        moby->update_dist = 0xFF;
        moby_set_state(moby, 1, -1);
        if (vars->unbreakable != 0)
            g_hovering_object_count--;
        break;
    case 1:
        if (g_level_chunks_l02.current != 1) {
            if (g_effect_spawner_last_frame != g_level_frame_count_l02) {
                g_effect_spawner_last_frame = g_level_frame_count_l02;
                gfx_add_draw_callback_first(DrawRotatingObjectGroupEffects, moby);
            }
            if (moby_get_hit(moby, 0x4010000, 0) != 0 && vars->unbreakable == 0) {
                g_hovering_object_count--;
                moby_set_state(moby, 2, -1);
            }
            moby->hit_slot = 0xFF;
        }
        break;
    case 2:
        part_explode_object_into_pieces(moby, &g_piece_explode_param_a, &g_piece_explode_param_b, &g_piece_explode_param_c, 0xFFFF, 0,
                          g_spawner_explode_param, 1, 0xFFFF, 0xFF, 0);
        part_spawn_scaled_bolts(moby, 5, 0.5f);
        SpawnExplosion(moby->position, 1.0f, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 1, 1, 0, 0, 20.0f);
        moby_set_state(moby, 3, -1);
        break;
    case 3:
        moby->parts_left = 0x8020;
        break;
    }
}


extern void *part_spawn_puff(void *, int, float, float);

extern float g_hero_puff_scale_min __attribute__((sda));

extern float g_hero_puff_scale_max;

/* Looks for a trigger in the hero block (g_hero): its half-word at +0x1490 is 10, its word at
   +0x340 is set, and either its words at +0x1B8 and +0x2294 are 1 and 2 (the selector then comes
   from math_random_int_below) or the object at +0x2290 has kind 3 or 4 (byte +0x43), the word at +0xC2C
   is clear and math_is_below_plane_within_depth accepts one of two distances (selector 0 or 1). On a trigger it
   places a point on the object's joint (selector + 0x16), moved by the hero's heading (+0x98)
   and raised, and hands it to part_spawn_puff. The block's address is taken three times, once for
   each of the tests, the kind switch and the effect, as three separate pointers. */
void hero_trigger_spawn_effect(void) {
    int found = 0;
    int selector = 0;
    float puff_pos[4];

    if (g_hero.ground_type == 10 && g_hero.grounded_frames != 0) {
        if (g_hero.state_timer == 1 && g_hero.state.current == HERO_STATE_RUN) {
            selector = math_random_int_below(2);
            found = 1;
        } else {
            switch (g_hero.moby->next_seq) {
            case 3:
                if (g_hero.anim_changing == 0) {
                    if (math_is_below_plane_within_depth(49.5f) != 0) {
                        found = 1;
                        selector = 0;
                    }
                    if (math_is_below_plane_within_depth(17.0f) != 0) {
                        found = 1;
                        selector = 1;
                    }
                }
                break;
            case 4:
                if (g_hero.anim_changing == 0) {
                    if (math_is_below_plane_within_depth(12.5f) != 0) {
                        found = 1;
                        selector = 0;
                    }
                    if (math_is_below_plane_within_depth(1.0f) != 0) {
                        found = 1;
                        selector = 1;
                    }
                }
                break;
            }
        }
    }
    if (found) {
        moby_transform_joint_to_world(g_hero.moby, selector + 0x16, puff_pos);
        puff_pos[0] += FastCos(g_hero.motion.rot[2]) * 0.15f;
        puff_pos[1] += FastSin(g_hero.motion.rot[2]) * 0.15f;
        puff_pos[2] = coll_probe_ground_height_below(puff_pos, 0, 0.5f) + 0.04f;
        part_spawn_puff(puff_pos, -1, math_random_float_range(g_hero_puff_scale_min, g_hero_puff_scale_max), 5250.0f);
    }
}
