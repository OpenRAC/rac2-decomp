#include "common.h"
#include "structs/voice.h"
#include "structs/path.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/animation.h"
#include "game/math.h"
/* dobbo_path_enemy_update_pal, the PAL copy of dobbo_path_enemy_update: the same C, where g_dobbo_timer_value is read as
   a word and scaled to 50 Hz, the anim_start_blended blend times 5 and (in state 8 only) 20 scale, and the
   floats passed to moby_set_controller_speed_limits and vec_scale_to_length change. */
#include "pvars/dobbo_path_enemy.h"
#include "structs/moby.h"

/* Offsets from the sound-table anchor; the index stride is 0x70. */

extern s32 g_dobbo_timer_value __attribute__((sda));
extern int g_dobbo_path_sound __attribute__((sda));
extern char g_str_dobbo_path_debug[], g_hero_position[];
extern struct {
    char pad[0x80];
    char position[0x10];
    char pad2[0x240C];
    char *target;
} g_hero;
extern LevelPath *g_paths_l09[];

extern void dobbo_update_large_release_record(char *);
extern void dobbo_restore_saved_height(char *);
extern void dobbo_alert_path_enemies(char *);
/* The wrapper replaces the path index with its pointer and forwards the other
   arguments to path_sample_position, then returns a status. */
extern int table_run_entry_by_index(int, int, char *, char *, int, float);
extern void STUB_printf(char *, ...);
extern void part_spawn_masked_debris(char *, int, void *, u8, float, float, float, float);
extern void dobbo_tick_timers_age_pal(char *);
extern void dobbo_update_height_separation_pal(char *);
extern void part_spawn_bone_sparks(char *);

