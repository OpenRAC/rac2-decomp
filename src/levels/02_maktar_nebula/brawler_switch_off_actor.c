#include "common.h"
#include "enums/text_id.h"
#include "structs/path.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "pvars/camera_point_actor.h"
#include "pvars/combat_actor.h"
#include "pvars/maktar_path_follower.h"
#include "pvars/slot.h"
#include "pvars/brawler_legs.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/camera.h"
#include "game/animation.h"
#include "game/particles.h"
#include "structs/impact.h"
#include "globals/player_stats.h"
#include "enums/skill_point.h"

extern Moby *g_moby_pool_start_l02 __attribute__((sda));

/* Switches the actor off: stops the effect that the state's slot at +0x26C indexes in the table at
   g_sound_state (0x70-byte records) when that record's owner (+0x88) is this actor and its live byte
   (+0x74) is set, clears the actor's own flags, and clears its child entity's state (the child
   is the table record that the state names at +0x244); the child is then handed to moby_detach_manipulator
   with each of the three sub-objects of the state whose byte at +0x171, +0x1B1, +0x1F1 is set. */
void brawler_switch_off_actor(Moby *moby) {
    BrawlerLegsVars *state = moby->pvars;
    int slot;
    VoicePoolRow *rec;

    moby_set_state(moby, 1, 0);
    slot = state->slot;
    if (slot != -1) {
        rec = VOICE_ROW(slot);
        if ((char *)rec->voice.moby == moby && rec->voice.state != VOICE_FREE)
            snd_stop_voice(slot);
    }
    state->slot = -1;
    anim_start_blended(moby, 0, 0, 3);
    MobyAnimAdvance(moby);
    moby->in_view = 0;
    moby->collision = 0;
    moby->flags = (moby->flags & ~MOBY_IS_TARGET) | 3;
    g_moby_pool_start_l02[((BrawlerLegsVars *)moby->pvars)->body].flags |= 1;
    g_moby_pool_start_l02[((BrawlerLegsVars *)moby->pvars)->body].in_view = 0;
    g_moby_pool_start_l02[((BrawlerLegsVars *)moby->pvars)->body].collision = 0;
    if ((char *)((BrawlerLegsVars *)moby->pvars)->top != 0)
        DeleteMoby((char *)((BrawlerLegsVars *)moby->pvars)->top);
    if (state->part_170.attached != 0)
        moby_detach_manipulator(&g_moby_pool_start_l02[((BrawlerLegsVars *)moby->pvars)->body], &state->part_170);
    if (state->part_1B0.attached != 0)
        moby_detach_manipulator(&g_moby_pool_start_l02[((BrawlerLegsVars *)moby->pvars)->body], &state->part_1B0);
    if (state->part_1F0.attached != 0)
        moby_detach_manipulator(&g_moby_pool_start_l02[((BrawlerLegsVars *)moby->pvars)->body], &state->part_1F0);
}

/* Stores the entity this actor is watching. */
void brawler_set_watched_entity(Moby *actor, int watched) {
    *(int *)(actor->pvars + 0x264) = watched;
}

/* Moves the actor to its next damage stage the first time it runs, skipping
   stages its health has already passed. */
void brawler_advance_damage_stage(Moby *actor) {
    BrawlerLegsVars *state = actor->pvars;

    if (state->is_hurt != 0)
        return;
    state->phase++;
    while (state->info.health <
           (float)state->info.max_health * (3.0f - (float)state->phase) * PER_SEC(20))
        state->phase++;
    state->is_hurt = 1;
}

/* Clears the flag that stops the damage stage from advancing again. */
void brawler_clear_damage_stage_latch(Moby *actor) {
    BrawlerLegsVars *state = actor->pvars;

    if (state->is_hurt != 0)
        state->is_hurt = 0;
}

/* Tells whether the watched entity is awake and the actor's health has dropped
   below the limit for its current damage stage. */
int brawler_is_health_below_stage(Moby *actor) {
    BrawlerLegsVars *state = actor->pvars;
    Moby *watched = state->hit_source;
    unsigned char kind;
    int result = 0;

    if (watched == 0)
        goto done;
    kind = watched->state;
    if (kind == 0xFE)
        goto done;
    if (kind == 0xFD)
        goto done;
    if (kind < 3)
        goto done;
    if (state->info.health <
        (float)state->info.max_health *
            (3.0f - (float)state->phase) * PER_SEC(20))
        result = 1;
done:
    return result;
}

