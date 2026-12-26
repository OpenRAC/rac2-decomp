#include "common.h"
#include "pvars/endako_path_actor.h"
#include "pvars/endako_respawning_enemy.h"
#include "pvars/laser_bot.h"
#include "structs/music.h"
#include "structs/moby.h"
#include "pvars/endako_boss.h"
#include "game/moby.h"
#include "game/ui.h"
#include "game/save.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/render.h"
#include "game/audio.h"
#include "game/animation.h"
#include "game/particles.h"

/* The private data of the object, as far as this file uses it. */
typedef struct EndakoRobotVars {
    /* 0x00 */ u8 pad_00[0x338];
    /* 0x338 */ u32 unk_338;
} EndakoRobotVars;

extern u8 g_sound_l03_slot_table[];


/* The entity's per-frame sub-states; several are still INCLUDE_ASM markers
 * further down this file, hence the prototypes that repeat their definition. */
extern void endako_boss_move_along_path(u8 *entity);
extern void endako_boss_update_attachment(u8 *entity);
extern void endako_boss_ease_view_angle(u8 *entity);
extern void endako_boss_blend_parts(Moby *entity);
extern void endako_wake_objects_low_counters(u8 *entity);
extern void endako_boss_draw_target_markers(u8 *entity);
extern void gfx_draw_beam_quad_packets(u8 *entity);

/* `lui $v0,%hi ; lw $v0,%lo($v0)` in the retail: one register, no HIGH/LO_SUM
 * split, which is what the sda attribute (SYMBOL_REF_FLAG) gives in -G0. */
extern u8 *g_moby_record_base __attribute__((sda));
extern u8 *g_entity_id_lists[];

/* One word of a stream: bits 0..14 name a record, bit 15 ends the walk. */
typedef struct {
    u16 raw;
} StreamEntry;

/* Measured partial layouts; the original types and game roles are unknown. */
typedef struct {
    u8 pad0[0x340];
    u32 entries[30];      /* 0x340 */
    u32 unknown3B8;       /* 0x3B8 */
    s32 count;            /* 0x3BC */
} LevelState;

typedef struct {
    u8 pad0[0x2DC];
    s32 current;          /* 0x2DC */
    u8 pad1[0x34];
    s32 table[1];         /* 0x314 */
} PickerState;

typedef struct {
    u32 field00;
    u8 pad04[0x0C];
    u8 field10[1];
} Entry;

extern Entry *g_path_l03_entry_table[];


/* Two flag bytes of the boot's state block, reached as members of one object: the stores
 * are then `lui $at ; sb` pairs that stay out of the call's delay slot, as in retail (a
 * separate symbol per byte puts the second store into the slot). */
extern u8 g_status_flag_b[0x40] __attribute__((sda));
extern s32 g_object_group_count[] __attribute__((sda));

/* Starts the boss area and wakes every object in the boss's group. */
/* Raises the two flags, sets the entity up from the state's words 0x58 and 0x5C, runs the two
 * boot steps with 13 (moby_handle_request_slot_state returns a value that the caller drops; declaring it that way
 * is what fixes the register choice of the table address), then hands every entity of the
 * state's group (word 0x80) to DeleteMoby and ends with MemcardSave(0, -1). */
void endako_boss_start_area_objects(Moby *entity) {
    EndakoBossVars *state = entity->pvars;
    u16 *p;
    u8 *e;

    part_start_record_effect_by_index(*(s32 *)&state->aim.position[2], *(s32 *)&state->aim.position[3]);
    g_status_flag_b[0x04] = 1;
    g_status_flag_b[0x3C] = 1;
    help_unlock_entry(13);
    moby_handle_request_slot_state(13);
    for (p = (u16 *)g_entity_id_lists[state->group];
         (state->group & 0xFF) != 0xFF && state->group <= g_object_group_count[0] &&
         p != 0 && ((p != 0 && (s16)p[-1] >= 0) || p == (u16 *)g_entity_id_lists[state->group]);
         p++) {
        e = g_moby_record_base + ((*p & 0x7FFF) << 8);
        if (e == 0)
            break;
        DeleteMoby(e);
    }
    MemcardSave(0, -1);
}

/* Runs the boss's helper steps every frame and counts up its frame timer. */
/* ticks the entity's sub-states, feeds the 0x95 counter to the engine and
 * re-arms its 200-second timer */
