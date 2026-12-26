#include "common.h"
#include "pvars/dobbo_path_enemy.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern u16 g_dobbo_timer_value __attribute__((sda));
extern int g_dobbo_path_sound __attribute__((sda));
extern char g_str_dobbo_path_debug[];
extern SoundVoices g_sound_state;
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
extern void dobbo_tick_timers_age(char *);
extern void dobbo_update_height_separation(char *);
extern void part_spawn_bone_sparks(char *);

/* Per-frame update of the Dobbo path enemy (moby class 3415): it waits, follows its path, walks up to the hero, and blows up when hit. */
void dobbo_path_enemy_update(Moby *obj)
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
        if (vars->aim.found == 1 || vars->dobbo_timer) {
            dobbo_alert_path_enemies(obj);
            if ((u8)(s8)obj->next_seq != 2)
                anim_start_blended(obj, 2, 0, 5);
            vars->unk_28C = vars->unk_244;
            vars->length = 0;
            vars->move.flags |= 4;
            moby_set_state(obj, 4, 1);
        }
        break;
    case 2:
        if (vars->aim.found == 1 || vars->dobbo_timer) {
            dobbo_alert_path_enemies(obj);
            vars->dobbo_timer = g_dobbo_timer_value;
            if ((u8)(s8)obj->next_seq != state)
                anim_start_blended(obj, 2, 0, 5);
            moby_set_controller_speed_limits(obj, 0.0066666668f, 0.06666667f, 0.8377582f, 0.8377582f);
            vars->move.area_path = vars->unk_254;
            vars->unk_28C = vars->unk_244;
            moby_set_state(obj, 3, 3);
        }
        break;
    case 3:
        if (!vars->aim.found && !vars->dobbo_timer) {
            moby_set_controller_speed_limits(obj, 0.0066666668f, 0.06666667f, 0.8377582f, 0.8377582f);
            if (obj->next_seq != 0)
                anim_start_blended(obj, 0, 0, 20);
            moby_set_state(obj, 2, 2);
        }
        break;
    }

    switch ((u8)(s8)obj->state) {
    case 2:
        enemy_update_wander_heading(obj, (char *)vars + 0x1F0, &vars->move.radius);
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
            moby_set_controller_speed_limits(obj, 0.0066666668f, 0.06666667f, 0.8377582f, 0.8377582f);
            vars->move.flags &= ~4;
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
        enemy_update_wander_heading(obj, (char *)vars + 0x1F0, &vars->move.radius);
        if (vars->unk_26A) {
            moby_set_controller_speed_limits(obj, 0.0066666668f, 0.06666667f, 0.8377582f, 0.8377582f);
            if ((u8)(s8)obj->next_seq != 2)
                anim_start_blended(obj, 2, 0, 5);
            moby_set_state(obj, 6, -1);
        }
        break;
    case 6:
        if (((s8)obj->anim_flags & MOBY_ANIM_ENDED) && (u8)(s8)obj->seq == 2) {
            if ((u8)(s8)obj->next_seq != 3)
                anim_start_blended(obj, 3, 0, 5);
            moby_set_state(obj, 7, -1);
        }
        break;
    case 7:
        if (flag_set_first_pending(obj)) {
            VoicePoolRow *entry = VOICE_ROW(vars->sound);
            if ((char *)entry->voice.moby != obj || !entry->voice.state)
                vars->sound = PlayMobySound(g_dobbo_path_sound, 4, obj);
        }
        moby_turn_toward_target_and_step(obj, vars->aim.position, 0.0f);
        if (g_hero.damage_source_moby == obj || vec_distance_xy(obj->position, (&g_hero.motion)) < 1.2f) {
            if ((u8)(s8)obj->next_seq != 4)
                anim_start_blended(obj, 4, 0, 5);
            moby_set_state(obj, 8, -1);
        }
        break;
    case 8:
        if (((s8)obj->anim_flags & MOBY_ANIM_ENDED) && (u8)(s8)obj->seq == 4) {
            if (obj->next_seq != 0)
                anim_start_blended(obj, 0, 0, 20);
            moby_set_state(obj, 5, -1);
        }
        break;
    case 9:
        flags = moby_dispatch_action_by_kind(obj, &vars->reaction.fade.timer);
        if (flags & 1) {
            STUB_printf(g_str_dobbo_path_debug, vars->sound, obj->uid);
            index = vars->sound;
            if (index != -1) {
                VoicePoolRow *entry = VOICE_ROW(index);
                if ((char *)entry->voice.moby == obj && entry->voice.state)
                    snd_stop_voice(index);
            }
            vars->sound = -1;
            FastVecSub(away, obj->position, g_hero.motion.pos);
            vec_transform_and_set_height(obj, away, away, 0, 0.0f);
            vec_scale_to_length(away, away, 0.10000001f);
            part_spawn_masked_debris(obj, 0x3F, away, 0xFF, 3.0f, 6.0f, 3.0f, 6.0f);
            PlayMobySound(0, 0, obj);
            SetDeathBits(obj, 0, 3);
            DeleteMoby(obj);
            return;
        } else if (flags & 2) {
            vars->dobbo_timer = g_dobbo_timer_value;
            moby_set_state(obj, 5, 3);
            PlayMobySound(3, 0, obj);
        }
        break;
    }

    if ((u8)(s8)obj->state != 7) {
        index = vars->sound;
        if (index != -1) {
            VoicePoolRow *entry = VOICE_ROW(index);
            if ((char *)entry->voice.moby == obj && entry->voice.state)
                snd_stop_voice(index);
        }
        vars->sound = -1;
    }
    dobbo_tick_timers_age(obj);
    dobbo_update_height_separation(obj);
    part_spawn_bone_sparks(obj);
}
