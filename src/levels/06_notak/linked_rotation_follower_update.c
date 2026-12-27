#include "common.h"
#include "structs/path.h"
#include "units.h"
#include "pvars/moby4070.h"
#include "pvars/notak_linked_rotation.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/math.h"

extern void part_spawn_spinning_effect_record(void *, void *, int, float, float);
extern float g_facing_speed_a_min __attribute__((sda));
extern float g_facing_speed_a_max __attribute__((sda));
extern float g_facing_lift_a_min __attribute__((sda));
extern float g_facing_lift_a_max __attribute__((sda));
extern float g_facing_speed_b_min __attribute__((sda));
extern float g_facing_speed_b_max __attribute__((sda));
extern float g_facing_lift_b_min __attribute__((sda));
extern float g_facing_lift_b_max __attribute__((sda));
extern int g_facing_effect_kind_a __attribute__((sda));
extern int g_facing_effect_kind_b __attribute__((sda));
extern int g_facing_effect_odds __attribute__((sda));

extern Moby *g_moby_pool_start_l06 MACRO_ADDR;
extern char *chained_segment_spawn(char *);

extern u8 *g_cuboids_l06 MACRO_ADDR;
extern char g_str_spawn_link_debug_a[];
extern char g_str_spawn_link_debug_b[];
extern char g_str_spawn_link_debug_c[];
extern char g_str_spawn_link_debug_d[];
extern LevelPath *g_paths_l06[];

extern void STUB_printf(char *, ...);
extern void path_l06_compute_segment_lengths(char *a0);
extern int actor_classify_headroom(char *a0, char *a1);
extern void actor_start_size_anim(unsigned char *a0, u8 *a1);

/* Turns this part to follow the progress value of the object it is linked to, and plays a sound while it moves. */
void linked_rotation_follower_update(Moby *moby) {
    NotakLinkedRotationVars *vars = moby->pvars;
    Moby *other;
    float tmp[4];
    switch (moby->state) {
    case 0:
        vars->angle = moby->rot[2];
        vars->start_pitch = moby->rot[1];
        vars->sound = 0;
        moby_transform_joint_to_world(moby, 0, tmp);
        FastVecSub(tmp, tmp, moby->position);
        {
            float length = FastVecLength(tmp);
            vars->segment_length -= length;
            vars->seg_length = length;
        }
        if (vars->dir_tag == 0.0f) vars->dir_tag = 1.0f;
        chained_segment_spawn(moby);
        vars->last_amount = 0;
        moby->state = 1;
        break;
    case 1:
        if (vars->linked_moby != -1) {
            other = &g_moby_pool_start_l06[vars->linked_moby];
            if (other) {
                float *link_vars = other->pvars;
                if (math_fabs(vars->dir_tag) > 0.0f)
                    vars->turn = *link_vars * (vars->dir_tag * PI);
                else vars->turn = 0;
                moby->rot[2] = FastAddRotations(vars->angle, vars->turn);
                if (*link_vars > 0.6f)
                    moby->rot[1] = fast_subtract_rotations(vars->start_pitch, (*link_vars - 0.6f) * DEG_PER_SEC(450));
                if (vars->sound == 0) {
                    if (*link_vars != vars->last_amount && *link_vars != 1.0f && *link_vars != 0.0f) {
                        if (!snd_is_voice_playing_for_owner(moby, vars->voice_index))
                            vars->voice_index = PlayMobySound(0, 4, moby);
                    } else if (snd_is_voice_playing_for_owner(moby, vars->voice_index)) {
                        if (vars->voice_index != -1) {
                        VoicePoolRow *sound = VOICE_ROW(vars->voice_index);
                        if ((char *)sound->voice.moby == moby && sound->voice.state) snd_stop_voice(vars->voice_index);
                        }
                        vars->voice_index = -1;
                    }
                }
                vars->last_amount = *link_vars;
            }
        }
        if (vars->sound) moby_transform_joint_to_world((void *)vars->sound, 0, moby->position);
        break;
    }
}

