#include "names.h"
/* func_PAL_L09_00408690, the PAL copy of func_L09_00403798: the same C, where D_L09_001B13C0 is read as
   a word and scaled to 50 Hz, the func_002A7470 blend times 5 and (in state 8 only) 20 scale, and the
   floats passed to func_002B60B0 and func_00282F20 change. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DobboPathEnemyVars {
    /* 0x00 */ u8 pad_00[0x138];
    /* 0x138 */ s32 unk_138;
    /* 0x13C */ s32 unk_13C;
    /* 0x140 */ u8 pad_140[0xF4];
    /* 0x234 */ s32 unk_234;
    /* 0x238 */ u8 pad_238[0xC];
    /* 0x244 */ s32 unk_244;
    /* 0x248 */ u8 pad_248[0x8];
    /* 0x250 */ s32 unk_250;
    /* 0x254 */ s32 unk_254;
    /* 0x258 */ u8 pad_258[0x4];
    /* 0x25C */ f32 unk_25C;
    /* 0x260 */ u8 pad_260[0xA];
    /* 0x26A */ s16 unk_26A;
    /* 0x26C */ s16 dobbo_timer;
    /* 0x26E */ u8 pad_26E[0x6];
    /* 0x274 */ s16 sound;
    /* 0x276 */ u8 pad_276[0x16];
    /* 0x28C */ s32 unk_28C;
    /* 0x290 */ f32 length;
} DobboPathEnemyVars;

/* Offsets from the sound-table anchor; the index stride is 0x70. */
typedef struct {
    u8 pad[0x74];
    u8 active;
    u8 pad2[0x13];
    char *owner;
} DobboSoundAnchor;

extern s32 g_dobbo_timer_value __attribute__((sda));
extern int g_dobbo_path_sound __attribute__((sda));
extern char g_str_dobbo_path_debug[], g_hero_position[], g_sound_state[];
extern struct {
    char pad[0x80];
    char position[0x10];
    char pad2[0x240C];
    char *target;
} g_hero;
extern int *g_path_l09_table[];

extern void dobbo_update_large_release_record(char *);
extern void dobbo_restore_saved_height(char *);
extern void dobbo_alert_path_enemies(char *);
extern void anim_start_blended(char *, int, int, int);
extern void moby_set_state(char *, int, int);
extern void moby_set_controller_speed_limits(char *, float, float, float, float);
extern void enemy_update_wander_heading(char *, char *, char *);
extern float IntToFloat(int);
/* The wrapper replaces the path index with its pointer and forwards the other
   arguments to func_002C9828, then returns a status. */
extern int table_run_entry_by_index(int, int, char *, char *, int, float);
extern int flag_set_first_pending(char *);
extern int PlayMobySound(int, int, char *);
extern int moby_turn_toward_target_and_step(char *, char *, float);
extern float vec_distance_xy(char *, char *);
extern int moby_dispatch_action_by_kind(char *, char *);
extern void STUB_printf(char *, ...);
extern void snd_stop_voice(int);
extern void FastVecSub(void *, void *, void *);
extern void vec_transform_and_set_height(char *, void *, void *, void *, float);
extern void vec_scale_to_length(void *, void *, float);
extern void part_spawn_masked_debris(char *, int, void *, u8, float, float, float, float);
extern void SetDeathBits(char *, int, int);
extern void DeleteMoby(char *);
extern void dobbo_tick_timers_age_pal(char *);
extern void dobbo_update_height_separation_pal(char *);
extern void part_spawn_bone_sparks(char *);

