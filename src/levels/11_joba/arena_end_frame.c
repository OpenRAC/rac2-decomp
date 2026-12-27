#include "common.h"
#include "enums/text_id.h"
#include "structs/arena.h"
#include "structs/path.h"
#include "structs/cuboid.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/music.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"
#include "structs/hero.h"
#include "pvars/joba_arena.h"
#include "pvars/joba_enemy3.h"
#include "pvars/joba_fighter.h"
#include "pvars/security_robot.h"
#include "pvars/smasher_robot.h"
#include "game/moby.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/hero.h"
#include "game/collision.h"
#include "game/particles.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "globals/path_entry_data.h"
#include "structs/camera.h"

extern LevelPath *g_paths_l11[];

/* bumps the 0xFFFF-saturated counter, then starts the state's timer and reports the object */
extern u8 g_moby_script_data_2_l11[];

/* Counts one more frame for the arena and starts its timer. */
void arena_end_frame(Moby *obj) {
    JobaArenaVars *state = obj->pvars;
    u16 *counter = &obj->state_time;
    if (*counter <= 0xFFFE) {
        *counter = *counter + 1;
    }
    fast_dec_word_timer(&state->action_delay);
    gfx_add_draw_callback_first(g_moby_script_data_2_l11, obj);
    ui_draw_help_box_l00();
}

/* Clears the arena's counters and slots so a new challenge can start. */
void arena_reset_state(Moby *obj) {
    JobaArenaVars *state = obj->pvars;
    s32 i;
    s32 *word_ptr = &state->squads[5];
    state->challenge = -1;
    state->selected_challenge = 0;
    state->wave = -1;
    for (i = 5; i >= 0; i--) {
        *word_ptr = 0;
        word_ptr--;
    }
    state->spawn_slot = 0;
    state->boss = 0;
    moby_set_state(obj, 1, -1);
    state->ring_scale = 1.0f;
    state->camera_guide = 0;
}

/* Finds the class entry the identifier names and hands it to that class's handler. */
extern u8 *g_moby_group_lists_l11[];

extern Moby *g_moby_pool_start_l11 __attribute__((section(".sdata")));

extern void joba_rail_reset(u8 *);

extern void rotor_reset_group(u8 *);

/* Wakes up the boss of the asked kind and counts it. */
u8 *arena_activate_boss_of_class(Moby *obj, s32 id) {
    JobaArenaVars *state = obj->pvars;
    s32 index = state->fighter_group;
    u16 *cursor;
    Moby *record;
    u8 *list;

    if (index == 0xFF) {
        return 0;
    }
    list = g_moby_group_lists_l11[index];
    if (list == 0) {
        return 0;
    }
    cursor = (u16 *)list;
    do {
        u16 value = *cursor & 0x7FFF;
        record = &g_moby_pool_start_l11[value];

        if (record != 0 && record->state != MOBY_FREE && record->state != MOBY_DELETED &&
            record->oclass == id && record->state == 1) {
            record->parent = obj;
            switch (id) {
            case MOBY_CLASS_ROTOR_GROUP_STATE:
                rotor_reset_group(record);
                state->placed[6] += 1;
                return record;
            case MOBY_CLASS_ARACHNOID:
                joba_rail_reset(record);
                state->placed[7] += 1;
                return record;
            }
        }
    } while (*(s16 *)cursor++ >= 0);
    return 0;
}

/* Hands a target point to the first free class-0xD37 moby (state 1) in this moby's
   group: records the caller as its owner, places it at the target facing -pi/2, sets
   its heading toward the target from the caller and starts it; 0 when the group is
   empty or has no free member. */
typedef struct {
    u8 pad0[0xC0];
    int group;
} GroupVars;
extern Moby *g_moby_pool_start_alt3 __attribute__((sda));
extern unsigned short *g_moby_group_lists_alt2[];
extern void enemy_init_state(void *, int, int);

