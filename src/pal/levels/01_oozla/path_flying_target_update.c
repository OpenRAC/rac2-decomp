#include "common.h"
#include "enums/text_id_pal.h"
#include "structs/path.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"

/* path_flying_target_update_pal, the PAL copy of path_flying_target_update: the same C, where rename anim_start_blended becomes anim_start_blended_pal; rename msg_box_show_short_text_id becomes msg_box_show_short_text_id_pal; rename part_spawn_explosion_with_sparks becomes part_spawn_explosion_with_sparks_pal; rename OozlaSpawnSplashParticles becomes OozlaSpawnSplashParticles_pal; rename part_spawn_scaled_bolts becomes part_spawn_scaled_bolts_pal. */
#include "enums/level.h"
#include "pvars/oozla_path_flying.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/skill_point.h"

extern LevelPath *g_paths_l01[];
extern float g_flying_target_speed_scale __attribute__((sda));
extern float g_flying_target_damping __attribute__((sda));
extern int g_flying_target_tick_count __attribute__((sda));
extern int g_current_map_index MACRO_ADDR;
extern u8 g_skill_points[] MACRO_ADDR;
extern int g_scene_trigger_flag_l01;
extern void path_sample_position(float,void *,int,void *,void *,int);
extern void anim_start_blended_pal(void *,int,int,int);
extern void msg_box_show_short_text_id_pal(int,int);
extern void part_spawn_explosion_with_sparks_pal(void *,void *,int,float,float);
extern void OozlaSpawnSplashParticles_pal(void *);
extern void part_spawn_scaled_bolts_pal(void *,int,float);
/* Flies a target along its path. When it is shot it falls into the water, makes a splash and disappears (PAL version). */
void path_flying_target_update_pal(Moby *object)
{
    OozlaPathFlyingVars *state = object->pvars;
    LevelPath *path = g_paths_l01[state->path];
    float first, last, oldHeight;
    int mode, count;
    switch (object->state) {
    case 0:
        if (state->path == -1) { DeleteMoby(object); return; }
        g_flying_target_tick_count = 0;
        first = fast_vec_dist((unsigned char *)path->points,&path->points[1]);
        last = fast_vec_dist((unsigned char *)path->points,(unsigned char *)((u8 *)path + (path->count) * 16));
        state->speed = (g_flying_target_speed_scale * PAL_SPEED(PER_SEC(1))) / first;
        state->is_loop = math_fabs(first-last) < 0.1f;
        state->path_distance = state->start_amount * path->count;
        object->state = 1;
        object->scale *= g_flying_target_damping;
        object->update_dist = 255;
    case 1:
        oldHeight = object->position[2];
        path_sample_position(state->path_distance,path,state->is_loop,object->position,object->rot,0);
        object->rot[1] *= 0.5f;
        object->position[2] += state->bob;
        state->path_distance += state->speed;
        if (state->path_distance > path->count) state->path_distance -= path->count;
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            if (oldHeight < object->position[2]) {
                if (object->next_seq != 0) anim_start_blended_pal(object,0,0,10);
            } else if (object->next_seq != 1) anim_start_blended_pal(object,1,0,10);
        }
        if (!moby_get_hit(object,0x10000,0)) return;
        state->up[0] = g_flying_target_speed_scale * PAL_SPEED(PER_SEC_SQ(30));
        matrix_mul_vec3(state->up,state->up,object->rot_rows);
        count = g_flying_target_tick_count + 1;
        state->up[2] = -0.060000002f;
        if ((g_flying_target_tick_count = count) > 3 && (mode = g_current_map_index) == LEVEL_OOZLA && !g_skill_points[SKILL_POINT_PREHISTORIC_RAMPAGE]) {
            g_skill_points[SKILL_POINT_PREHISTORIC_RAMPAGE] = 1;
            snd_play_from_global_bank(1,0,0);
            msg_box_show_short_text_id_pal(TEXT_YOU_GOT_A_SKILL_POINT,-1);
            g_scene_trigger_flag_l01 = mode;
        }
        moby_set_state(object,2,-1);
        break;
    case 2:
        if (moby_enters_state(object)) {
            part_spawn_explosion_with_sparks_pal(object,object->position,-1,0.5f,13.0f);
            PlayMobySound(0,0,object);
        }
        object->anim_speed = 0.5f;
        FastVecAdd(object->position,object->position,state->up);
        state->up[2] -= PAL_ACCEL(0.003f);
        state->up[0] *= 0.976f;
        state->up[1] *= 0.976f;
        object->rot[0] = FastAddRotations(-PI,(object->rot[0]+PI)*0.94f);
        if (math_fabs(coll_probe_ground_height_below(object->position,0,0.5f)-object->position[2]) < 0.5f) {
            state->timer = 25;
            moby_set_state(object,3,-1);
        }
        break;
    case 3:
        if (moby_enters_state(object)) {
            OozlaSpawnSplashParticles_pal(object);
            PlayMobySound(1,0,object);
            part_spawn_scaled_bolts_pal(object,1,0.0f);
        }
        object->position[2] += state->up[2];
        if (fast_dec_word_timer(&state->timer)) DeleteMoby(object);
        return;
    default:
        return;
    }
}

