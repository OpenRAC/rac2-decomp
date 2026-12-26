#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "pvars/bursting_pod.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/ui.h"


extern u8 *g_moby_l01_table;

extern u32 g_group_list_table[];

extern float g_l01_moby_scale_factor __attribute__((sda));

/* The spawned moby's vars (+0x68). Struct stores let the fixed scalar scale
   load be scheduled ahead of the model-pointer load, as in retail. */
typedef struct {
    u8 pad0[0x60];
    u8 pos[0x10];
    u8 *owner;
    int link;
    int timer;
    u16 index;
    s16 target;
} SpawnVars;

/* Creates a child moby at a position and ties it to its owner. */
u8 *moby_l01_spawn_child(Moby *owner, void *pos, void *vel, int cls, int index)
{
    Moby *child = CreateMoby(cls);
    if (child) {
        u8 *parent = owner->pvars;
        SpawnVars *state = child->pvars;
        child->update_dist = 0xFF;
        child->in_view = 1;
        child->draw_dist = 0xFF;
        child->state = 0;
        child->command = 0;
        state->owner = owner;
        state->index = index;
        child->scale = child->pclass->scale * g_l01_moby_scale_factor;
        qcopy(child->position, pos);
        qcopy(child->rot, vel);
        qcopy(state->pos, pos);
        {
            int value;
            parent += index * 4;
            value = *(int *)(parent + 0x10);
            state->target = -1;
            state->link = value;
        }
        state->timer = 0;
        PlayMobySound(2, 0, child);
        refresh_moby_spatial_bounds(child);
        moby_copy_hero_light(child);
    }
    return child;
}

/* Walks the 0x7FFF-masked id list at table[index] and flags class 0xB2B entries. */
/* Flags every Mutant Muckdweller in a linked list so that it reacts. */
void muckdweller_flag_group(s32 index)
{
    u16 *id_ptr;
    u32 slot;
    u8 *base;
    Moby *entry;

    if (index == -1)
        return;
    slot = g_group_list_table[index];
    if (slot == 0)
        return;
    id_ptr = (u16 *)slot;
    base = g_moby_l01_table;
    do {
        entry = base + ((*id_ptr & 0x7FFF) << 8);
        if ((s8)entry->state >= 0 && entry->oclass == MOBY_CLASS_MUTANT_MUCKDWELLER)
            *(u16 *)(entry->pvars + 0x3DA) = 1;
    } while (*(s16 *)id_ptr++ >= 0);
}

extern int g_current_map_index;
extern u8 g_moby_nibble_table[];
extern u8 g_moby_group_flags[];
/* Level save state: collected[] is indexed by a moby's save id (s16 at +0xB2). */
typedef struct { u8 pad[0x464]; u8 collected[0]; } LevelSaveState;
extern LevelSaveState g_level_l01_save_state;
extern LevelSaveState g_level_save_state_backup;
typedef struct { u8 flags[256]; } MissionFlags;
extern MissionFlags g_mission_flags __attribute__((sda));

/* Records a moby (mission byte +0xB0, save id +0xB2) in the current and checkpoint
   collected[] tables; same shape as RAC1's helga_update tail. */
/* Records that a moby was collected, in the current and the checkpoint tables. */
void level_record_moby_collected(Moby *moby)
{
    u8 *counter;
    u8 group;

    if (moby->mission != MISSION_NONE && moby->uid >= 0 && !(moby->bolt_source & 0x80)) {
        if ((u16)moby->uid & 1) {
            counter = g_moby_nibble_table + ((moby->uid >> 1) + (g_current_map_index << 10));
            if (((*counter >> 4) & 7) != 7) *counter += 0x10;
        } else {
            counter = g_moby_nibble_table + ((moby->uid >> 1) + (g_current_map_index << 10));
            if ((*counter & 7) != 7) ++*counter;
        }
        g_level_l01_save_state.collected[moby->uid] = moby->mission + 2;
        if (moby->mission == MISSION_NONE) goto record;
        group = moby->mission;
        if (!(g_mission_flags.flags[group] & 0x80) && (g_moby_group_flags[group + (g_current_map_index << 4)] & 0x80)) {
        record:
            g_level_save_state_backup.collected[moby->uid] = moby->mission + 2;
        }
    }
}

extern u8 g_water_l01_height[] MACRO_ADDR;
/* The tails read the level number $gp-relative, case 0 through g_current_map_index's absolute address. */
extern int D_001A79F0_gp SDATA(D_001A79F0);
extern float g_pod_scale_factor_a __attribute__((sda));
extern float g_pod_scale_factor_b __attribute__((sda));
extern float g_pod_scale_factor_c __attribute__((sda));
extern float g_pod_scale_factor_d __attribute__((sda));
extern float level_get_water_height(void);
extern void *part_spawn_ripple(void *position, void *owner, int color, float size, float spin);
extern void part_spawn_water_splash(void *, int, int, int);
extern void part_l01_spawn_burst(void *);