/* Per-frame update of the Dobbo path enemy (moby class 3415): it waits, follows its path, walks up to the hero, and blows up when hit (PAL: 50 Hz timings). */
void dobbo_path_enemy_update_pal(Moby *obj)
{
    DobboPathEnemyVars *vars = obj->pvars;
    int state, flags, index;
    LevelPath *path;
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
                anim_start_blended(obj, 2, 0, 4);
            vars->aim_target = vars->next_path;
            vars->length = 0;
            vars->move.flags |= 4;
            moby_set_state(obj, DOBBO_PATH_ENEMY_NOTICES, 1);
        }
        break;
    case 2:
        if (vars->aim.found == 1 || vars->dobbo_timer) {
            dobbo_alert_path_enemies(obj);
            vars->dobbo_timer = PAL_FRAMES(g_dobbo_timer_value);
            if ((u8)(s8)obj->next_seq != state)
                anim_start_blended(obj, 2, 0, 4);
            moby_set_controller_speed_limits(obj, PAL_ACCEL(0.006666667f), PAL_SPEED(PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(2880))), PAL_SPEED(PER_SEC(DEG(2880))));
            vars->move.area_path = vars->area;
            vars->aim_target = vars->next_path;
            moby_set_state(obj, DOBBO_PATH_ENEMY_STANDS_UP, 3);
        }
        break;
    case 3:
        if (!vars->aim.found && !vars->dobbo_timer) {
            moby_set_controller_speed_limits(obj, PAL_ACCEL(0.006666667f), PAL_SPEED(PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(2880))), PAL_SPEED(PER_SEC(DEG(2880))));
            if (obj->next_seq != 0)
                anim_start_blended(obj, 0, 0, 20);
            moby_set_state(obj, DOBBO_PATH_ENEMY_WANDERS, 2);
        }
        break;
    }

    switch ((u8)(s8)obj->state) {
    case DOBBO_PATH_ENEMY_WANDERS:
        enemy_update_wander_heading(obj, &vars->wander, &vars->move.radius);
        break;
    case DOBBO_PATH_ENEMY_STANDS_UP:
        if ((s8)obj->anim_flags & MOBY_ANIM_ENDED)
            moby_set_state(obj, DOBBO_PATH_ENEMY_WALKS, -1);
        break;
    case DOBBO_PATH_ENEMY_NOTICES:
        if ((s8)obj->anim_flags & MOBY_ANIM_ENDED) {
            if (obj->next_seq != 0)
                anim_start_blended(obj, 0, 0, 20);
        }
        path = g_paths_l09[vars->path];
        length = IntToFloat(path->count);
        vars->length += length / (vars->travel_time * 60.0f);
        if (length <= vars->length) {
            vars->length = length;
            moby_set_controller_speed_limits(obj, PAL_ACCEL(0.006666667f), PAL_SPEED(PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(2880))), PAL_SPEED(PER_SEC(DEG(2880))));
            vars->move.flags &= ~4;
            moby_set_state(obj, DOBBO_PATH_ENEMY_WALKS, 3);
        }
        table_run_entry_by_index(vars->path, 0, obj->position, obj->rot, 0,
                         vars->length);
        break;
    case DOBBO_PATH_ENEMY_WALKS:
        if ((s8)obj->anim_flags & MOBY_ANIM_ENDED) {
            if (obj->next_seq != 0)
                anim_start_blended(obj, 0, 0, 20);
        }
        enemy_update_wander_heading(obj, &vars->wander, &vars->move.radius);
        if (vars->is_flying) {
            moby_set_controller_speed_limits(obj, PAL_ACCEL(0.006666667f), PAL_SPEED(PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(2880))), PAL_SPEED(PER_SEC(DEG(2880))));
            if ((u8)(s8)obj->next_seq != 2)
                anim_start_blended(obj, 2, 0, 4);
            moby_set_state(obj, DOBBO_PATH_ENEMY_STARTS_FLIGHT, -1);
        }
        break;
    case DOBBO_PATH_ENEMY_STARTS_FLIGHT:
        if (((s8)obj->anim_flags & MOBY_ANIM_ENDED) && (u8)(s8)obj->seq == 2) {
            if ((u8)(s8)obj->next_seq != 3)
                anim_start_blended(obj, 3, 0, 4);
            moby_set_state(obj, DOBBO_PATH_ENEMY_FLIES_AT_PLAYER, -1);
        }
        break;
    case DOBBO_PATH_ENEMY_FLIES_AT_PLAYER:
        if (flag_set_first_pending(obj)) {
            VoicePoolRow *entry = VOICE_ROW(vars->sound);
            if (entry->voice.moby != obj || !entry->voice.state)
                vars->sound = PlayMobySound(g_dobbo_path_sound, 4, obj);
        }
        moby_turn_toward_target_and_step(obj, vars->aim.position, 0.0f);
        if (g_hero.target == obj || vec_distance_xy(obj->position, g_hero.position) < 1.2f) {
            if ((u8)(s8)obj->next_seq != 4)
                anim_start_blended(obj, 4, 0, 4);
            moby_set_state(obj, DOBBO_PATH_ENEMY_ENDS_FLIGHT, -1);
        }
        break;
    case DOBBO_PATH_ENEMY_ENDS_FLIGHT:
        if (((s8)obj->anim_flags & MOBY_ANIM_ENDED) && (u8)(s8)obj->seq == 4) {
            if (obj->next_seq != 0)
                anim_start_blended(obj, 0, 0, 17);
            moby_set_state(obj, DOBBO_PATH_ENEMY_WALKS, -1);
        }
        break;
    case DOBBO_PATH_ENEMY_IS_HIT:
        flags = moby_dispatch_action_by_kind(obj, &vars->reaction.fade.timer);
        if (flags & 1) {
            STUB_printf(g_str_dobbo_path_debug, vars->sound, obj->uid);
            index = vars->sound;
            if (index != -1) {
                VoicePoolRow *entry = VOICE_ROW(index);
                if (entry->voice.moby == obj && entry->voice.state)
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
            vars->dobbo_timer = PAL_FRAMES(g_dobbo_timer_value);
            moby_set_state(obj, DOBBO_PATH_ENEMY_WALKS, 3);
            PlayMobySound(3, 0, obj);
        }
        break;
    }

    if ((u8)(s8)obj->state != DOBBO_PATH_ENEMY_FLIES_AT_PLAYER) {
        index = vars->sound;
        if (index != -1) {
            VoicePoolRow *entry = VOICE_ROW(index);
            if (entry->voice.moby == obj && entry->voice.state)
                snd_stop_voice(index);
        }
        vars->sound = -1;
    }
    dobbo_tick_timers_age_pal(obj);
    dobbo_update_height_separation_pal(obj);
    part_spawn_bone_sparks(obj);
}
