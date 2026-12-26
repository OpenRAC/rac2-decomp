#include "include_asm.h"
#include "common.h"
#include "pvars/oozla_path_flying.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/oozla_swamp_beast.h"
#include "structs/vector.h"
#include "enums/item_id.h"

extern float g_moby_probe_length __attribute__((sda));

extern float g_water_l01_height __attribute__((sda));

/* Returns the height of the water surface in this level. */
float level_get_water_height(void) {
    return g_water_l01_height;
}

extern char *g_moby_l01_table __attribute__((sda));

extern char g_collision_hit_offset[];

extern u8 *g_group_list_table[];

extern void FastVecAdd(char *, char *, char *);

extern void FastVecSub(char *, char *, char *);

extern void vec_scale_to_length(char *, char *, float);

extern int coll_test_point(char *, int, char *, float);

/* Moves the object by its speed for one frame and pushes it back along the surface if it hits something. */
void moby_move_with_collision(Moby *object) {
    char buf[16];

    vec_scale_to_length(buf, object->rot_rows[2], g_moby_probe_length);
    FastVecAdd(buf, buf, object->position);
    if (coll_test_point(buf, 0, object, g_moby_probe_length) != 0) {
        FastVecSub(buf, g_collision_hit_offset, buf);
        FastVecAdd(object->position, object->position, buf);
    }
}

/* Wakes up every swamp beast in the same group as this object, so they all notice the player. */
void swamp_beast_alert_group(Moby *object) {
    char *moby_base;
    u8 *entry;
    u8 *group_list;

    if (object->group == 0xFF)
        return;
    group_list = g_group_list_table[object->group];
    if (group_list == 0)
        return;
    entry = group_list;
    moby_base = g_moby_l01_table;
    for (;;) {
        Moby *other = moby_base + ((*(unsigned short *)entry & 0x7FFF) << 8);

        if ((signed char)other->state >= 0) {
            if (other->oclass == MOBY_CLASS_MUTANT_SWAMP_BEAST) {
                *(int *)(other->pvars + 0x350) = 1;
            }
        }
        if (*(short *)entry < 0)
            break;
        entry += 2;
    }
}

/* func_L01_003B57A8 is defined in L01_003835D8.c. */