/* Sends the first free fighter of one kind toward a target point. */
int arena_launch_fighter_toward_target(Moby *object, float *target)
{
    Moby *member;
    unsigned short *list;
    unsigned short *cursor;
    int group;
    float dx;

    group = ((GroupVars *)(object->pvars))->group;
    if (group == 0xFF)
        return 0;
    list = g_moby_group_lists_alt2[group];
    if (list == 0)
        return 0;
    cursor = list;
    do {
        member = &g_moby_pool_start_alt3[*cursor & 0x7FFF];
        if (member != 0 && member->state != MOBY_FREE && member->state != MOBY_DELETED &&
            member->oclass == MOBY_CLASS_FLYING_ENEMY_2 && member->state == 1) {
            member->parent = object;
            qcopy(member->position, target);
            member->rot[0] = 0.0f;
            member->rot[1] = -DEG(90);
            dx = target[0] - ((float *)arena_get_center_point(object))[0];
            member->rot[2] = fast_arc_tan(dx, target[1] - ((float *)arena_get_center_point(object))[1]);
            euler_rotation_basis(((float *)member->rot_rows[0]), member->rot);
            enemy_init_state(member, 0, 1);
            return 1;
        }
    } while ((short)*cursor++ >= 0);
    return 0;
}

/* Returns how many fighters of one kind the arena counted. */
s16 arena_get_fighter_count(Moby *obj) {
    return ((JobaArenaVars *)obj->pvars)->frames;
}

/* Adds a fighter to the current squad and counts it by kind. Returns 1 when it was added. */
s32 arena_add_fighter_to_squad(Moby *obj, Moby *other)
{
    JobaArenaVars *state = obj->pvars;
    u8 *slots = state->squads;

    if (*(u8 **)(slots + (state->spawn_slot << 2)) != 0 &&
        moby_has_free_child_slot_state2(*(u8 **)(slots + state->spawn_slot * 4)) != 0) {
        switch (other->oclass) {
        case MOBY_CLASS_SECURITY_ROBOT:
            state->placed[0] += 1;
            ((EnemyVars *)other->pvars)->info.health = 1.0f;
            break;
        case MOBY_CLASS_SMASHER_ROBOT:
            state->placed[1] += 1;
            ((EnemyVars *)other->pvars)->info.health = 1.0f;
            break;
        case MOBY_CLASS_FLAMETHROWER_ROBOT:
            state->placed[2] += 1;
            ((EnemyVars *)other->pvars)->info.health = 1.0f;
            break;
        case MOBY_CLASS_DRONE:
            state->placed[3] += 1;
            ((EnemyVars *)other->pvars)->info.health = 1.0f;
            break;
        case MOBY_CLASS_JOBA_COMBAT_ACTOR:
            if (moby_has_any_child_slot_used(*(u8 **)(slots + (state->spawn_slot << 2))) != 0)
                return 0;
            state->placed[4] += 1;
            ((EnemyVars *)other->pvars)->info.health = 1.0f;
            break;
        case MOBY_CLASS_FLYING_ENEMY_2:
            state->placed[5] += 1;
            ((EnemyVars *)other->pvars)->info.health = 1.0f;
            break;
        }
        moby_attach_child_first_free_slot(state->squads[state->spawn_slot], other);
        return 1;
    }
    return 0;
}

/* Refreshes every squad slot that is in use. */
void arena_refresh_squad_slots(Moby *obj) {
    JobaArenaVars *state = obj->pvars;
    s32 i;
    for (i = 0; i <= state->spawn_slot; i++) {
        s32 *slot = (s32 *)((u8 *)state->squads + i * 4);
        if (slot[0] == 0) {
            continue;
        }
        if (moby_has_any_child_slot_used(slot[0]) == 0) {
            continue;
        }
        moby_reset_scale_switch_state3(slot[0]);
    }
}