extern CameraSystem g_camera_l02;

/* Makes the actor react when the hero comes within 64 units of it. */
void brawler_head_react_hero_near(Moby *actor) {
    if (actor->in_view != 0) {
        if (fast_vec_dist(actor->position, g_camera_l02.pos) < 64.0f) {
            moby_update_ground_check(actor);
            actor->shadow_range = 60;
        }
    }
}

extern int g_slot_reel_symbol_table[3][9];

/* The actor's state, as far as this function goes: three tracks of nine positions each. */
/* Advances the actor's three tracks (position +0x60, countdown +0x6C, mode +0x78, speed +0x84,
   wanted table entry +0x90), each position kept in [0, 9). The first time moby_enters_state agrees the
   countdowns are set (100 for the middle track, 50 and 180 for the others, swapped when bit 15 of
   +0x34 is set) and every mode becomes 1. Mode 1 moves the position back by its speed and becomes
   mode 2 when fast_dec_word_timer says its countdown is over. Mode 2 moves it the same way until the
   entry g_slot_reel_symbol_table[track][(int)(position + 9) % 9] is the wanted one and the position is less
   than 0.2 above a whole number: the mode is then 0. Once all three modes are 0 the actor changes
   state (moby_set_state with 4). */
void slot_machine_update_reels(Moby *actor) {
    SlotVars *st = actor->pvars;
    int i;

    if (moby_enters_state(actor)) {
        st->timer[1] = 100;
        st->timer[0] = 50;
        st->timer[2] = 180;
        if (actor->flags & MOBY_MIRRORED) {
            st->timer[0] = 180;
            st->timer[2] = 50;
        }
        st->mode[0] = 1;
        st->mode[1] = 1;
        st->mode[2] = 1;
    }
    for (i = 0; i < 3; i++) {
        switch (st->mode[i]) {
        case 0:
            break;
        case 1:
            st->pos[i] = st->pos[i] - st->rates[i];
            if (st->pos[i] < 0.0f)
                st->pos[i] += 9.0f;
            if (fast_dec_word_timer(&st->timer[i]))
                st->mode[i] = 2;
            break;
        case 2:
            st->pos[i] = st->pos[i] - st->rates[i];
            if (st->pos[i] < 0.0f)
                st->pos[i] += 9.0f;
            if (g_slot_reel_symbol_table[i][FloatToInt(st->pos[i] + 9.0f) % 9] == st->wanted_symbols[i]) {
                if (st->pos[i] - (float)FloatToInt(st->pos[i]) < 0.2f)
                    st->mode[i] = 0;
            }
            break;
        }
        if (st->mode[0] == 0 && st->mode[1] == 0 && st->mode[2] == 0)
            moby_set_state(actor, 4, -1);
    }
}

extern u8 *moby_create_effect_at_position(float *, int);
extern void STUB_printf(const char *, ...);
extern char g_str_slot_award[];
extern int g_hovering_object_count __attribute__((sda));
extern int g_scene_trigger_flag_l02 __attribute__((sda));
extern int g_player_bolts __attribute__((sda));

extern PlayerStats g_player_stats __attribute__((sda));

/* Re-arms the actor (moby_set_state with 1), builds a random point near it (a, from
   moby_compute_local_point, plus the offset b from math_random_planar_offset) and acts on the mode at +0x5C of
   its state (the one slot_machine_roll_result rolls). Mode 1 starts
   an effect (part_spawn_bolt_pickups). Mode 2 sets the word at +0xA4, decrements g_hovering_object_count and
   changes the actor's state to 5. Mode 3 scales by 0.35 the state of the object SpawnWeaponAmmoPickup
   makes at the point. Mode 4 calls moby_create_effect_at_position and prints g_str_slot_award. Mode 5 runs a
   one-shot (SKILL_POINT_CLANK_NEEDS_A_NEW_PAIR_OF_SHOES, snd_play_from_global_bank, msg_box_show_short_text_id and g_scene_trigger_flag_l02) and
   adds 300 to g_player_bolts. Modes 1, 3, 4 and 5 call PlayMobySound with 2 first, any other mode
   with 3. */
