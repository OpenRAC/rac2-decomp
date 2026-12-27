#include "common.h"
#include "structs/path.h"
#include "structs/cuboid.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/music.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/joba_arena.h"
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

/* Consumes one positive counter selected by the measured class identifier. */
typedef struct {
    u8 prefix[0xe0];
    s32 fielde0, fielde4, fielde8, fieldec, fieldf0, fieldf4;
} JobaClassCounterView;

/* bumps the 0xFFFF-saturated counter, then starts the state's timer and reports the object */
extern u8 g_moby_l11_script_data_2[];

/* Counts one more frame for the arena and starts its timer. */
void arena_end_frame(Moby *obj) {
    JobaArenaVars *state = obj->pvars;
    u16 *counter = &obj->state_time;
    if (*counter <= 0xFFFE) {
        *counter = *counter + 1;
    }
    fast_dec_word_timer(&state->action_delay);
    gfx_add_draw_callback_first(g_moby_l11_script_data_2, obj);
    module_l00_call_handler_2();
}

/* clears the state's six-word block and its counters, then restarts the object */

/* Clears the arena's counters and slots so a new challenge can start. */
void arena_reset_state(Moby *obj) {
    JobaArenaVars *state = obj->pvars;
    s32 i;
    s32 *word_ptr = state->kill_counts;
    state->challenge = -1;
    state->selected_challenge = 0;
    state->wave = -1;
    for (i = 5; i >= 0; i--) {
        *word_ptr = 0;
        word_ptr--;
    }
    state->spawn_slot = 0;
    state->target = 0;
    moby_set_state(obj, 1, -1);
    state->previous = 1.0f;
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
    s32 index = state->crowd_list;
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
            case 0xD4A /* moby class 3402 */:
                rotor_reset_group(record);
                state->count_7 += 1;
                return record;
            case MOBY_CLASS_ARACHNOID:
                joba_rail_reset(record);
                state->count_8 += 1;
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

/* Returns the state's 0x200 halfword. */
/* Returns how many fighters of one kind the arena counted. */
s16 arena_get_fighter_count(Moby *obj) {
    return *(s16 *)(obj->pvars + 0x200);
}

extern s32 moby_has_any_child_slot_used(u8 *);
extern void moby_attach_child_first_free_slot(u8 *, u8 *);

/* The weight word (+0x20) of OTHER's state. */

/* Adds OTHER to the group in the state's current slot (+0x120, indexed by +0x18C) when that
   group exists and accepts it: the class of OTHER is counted (0xD98 +0x100, 0xDCF +0x104,
   0xDF4 +0x108, 0xDF7 +0x10C, 0xDF9 +0x110 unless the group refuses it, 0xD37 +0x114) and
   its state's weight set to 1.0. Returns 1 when added, else 0. */
/* Adds a fighter to the current squad and counts it by kind. Returns 1 when it was added. */
s32 arena_add_fighter_to_squad(Moby *obj, Moby *other)
{
    JobaArenaVars *state = obj->pvars;
    u8 *slots = state->enemy_counts;

    if (*(u8 **)(slots + (state->spawn_slot << 2)) != 0 &&
        moby_has_free_child_slot_state2(*(u8 **)(slots + state->spawn_slot * 4)) != 0) {
        switch (other->oclass) {
        case 0xD98 /* Joba security robot */:
            state->count_1 += 1;
            (*(f32 *)(other->pvars + 0x20)) = 1.0f;
            break;
        case 0xDCF /* Joba smasher robot */:
            state->count_2 += 1;
            (*(f32 *)(other->pvars + 0x20)) = 1.0f;
            break;
        case MOBY_CLASS_FLAMETHROWER_ROBOT:
            state->count_3 += 1;
            (*(f32 *)(other->pvars + 0x20)) = 1.0f;
            break;
        case MOBY_CLASS_DRONE:
            state->count_4 += 1;
            (*(f32 *)(other->pvars + 0x20)) = 1.0f;
            break;
        case 0xDF9 /* Joba fighter */:
            if (moby_has_any_child_slot_used(*(u8 **)(slots + (state->spawn_slot << 2))) != 0)
                return 0;
            state->count_5 += 1;
            (*(f32 *)(other->pvars + 0x20)) = 1.0f;
            break;
        case MOBY_CLASS_FLYING_ENEMY_2:
            state->count_6 += 1;
            (*(f32 *)(other->pvars + 0x20)) = 1.0f;
            break;
        }
        moby_attach_child_first_free_slot(*(u8 **)((u8 *)state + (state->spawn_slot << 2) + 0x120), other);
        return 1;
    }
    return 0;
}

/* Walks the state's 0x120 slots in order and renews each live entry through the two shared helpers. */

extern void moby_reset_scale_switch_state3(s32);

/* Refreshes every squad slot that is in use. */
void arena_refresh_squad_slots(Moby *obj) {
    JobaArenaVars *state = obj->pvars;
    s32 i;
    for (i = 0; i <= state->spawn_slot; i++) {
        s32 *slot = (s32 *)((u8 *)state + 0x120 + i * 4);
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
extern s32 moby_is_state_two_no_children(s32);

/* Empties all squad slots once every squad is finished. */
void arena_clear_squad_slots_when_done(Moby *obj) {
    JobaArenaVars *state = obj->pvars;
    s32 i;
    s32 accepted = 1;
    for (i = 0; i <= state->spawn_slot; i++) {
        s32 *slot = (s32 *)((u8 *)state + 0x120 + i * 4);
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
            *(s32 *)((u8 *)state + 0x120 + j * 4) = 0;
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
extern u8 *D_L11_001B359C_base[] __asm__("D_L11_001B359C") __attribute__((sda));

/* Calls the matching handler for every fighter in the arena group. */
void arena_run_member_handlers(Moby *obj)
{
    s32 index = ((JobaArenaVars *)obj->pvars)->crowd_list;
    u16 *cursor;
    u8 *list;
    u8 *entry;

    if (index == 0xFF)
        return;
    list = g_moby_group_lists_l11[index];
    if (list == 0)
        return;
    cursor = (u16 *)list;
    do {
        entry = D_L11_001B359C_base[0] + ((*cursor & 0x7FFF) << 8);
        switch (*(s16 *)(entry + 0xAA)) {
        case 0xD98 /* Joba security robot */:
            security_robot_deactivate(entry);
            break;
        case 0xDCF /* Joba smasher robot */:
            smasher_robot_deactivate(entry);
            break;
        case 0xDF4 /* moby class 3572 */:
            flamethrower_robot_deactivate(entry);
            break;
        case 0xDF7 /* moby class 3575 */:
            drone_reset_to_idle(entry);
            break;
        case 0xDF9 /* Joba fighter */:
            fighter_reset_to_idle(entry);
            break;
        case 0xD37 /* moby class 3383 */:
            enemy_reset_to_idle(entry);
            break;
        case 0xD4A /* moby class 3402 */:
            chain_creature_clear_sound_flags(entry);
            break;
        case 0xD4B /* moby class 3403 */:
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

/* returns zero for a missing state polygon index or dispatches its point query to the integrated crossing-parity helper */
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

/* Returns the state's 0xC0 word. */
/* Returns the number of the arena's main group. */
s32 arena_get_group_index(Moby *obj) {
    return *(s32 *)(obj->pvars + 0xC0);
}

/* consumes one positive signed state counter selected by a measured class identifier and reports success */
/* Uses up one waiting fighter of the asked kind. Returns 1 if there was one. */
s32 arena_consume_waiting_fighter(Moby *object, s32 class_id) {
    JobaClassCounterView *state = object->pvars;
    switch (class_id) {
    case 0xd98 /* Joba security robot */:
        if (state->fielde0 > 0) { state->fielde0--; return 1; }
        break;
    case 0xdcf /* Joba smasher robot */:
        if (state->fielde4 > 0) { state->fielde4--; return 1; }
        break;
    case 0xdf4 /* moby class 3572 */:
        if (state->fielde8 > 0) { state->fielde8--; return 1; }
        break;
    case 0xdf7 /* moby class 3575 */:
        if (state->fieldec > 0) { state->fieldec--; return 1; }
        break;
    case 0xdf9 /* Joba fighter */:
        if (state->fieldf0 > 0) { state->fieldf0--; return 1; }
        break;
    case 0xd37 /* moby class 3383 */:
        if (state->fieldf4 > 0) { state->fieldf4--; return 1; }
        break;
    }
    return 0;
}

/* increments one signed state counter selected by a measured class identifier */
/* Increments the state counter selected by the measured class identifier. */
/* Adds one waiting fighter of the asked kind. */
void arena_add_waiting_fighter(Moby *object, s32 class_id) {
    JobaClassCounterView *state = object->pvars;
    switch (class_id) {
        case 0xd98 /* Joba security robot */: state->fielde0++; break;
        case 0xdcf /* Joba smasher robot */: state->fielde4++; break;
        case 0xdf4 /* moby class 3572 */: state->fielde8++; break;
        case 0xdf7 /* moby class 3575 */: state->fieldec++; break;
        case 0xdf9 /* Joba fighter */: state->fieldf0++; break;
        case 0xd37 /* moby class 3383 */: state->fieldf4++; break;
    }
}

/* Each group word of the object's state names an id list in g_moby_group_lists_l11: halfwords whose low
   15 bits index the 256-byte records of g_moby_pool_start_l11, the last one with its sign bit set. A
   walk stops when the group word (re-read after every callback) is 0xFF or above the limit
   kept at g_moby_group_count_l11. */
extern s32 g_moby_group_count_l11[] __attribute__((sda));

#define GROUP(off) (*(s32 *)((u8 *)state + (off)))
#define FOR_EACH_ID(p, off) \
    for (p = (u16 *)D_L11_001FC420[GROUP(off)]; \
         (GROUP(off) & 0xFF) != 0xFF && GROUP(off) <= D_L11_001B35B8[0] && p != 0 && \
         ((p != 0 && (s16)p[-1] >= 0) || p == (u16 *)D_L11_001FC420[GROUP(off)]); \
         p++)

extern s16 moby_get_vars_counter(u8 *);
extern void moby_set_vars_counter_to_1(u8 *);
extern void moby_clear_vars_counter(u8 *);

/* Counts the entities of the object's group (state word 0xC8) for which moby_get_vars_counter
   holds, then sets (moby_set_vars_counter_to_1) or clears (moby_clear_vars_counter) entities until the count
   equals the second argument. */
/* Switches fighters in the first group on or off until the wanted number are active. */
void arena_set_group_a_active_count(Moby *object, s32 count) {
    u8 *state = object->pvars;
    u16 *cursor;
    Moby *member;
    s32 active_count = 0;

    FOR_EACH_ID(cursor, 0xC8) {
        member = &g_moby_pool_start_l11[*cursor & 0x7FFF];
        if (member == 0)
            break;
        if (moby_get_vars_counter(member))
            active_count++;
    }
    if (active_count < count) {
        FOR_EACH_ID(cursor, 0xC8) {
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
        FOR_EACH_ID(cursor, 0xC8) {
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

extern void moby_set_busy_flag(u8 *);
extern void moby_clear_busy_flag(u8 *);

/* Counts the entities of the object's group (state word 0xCC) for which moby_get_busy_flag
   holds, then sets (moby_set_busy_flag) or clears (moby_clear_busy_flag) entities until the count
   equals the second argument. */
/* Switches fighters in the second group on or off until the wanted number are active. */
void arena_set_group_b_active_count(Moby *object, s32 count) {
    u8 *state = object->pvars;
    u16 *cursor;
    Moby *member;
    s32 active_count = 0;

    FOR_EACH_ID(cursor, 0xCC) {
        member = &g_moby_pool_start_l11[*cursor & 0x7FFF];
        if (member == 0)
            break;
        if (moby_get_busy_flag(member))
            active_count++;
    }
    if (active_count < count) {
        FOR_EACH_ID(cursor, 0xCC) {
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
        FOR_EACH_ID(cursor, 0xCC) {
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

/* Over the entities of the object's group (state word 0xC0): first resets the "armed" halfword
   (1 -> 0) of the state of every entity of the four measured classes and reports its class to
   arena_add_waiting_fighter. Then, twice: picks the entity of those classes (state byte not 0xFE or 0xFD
   and at least 4, halfword not 1) that vec_distance_squared_xy puts nearest to g_hero_position, and arms
   its halfword when arena_consume_waiting_fighter consumes the class's counter. */
/* Marks the fighters nearest to the player as the next ones to attack. */
void arena_mark_nearest_fighters_to_attack(Moby *object) {
    u8 *state = object->pvars;
    u16 *cursor;
    Moby *member;
    Moby *nearest;
    f32 best_distance;
    f32 distance;
    s32 i;
    s32 ready_flag;

    FOR_EACH_ID(cursor, 0xC0) {
        member = &g_moby_pool_start_l11[*cursor & 0x7FFF];
        if (member == 0)
            break;
        switch (member->oclass) {
        case 0xD98 /* Joba security robot */:
            if (*(s16 *)(member->pvars + 0x366) == 1) {
                *(s16 *)(member->pvars + 0x366) = 0;
                arena_add_waiting_fighter(object, member->oclass);
            }
            break;
        case 0xDCF /* Joba smasher robot */:
            if (*(s16 *)(member->pvars + 0x4CA) == 1) {
                *(s16 *)(member->pvars + 0x4CA) = 0;
                arena_add_waiting_fighter(object, member->oclass);
            }
            break;
        case 0xDF9 /* Joba fighter */:
            if (*(s16 *)(member->pvars + 0x256) == 1) {
                *(s16 *)(member->pvars + 0x256) = 0;
                arena_add_waiting_fighter(object, member->oclass);
            }
            break;
        case MOBY_CLASS_FLYING_ENEMY_2:
            if (*(s16 *)(member->pvars + 0x282) == 1) {
                *(s16 *)(member->pvars + 0x282) = 0;
                arena_add_waiting_fighter(object, member->oclass);
            }
            break;
        }
    }

    for (i = 0; i < 2; i++) {
        nearest = 0;
        best_distance = 10000.0f;
        FOR_EACH_ID(cursor, 0xC0) {
            member = &g_moby_pool_start_l11[*cursor & 0x7FFF];
            if (member == 0)
                break;
            ready_flag = -1;
            switch (member->oclass) {
            case 0xD98 /* Joba security robot */:
                ready_flag = *(s16 *)(member->pvars + 0x366);
                break;
            case 0xDCF /* Joba smasher robot */:
                ready_flag = *(s16 *)(member->pvars + 0x4CA);
                break;
            case 0xDF9 /* Joba fighter */:
                ready_flag = *(s16 *)(member->pvars + 0x256);
                break;
            case MOBY_CLASS_FLYING_ENEMY_2:
                ready_flag = *(s16 *)(member->pvars + 0x282);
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
            if ((s16)(u16)member->oclass != MOBY_CLASS_SECURITY_ROBOT /* Joba security robot */ && (s16)(u16)member->oclass != MOBY_CLASS_SMASHER_ROBOT /* Joba smasher robot */ &&
                (s16)(u16)member->oclass != MOBY_CLASS_JOBA_COMBAT_ACTOR /* Joba fighter */ && (s16)(u16)member->oclass != MOBY_CLASS_FLYING_ENEMY_2)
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
            case 0xD98 /* Joba security robot */:
                if (arena_consume_waiting_fighter(object, 0xD98 /* Joba security robot */))
                    *(s16 *)(nearest->pvars + 0x366) = 1;
                break;
            case 0xDCF /* Joba smasher robot */:
                if (arena_consume_waiting_fighter(object, 0xDCF /* Joba smasher robot */))
                    *(s16 *)(nearest->pvars + 0x4CA) = 1;
                break;
            case 0xDF9 /* Joba fighter */:
                if (arena_consume_waiting_fighter(object, 0xDF9 /* Joba fighter */))
                    *(s16 *)(nearest->pvars + 0x256) = 1;
                break;
            case MOBY_CLASS_FLYING_ENEMY_2:
                if (arena_consume_waiting_fighter(object, 0xD37 /* moby class 3383 */))
                    *(s16 *)(nearest->pvars + 0x282) = 1;
                break;
            }
        }
    }
}

extern s32 arena_is_target_outside(u8 *, u8 *, s32);
extern void security_robot_kill(u8 *, s32, s32);
extern s32 drone_is_state_at_least_four(u8 *);

/* Hands every entity of the object's group (state word 0xC0) that the shared test arena_is_target_outside
   accepts, and whose state byte is not 0xFE, 0xFD or below 3, to the handler of its class (the
   halfword at +0xAA); then runs the test once more on the entity g_hero holds at +0x2290. */
/* Lets every fighter that is inside the arena act, and checks the player too. */
void arena_update_fighters_inside(Moby *object) {
    u8 *state = object->pvars;
    u16 *cursor;
    Moby *member;

    FOR_EACH_ID(cursor, 0xC0) {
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
        case 0xD98 /* Joba security robot */:
            security_robot_kill(member, 0, 0);
            break;
        case 0xDCF /* Joba smasher robot */:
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
        case 0xDF9 /* Joba fighter */:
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
        hero_record_play_counters();
}

/* arena_reset_encounter is defined in its dedicated source unit. */

/* arena_is_entity_far_in_direction is defined in its dedicated source unit. */

/* Runs moby_finish_release_child on every entity of the object's two groups (state words 0x178 and
   0x174); an empty group, or a group word of 0xFF, ends the function. */
/* Runs the same helper on every member of the two spawn point groups. */
void arena_release_spawn_groups(Moby *object) {
    u8 *state = object->pvars;
    u16 *cursor;
    u16 *first_entry;
    Moby *member;

    if (GROUP(0x178) == 0xFF)
        return;
    first_entry = (u16 *)g_moby_group_lists_l11[GROUP(0x178)];
    if (first_entry == 0)
        return;
    for (cursor = first_entry; (GROUP(0x178) & 0xFF) != 0xFF && GROUP(0x178) <= g_moby_group_count_l11[0] && cursor != 0 &&
                ((cursor != 0 && (s16)cursor[-1] >= 0) || cursor == (u16 *)g_moby_group_lists_l11[GROUP(0x178)]);
         cursor++) {
        member = &g_moby_pool_start_l11[*cursor & 0x7FFF];
        if (member == 0)
            break;
        moby_finish_release_child(member);
    }
    if (GROUP(0x174) == 0xFF)
        return;
    first_entry = (u16 *)g_moby_group_lists_l11[GROUP(0x174)];
    if (first_entry == 0)
        return;
    for (cursor = first_entry; (GROUP(0x174) & 0xFF) != 0xFF && GROUP(0x174) <= g_moby_group_count_l11[0] && cursor != 0 &&
                ((cursor != 0 && (s16)cursor[-1] >= 0) || cursor == (u16 *)g_moby_group_lists_l11[GROUP(0x174)]);
         cursor++) {
        member = &g_moby_pool_start_l11[*cursor & 0x7FFF];
        if (member == 0)
            break;
        moby_finish_release_child(member);
    }
}

/* arena_start_intro_script and arena_update_intro_script live in the sibling small-data unit
   arena_is_wave_complete.c: they reach the level's globals through $gp. */

/* maps the class index to its measured identifier */

/* Returns the text number of a challenge's title. */
s32 arena_get_challenge_title_text_id(s32 index) {

    switch (index) {
    case 0:
        return 0x2F66;
    case 1:
        return 0x2F67;
    case 2:
        return 0x2F68;
    case 3:
        return 0x2F69;
    case 4:
        return 0x2F6A;
    case 5:
        return 0x2F6B;
    case 6:
        return 0x2F6C;
    case 7:
        return 0x2F6D;
    case 9:
        return 0x2F70;
    case 10:
        return 0x2F71;
    case 8:
        return 0x3243;
    case 11:
        return 0x3244;
    case 12:
        return 0x3245;
    default:
        return 0x2F66;
    }
}

/* Claims the shared call slot for the state entry the caller's class identifier
   selects, unless the slot is already busy or waiting. */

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
/* hands the state's 0x1C4 field to the shared helper, after the caller's argument */

/* Tells whether a point is inside the arena's inner zone. */
int arena_is_point_in_inner_zone(Moby *object, u8 *point) {
    JobaArenaVars *state = object->pvars;
    return coll_point_inside_record_volume(point, state->arena_volume_id);
}