/* Clears the state's 0x120 slot table once every live entry has been accepted. */

/* Empties all squad slots once every squad is finished. */
void arena_clear_squad_slots_when_done(Moby *obj) {
    JobaArenaVars *state = obj->pvars;
    s32 i;
    s32 accepted = 1;
    for (i = 0; i <= state->spawn_slot; i++) {
        s32 *slot = (s32 *)((u8 *)state->squads + i * 4);
        if (slot[0] == 0) {
            continue;
        }
        if (moby_is_state_two_no_children(slot[0]) != 0) {
            continue;
        }
        accepted = 0;
        break;
    }
    if (accepted != 0) {
        s32 j;
        for (j = 0; j <= state->spawn_slot; j++) {
            *(s32 *)((u8 *)state->squads + j * 4) = 0;
        }
        state->spawn_slot = 0;
    }
}

/* hands every entry of the class list to its measured handler */
extern u8 *g_moby_group_lists_l11[];

extern Moby *g_moby_pool_start_l11;

extern void security_robot_deactivate(u8 *);

extern void smasher_robot_deactivate(u8 *);

extern void flamethrower_robot_deactivate(u8 *);

extern void drone_reset_to_idle(u8 *);

extern void fighter_reset_to_idle(u8 *);

extern void enemy_reset_to_idle(u8 *);

extern void chain_creature_clear_sound_flags(u8 *);

extern void drone_kill_with_effects(u8 *);

extern void joba_enemy_reset(u8 *);

/* The class table base read through an incomplete `sda` array: cc1 emits the one-instruction
   load, which the assembler expands absolute (`lui $r` / `lw $r,%lo($r)`) and which is not
   hoisted out of the loop, as retail has it (docs/build/compiler-notes.md). */
extern Moby *D_L11_001B359C_base[] __asm__("D_L11_001B359C") __attribute__((sda));

/* Calls the matching handler for every fighter in the arena group. */
void arena_run_member_handlers(Moby *obj)
{
    s32 index = ((JobaArenaVars *)obj->pvars)->fighter_group;
    u16 *cursor;
    u8 *list;
    Moby *entry;

    if (index == 0xFF)
        return;
    list = g_moby_group_lists_l11[index];
    if (list == 0)
        return;
    cursor = (u16 *)list;
    do {
        entry = &D_L11_001B359C_base[0][*cursor & 0x7FFF];
        switch (entry->oclass) {
        case MOBY_CLASS_SECURITY_ROBOT:
            security_robot_deactivate(entry);
            break;
        case MOBY_CLASS_SMASHER_ROBOT:
            smasher_robot_deactivate(entry);
            break;
        case MOBY_CLASS_FLAMETHROWER_ROBOT:
            flamethrower_robot_deactivate(entry);
            break;
        case MOBY_CLASS_DRONE:
            drone_reset_to_idle(entry);
            break;
        case MOBY_CLASS_JOBA_COMBAT_ACTOR:
            fighter_reset_to_idle(entry);
            break;
        case MOBY_CLASS_FLYING_ENEMY_2:
            enemy_reset_to_idle(entry);
            break;
        case MOBY_CLASS_ROTOR_GROUP_STATE:
            chain_creature_clear_sound_flags(entry);
            break;
        case MOBY_CLASS_TUMBLE_AND_FIRE_STATES:
            drone_kill_with_effects(entry);
            break;
        case MOBY_CLASS_ARACHNOID:
            joba_enemy_reset(entry);
            break;
        }
    } while (*(s16 *)cursor++ >= 0);
}

/* arena_mark_nearest_fighters_to_attack lives below, after the id-list macros it uses. */

extern CameraSystem g_camera_l11;