void endako_boss_update_parts(Moby *entity) {
    EndakoBossVars *state = entity->pvars;
    u32 timer;

    gfx_update_color_fade(entity, (u8 *)state + 0x70);
    endako_boss_move_along_path(entity);
    endako_boss_ease_view_angle(entity);
    endako_boss_blend_parts(entity);
    endako_wake_objects_low_counters(entity);
    endako_boss_update_attachment(entity);
    if (entity->behavior >= 2)
        hud_start_overlay(5, 0, state->info.health / IntToFloat(state->info.max_health));
    if (state->shot_count != 0)
        gfx_add_draw_callback_first(endako_boss_draw_target_markers, entity);
    if (entity->in_view != 0)
        gfx_add_draw_callback_first(gfx_draw_beam_quad_packets, entity);
    timer = entity->state_time;
    if (timer <= 0xFFFE) entity->state_time = (u16)(timer + 1);
}

/* Picks a new random pose for the boss that differs from the current one. */
/* draws a value distinct from the state's current one and stores the table word it names */
void endako_boss_pick_pose(Moby *entity, s32 selector) {
    EndakoBossVars *state = entity->pvars;
    s32 value;

    do {
        if (selector == 1)
            value = math_random_int_below(3) * 2 + 1;
        else if (selector == 0)
            value = math_random_int_below(4) * 2;
        else
            value = math_random_int_below(7);
    } while (value == state->path_point);
    state->path_point = state->table[value];
}

/* Blends the boss body parts and animation speed each frame. */
/* steps the entity's two blend channels and its rate */
void endako_boss_blend_parts(Moby *entity) {
    EndakoBossVars *state = entity->pvars;

    if (state->unk_0D1 == 0) AttachManipulator(entity, 7, (u8 *)state + 0xD0);
    build_axis_rotation_quaternion((u8 *)state + 0xE0, 2, state->rotor_angle);
    state->rotor_angle = fast_subtract_rotations(state->rotor_angle, 0.41597018f);
    joint_turn_update(entity, &state->joint0_turn, 0, 0.03f, 0.3f);
    joint_turn_update(entity, &state->joint1_turn, 1, 0.03f, 0.3f);
}

/* Passes each object in the boss's linked group to the engine. */
/* hands every record of the stream at slot 0xAC to moby_finish_release_child */
void endako_boss_process_group(Moby *entity) {
    EndakoBossVars *state = entity->pvars;
    s32 index = state->wake_list;
    StreamEntry *entry;

    if (index == -1) return;
    entry = (StreamEntry *)g_entity_id_lists[index];
    if (entry == 0) return;
    do {
        moby_finish_release_child(g_moby_record_base + ((entry->raw & 0x7FFF) << 8));
        if ((s16)entry->raw < 0) break;
        entry++;
    } while (1);
}

/* Adds a target to the boss's list of up to 30 targets. */
/* appends one word to the level state's 30-entry table */
void endako_boss_add_target(Moby *entity, u32 value) {
    EndakoBossVars *state = entity->pvars;

    if (state->shot_count < 30) {
        state->targets[state->shot_count] = value;
        state->shot_count = state->shot_count + 1;
    }
}

/* Removes one entry from the table by copying the last entry over it. */
void endako_boss_remove_target(Moby *entity, s32 index) {
    EndakoBossVars *state = entity->pvars;

    state->targets[index] = state->targets[--state->shot_count];
}


/* Starts a boss voice line unless one is already playing. */
/* Picks the free voice slot the entity asks for, unless the engine is busy
   or already holds that slot. */
void endako_boss_start_voice_line(Moby *entity, s32 requested) {
    MusicStreamState *voice = &g_music_state;
    s32 slotIndex = requested;
    EndakoBossVars *vars = entity->pvars;
    u8 *slot;
    s32 *row;
    u32 slotWord;

    if (voice->secondary.handle != 0) return;
    if (voice->queued_secondary_track != -1) return;
    if (slotIndex == vars->slot_index) return;
    slot = (u8 *)vars + slotIndex;
    row = (s32 *)((u8 *)vars + slotIndex * 4);
    slotWord = *(u32 *)((u8 *)row + 0x3D0);
    voice->queued_volume = 0;
    voice->queued_secondary_track = (slotWord & 0x3FFF) + 0x7D0;
    *(u8 *)(slot + 0x410) = 1;
    vars->voice_delay = 0x258;
    vars->slot_index = slotIndex;
}

/* endako_boss_remove_target has a near miss in drafts/L03_003F09C0-w29-nearmiss.c: the
 * body is byte-identical except that the two `addu` come out (index, base)
 * instead of the retail's (base, index). */

