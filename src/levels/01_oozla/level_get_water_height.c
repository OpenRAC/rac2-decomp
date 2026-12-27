#include "common.h"
#include "enums/text_id.h"
#include "structs/path.h"
#include "structs/collision.h"
#include "structs/camera.h"
#include "units.h"
#include "enums/level.h"
#include "pvars/oozla_path_flying.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/oozla_swamp_beast.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "structs/moby_blocks.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"
#include "enums/skill_point.h"


extern float g_moby_probe_length __attribute__((sda));

extern float g_water_height_l01 __attribute__((sda));

/* Returns the height of the water surface in this level. */
float level_get_water_height(void) {
    return g_water_height_l01;
}

extern Moby *g_moby_pool_start_l01 __attribute__((sda));

extern CollisionHit g_collision_hit_l01;

extern u8 *g_moby_group_lists_l01[];


/* Moves the object by its speed for one frame and pushes it back along the surface if it hits something. */
void moby_move_with_collision(Moby *object) {
    char buf[16];

    vec_scale_to_length(buf, object->rot_rows[2], g_moby_probe_length);
    FastVecAdd(buf, buf, object->position);
    if (coll_test_point(buf, 0, object, g_moby_probe_length) != 0) {
        FastVecSub(buf, g_collision_hit_l01.pushed.i, buf);
        FastVecAdd(object->position, object->position, buf);
    }
}

/* Wakes up every swamp beast in the same group as this object, so they all notice the player. */
void swamp_beast_alert_group(Moby *object) {
    Moby *moby_base;
    u8 *entry;
    u8 *group_list;

    if (object->group == 0xFF)
        return;
    group_list = g_moby_group_lists_l01[object->group];
    if (group_list == 0)
        return;
    entry = group_list;
    moby_base = g_moby_pool_start_l01;
    for (;;) {
        Moby *other = (char *)&moby_base->bsphere[((*(unsigned short *)entry & 0x7FFF)) * 64];

        if ((signed char)other->state >= 0) {
            if (other->oclass == MOBY_CLASS_MUTANT_SWAMP_BEAST) {
                ((OozlaSwampBeastVars *)other->pvars)->glow_effect = 1;
            }
        }
        if (*(short *)entry < 0)
            break;
        entry += 2;
    }
}

extern LevelPath *g_paths_l01[];
extern float g_flying_target_speed_scale __attribute__((sda));
extern float g_flying_target_damping __attribute__((sda));
extern int g_flying_target_tick_count __attribute__((sda));
extern int g_current_map_index MACRO_ADDR;
extern u8 g_skill_points[] MACRO_ADDR;
extern int g_scene_trigger_flag_l01;
extern void path_sample_position(float,void *,int,void *,void *,int);
extern void part_spawn_explosion_with_sparks(void *,void *,int,float,float);
extern void OozlaSpawnSplashParticles(void *);
extern void part_spawn_scaled_bolts(void *,int,float);
/* Flies a target along its path. When it is shot it falls into the water, makes a splash and disappears. */
void path_flying_target_update(Moby *object)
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
        state->speed = (g_flying_target_speed_scale * PER_SEC(1)) / first;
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
                if (object->next_seq != 0) anim_start_blended(object,0,0,10);
            } else if (object->next_seq != 1) anim_start_blended(object,1,0,10);
        }
        if (!moby_get_hit(object,0x10000,0)) return;
        state->up[0] = g_flying_target_speed_scale * PER_SEC_SQ(30);
        matrix_mul_vec3(state->up,state->up,object->rot_rows);
        count = g_flying_target_tick_count + 1;
        state->up[2] = -PER_SEC(3);
        if ((g_flying_target_tick_count = count) > 3 && (mode = g_current_map_index) == LEVEL_OOZLA && !g_skill_points[SKILL_POINT_PREHISTORIC_RAMPAGE]) {
            g_skill_points[SKILL_POINT_PREHISTORIC_RAMPAGE] = 1;
            snd_play_from_global_bank(1,0,0);
            msg_box_show_short_text_id(TEXT_YOU_GOT_A_SKILL_POINT,-1);
            g_scene_trigger_flag_l01 = mode;
        }
        moby_set_state(object,2,-1);
        break;
    case 2:
        if (moby_enters_state(object)) {
            part_spawn_explosion_with_sparks(object,object->position,-1,0.5f,13.0f);
            PlayMobySound(0,0,object);
        }
        object->anim_speed = 0.5f;
        FastVecAdd(object->position,object->position,state->up);
        state->up[2] -= 0.003f;
        state->up[0] *= 0.98f;
        state->up[1] *= 0.98f;
        object->rot[0] = FastAddRotations(-PI,(object->rot[0]+PI)*0.95f);
        if (math_fabs(coll_probe_ground_height_below(object->position,0,0.5f)-object->position[2]) < 0.5f) {
            state->timer = 30;
            moby_set_state(object,3,-1);
        }
        break;
    case 3:
        if (moby_enters_state(object)) {
            OozlaSpawnSplashParticles(object);
            PlayMobySound(1,0,object);
            part_spawn_scaled_bolts(object,1,0.0f);
        }
        object->position[2] += state->up[2];
        if (fast_dec_word_timer(&state->timer)) DeleteMoby(object);
        return;
    default:
        return;
    }
}