/* Remembers which boss is in charge of the arena music and its health bar. */
void arena_set_boss_owner(Moby *object, s32 value) {
    JobaArenaVars *state = object->pvars;
    if (g_camera_l11.follow.look_moby == (s32)state->watched_enemy) {
        g_camera_l11.follow.look_moby = 0;
    }
    if (value != 0 && g_camera_l11.follow.look_moby == 0) {
        g_camera_l11.follow.look_moby = value;
        g_camera_l11.follow.look_frames = 0;
    }
    *(s32 *)&state->watched_enemy = value;
}

/* returns the 128-byte entry selected by the state index, at its 0x30-byte payload */
extern Cuboid *g_cuboids_l11 __attribute__((sda));

/* Returns the position of the arena's center point. */
u8 *arena_get_center_point(Moby *object) {
    JobaArenaVars *state = object->pvars;
    return g_cuboids_l11[state->center_cuboid].position;
}

/* Tells whether a point is inside the arena's floor shape. */
s32 arena_is_point_in_polygon(Moby *object, f32 *point) {
    JobaArenaVars *state = object->pvars;
    s32 index = state->current_door;
    LevelPath *header;
    s32 result;
    if (index == -1) {
        result = 0;
    } else {
        header = g_paths_l11[index];
        result = point_in_path_xy(point, header->points, header->count);
    }
    return result;
}

/* Returns the number of the arena's main group. */
s32 arena_get_group_index(Moby *obj) {
    return ((JobaArenaVars *)obj->pvars)->fighter_group;
}

/* Takes an attack turn of this kind of fighter, so that only a few attack at the same time. Returns 1 if there was one. */
s32 arena_take_attack_turn_l11(Moby *object, s32 class_id) {
    JobaArenaVars *state = object->pvars;
    switch (class_id) {
    case MOBY_CLASS_SECURITY_ROBOT:
        if (state->attack_turns[0] > 0) { state->attack_turns[0]--; return 1; }
        break;
    case MOBY_CLASS_SMASHER_ROBOT:
        if (state->attack_turns[1] > 0) { state->attack_turns[1]--; return 1; }
        break;
    case MOBY_CLASS_FLAMETHROWER_ROBOT:
        if (state->attack_turns[2] > 0) { state->attack_turns[2]--; return 1; }
        break;
    case MOBY_CLASS_DRONE:
        if (state->attack_turns[3] > 0) { state->attack_turns[3]--; return 1; }
        break;
    case MOBY_CLASS_JOBA_COMBAT_ACTOR:
        if (state->attack_turns[4] > 0) { state->attack_turns[4]--; return 1; }
        break;
    case MOBY_CLASS_FLYING_ENEMY_2:
        if (state->attack_turns[5] > 0) { state->attack_turns[5]--; return 1; }
        break;
    }
    return 0;
}

/* Gives an attack turn of this kind of fighter back to the arena. */
void arena_give_back_attack_turn_l11(Moby *object, s32 class_id) {
    JobaArenaVars *state = object->pvars;
    switch (class_id) {
        case MOBY_CLASS_SECURITY_ROBOT: state->attack_turns[0]++; break;
        case MOBY_CLASS_SMASHER_ROBOT: state->attack_turns[1]++; break;
        case MOBY_CLASS_FLAMETHROWER_ROBOT: state->attack_turns[2]++; break;
        case MOBY_CLASS_DRONE: state->attack_turns[3]++; break;
        case MOBY_CLASS_JOBA_COMBAT_ACTOR: state->attack_turns[4]++; break;
        case MOBY_CLASS_FLYING_ENEMY_2: state->attack_turns[5]++; break;
    }
}

/* Each group word of the object's state names an id list in g_moby_group_lists_l11: halfwords whose low
   15 bits index the 256-byte records of g_moby_pool_start_l11, the last one with its sign bit set. A
   walk stops when the group word (re-read after every callback) is 0xFF or above the limit
   kept at g_moby_group_count_l11. */
extern s32 g_moby_group_count_l11[] __attribute__((sda));