void slot_machine_award_prize(Moby *actor) {
    SlotVars *state = actor->pvars;
    float spawn_point[4];
    float random_offset[4];
    int ammo_item;
    char *pickup_velocity;
    unsigned int prize_mode;

    moby_set_state(actor, 1, -1);
    math_random_planar_offset(random_offset, 1.0f);
    moby_compute_local_point(actor, spawn_point, 3.0f, 0.0f, 2.0f);
    FastVecAdd(spawn_point, random_offset, spawn_point);
    prize_mode = state->mode_5C - 1;
    switch (prize_mode) {
    case 0:
        PlayMobySound(2, 0x20, actor);
        part_spawn_bolt_pickups(actor, 0xF, 0x41, 3, -1, 4, 0.0f);
        return;
    case 1:
        state->has_started = 1;
        g_hovering_object_count--;
        moby_set_state(actor, 5, -1);
        return;
    case 2:
        PlayMobySound(2, 0x20, actor);
        PickAmmoDropItem(actor, &ammo_item);
        pickup_velocity = *(char **)(SpawnWeaponAmmoPickup(spawn_point, ammo_item, -1, 0) + 0x68);
        FastVecScale(pickup_velocity, pickup_velocity, 0.35f);
        return;
    case 3:
        PlayMobySound(2, 0x20, actor);
        moby_create_effect_at_position(spawn_point, 0);
        STUB_printf(g_str_slot_award);
        return;
    case 4:
        PlayMobySound(2, 0x20, actor);
        if (g_player_stats.skill_points[SKILL_POINT_CLANK_NEEDS_A_NEW_PAIR_OF_SHOES] == 0) {
            g_player_stats.skill_points[SKILL_POINT_CLANK_NEEDS_A_NEW_PAIR_OF_SHOES] = 1;
            snd_play_from_global_bank(1, 0, 0);
            msg_box_show_short_text_id(TEXT_YOU_GOT_A_SKILL_POINT, -1);
            g_scene_trigger_flag_l02 = 1;
        }
        g_player_bolts += 300;
        return;
    default:
        PlayMobySound(3, 0x20, actor);
        return;
    }
}

/* DrawScrollingTileBands moved to L02_003E7B58.c */

/* DrawRotatingObjectGroupEffects moved to draw_rotating_object_group_effects.c */

/* Re-arms the actor's sub-object and clears the low bits of its flags. */
void actor_prepare_first_frame(Moby *actor) {
    SlotVars *vars = actor->pvars;

    if (actor->state != 0)
        return;
    vars->mode_5C |= 4;
    moby_set_state(actor, 1, -1);
    actor->collision = 0;
    actor->flags =
        (actor->flags & ~MOBY_IS_TARGET) | 0x43;
}

typedef struct {
    int id;
    char pad04[0x2C];
    int idx;
    float t;
} PathProgressState;

extern LevelPath *g_paths_l02[];

/* Moves the actor along its path when the hero gets closer to the next or the
   previous path point, and returns the hero's distance to the closest point. */
float path_update_progress(Moby *actor) {
    PathProgressState *state = actor->pvars;
    LevelPath *entry = g_paths_l02[state->id];
    float current_distance = vec_distance_xy(g_hero.motion.pos, &entry->points[state->idx]);
    float neighbor_distance;

    if (state->idx < entry->count - 1) {
        neighbor_distance = vec_distance_xy(g_hero.motion.pos, (char *)&entry->points[state->idx + 1]);
        if (neighbor_distance < current_distance) {
            state->t += entry->points[state->idx].w;
            if (state->t > 14.0f)
                state->t = 14.0f;
            state->idx += 1;
            return neighbor_distance;
        }
    }
    if (state->idx > 0) {
        neighbor_distance = vec_distance_xy(g_hero.motion.pos, (char *)&entry->points[state->idx - 1]);
        if (neighbor_distance < current_distance) {
            state->t -= entry->points[state->idx].w;
            if (state->t < 0.0f)
                state->t = 0.0f;
            state->idx -= 1;
            return neighbor_distance;
        }
    }
    return current_distance;
}

extern float g_path_heading_easing_scale __attribute__((sda));

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
} PathUpdateHeroHeadingP1;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
} PathUpdateHeroHeadingP0;

/* Updates the heading (float at +0x38 of the actor's state) from the path g_paths_l02[*state]:
   its first word is the point count and its 16-byte points start at +0x10. The segment runs from
   point i (the index at +0x30, one back when it is the last point) to point j (i plus the
   lookahead at +0x3C, at most the last point). The segment's angle (fast_arc_tan) minus the
   angle of the hero's direction vector (floats at +0x160 of its state, the pointer at +0x70 of the
   object at g_camera_eye_l02 + 0x50) turned by pi, wrapped by FastAddRotations and fast_subtract_rotations, clears
   the heading when it is under about a tenth of a degree; otherwise math_approach_target_with_braking eases the
   heading towards it, weighted by the progress (+0x34, minus 6, over 8, at least 0). The heading
   is then copied into the hero's state at +0x1D4, +0x1DC gets 1.0 and, from a progress of 0.9, the
   two shared calls run. Nothing happens while the hero's halfword at +0x86 is not 0. */
