#include "common.h"
#include "enums/text_id.h"
#include "enums/progress_flag.h"
#include "structs/camera.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/text.h"
#include "game/moby.h"
#include "game/audio.h"
#include "structs/usage_stat.h"
#include "enums/skill_point.h"

/* track_find_farthest_entry and region_scan_objects of mob_list_update_flags.c, in a unit of their own: retail's
   gcse ran on the unsplit flow graph here (-frac2-gcse-unsplit-edges, config/cflags.txt). With the
   critical edge from the peeled first comparison into the scan loop split, PRE puts the
   next-track-pointer add at the end of both peeled arms and the two successful-search exits no
   longer cross-jump. In region_scan_objects, without the split, PRE puts the moby's state-byte load
   at the end of the 0xD0F test, where the class is still live in $v0, so the byte takes $v1 as in
   retail; the split edge block would take it instead and leave the byte in $v0. */

extern unsigned short *g_moby_group_lists_l09[];
extern Moby *D_L09_001B285C_1[3] __attribute__((sda));
extern int g_track_entry_ids[];
extern CameraSystem g_camera_l09;

extern unsigned char g_game_flag_table[];
extern UsageStat g_progress_statistics[];
extern UsageStat g_subtitle_history[];
extern int g_subtitle_pending_word;
extern unsigned char g_skill_points[] __attribute__((sda)), g_has_sheepinator[] __attribute__((sda));
extern short g_missed_experience[] __attribute__((sda));
extern unsigned int g_frame_counter MACRO_ADDR;
extern int g_release_busy_flag[] __attribute__((sda)), g_scene_trigger_flag_l09[] __attribute__((sda));
typedef struct {
    int region[4];
    int entered;
    int hint14;
    int hint18;
    int hint1c;
    char pad20[0xc];
    int f2c;
    char pad30[0x28];
    int scan;
    int count;
} RegionState;
typedef struct { char pad[0x3d6]; short busy; } ScanVars;
extern Moby *g_moby_pool_start_l09 MACRO_ADDR, *g_moby_pool_end_l09 MACRO_ADDR;

/* Goes through a list of moby indices (the last one has its top bit set) and returns the moby
   farthest from the camera on the ground plane, skipping those whose halfword at +0xB2 is in a
   twenty-entry id table. Returns 0 if there is no list. */
void *track_find_farthest_entry(int index, int *table)
{
    unsigned short *entry = g_moby_group_lists_l09[index];
    Moby *moby;
    Moby *farthest_moby = 0;
    float farthest_distance = 0.0f;
    int excluded;
    int i;

    if (entry == 0)
        return 0;
    do {
        excluded = 0;
        moby = (char *)&D_L09_001B285C_1[0][(entry[0] & 0x7FFF)];
        for (i = 0; i < 20; i++) {
            if (moby->uid == g_track_entry_ids[i]) {
                excluded = 1;
                break;
            }
        }
        if (excluded == 0) {
            float distance = vec_distance_xy((char *)g_camera_l09.pos, moby->position);
            if (farthest_distance < distance) {
                farthest_distance = distance;
                farthest_moby = moby;
            }
        }
    } while ((short)*entry++ >= 0);
    return farthest_moby;
}