#define FOR_EACH_ID(p, off) \
    for (p = (u16 *)D_L11_001FC420[state->off]; \
         (state->off & 0xFF) != 0xFF && state->off <= D_L11_001B35B8[0] && p != 0 && \
         ((p != 0 && (s16)p[-1] >= 0) || p == (u16 *)D_L11_001FC420[state->off]); \
         p++)

/* Switches fighters in the first group on or off until the wanted number are active. */
void arena_set_group_a_active_count(Moby *object, s32 count) {
    JobaArenaVars *state = object->pvars;
    u16 *cursor;
    Moby *member;
    s32 active_count = 0;

    FOR_EACH_ID(cursor, hazard_group_a) {
        member = &g_moby_pool_start_l11[*cursor & 0x7FFF];
        if (member == 0)
            break;
        if (moby_get_vars_counter(member))
            active_count++;
    }
    if (active_count < count) {
        FOR_EACH_ID(cursor, hazard_group_a) {
            member = &g_moby_pool_start_l11[*cursor & 0x7FFF];
            if (member == 0)
                break;
            if (!moby_get_vars_counter(member)) {
                moby_set_vars_counter_to_1(member);
                active_count++;
                if (active_count >= count)
                    break;
            }
        }
    } else if (active_count > count) {
        FOR_EACH_ID(cursor, hazard_group_a) {
            member = &g_moby_pool_start_l11[*cursor & 0x7FFF];
            if (member == 0)
                break;
            if (moby_get_vars_counter(member)) {
                moby_clear_vars_counter(member);
                active_count--;
                if (active_count <= count)
                    break;
            }
        }
    }
}

/* Switches fighters in the second group on or off until the wanted number are active. */
void arena_set_group_b_active_count(Moby *object, s32 count) {
    JobaArenaVars *state = object->pvars;
    u16 *cursor;
    Moby *member;
    s32 active_count = 0;

    FOR_EACH_ID(cursor, hazard_group_b) {
        member = &g_moby_pool_start_l11[*cursor & 0x7FFF];
        if (member == 0)
            break;
        if (moby_get_busy_flag(member))
            active_count++;
    }
    if (active_count < count) {
        FOR_EACH_ID(cursor, hazard_group_b) {
            member = &g_moby_pool_start_l11[*cursor & 0x7FFF];
            if (member == 0)
                break;
            if (!moby_get_busy_flag(member)) {
                moby_set_busy_flag(member);
                active_count++;
                if (active_count >= count)
                    break;
            }
        }
    } else if (active_count > count) {
        FOR_EACH_ID(cursor, hazard_group_b) {
            member = &g_moby_pool_start_l11[*cursor & 0x7FFF];
            if (member == 0)
                break;
            if (moby_get_busy_flag(member)) {
                moby_clear_busy_flag(member);
                active_count--;
                if (active_count <= count)
                    break;
            }
        }
    }
}