void path_update_hero_heading(Moby *actor) {
    Camera *hero = g_camera_l02.current;
    MaktarPathFollowerVars *state;
    char *hero_vars;
    Camera *cam_vars;
    float *dir;
    LevelPath *path;
    float scale;
    float segment_angle;
    float hero_angle;
    float easing;
    int last;
    int i;
    int j;

    if (hero->id != 0)
        return;
    state = actor->pvars;
    hero_vars = hero->state_buf;
    cam_vars = (Camera *)(hero_vars + 0x1C0);
    dir = (float *)(hero_vars + 0x160);
    path = g_paths_l02[state->path];
    scale = (*(f32 *)&state->unk_034 - 6.0f) * 0.125f;
    if (scale < 0.0f)
        scale = 0.0f;
    last = path->count - 1;
    i = state->from_index;
    if (i == last)
        i--;
    j = i + state->look_ahead_points;
    if (j > last)
        j = last;
    {
        PathUpdateHeroHeadingP0 *p0 = (char *)((u8 *)path + (i) * 16);
        PathUpdateHeroHeadingP1 *p1 = (char *)((u8 *)path + (j) * 16);

        segment_angle = fast_arc_tan(p1->unk_10 - p0->unk_10,
                           p1->unk_14 - p0->unk_14);
    }
    hero_angle = fast_arc_tan(dir[0], dir[1]);
    hero_angle = FastAddRotations(hero_angle, PI);
    segment_angle = fast_subtract_rotations(segment_angle, hero_angle);
    if (math_fabs(segment_angle) < DEG_PER_SEC(6)) {
        state->heading = 0.0f;
    } else {
        easing = scale * g_path_heading_easing_scale;
        math_approach_target_with_braking(&state->heading, segment_angle, (easing + 0.5f) * PER_SEC_SQ(1),
                      (easing + 0.5f) * PER_SEC_SQ(1), easing * PER_SEC(1));
    }
    cam_vars->basis[1][3] = 1.0f;
    cam_vars->basis[1][1] = state->heading;
    if (scale >= 0.9f) {
        set_follow_camera_orbit_clamp_mode(0);
        follow_camera_start_slide();
    }
}

extern int vec_find_nearest_point_index(void *, char *);

/* True when g_hero_position is within the radius at +0x2C of the actor's position (+0x20) and also
   of one of the 16-byte points of the actor's table entry (taking every +0x40 of them); the
   point is then copied to a local vector that goes to vec_find_nearest_point_index with the entry. */
int path_is_hero_near_point(Moby *actor) {
    MaktarPathFollowerVars *state = actor->pvars;
    LevelPath *entry = g_paths_l02[state->path];
    VecQuad buf;
    int i;

    if (state->path_bounds[3] < fast_vec_dist(g_hero.motion.pos, state->path_bounds))
        return 0;
    for (i = 0; i < entry->count; i += state->point_step) {
        if (fast_vec_dist(g_hero.motion.pos, &entry->points[i]) < state->path_bounds[3]) {
            buf = *(VecQuad *)&g_hero.motion;
            state->from_index = vec_find_nearest_point_index(&buf, entry);
            return 1;
        }
    }
    return 0;
}

extern void enemy_attach_turn_child_parts(float, void *, void *, int, void *);
extern void actor_tear_down(Moby *);
extern void actor_update_loop_effect(Moby *);
extern Vec4 g_zero_vector_l02 __attribute__((sda));

/* The actor's state: only the words this function touches are named. */
/* Update with a lazy start: the first call (state byte +0x20 still 0) sets the actor up (a random
   sway angle of 15 to 40 degrees, either sign, two random bytes from 15 and 12, its speed and
   timing words), registers it and runs actor_tear_down; every call then fires moby_update_ground_check when
   the player is within 24 units, turns the angle by the rate at +0x4CC, updates the effect,
   and for a visible actor of state 3 or more looks for the object of class 0xA03 / 0xB89 that
   it is attached to and releases it. */