/* Resolves the table entries a spawn record names; returns 1 after reporting a missing one. */
int spawn_record_resolve_links(Moby *moby, Moby4070Vars *vars)
{
    s32 path_idx_a, path_idx_b, anchor_idx, home_idx;
    LevelPath *path_a;
    LevelPath *path_b;

    path_idx_a = vars->path_idx_a;
    if (path_idx_a == -1) {
        STUB_printf(g_str_spawn_link_debug_a, ((u8 *)moby - (u8 *)g_moby_pool_start_l06) >> 8);
        return 1;
    }
    path_a = g_paths_l06[path_idx_a];
    vars->path = path_a;
    path_l06_compute_segment_lengths(path_a);
    path_idx_b = vars->path_idx_b;
    if (path_idx_b == -1) {
        STUB_printf(g_str_spawn_link_debug_b, ((u8 *)moby - (u8 *)g_moby_pool_start_l06) >> 8);
        return 1;
    }
    path_b = g_paths_l06[path_idx_b];
    vars->path_b = path_b;
    path_l06_compute_segment_lengths(path_b);
    anchor_idx = vars->anchor_idx;
    if (anchor_idx == -1) {
        STUB_printf(g_str_spawn_link_debug_c, ((u8 *)moby - (u8 *)g_moby_pool_start_l06) >> 8);
        return 1;
    }
    vars->ceiling = &g_moby_pool_start_l06[anchor_idx].position[2];
    moby->command = actor_classify_headroom((char *)moby, vars);
    home_idx = vars->cuboid_index;
    if (home_idx == -1) {
        STUB_printf(g_str_spawn_link_debug_d, ((u8 *)moby - (u8 *)g_moby_pool_start_l06) >> 8);
        return 1;
    }
    qcopy(vars->goal, g_cuboids_l06 + 0x30 + (home_idx << 7));
    qcopy(vars->last_position, moby->position);
    actor_start_size_anim(moby, vars);
    vars->timer = rand() % 120;
    if (rand() & 1)
        vars->turn_step = DEG(20);
    else
        vars->turn_step = -DEG(20);
    vars->speed_scale = 0;
    vars->info.unk_09 = 1;
    return 0;
}

/* Spits out a few small particles in front of the object, along the direction it is facing. */
void part_emit_facing(Moby *moby) {
    float velocity[4], pos[4], offset[4];
    qcopy(pos, moby->position);
    pos[2] += 3.3f + math_random_float_range(-0.05f, 0.05f);
    pos[0] += math_random_float_range(-0.1f, 0.1f);
    pos[1] += math_random_float_range(-0.1f, 0.1f);
    offset[0] = FastCos(moby->rot[2]) * 1.5f;
    offset[1] = FastSin(moby->rot[2]) * 1.5f;
    offset[2] = 0;
    FastVecAdd(pos, pos, offset);
    velocity[0] = FastCos(moby->rot[2]) * math_random_float_range(g_facing_speed_a_min * PER_SEC(1), g_facing_speed_a_max * PER_SEC(1));
    velocity[1] = FastSin(moby->rot[2]) * math_random_float_range(g_facing_speed_a_min * PER_SEC(1), g_facing_speed_a_max * PER_SEC(1));
    velocity[2] = 0;
    velocity[2] = math_random_float_range(g_facing_lift_a_min * PER_SEC(1), g_facing_lift_a_max * PER_SEC(1));
    part_spawn_spinning_effect_record(pos, velocity, g_facing_effect_kind_b, 0.5f, 50.4f);
    part_spawn_spinning_effect_record(pos, velocity, g_facing_effect_kind_b, 0.5f, 50.4f);
    if (math_random_int_below(g_facing_effect_odds) != 1) {
    velocity[0] = FastCos(moby->rot[2]) * math_random_float_range(g_facing_speed_a_min * PER_SEC(1), g_facing_speed_a_max * PER_SEC(1));
    velocity[1] = FastSin(moby->rot[2]) * math_random_float_range(g_facing_speed_a_min * PER_SEC(1), g_facing_speed_a_max * PER_SEC(1));
    velocity[2] = 0;
    velocity[2] = math_random_float_range(g_facing_lift_a_min * PER_SEC(1), g_facing_lift_a_max * PER_SEC(1));
        part_spawn_spinning_effect_record(pos, velocity, g_facing_effect_kind_a, 0.5f, 50.4f);
    }
    if (math_random_int_below(g_facing_effect_odds) != 1) {
    velocity[0] = FastCos(moby->rot[2]) * math_random_float_range(g_facing_speed_b_min * PER_SEC(1), g_facing_speed_b_max * PER_SEC(1));
    velocity[1] = FastSin(moby->rot[2]) * math_random_float_range(g_facing_speed_b_min * PER_SEC(1), g_facing_speed_b_max * PER_SEC(1));
    velocity[2] = 0;
    velocity[2] = math_random_float_range(g_facing_lift_b_min * PER_SEC(1), PER_SEC(1.8f));
        part_spawn_spinning_effect_record(pos, velocity, g_facing_effect_kind_a, 0.75f, 50.4f);
    }
    if (math_random_int_below(g_facing_effect_odds) == 1) {
    velocity[0] = FastCos(moby->rot[2]) * math_random_float_range(g_facing_speed_b_min * PER_SEC(1), g_facing_speed_b_max * PER_SEC(1));
    velocity[1] = FastSin(moby->rot[2]) * math_random_float_range(g_facing_speed_b_min * PER_SEC(1), g_facing_speed_b_max * PER_SEC(1));
    velocity[2] = 0;
    velocity[2] = math_random_float_range(g_facing_lift_b_min * PER_SEC(1), g_facing_lift_b_max * PER_SEC(1));
        part_spawn_spinning_effect_record(pos, velocity, g_facing_effect_kind_a, 0.75f, 50.4f);
    }
}