extern CameraSystem g_camera_l01;
extern int g_level_frame_count_l01 MACRO_ADDR;
extern int weapon_select_aim_target(void *, int, float, float, int, int);
extern void swamp_beast_release_group_slot(void *);
extern void swamp_beast_spawn_bubbles(void *);
/* Main behaviour for a swimming creature. It checks for the player, steers toward its goal, makes bubbles near the surface and picks its group mates. */
void swamp_beast_update_awareness(Moby *object)
{
    VecQuad saved[2];
    Moby *iterator;
    OozlaSwampBeastVars *common;
    OozlaSwampBeastVars *state = object->pvars;
    TargetInfo *detail;
    Moby *target;
    float angle, distance, best;
    if (object->in_view && fast_vec_dist(object->position,g_camera_l01.pos) < 24.0f) {
        moby_update_ground_check(object);
        object->shadow_range = 22;
    }
    saved[0] = *(VecQuad *)state->aim.position;
    saved[1] = *(VecQuad *)&state->aim.moby;
    if (weapon_select_aim_target(object, state->aim_target, state->range, 0.5f, 0, 0) != 1 && ((int *)saved)[5] == 1) {
        target = ((u8 **)saved)[4];
        if (target && target->state != MOBY_FREE && target->state != MOBY_DELETED && vec_distance_xy(object->position,target->position) < state->attack_distance) {
            *(VecQuad *)state->aim.position = saved[0];
            *(VecQuad *)&state->aim.moby = saved[1];
            target = state->aim.moby;
            if (target == g_hero.moby) {
                qcopy(state->aim.position, g_hero.motion.near_ground_point);
            } else {
                qcopy(state->aim.position, target->position);
                detail = moby_get_target_info(target);
                if (detail) state->aim.position[2] += detail->aim_height;
            }
        }
    }
    common = object->pvars;
    if (moby_apply_damage_to_object(object,&common->reaction.fade.timer,0)) {
        if (common->info.health <= 0.0f) common->reaction.area_path = -1;
        else common->reaction.area_path = common->move.area_path;
        swamp_beast_release_group_slot(object);
        swamp_beast_alert_group(object);
        if (object->behavior < SWAMP_BEAST_IS_ON_LAND) {
            common->reaction.phase = 2;
            if (object->next_seq != 4) anim_start_blended(object,4,0,15);
            common->unk_320 = 0;
            moby_set_state(object,1,1);
        }
    }
    if (object->in_view) {
        Moby *goal = state->aim.moby;
        angle = fast_arc_tan(goal->position[0]-object->position[0],goal->position[1]-object->position[1]);
        state->joint6_turn.goal[2] = fast_subtract_rotations(angle,object->rot[2]);
        joint_turn_update(object,&state->joint6_turn,4,0.03f,0.3f);
        if (object->position[2] <= level_get_water_height()+0.3f && (object->behavior >= SWAMP_BEAST_JUMPS_OUT || math_random_int_below(9) == 0))
            swamp_beast_spawn_bubbles(object);
    }
    if (object->group != 255 && *((int *)state->group_stage) != g_level_frame_count_l01) {
        if (*((int *)state->next_stage) == -1 || *((int *)state->group_stage) < g_level_frame_count_l01-10) {
            *(s32 *)state->next_stage = -1;
            *(s32 *)state->group_leader = -1;
            best = 100000.0f;
            GetFirstMobyInGroup(&iterator,object->group,0,0);
            while (iterator) {
                if (iterator->oclass == object->oclass) {
                    distance = vec_distance_xy(iterator->position,g_hero.motion.pos);
                    if (distance < best && iterator->behavior == 3 && iterator->state < 3) {
                        best = distance;
                        *(s32 *)state->group_leader = *((int *)state->next_stage);
                        *(s32 *)state->next_stage = iterator->uid;
                    }
                }
                GetNextMobyInGroup(&iterator,iterator,0,0);
            }
            *(s32 *)state->group_stage = g_level_frame_count_l01;
        }
    }
}