void swaying_actor_update(Moby *actor) {
    CombatActorVars *vars = actor->pvars;
    float sway_angle;

    if (actor->state == 0) {
        vars->blocks.move = &vars->move;
        sway_angle = math_random_float_range(15.0f, 40.0f) * DEG(1);
        vars->turn_direction = (math_random_int_below(2) != 0) ? -sway_angle : sway_angle;
        vars->info.look_range = FloatToInt(15.0f);
        vars->info.look_height = FloatToInt(12.0f);
        if (math_random_int_below(2) == 1)
            actor->flags |= MOBY_MIRRORED;
        vars->turn_degrees = 8.0f;
        vars->reaction.radius = 0.8f;
        vars->reaction.state = 10;
        vars->reaction.behavior = 5;
        vars->reaction.height = 0.8f;
        vars->reaction.bounce = 0.4f;
        vars->move.max_step_up = 0.4f;
        vars->move.radius = 0.6f;
        vars->move.clearance = 0.2f;
        vars->move.max_step_down = 0.4f;
        vars->parts_angle = 0.0f;
        vars->move.max_slope = DEG(90);
        vars->move.walk_angle = DEG(30);
        vars->move.gravity = PER_SEC_SQ(20);
        vars->info.weight = 3;
        vars->info.morph = 1;
        enemy_spawn_child_parts(actor, vars->parts, 0, 1);
        vars->has_attack_turn = 0;
        actor_tear_down(actor);
    }
    if (actor->in_view != 0) {
        if (fast_vec_dist(actor->position, g_camera_l02.pos) < 24.0f) {
            moby_update_ground_check(actor);
            actor->shadow_range = 0x16;
        }
    }
    vars->parts_angle = FastAddRotations(vars->parts_angle, vars->turn_degrees * DEG(1));
    enemy_attach_turn_child_parts(vars->parts_angle, actor, vars->parts, 1, &g_zero_vector_l02);
    group_sync_counter(actor, &vars->group_glow_time);
    if (actor->in_view != 0 && actor->state >= 3) {
        Impact *contact = moby_get_hit(actor, 0x10000, 1);

        if (contact != 0 && *(char **)(&contact->source) != 0 && actor->in_view == 0 &&
            (contact->source->oclass == MOBY_CLASS_SND_EMITTER ||
             contact->source->oclass == MOBY_CLASS_BEAM_HAZARD))
            *(int *)(&contact->damage) = 0;
        if (moby_apply_damage_to_object(actor, &vars->reaction, 0) == 5) {
            vars->reaction.spin[0] = 0;
            vars->reaction.spin[1] = PER_SEC(DEG(2880));
        }
        if (actor->state >= 2 && vars->info.morph == 2)
            actor_tear_down(actor);
        actor_update_loop_effect(actor);
    }
}

extern int coll_sweep_from_object(char *, char *, int, float, float, float, int, int, int);

/* Counts up a timer and checks the actor for hits every frame. */
void actor_update_hit_timer(Moby *actor) {
    CombatActorVars *state = actor->pvars;

    if (actor->state_time < 0xFFFF)
        actor->state_time++;
    joint_turn_set_cheat_scale(actor, &state->joint7_turn, 7, 1, 2.5f);
    coll_sweep_from_object(actor, actor->position, 0x4000000, 1.3f, 1.0f, 1.0f, 0, 1, 0);
}

extern int arena_take_attack_turn_l02(Moby *, short);

extern int weapon_select_aim_target(char *, int, float, float, int, int);

/* Starts and keeps up an effect on the actor once it reaches state 4, and
   clears the effect flag before that. */
void actor_update_loop_effect(Moby *actor) {
    CombatActorVars *state = actor->pvars;

    if (actor->state < 4) {
        state->aim_moby = 0;
        goto done;
    }

    if (state->has_attack_turn == 1) {
        state->hits_left =
            weapon_select_aim_target(actor, state->aim_target, 100.0f, 100.0f, 0, 0);
        state->aim_moby = state->aim.moby;
    } else {
        if (arena_take_attack_turn_l02(actor->parent, actor->oclass) == 0)
            goto done;
        state->has_attack_turn = 1;
        state->hits_left =
            weapon_select_aim_target(actor, state->aim_target, 100.0f, 100.0f, 0, 0);
        state->aim_moby = state->aim.moby;
    }
    return;

done:
    state->has_attack_turn = 0;
}