/* Gives every sweeper bot in the boss's group a fresh random delay. */
/* walks entity's stream, asking math_random_int_range for the value it stores at +0x2D8
 * of every record whose halfword at +0xAA is 0xFF3 */
void sweeper_bot_reset_delays(Moby *entity) {
    StreamEntry *entry;
    StreamEntry *p;
    Moby *record;

    if (entity->group == 0xFF) return;
    entry = (StreamEntry *)g_entity_id_lists[entity->group];
    if (entry == 0) return;
    p = entry;
    do {
        record = g_moby_record_base + ((p->raw & 0x7FFF) << 8);
        if ((signed char)record->state >= 0) {
            if (record->oclass == MOBY_CLASS_MEGACORP_SWEEPER_BOT) {
                u8 *owner = record->pvars;

                *(int *)(owner + 0x2D8) = math_random_int_range(0x28, 0x32);
            }
        }
        if ((s16)p->raw < 0) break;
        p++;
    } while (1);
}

/* Checks whether the actor has reached its path point; 1 means it did. */
/* asks the current entry to resolve; 1 when it consumed the query */
u32 path_check_point_reached(Moby *entity) {
    EndakoRespawningEnemyVars *state = entity->pvars;
    u8 *sub = entity->position;
    Entry *entry = g_path_l03_entry_table[state->path];
    u32 local[4];

    if (point_in_path_xy(sub, entry->field10, entry->field00)) {
        if (path_push_point_away(state->path, sub, local,
                        state->move.radius) == 0)
            return 1;
    }
    return 0;
}

/* Moves a path robot along its path and plays its engine sound. */
/* Projects the state position onto its path, clamps lateral displacement,
 * advances the path blend nearby, and maintains its movement sound. */
void rivet_bot_move_along_path(Moby *entity) {
    EndakoPathActorVars *state = entity->pvars;
    u8 *entry = (u8 *)g_path_l03_entry_table[state->path];
    float delta[4], along[4], across[4], axis[4], point[4], scaled[4];
    float distance;
    float side;
    set_vector_unit_z(axis);
    FastVecSub(along, entry + 0x20, entry + 0x10);
    along[2] = 0;
    FastVecCross(across, along, axis);
    vec_scale_to_length(across, across, 1.0f);
    vec_scale_to_length(along, along, 1.0f);
    FastVecSub(delta, state->aim.position, entry + 0x10);
    delta[2] = 0;
    distance = FastVecDot(delta, across);
    if (distance > state->distance) distance = state->distance;
    else if (distance < -state->distance) distance = -state->distance;
    lerp_vector(point, entry + 0x10, entry + 0x20, state->path_distance);
    vec_scale_to_length(scaled, across, distance);
    FastVecAdd(point, point, scaled);
    FastVecSub(delta, state->aim.position, point);
    delta[2] = 0;
    side = FastVecDot(delta, along);
    if (vec_distance_xy(state->aim.position, point) < 6.0f) {
        float target = (side < 0.0f);
        ApproachValue(&state->path_distance, target, 0.016666668f);
    }
    if (fast_vec_dist(entity->position, point) >= 0.5f) {
        u8 *sound = g_sound_l03_slot_table + state->slot * 0x70;
        if (*(u8 **)(sound + 0x88) != entity || !sound[0x74])
            state->slot = PlayMobySound(0, 4, entity);
    } else {
        int slot = state->slot;
        if (slot != -1) {
            u8 *sound = g_sound_l03_slot_table + slot * 0x70;
            if (*(u8 **)(sound + 0x88) == entity && sound[0x74]) snd_stop_voice(slot);
        }
        state->slot = -1;
    }
    moby_l01_turn_toward_target(entity, point);
    *(s32 *)&state->move.velocity[2] = 0;
}

/* Updates the actor's small timers and effects every frame. */
/* re-arms the entity's two channel counters and its 200-second timer */
void robot_update_timers(Moby *entity) {
    LaserBotVars *state = entity->pvars;
    u32 timer;

    gfx_update_color_fade(entity, (u8 *)state + 0x50);
    FastDecTimer(&state->timer_320);
    FastDecTimer(&state->timer_322);
    timer = entity->state_time;
    if (timer <= 0xFFFE) entity->state_time = (u16)(timer + 1);
    joint_turn_set_cheat_scale(entity, &state->joint0_turn, 0, 1, 2.0f);
}

/* Switches the entity to state 6 and stores a value in its private data. */
void robot_set_speed_state(Moby *entity, u32 value) {
    EndakoRobotVars *state = entity->pvars;

    moby_set_state(entity, 6, 2);
    state->unk_338 = value;
}