/* Per-frame update of the Dobbo path enemy (moby class 3415): it waits, follows its path, walks up to the hero, and blows up when hit (PAL: 50 Hz timings). */
void dobbo_path_enemy_update_pal(Moby *obj)
{
    DobboPathEnemyVars *vars = obj->pvars;
    int state, flags, index;
    int *path;
    float length;
    float away[4];

    dobbo_update_large_release_record(obj);
    dobbo_restore_saved_height(obj);
    state = (u8)(s8)obj->behavior;
    switch (state) {
    case 0:
        if (vars->unk_234 == 1 || vars->dobbo_timer) {
            dobbo_alert_path_enemies(obj);
            if ((u8)(s8)obj->next_seq != 2)
                anim_start_blended(obj, 2, 0, 4);
            vars->unk_28C = vars->unk_244;
            vars->length = 0;
            vars->unk_138 |= 4;
            moby_set_state(obj, 4, 1);
        }
        break;
    case 2:
        if (vars->unk_234 == 1 || vars->dobbo_timer) {
            dobbo_alert_path_enemies(obj);
            vars->dobbo_timer = ((s32)(g_dobbo_timer_value) * 5 + 2) / 6;
            if ((u8)(s8)obj->next_seq != state)
                anim_start_blended(obj, 2, 0, 4);
            moby_set_controller_speed_limits(obj, 0.0096f, 0.080000006f, 1.0053098f, 1.0053098f);
            vars->unk_13C = vars->unk_254;
            vars->unk_28C = vars->unk_244;
            moby_set_state(obj, 3, 3);
        }
        break;
    case 3:
        if (!vars->unk_234 && !vars->dobbo_timer) {
            moby_set_controller_speed_limits(obj, 0.0096f, 0.080000006f, 1.0053098f, 1.0053098f);
            if (obj->next_seq != 0)
                anim_start_blended(obj, 0, 0, 20);
            moby_set_state(obj, 2, 2);
        }
        break;
    }

    switch ((u8)(s8)obj->state) {
    case 2:
        enemy_update_wander_heading(obj, (char *)vars + 0x1F0, (char *)vars + 0x100);
        break;
    case 3:
        if ((s8)obj->anim_flags & MOBY_ANIM_ENDED)
            moby_set_state(obj, 5, -1);
        break;
    case 4:
        if ((s8)obj->anim_flags & MOBY_ANIM_ENDED) {
            if (obj->next_seq != 0)
                anim_start_blended(obj, 0, 0, 20);
        }
        path = g_path_l09_table[vars->unk_250];
        length = IntToFloat(*path);
        vars->length += length / (vars->unk_25C * 60.0f);
        if (length <= vars->length) {
            vars->length = length;
            moby_set_controller_speed_limits(obj, 0.0096f, 0.080000006f, 1.0053098f, 1.0053098f);
            vars->unk_138 &= ~4;
            moby_set_state(obj, 5, 3);
        }
        table_run_entry_by_index(vars->unk_250, 0, obj->position, obj->rot, 0,
                         vars->length);
        break;
    case 5:
        if ((s8)obj->anim_flags & MOBY_ANIM_ENDED) {
            if (obj->next_seq != 0)
                anim_start_blended(obj, 0, 0, 20);
        }
        enemy_update_wander_heading(obj, (char *)vars + 0x1F0, (char *)vars + 0x100);
        if (vars->unk_26A) {
            moby_set_controller_speed_limits(obj, 0.0096f, 0.080000006f, 1.0053098f, 1.0053098f);
            if ((u8)(s8)obj->next_seq != 2)
                anim_start_blended(obj, 2, 0, 4);
            moby_set_state(obj, 6, -1);
        }
        break;
    case 6:
        if (((s8)obj->anim_flags & MOBY_ANIM_ENDED) && (u8)(s8)obj->seq == 2) {
            if ((u8)(s8)obj->next_seq != 3)
                anim_start_blended(obj, 3, 0, 4);
            moby_set_state(obj, 7, -1);
        }
        break;
    case 7:
        if (flag_set_first_pending(obj)) {
            DobboSoundAnchor *entry = (DobboSoundAnchor *)(g_sound_state + vars->sound * 0x70);
            if (entry->owner != obj || !entry->active)
                vars->sound = PlayMobySound(g_dobbo_path_sound, 4, obj);
        }
        moby_turn_toward_target_and_step(obj, (char *)vars + 0x220, 0.0f);
        if (g_hero.target == obj || vec_distance_xy(obj->position, g_hero.position) < 1.2f) {
            if ((u8)(s8)obj->next_seq != 4)
                anim_start_blended(obj, 4, 0, 4);
            moby_set_state(obj, 8, -1);
        }
        break;
    case 8:
        if (((s8)obj->anim_flags & MOBY_ANIM_ENDED) && (u8)(s8)obj->seq == 4) {
            if (obj->next_seq != 0)
                anim_start_blended(obj, 0, 0, 17);
            moby_set_state(obj, 5, -1);
        }
        break;
    case 9:
        flags = moby_dispatch_action_by_kind(obj, (char *)vars + 0x50);
        if (flags & 1) {
            STUB_printf(g_str_dobbo_path_debug, vars->sound, obj->uid);
            index = vars->sound;
            if (index != -1) {
                DobboSoundAnchor *entry = (DobboSoundAnchor *)(g_sound_state + index * 0x70);
                if (entry->owner == obj && entry->active)
                    snd_stop_voice(index);
            }
            vars->sound = -1;
            FastVecSub(away, obj->position, g_hero_position);
            vec_transform_and_set_height(obj, away, away, 0, 0.0f);
            vec_scale_to_length(away, away, 0.120000005f);
            part_spawn_masked_debris(obj, 0x3F, away, 0xFF, 3.0f, 6.0f, 3.0f, 6.0f);
            PlayMobySound(0, 0, obj);
            SetDeathBits(obj, 0, 3);
            DeleteMoby(obj);
            return;
        } else if (flags & 2) {
            vars->dobbo_timer = ((s32)(g_dobbo_timer_value) * 5 + 2) / 6;
            moby_set_state(obj, 5, 3);
            PlayMobySound(3, 0, obj);
        }
        break;
    }

    if ((u8)(s8)obj->state != 7) {
        index = vars->sound;
        if (index != -1) {
            DobboSoundAnchor *entry = (DobboSoundAnchor *)(g_sound_state + index * 0x70);
            if (entry->owner == obj && entry->active)
                snd_stop_voice(index);
        }
        vars->sound = -1;
    }
    dobbo_tick_timers_age_pal(obj);
    dobbo_update_height_separation_pal(obj);
    part_spawn_bone_sparks(obj);
}