/* Marks the fighters nearest to the player as the next ones to attack. */
void arena_mark_nearest_fighters_to_attack(Moby *object) {
    JobaArenaVars *state = object->pvars;
    u16 *cursor;
    Moby *member;
    Moby *nearest;
    f32 best_distance;
    f32 distance;
    s32 i;
    s32 ready_flag;

    FOR_EACH_ID(cursor, fighter_group) {
        member = &g_moby_pool_start_l11[*cursor & 0x7FFF];
        if (member == 0)
            break;
        switch (member->oclass) {
        case MOBY_CLASS_SECURITY_ROBOT:
            if (((SecurityRobotVars *)member->pvars)->fight_kind == 1) {
                ((SecurityRobotVars *)member->pvars)->fight_kind = 0;
                arena_give_back_attack_turn_l11(object, member->oclass);
            }
            break;
        case MOBY_CLASS_SMASHER_ROBOT:
            if (((SmasherRobotVars *)member->pvars)->has_attack_turn == 1) {
                ((SmasherRobotVars *)member->pvars)->has_attack_turn = 0;
                arena_give_back_attack_turn_l11(object, member->oclass);
            }
            break;
        case MOBY_CLASS_JOBA_COMBAT_ACTOR:
            if (((JobaFighterVars *)member->pvars)->has_attack_turn == 1) {
                ((JobaFighterVars *)member->pvars)->has_attack_turn = 0;
                arena_give_back_attack_turn_l11(object, member->oclass);
            }
            break;
        case MOBY_CLASS_FLYING_ENEMY_2:
            if (((JobaEnemy3Vars *)member->pvars)->has_attack_turn == 1) {
                ((JobaEnemy3Vars *)member->pvars)->has_attack_turn = 0;
                arena_give_back_attack_turn_l11(object, member->oclass);
            }
            break;
        }
    }

    for (i = 0; i < 2; i++) {
        nearest = 0;
        best_distance = 10000.0f;
        FOR_EACH_ID(cursor, fighter_group) {
            member = &g_moby_pool_start_l11[*cursor & 0x7FFF];
            if (member == 0)
                break;
            ready_flag = -1;
            switch (member->oclass) {
            case MOBY_CLASS_SECURITY_ROBOT:
                ready_flag = ((SecurityRobotVars *)member->pvars)->fight_kind;
                break;
            case MOBY_CLASS_SMASHER_ROBOT:
                ready_flag = ((SmasherRobotVars *)member->pvars)->has_attack_turn;
                break;
            case MOBY_CLASS_JOBA_COMBAT_ACTOR:
                ready_flag = ((JobaFighterVars *)member->pvars)->has_attack_turn;
                break;
            case MOBY_CLASS_FLYING_ENEMY_2:
                ready_flag = ((JobaEnemy3Vars *)member->pvars)->has_attack_turn;
                break;
            }
            /* Retail tests the entity again after the switch and reads its class a second time as
               an unsigned halfword: both are needed for the same words. */
            if (member == 0)
                continue;
            if (member->state == MOBY_FREE)
                continue;
            if (member->state == MOBY_DELETED)
                continue;
            if ((s16)(u16)member->oclass != MOBY_CLASS_SECURITY_ROBOT && (s16)(u16)member->oclass != MOBY_CLASS_SMASHER_ROBOT &&
                (s16)(u16)member->oclass != MOBY_CLASS_JOBA_COMBAT_ACTOR && (s16)(u16)member->oclass != MOBY_CLASS_FLYING_ENEMY_2)
                continue;
            if (ready_flag == 1)
                continue;
            if (member->state < 4)
                continue;
            if (nearest == 0) {
                nearest = member;
                best_distance = vec_distance_squared_xy(nearest->position, g_hero.motion.pos);
            } else {
                distance = vec_distance_squared_xy(member->position, g_hero.motion.pos);
                if (distance < best_distance) {
                    nearest = member;
                    best_distance = distance;
                }
            }
        }
        if (nearest != 0) {
            switch (nearest->oclass) {
            case MOBY_CLASS_SECURITY_ROBOT:
                if (arena_take_attack_turn_l11(object, 0xD98 /* Joba security robot */))
                    ((SecurityRobotVars *)nearest->pvars)->fight_kind = 1;
                break;
            case MOBY_CLASS_SMASHER_ROBOT:
                if (arena_take_attack_turn_l11(object, 0xDCF /* Joba smasher robot */))
                    ((SmasherRobotVars *)nearest->pvars)->has_attack_turn = 1;
                break;
            case MOBY_CLASS_JOBA_COMBAT_ACTOR:
                if (arena_take_attack_turn_l11(object, 0xDF9 /* Joba fighter */))
                    ((JobaFighterVars *)nearest->pvars)->has_attack_turn = 1;
                break;
            case MOBY_CLASS_FLYING_ENEMY_2:
                if (arena_take_attack_turn_l11(object, MOBY_CLASS_FLYING_ENEMY_2))
                    ((JobaEnemy3Vars *)nearest->pvars)->has_attack_turn = 1;
                break;
            }
        }
    }
}