extern void *g_path_l01_table[];
extern float g_flying_target_speed_scale __attribute__((sda));
extern float g_flying_target_damping __attribute__((sda));
extern int g_flying_target_tick_count __attribute__((sda));
extern int g_current_map_index MACRO_ADDR;
extern u8 g_item_enabled_flags[] MACRO_ADDR;
extern int g_flying_path_mode;
extern void DeleteMoby(void *);
extern float fast_vec_dist(void *,void *);
extern float math_fabs(float);
extern void path_sample_position(float,void *,int,void *,void *,int);
extern void anim_start_blended(void *,int,int,int);
extern void *moby_get_hit(void *,int,int);
extern void matrix_mul_vec3(void *,void *,void *);
extern int snd_play_from_global_bank(int,int,int);
extern void value_set_entry_by_index(int,int);
extern int flag_set_first_pending(void *);
extern void part_spawn_explosion_with_sparks(void *,void *,int,float,float);
extern int PlayMobySound(int,int,void *);
extern float FastAddRotations(float,float);
extern float coll_probe_ground_height_below(void *,int,float);
extern void moby_set_state(void *,int,int);
extern void OozlaSpawnSplashParticles(void *);
extern void part_spawn_scaled_bolts(void *,int,float);
extern int fast_dec_word_timer(void *);
/* Flies a target along its path. When it is shot it falls into the water, makes a splash and disappears. */
void path_flying_target_update(Moby *object)
{
    OozlaPathFlyingVars *state = object->pvars;
    u8 *path = g_path_l01_table[state->path];
    float first, last, oldHeight;
    int mode, count;
    switch (object->state) {
    case 0:
        if (state->path == -1) { DeleteMoby(object); return; }
        g_flying_target_tick_count = 0;
        first = fast_vec_dist(path + 0x10,path + 0x20);
        last = fast_vec_dist(path + 0x10,path + *(int *)((u8 *)path + 0)*16);
        state->speed = (g_flying_target_speed_scale * 0.016666668f) / first;
        state->is_loop = math_fabs(first-last) < 0.1f;
        state->path_distance = state->start_amount * *(int *)((u8 *)path + 0);
        object->state = 1;
        object->scale *= g_flying_target_damping;
        object->update_dist = 255;
    case 1:
        oldHeight = object->position[2];
        path_sample_position(state->path_distance,path,state->is_loop,object->position,object->rot,0);
        object->rot[1] *= 0.5f;
        object->position[2] += state->bob;
        state->path_distance += state->speed;
        if (state->path_distance > *(int *)((u8 *)path + 0)) state->path_distance -= *(int *)((u8 *)path + 0);
        if (object->anim_flags & 2) {
            if (oldHeight < object->position[2]) {
                if (object->next_seq != 0) anim_start_blended(object,0,0,10);
            } else if (object->next_seq != 1) anim_start_blended(object,1,0,10);
        }
        if (!moby_get_hit(object,0x10000,0)) return;
        state->up[0] = g_flying_target_speed_scale * 0.008333334f;
        matrix_mul_vec3(state->up,state->up,object->rot_rows);
        count = g_flying_target_tick_count + 1;
        state->up[2] = -0.0500000045f;
        if ((g_flying_target_tick_count = count) > 3 && (mode = g_current_map_index) == 1 && !g_item_enabled_flags[ITEM_SWINGSHOT]) {
            g_item_enabled_flags[ITEM_SWINGSHOT] = 1;
            snd_play_from_global_bank(1,0,0);
            value_set_entry_by_index(0x1233,-1);
            g_flying_path_mode = mode;
        }
        moby_set_state(object,2,-1);
        break;
    case 2:
        if (flag_set_first_pending(object)) {
            part_spawn_explosion_with_sparks(object,object->position,-1,0.5f,13.0f);
            PlayMobySound(0,0,object);
        }
        object->anim_speed = 0.5f;
        FastVecAdd(object->position,object->position,state->up);
        state->up[2] -= 0.003f;
        state->up[0] *= 0.98f;
        state->up[1] *= 0.98f;
        object->rot[0] = FastAddRotations(-3.1415927f,(object->rot[0]+3.1415927f)*0.95f);
        if (math_fabs(coll_probe_ground_height_below(object->position,0,0.5f)-object->position[2]) < 0.5f) {
            state->timer = 30;
            moby_set_state(object,3,-1);
        }
        break;
    case 3:
        if (flag_set_first_pending(object)) {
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

extern float g_camera_l01_position[];
extern int g_oozla_intro_stage MACRO_ADDR;
extern void moby_update_ground_check(void *);
extern int weapon_select_aim_target(void *,int,int,int,float,float);
extern float vec_distance_xy(void *,void *);
extern char *moby_get_private_value_0(u8 *);
extern int moby_apply_damage_to_object(void *,void *,int);
extern void swamp_beast_release_group_slot(void *);
extern float fast_arc_tan(float,float);
extern float fast_subtract_rotations(float,float);
extern void moby_update_eased_node(void *,void *,int,float,float);
extern int math_random_int_below(int);
extern void swamp_beast_spawn_bubbles(void *);
extern int GetFirstMobyInGroup(void *,int,int,int);
extern int GetNextMobyInGroup(void *,void *,int,int);
/* Main behaviour for a swimming creature. It checks for the player, steers toward its goal, makes bubbles near the surface and picks its group mates. */
void swamp_beast_update_awareness(Moby *object)
{
    VecQuad saved[2];
    Moby *iterator;
    OozlaSwampBeastVars *common;
    OozlaSwampBeastVars *state = object->pvars;
    u8 *detail;
    Moby *target;
    float angle, distance, best;
    if (object->in_view && fast_vec_dist(object->position,g_camera_l01_position) < 24.0f) {
        moby_update_ground_check(object);
        object->shadow_range = 22;
    }
    saved[0] = *(VecQuad *)state->aim.position;
    saved[1] = *(VecQuad *)&state->aim.moby;
    if (weapon_select_aim_target(object,state->aim_target,0,0,state->range,0.5f) != 1 && ((int *)saved)[5] == 1) {
        target = ((u8 **)saved)[4];
        if (target && (target->state) != 254 && (target->state) != 253 && vec_distance_xy(object->position,target->position) < state->attack_distance) {
            *(VecQuad *)state->aim.position = saved[0];
            *(VecQuad *)&state->aim.moby = saved[1];
            target = (void *)state->aim.moby;
            if (target == g_hero.moby) {
                qcopy(state->aim.position, g_hero.motion.near_ground_point);
            } else {
                qcopy(state->aim.position, target->position);
                detail = (u8 *)moby_get_private_value_0(target);
                if (detail) state->aim.position[2] += *(float *)((u8 *)detail + 0x10);
            }
        }
    }
    common = object->pvars;
    if (moby_apply_damage_to_object(object,&common->reaction.fade.timer,0)) {
        if (common->info.health <= 0.0f) common->reaction.area_path = -1;
        else common->reaction.area_path = common->move.area_path;
        swamp_beast_release_group_slot(object);
        swamp_beast_alert_group(object);
        if (object->behavior < 3) {
            common->reaction.phase = 2;
            if (object->next_seq != 4) anim_start_blended(object,4,0,15);
            common->unk_320 = 0;
            moby_set_state(object,1,1);
        }
    }
    if (object->in_view) {
        Moby *goal = (void *)state->aim.moby;
        angle = fast_arc_tan(goal->position[0]-object->position[0],goal->position[1]-object->position[1]);
        state->joint6_turn.goal[2] = fast_subtract_rotations(angle,object->rot[2]);
        moby_update_eased_node(object,&state->joint6_turn,4,0.03f,0.3f);
        if (object->position[2] <= level_get_water_height()+0.3f && (object->behavior >= 2 || math_random_int_below(9) == 0))
            swamp_beast_spawn_bubbles(object);
    }
    if (object->group != 255 && *((int *)state->group_stage) != g_oozla_intro_stage) {
        if (*((int *)state->next_stage) == -1 || *((int *)state->group_stage) < g_oozla_intro_stage-10) {
            *(s32 *)state->next_stage = -1;
            *(s32 *)state->group_leader = -1;
            best = 100000.0f;
            GetFirstMobyInGroup(&iterator,object->group,0,0);
            while (iterator) {
                if (iterator->oclass == object->oclass) {
                    distance = vec_distance_xy(iterator->position,(&g_hero.motion));
                    if (distance < best && iterator->behavior == 3 && iterator->state < 3) {
                        best = distance;
                        *(s32 *)state->group_leader = *((int *)state->next_stage);
                        *(s32 *)state->next_stage = iterator->uid;
                    }
                }
                GetNextMobyInGroup(&iterator,iterator,0,0);
            }
            *(s32 *)state->group_stage = g_oozla_intro_stage;
        }
    }
}