/* Sets the actor up: re-registers its sub-objects and arms its effects. */
void actor_revive(Moby *actor, int value) {
    CombatActorVars *state = actor->pvars;
    int i;

    state->info.health = (float)state->info.max_health;
    state->reaction.flags = 0;
    moby_set_controller_speed_limits(actor, PER_SEC_SQ(16), PER_SEC(8),
                  DEG_PER_SEC(4), PER_SEC(DEG(360)));
    moby_set_state(actor, COMBAT_ACTOR_STANDS, 0);
    actor->collision = actor->pclass->collision;
    state->reaction.phase = 0;
    actor->in_view = 1;
    actor->death_count = 0;
    actor->flags = (actor->flags | 0x1000) & 0xFFB8;
    {
        Moby **slot = state->parts;

        for (i = 1; i >= 0; i--) {
            if (*slot != 0) {
                (*slot)->flags &= 0xFFFE;
                (*slot)->in_view = 1;
                (*slot)->collision = (*slot)->pclass->collision;
            }
            slot++;
        }
    }
    {
        short flag = state->reaction.fade.timer;

        state->state_frames = value;
        state->has_attack_turn = 0;
        if (flag != 0) {
            state->reaction.fade.timer = 0;
            set_moby_color(actor, state->reaction.fade.normal[0], state->reaction.fade.normal[1],
                          state->reaction.fade.normal[2]);
            state->reaction.fade.goes_back = 1;
        }
    }
}

extern void part_spawn_masked_debris(char *, int, char *, float, float, float, float, int);

extern void arena_give_back_attack_turn_l02(Moby *, int);

extern void *SpawnExplosion(char *, int, int, int, int, int, int, int, float, float, int, int, int, int);

/* Tears the actor down: stops its effect, clears its sub-objects, resets flags. */
void actor_tear_down(Moby *actor) {
    CombatActorVars *state = actor->pvars;
    char buffer[0x10];
    int i;

    if (state->has_attack_turn == 1)
        arena_give_back_attack_turn_l02(actor->parent, 0xB22);
    state->has_attack_turn = 0;
    state->aim_moby = 0;
    state->reaction.phase = 0;
    state->info.morph = 1;
    if (actor->in_view != 0) {
        SpawnExplosion(actor->position, 0, 0x1E, 5, 5, 5, 0x2D, 1, 0.5f, 0.0f, 1, 0, 0, 0);
        snd_play_from_class_bank(0, 0, actor, 0xC3E);
        vec_random_direction(buffer, PER_SEC(2), PER_SEC(5));
        FastVecAdd(buffer, buffer, state->reaction.velocity);
        part_spawn_masked_debris(actor, 0x7F, buffer, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
    }
    {
        Moby **slot = state->parts;

        for (i = 1; i >= 0; i--) {
            if (*slot != 0) {
                (*slot)->flags |= 1;
                (*slot)->in_view = 0;
                (*slot)->collision = 0;
            }
            slot++;
        }
    }
    anim_start_blended(actor, 0, 0, 3);
    MobyAnimAdvance(actor);
    moby_set_state(actor, 1, 0);
    actor->in_view = 0;
    actor->collision = 0;
    actor->flags =
        (actor->flags & ~MOBY_IS_TARGET) | 0x47;
}

/* Remembers the actor's current state and a byte of its data, then switches it
   to state 6. */
void actor_save_state_and_switch(Moby *actor) {
    CombatActorVars *state = actor->pvars;

    state->last_state = actor->state;
    state->sub_state = actor->behavior;
    moby_set_state(actor, COMBAT_ACTOR_IS_THROWN, COMBAT_ACTOR_FIGHTS);
}

extern char *g_shrub_table_l02 __attribute__((sda));
extern char *g_shrub_table_end_l02 __attribute__((sda));
extern u8 g_actor_match_key;

/* Appends to the actor's list of 16-bit indices (at +0x40, count at +0x80, at most 0x20) the
   index of every 0x20-byte record of the table whose byte at +0x1A equals the current key. */
void actor_collect_matching_indices(Moby *actor) {
    CameraPointActorVars *state = actor->pvars;
    s16 *tbl = state->ids;
    u8 key = g_actor_match_key;
    char *end = g_shrub_table_end_l02;
    int i = 0;
    char *p;

    for (p = g_shrub_table_l02; p < end; p += 0x20, i++) {
        if (*(u8 *)(p + 0x1A) == key) {
            s16 *q = tbl + state->frames;

            *q = i;
            if (++state->frames >= 0x20)
                break;
        }
    }
}