/* The moby's vars (+0x68). */
typedef struct {
    u8 pad[0x50];
    int mode;
    int parentIndex;
    int hitIndex;
    int childIndex;
    int persistent;
    int linkIndex;
    int linkCount;
    u8 unknown6c[4];
    int soundIndex;
} HandlerState;

/* Per-state update: state 0 initialises by mode, 1 runs the mode's behaviour, 2 finishes.
   A persistent moby (save id at +0xB2) counts itself in the level's 3-bit collection
   counters before it is deleted; any other one is recorded by level_record_moby_collected. */
/* Updates a moby that bursts open, with several modes. It makes sparkles, bursts into particles when it is hit and is removed after it is counted. */
void bursting_pod_update(Moby *moby)
{
    BurstingPodVars *state = moby->pvars;
    Moby *linked_moby;
    VoicePoolRow *entry;
    int flag, hit, i, color, persist_id;
    float size;
    float position[4] __attribute__((aligned(16)));

    switch (moby->state) {
    case 0:
        if (state->persistent && moby->mission != MISSION_NONE) {
            u16 id = (u16)moby->uid;
            int bits;
            if (g_level_save_state_backup.collected[(short)id] ||
                (bits = g_moby_nibble_table[((short)id >> 1) + (g_current_map_index << 10)],
                 (id & 1) ? ((bits >> 4) & 7) : (bits & 7))) {
                if (state->child_index != -1)
                    DeleteMoby(g_moby_l01_table + (state->child_index << 8));
                DeleteMoby(moby);
                return;
            }
        }
        moby->behavior = 0;
        state->sound_index = -1;
        switch (state->unk_50) {
        case 0:
            moby->draw_dist = 0x3FF;
            moby->update_dist = 255;
            if (state->parent_index != -1) {
                Moby *parent = g_moby_l01_table + (state->parent_index << 8);
                if (parent) {
                    if (parent->pvars && *(int *)(parent->pvars + 0xC8))
                        anim_start_immediate(moby, 6, 0);
                    else
                        anim_start_immediate(moby, 9, 0);
                }
            }
            moby->scale = moby->pclass->scale * g_pod_scale_factor_a;
            break;
        case 1:
            moby->scale = moby->pclass->scale * g_pod_scale_factor_b;
            anim_start_immediate(moby, 2, 0);
            break;
        case 2:
            moby->scale = moby->pclass->scale * g_pod_scale_factor_c;
            anim_start_immediate(moby, 4, 0);
            if (state->link_index != -1)
                state->link_count = moby_count_group_not_in_state(state->link_index, -1);
            break;
        case 3:
            moby->collision = 0;
            moby->scale = moby->pclass->scale * g_pod_scale_factor_d;
            anim_start_immediate(moby, 10, 0);
            break;
        }
        if (state->parent_index != -1) {
            linked_moby = g_moby_l01_table + (state->parent_index << 8);
            if (linked_moby) {
                moby->frame = linked_moby->frame;
                moby->next_frame = linked_moby->next_frame;
                moby->anim_time = linked_moby->anim_time;
                update_moby_animation_state(moby);
            }
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        switch (state->unk_50) {
        case 1:
            if (state->sound_index == -1 && !math_random_int_below(79))
                state->sound_index = PlayMobySound(0, 0, moby);
            if (moby->anim_flags & MOBY_ANIM_ENDED) {
                if (!math_random_int_below(3)) {
                    if (moby->next_seq != 2)
                        anim_start_blended(moby, 2, 0, math_random_int_range(8, 15));
                } else if (moby->next_seq != 1)
                    anim_start_blended(moby, 1, 0, math_random_int_range(8, 15));
                moby->anim_speed = math_random_float_range(0.7f, 1.1f);
            }
            if (!math_random_int_below(19)) {
                qcopy(position, moby->position);
                position[2] = level_get_water_height();
                size = math_random_float_range(0.2f, 2.0f);
                color = ((math_random_int_below(6) + 20) << 24) | 0x5060;
                part_spawn_ripple(position, g_water_l01_height, color, size, 10000.0f);
            }
            hit = 0;
            if (moby_get_hit(moby, 0x10001, 0))
                hit = 1;
            if (IsPointInCuboid(g_hero.motion.pos, state->hit_index))
                hit = 1;
            if (hit) {
                state->sound_index = PlayMobySound(0, 0, moby);
                part_spawn_water_splash(moby, 3, 10, 1);
                if (moby->next_seq != 3)
                    anim_start_blended(moby, 3, 0, 10);
                moby_set_state(moby, 2, -1);
            }
            break;
        case 2:
            switch (moby->command) {
            case 0:
                if (state->sound_index == -1 && !math_random_int_below(89))
                    state->sound_index = PlayMobySound(0, 0, moby);
                {
                    int detected = moby_get_hit(moby, 0x10001, 0);
                    flag = 0;
                    if (detected) {
                        flag = 1;
                        muckdweller_flag_group(state->link_index);
                    }
                }
                if (state->link_index != -1 && state->link_count) {
                    if (moby_count_group_not_in_state(state->link_index, -1) < state->link_count)
                        flag = 1;
                }
                if (flag) {
                    state->sound_index = PlayMobySound(0, 0, moby);
                    part_l01_spawn_burst(moby);
                    part_l01_spawn_burst(moby);
                    part_l01_spawn_burst(moby);
                    if (moby->next_seq != 11)
                        anim_start_blended(moby, 11, 0, 15);
                    moby->command = 1;
                }
                moby->hit_slot = MOBY_NO_HIT;
                break;
            case 1:
                part_l01_spawn_burst(moby);
                if (moby->anim_flags & MOBY_ANIM_ENDED) {
                    if (moby->next_seq != 3)
                        anim_start_blended(moby, 3, 0, 15);
                    moby_set_state(moby, 2, -1);
                }
                break;
            }
            break;
        case 3:
            moby->collision = 0;
            if (state->parent_index != -1) {
                linked_moby = g_moby_l01_table + (state->parent_index << 8);
                if (!linked_moby || linked_moby->state == 254 || linked_moby->state == 253) {
                    level_record_moby_collected(moby);
                } else {
                    qcopy(moby->position, linked_moby->position);
                    qcopy(moby->rot, linked_moby->rot);
                }
            }
            if (IsPointInCuboid(g_hero.motion.pos, state->hit_index)) {
                /* Retail shares state 2's counter and delete tails. */
                if (state->persistent) {
                    if (moby->mission != MISSION_NONE) {
                        if ((persist_id = (u16)moby->uid) & 1)
                            goto persist_high;
                        else
                            goto persist_low;
                    }
                } else
                    goto delete_cleanup;
                DeleteMoby(moby);
                return;
            }
            /* Falls through to the sound trigger used by mode zero. */
        case 0:
            if (state->sound_index == -1 && !math_random_int_below(89))
                state->sound_index = PlayMobySound(0, 0, moby);
            break;
        }
        break;
    case 2:
        if (state->unk_50 == 2) {
            part_l01_spawn_burst(moby);
        } else if (state->unk_50 == 1 && !math_random_int_below(4)) {
            part_spawn_water_splash(moby, 3, 10, 1);
            qcopy(position, moby->position);
            position[2] = level_get_water_height();
            size = math_random_float_range(0.2f, 2.0f);
            color = ((math_random_int_below(6) + 20) << 24) | 0x5060;
            part_spawn_ripple(position, g_water_l01_height, color, size, 10000.0f);
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (state->persistent) {
                if (moby->mission != MISSION_NONE) {
                    if ((persist_id = (u16)moby->uid) & 1) {
                        u8 *counter;
                        u32 value;
persist_high:
                        counter = g_moby_nibble_table + (((short)persist_id >> 1) + (D_001A79F0_gp << 10));
                        value = *counter;
                        if (((value >> 4) & 7) != 7)
                            *counter = value + 16;
                    } else {
                        u8 *counter;
                        u32 value;
persist_low:
                        counter = g_moby_nibble_table + (((short)persist_id >> 1) + (D_001A79F0_gp << 10));
                        value = *counter;
                        if ((value & 7) != 7)
                            *counter = value + 1;
                    }
                }
            } else {
delete_cleanup:
                level_record_moby_collected(moby);
            }
            DeleteMoby(moby);
            return;
        }
        break;
    }
    /* Retail stores the index three times; the slot found by the scan is discarded. */
    if (!snd_is_voice_playing_for_owner(moby, state->sound_index)) {
        state->sound_index = -1;
        for (i = 0; i < 52; i++) {
            state->sound_index = -1;
            entry = VOICE_ROW(i);
            if ((u8 *)entry->voice.moby == moby && entry->voice.state) {
                state->sound_index = i;
                break;
            }
        }
        state->sound_index = -1;
    }
    if (moby->behavior) {
        if (state->persistent) {
            if (moby->mission != MISSION_NONE) {
                if ((u16)moby->uid & 1) {
                    u8 *counter = g_moby_nibble_table + ((moby->uid >> 1) + (D_001A79F0_gp << 10));
                    u32 value = *counter;
                    if (((value >> 4) & 7) != 7)
                        *counter = value + 16;
                } else {
                    u8 *counter = g_moby_nibble_table + ((moby->uid >> 1) + (D_001A79F0_gp << 10));
                    u32 value = *counter;
                    if ((value & 7) != 7)
                        *counter = value + 1;
                }
            }
        } else {
            level_record_moby_collected(moby);
        }
        DeleteMoby(moby);
    }
}