extern s32 arena_is_target_outside(u8 *, u8 *, s32);
extern void security_robot_kill(u8 *, s32, s32);
extern s32 drone_is_state_at_least_four(u8 *);

/* Lets every fighter that is inside the arena act, and checks the player too. */
void arena_update_fighters_inside(Moby *object) {
    JobaArenaVars *state = object->pvars;
    u16 *cursor;
    Moby *member;

    FOR_EACH_ID(cursor, fighter_group) {
        member = &g_moby_pool_start_l11[*cursor & 0x7FFF];
        if (member == 0)
            break;
        if (member->state == MOBY_FREE)
            continue;
        if (member->state == MOBY_DELETED)
            continue;
        if (member->state < 3)
            continue;
        if (arena_is_target_outside(object, member, 0) == 0)
            continue;
        switch (member->oclass) {
        case MOBY_CLASS_SECURITY_ROBOT:
            security_robot_kill(member, 0, 0);
            break;
        case MOBY_CLASS_SMASHER_ROBOT:
            moby_set_anim_type_three(member, 0, -1);
            smasher_robot_deactivate(member);
            break;
        case MOBY_CLASS_FLAMETHROWER_ROBOT:
            moby_set_anim_type_three(member, 0, -1);
            flamethrower_robot_deactivate(member);
            break;
        case MOBY_CLASS_DRONE:
            moby_set_anim_type_three(member, 0, -1);
            drone_reset_to_idle(member);
            break;
        case MOBY_CLASS_JOBA_COMBAT_ACTOR:
            moby_set_anim_type_three(member, 0, -1);
            part_queue_moby_for_glow(member, 0, fighter_reset_to_idle);
            break;
        case MOBY_CLASS_FLYING_ENEMY_2:
            moby_set_anim_type_three(member, 0, -1);
            enemy_reset_to_idle(member);
            break;
        case MOBY_CLASS_TUMBLE_AND_FIRE_STATES:
            if (drone_is_state_at_least_four(member))
                drone_kill_with_effects(member);
            break;
        }
    }
    if (arena_is_target_outside(object, g_hero.moby, 1))
        hero_record_death();
}

/* arena_reset_encounter is defined in its dedicated source unit. */

/* arena_is_entity_far_in_direction is defined in its dedicated source unit. */

/* Runs the same helper on every member of the two spawn point groups. */
void arena_put_away_crates(Moby *object) {
    JobaArenaVars *state = object->pvars;
    u16 *cursor;
    u16 *first_entry;
    Moby *member;

    if (state->crate_group_b == 0xFF)
        return;
    first_entry = (u16 *)g_moby_group_lists_l11[state->crate_group_b];
    if (first_entry == 0)
        return;
    for (cursor = first_entry; (state->crate_group_b & 0xFF) != 0xFF && state->crate_group_b <= g_moby_group_count_l11[0] && cursor != 0 &&
                ((cursor != 0 && (s16)cursor[-1] >= 0) || cursor == (u16 *)g_moby_group_lists_l11[state->crate_group_b]);
         cursor++) {
        member = &g_moby_pool_start_l11[*cursor & 0x7FFF];
        if (member == 0)
            break;
        moby_finish_release_child(member);
    }
    if (state->crate_group_a == 0xFF)
        return;
    first_entry = (u16 *)g_moby_group_lists_l11[state->crate_group_a];
    if (first_entry == 0)
        return;
    for (cursor = first_entry; (state->crate_group_a & 0xFF) != 0xFF && state->crate_group_a <= g_moby_group_count_l11[0] && cursor != 0 &&
                ((cursor != 0 && (s16)cursor[-1] >= 0) || cursor == (u16 *)g_moby_group_lists_l11[state->crate_group_a]);
         cursor++) {
        member = &g_moby_pool_start_l11[*cursor & 0x7FFF];
        if (member == 0)
            break;
        moby_finish_release_child(member);
    }
}