/* Scans the nearby objects of this region and reacts to the ones it finds. */
void region_scan_objects(Moby *object)
{
    RegionState *s = object->pvars;
    Moby *m;
    int i;

    if (!object->state) {
        object->state = 1;
        object->update_dist = 255;
        s->entered = 0;
        if (g_game_flag_table[PROGRESS_DOBBO_DEATHS_B] >= 126)
            g_game_flag_table[PROGRESS_DOBBO_DEATHS_B] = 125;
        if (g_game_flag_table[PROGRESS_DOBBO_DEATHS_A] >= 126)
            g_game_flag_table[PROGRESS_DOBBO_DEATHS_A] = 125;
        s->f2c = 0;
    }
    if (object->state != 1)
        return;

    /* Scan 40 mobys a frame, counting those of five classes whose state byte is non-negative
       (a busy 0xD30 or an 0xD0F in state 5 is skipped). A full pass that counts none sets the
       done flag once and makes the two calls. The regions below are point-in-cuboid tests on the
       player's position that play hint lines. */
    if (g_release_busy_flag[0] && !g_skill_points[SKILL_POINT_OLD_SKOOL]) {
        for (i = 0; i < 40; i++) {
            m = &g_moby_pool_start_l09[s->scan];
            if (m->oclass == MOBY_CLASS_MEGACORP_TROOPER_LEGS || m->oclass == MOBY_CLASS_DOBBO_PATH_ENEMY || m->oclass == MOBY_CLASS_MEGACORP_SENTINEL ||
                m->oclass == MOBY_CLASS_MEGACORP_HOVER_TANK || m->oclass == MOBY_CLASS_DOBBO_WANDERING) {
                if (m->oclass == MOBY_CLASS_MEGACORP_SENTINEL && ((ScanVars *)m->pvars)->busy) {
                    s->scan++;
                    continue;
                }
                if (m->oclass == MOBY_CLASS_MEGACORP_TROOPER_LEGS) {
                    int state = m->state;
                    if (state == 5) {
                        s->scan++;
                        continue;
                    }
                }
                {
                    int state = m->state;
                    if ((signed char)state >= 0)
                        s->count++;
                }
            }
            s->scan++;
            if (&g_moby_pool_start_l09[s->scan] >= g_moby_pool_end_l09) {
                if (!s->count && !g_skill_points[SKILL_POINT_OLD_SKOOL]) {
                    g_skill_points[SKILL_POINT_OLD_SKOOL] = 1;
                    snd_play_from_global_bank(1, 0, 0);
                    msg_box_show_short_text_id(TEXT_YOU_GOT_A_SKILL_POINT, -1);
                    g_scene_trigger_flag_l09[0] = 1;
                }
                s->scan = 0;
                s->count = 0;
            }
        }
    }

    if (!g_subtitle_history[89].count && g_subtitle_pending_word < 0 && !g_has_sheepinator[5]) {
        if (IsPointInCuboid(g_hero.motion.pos, s->region[0]))
            subtitle_request_voice_line(0xa02, 0x59);
    }
    if (IsPointInCuboid(g_hero.motion.pos, s->region[1]))
        s->entered = 1;
    if (g_hero.state.current == HERO_STATE_DYING && !g_hero.state_timer && s->entered)
        g_game_flag_table[PROGRESS_DOBBO_DEATHS_B]++;
    if (g_missed_experience[4] <= 0 && IsPointInCuboid(g_hero.motion.pos, s->region[1])) {
        if (g_game_flag_table[PROGRESS_DOBBO_DEATHS_B] % 5 == 4 && !s->hint1c && g_hero.state.current != HERO_STATE_DYING) {
            if ((s32)g_subtitle_history[82].level_mask >= 0)
                subtitle_request_voice_line(0x9fb, 0x52);
            s->hint1c = 1;
            g_game_flag_table[PROGRESS_DOBBO_DEATHS_B]++;
        }
    }
    if (IsPointInCuboid(g_hero.motion.pos, s->region[2])) {
        if (g_hero.state.current == HERO_STATE_DYING && !g_hero.state_timer)
            g_game_flag_table[PROGRESS_DOBBO_DEATHS_A]++;
    }
    if (!g_has_sheepinator[7] && IsPointInCuboid(g_hero.motion.pos, s->region[2])) {
        if (g_game_flag_table[PROGRESS_DOBBO_DEATHS_A] % 5 == 4 && !s->hint18 && g_hero.state.current != HERO_STATE_DYING) {
            if ((s32)g_subtitle_history[85].level_mask >= 0)
                subtitle_request_voice_line(0x9fe, 0x55);
            s->hint18 = 1;
            g_game_flag_table[PROGRESS_DOBBO_DEATHS_A]++;
        }
    }
    if (IsPointInCuboid(g_hero.motion.pos, s->region[3])) {
        if ((!g_progress_statistics[37].count || g_frame_counter - g_progress_statistics[37].last_time > 432000) &&
            g_game_flag_table[PROGRESS_LOCK_ON_HINTS_DOBBO] < 3 && !s->hint14) {
            if ((s32)g_subtitle_history[58].level_mask >= 0)
                subtitle_request_voice_line(0x9e3, 0x3a);
            g_game_flag_table[PROGRESS_LOCK_ON_HINTS_DOBBO]++;
            s->hint14 = 1;
        }
    }
}
