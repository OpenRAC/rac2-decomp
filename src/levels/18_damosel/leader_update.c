#include "common.h"
#include "structs/path.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/voice.h"
#include "structs/hero.h"
#include "game/moby.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/animation.h"
#include "game/math.h"
#include "game/gameplay.h"

extern char *SpawnExplosion(void *, float, int, int, int, int, int, int, int, int, int, int, void *, float);
extern Moby *g_moby_pool_start_l18;
extern void extermibot_destroy_piece_and_parts(u8 *);
extern void extermibot_shrink_piece_and_parts(u8 *, int);
extern void extermibot_advance_piece_to_state(u8 *);
extern void leader_start_moving(u8 *);
extern void leader_steer(u8 *, int, int);
extern int path_step_along_point(u8 *, void *, int, void *, int, float);
extern void part_spawn_masked_debris(u8 *, int, void *, float, float, float, float, int);
extern LevelPath *g_paths_l18[];

typedef struct {
    u8 pad00[0x20];
    float health;
    u8 pad24[10];
    u8 state;
    u8 pad2F[0x21];
    float hit[4];
    u8 pad60[0x10];
    float movement[4];
    float velocity[4];
    int piece_ids[6];
    int paths[2];
    short piece_stages[6];
    short waypoint;
    short stage;
    int escapePath;
    int trigger;
    u8 padC8[0x14];
    int voice;
} LeaderState;

/* Stops the boss's looping sound if the voice slot still belongs to it, then forgets the slot. */
static inline void ReleaseVoice(u8 *moby, LeaderState *vars) {
    int voice_slot = vars->voice;
    if (voice_slot != -1) {
        VoicePoolRow *voice = VOICE_ROW(voice_slot);
        if ((u8 *)voice->voice.moby == moby && voice->voice.state)
            snd_stop_voice(voice_slot);
    }
    vars->voice = -1;
}

/* Updates the leader boss: it takes damage, follows its paths, drops pieces in
   stages, and explodes when its health runs out. */
void leader_update(Moby *moby) {
    LeaderState *vars = moby->pvars;
    float hit_damage;
    float velocity[4];

    if (moby->state >= 2) {
        if (!snd_is_voice_playing_for_owner(moby, vars->voice))
            vars->voice = PlayMobySound(0, 4, moby);
    } else if (snd_is_voice_playing_for_owner(moby, vars->voice)) {
        ReleaseVoice(moby, vars);
    }
    hit_damage = moby_update_aim_target_strength(moby, moby_get_hit(moby, 0x10000, 0));
    if (moby->state >= 2) {
        vars->health -= hit_damage;
        part_spawn_damage_debris(moby, vars->hit, &vars->health);
        if (vars->health <= 0.0f || vars->state == 2) {
            int i;
            SpawnExplosion(moby->position, 1.0f, 1, 0x19, 20, 20, 20, 45, 1, 1, 1, 0, 0, 20.0f);
            for (i = 0; i < 6; i++) {
                if (vars->piece_ids[i] != -1)
                    extermibot_destroy_piece_and_parts(&g_moby_pool_start_l18[vars->piece_ids[i]]);
            }
            if (snd_is_voice_playing_for_owner(moby, vars->voice))
                ReleaseVoice(moby, vars);
            vec_random_direction(velocity, PER_SEC(6), 0.25f);
            FastVecAdd(velocity, velocity, vars->velocity);
            part_spawn_masked_debris(moby, 63, velocity, 3.0f, 6.0f, 3.0f, 6.0f, 255);
            DeleteMoby(moby);
            return;
        }
    }
    switch (moby->state) {
    case 0: {
        int i;
        int all_gone;
        Moby *mobys;
        anim_start_blended(moby, 1, 0, 0);
        moby->anim_speed = 0;
        moby->collision = 0;
        moby->flags = (moby->flags | 0x41) & 0xEFFF;
        moby_set_state(moby, 1, -1);
        vars->state = 1;
        ReleaseVoice(moby, vars);
        mobys = g_moby_pool_start_l18;
        moby->flags |= 0x1000;
        all_gone = 1;
        for (i = 0; i < 6; i++) {
            u8 *piece;
            if (vars->piece_ids[i] == -1)
                continue;
            piece = (unsigned char *)&mobys->bsphere[(vars->piece_ids[i]) * 64];
            if (piece == 0)
                continue;
            if (piece[0x20] == 0xFE)
                continue;
            if (piece[0x20] == 0xFD)
                continue;
            all_gone = 0;
            break;
        }
        if (all_gone) {
            DeleteMoby(moby);
            return;
        }
        break;
    }
    case 1:
        if (vars->trigger != -1 && IsPointInCuboid(g_hero.motion.pos, vars->trigger))
            leader_start_moving(moby);
        break;
    case 2: {
        float anim_frame = moby_get_anim_value(moby);
        if (flag_set_first_pending(moby)) {
            int i;
            moby->command = 0;
            moby->anim_speed = 1.0f;
            for (i = 0; i < 6; i++) {
                if (vars->piece_ids[i] != -1)
                    extermibot_shrink_piece_and_parts(&g_moby_pool_start_l18[vars->piece_ids[i]], (int)moby);
            }
        } else if (moby->command == 0) {
            leader_steer(moby, 1, 1);
            if (anim_frame > 8.0f) {
                int i;
                moby->command = 1;
                for (i = 0; i < 6; i++) {
                    if (vars->piece_ids[i] != -1 && vars->piece_stages[i] == vars->stage) {
                        extermibot_advance_piece_to_state(&g_moby_pool_start_l18[vars->piece_ids[i]]);
                        vars->piece_ids[i] = -1;
                    }
                }
                vars->stage++;
                moby->anim_speed = 0;
            }
        } else if (moby->command == 1) {
            leader_steer(moby, 1, 1);
            if (moby->state_time >= 31) {
                moby->command = 2;
                moby->anim_speed = 1.0f;
            }
        } else if (moby->command == 2) {
            leader_steer(moby, 1, 1);
            if (anim_frame > 59.0f) {
                moby->anim_speed = 0;
                moby_set_state(moby, moby->prev_state, -1);
            }
        }
        break;
    }
    case 3:
        if (flag_set_first_pending(moby)) {
            vars->waypoint = path_measure_moby_against_entry(moby->position, vars->paths[vars->stage], 0.0f);
            break;
        } else {
            int path_id = vars->paths[vars->stage];
            float speed = 5.0f;
            if (vars->waypoint == g_paths_l18[path_id]->count - 1)
                speed = 0.3f;
            if (!path_step_along_point(moby, vars->movement, path_id, &vars->waypoint, 0, speed)) {
                if (vars->stage <= 0 && vars->paths[1] != -1)
                    moby_set_state(moby, 3, -1);
                else
                    moby_set_state(moby, 4, -1);
                moby_set_state(moby, 2, -1);
            }
        }
        leader_steer(moby, 1, 1);
        break;
    case 4:
        if (flag_set_first_pending(moby)) {
            vars->waypoint = path_measure_moby_against_entry(moby->position, vars->escapePath, 0.0f);
            break;
        } else if (!path_step_along_point(moby, vars->movement, vars->escapePath, &vars->waypoint, 0, 2.0f)) {
            if (snd_is_voice_playing_for_owner(moby, vars->voice))
                ReleaseVoice(moby, vars);
            DeleteMoby(moby);
            return;
        }
        leader_steer(moby, 1, 1);
        break;
    }
    if (moby->state_time <= 0xFFFE)
        moby->state_time++;
}