/* arena_start_intro_script and arena_update_intro_script live in the sibling small-data unit
   arena_is_wave_complete.c: they reach the level's globals through $gp. */

/* Returns the text number of a challenge's title. */
s32 arena_get_challenge_title_text_id(s32 index) {

    switch (index) {
    case JOBA_CHALLENGE_GRAVITY_BOOTS:
        return TEXT_BATTLE_FOR_THE_GRAVITY_BOOTS;
    case JOBA_CHALLENGE_INFILTRATOR:
        return TEXT_CAGE_MATCH_FOR_THE_INFILTRATOR;
    case JOBA_CHALLENGE_ARACHNOID:
        return TEXT_ARACHNOID_BATTLE;
    case JOBA_CHALLENGE_NO_DAMAGE:
        return TEXT_DAMAGE_AVOIDANCE_CHALLENGE_DONT_TAKE_A_HIT;
    case JOBA_CHALLENGE_HAZARD_CAGE:
        return TEXT_HAZARD_CAGE_MATCH;
    case JOBA_CHALLENGE_90_KILLS:
        return TEXT_TIME_CHALLENGE_KILL_90_ENEMIES;
    case JOBA_CHALLENGE_MEGAPEDE:
        return TEXT_MEGAPEDE_BATTLE;
    case JOBA_CHALLENGE_WRENCH_ONLY:
        return TEXT_LIMITED_WEAPON_CHALLENGE_USE_ONLY_THE_WRENCH;
    case JOBA_CHALLENGE_MEGAPEDE_TIMED:
        return TEXT_TIME_CHALLENGE_KILL_MEGAPEDE;
    case JOBA_CHALLENGE_IMPOSSIBLE:
        return TEXT_THE_IMPOSSIBLE_CHALLENGE;
    case JOBA_CHALLENGE_LANCER_ONLY:
        return TEXT_TIMED_LIMITED_WEAPON_CHALLENGE;
    case JOBA_CHALLENGE_MEGAPEDE_NO_DAMAGE:
        return TEXT_DAMAGE_AVOIDANCE_CHALLENGE_MEGAPEDE;
    case JOBA_CHALLENGE_100_KILLS_CAGE:
        return TEXT_TIMED_CAGE_MATCH_CHALLENGE;
    default:
        return TEXT_BATTLE_FOR_THE_GRAVITY_BOOTS;
    }
}

/* Starts a voice line for the arena. Returns 1 if the line could be started. */
s32 arena_queue_voice_line(Moby *obj, s32 idx) {
    JobaArenaVars *state = obj->pvars;
    s32 line_value;

    if ((u32)idx >= 0x27) {
        return 0;
    }
    if (idx < 0x14) {
        s32 *slot_ptr = (s32 *)((u8 *)state + idx * 4);
        line_value = slot_ptr[0x84];
    } else {
        s32 *slot_ptr = (s32 *)((u8 *)state + (idx - 0x14) * 4);
        line_value = slot_ptr[0x98];
    }

    if (g_music_state.secondary.handle != 0) goto fail;
    if (g_music_state.queued_secondary_track != -1) goto fail;
    g_music_state.queued_secondary_track = (line_value & 0x3FFF) + 0x7D0;
    g_music_state.queued_volume = 0;
    {
        s16 *slot_ptr = (s16 *)((u8 *)state + idx * 2 + 0x2A0);
        *slot_ptr = 1;
    }
    return 1;
fail:
    return 0;
}

/* Tells whether a point is inside the arena's inner zone. */
int arena_is_point_in_inner_zone(Moby *object, u8 *point) {
    JobaArenaVars *state = object->pvars;
    return coll_point_inside_record_volume(point, state->arena_volume_id);
}
