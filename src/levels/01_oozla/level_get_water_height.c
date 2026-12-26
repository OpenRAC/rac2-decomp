#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/oozla_swamp_beast.h"
#include "structs/vector.h"
#include "enums/item_id.h"

/* The private data of the object, as far as this file uses it. */
typedef struct OozlaPathFlyingVars {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60[4];
    /* 0x70 */ s32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ s32 timer;
} OozlaPathFlyingVars;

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
void moby_move_with_collision(char *object) {
    char buf[16];

    vec_scale_to_length(buf, object + 0xE0, g_moby_probe_length);
    FastVecAdd(buf, buf, object + 0x10);
    if (coll_test_point(buf, 0, object, g_moby_probe_length) != 0) {
        FastVecSub(buf, g_collision_hit_offset, buf);
        FastVecAdd(object + 0x10, object + 0x10, buf);
    }
}

/* Wakes up every swamp beast in the same group as this object, so they all notice the player. */
void swamp_beast_alert_group(u8 *object) {
    char *moby_base;
    u8 *entry;
    u8 *group_list;

    if (object[0x21] == 0xFF)
        return;
    group_list = g_group_list_table[object[0x21]];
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
    u8 *path = g_path_l01_table[state->unk_50];
    float first, last, oldHeight;
    int mode, count;
    switch (object->state) {
    case 0:
        if (state->unk_50 == -1) { DeleteMoby(object); return; }
        g_flying_target_tick_count = 0;
        first = fast_vec_dist(path + 0x10,path + 0x20);
        last = fast_vec_dist(path + 0x10,path + *(int *)((u8 *)path + 0)*16);
        state->unk_74 = (g_flying_target_speed_scale * 0.016666668f) / first;
        state->unk_70 = math_fabs(first-last) < 0.1f;
        state->unk_5C = state->unk_58 * *(int *)((u8 *)path + 0);
        object->state = 1;
        object->scale *= g_flying_target_damping;
        object->update_dist = 255;
    case 1:
        oldHeight = object->position[2];
        path_sample_position(state->unk_5C,path,state->unk_70,object->position,object->rot,0);
        object->rot[1] *= 0.5f;
        object->position[2] += state->unk_54;
        state->unk_5C += state->unk_74;
        if (state->unk_5C > *(int *)((u8 *)path + 0)) state->unk_5C -= *(int *)((u8 *)path + 0);
        if (object->anim_flags & 2) {
            if (oldHeight < object->position[2]) {
                if (object->next_seq != 0) anim_start_blended(object,0,0,10);
            } else if (object->next_seq != 1) anim_start_blended(object,1,0,10);
        }
        if (!moby_get_hit(object,0x10000,0)) return;
        state->unk_60[0] = g_flying_target_speed_scale * 0.008333334f;
        matrix_mul_vec3(state->unk_60,state->unk_60,object->rot_rows);
        count = g_flying_target_tick_count + 1;
        state->unk_60[2] = -0.0500000045f;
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
        FastVecAdd(object->position,object->position,state->unk_60);
        state->unk_60[2] -= 0.003f;
        state->unk_60[0] *= 0.98f;
        state->unk_60[1] *= 0.98f;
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
        object->position[2] += state->unk_60[2];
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
    u8 *common;
    OozlaSwampBeastVars *state = object->pvars;
    u8 *target, *detail;
    float angle, distance, best;
    if (object->in_view && fast_vec_dist(object->position,g_camera_l01_position) < 24.0f) {
        moby_update_ground_check(object);
        object->shadow_range = 22;
    }
    saved[0] = *(VecQuad *)state->unk_230;
    saved[1] = *(VecQuad *)&state->target;
    if (weapon_select_aim_target(object,state->unk_398,0,0,state->range,0.5f) != 1 && ((int *)saved)[5] == 1) {
        target = ((u8 **)saved)[4];
        if (target && target[0x20] != 254 && target[0x20] != 253 && vec_distance_xy(object->position,target+0x10) < state->unk_39C) {
            *(VecQuad *)state->unk_230 = saved[0];
            *(VecQuad *)&state->target = saved[1];
            target = state->target;
            if (target == g_hero.moby) {
                qcopy(state->unk_230, g_hero.motion.near_ground_point);
            } else {
                qcopy(state->unk_230, target+0x10);
                detail = (u8 *)moby_get_private_value_0(target);
                if (detail) state->unk_230[2] += *(float *)((u8 *)detail + 0x10);
            }
        }
    }
    common = object->pvars;
    if (moby_apply_damage_to_object(object,common+0x60,0)) {
        if (*(float *)((u8 *)common + 0x20) <= 0.0f) *(int *)((u8 *)common + 0xDC) = -1;
        else *(int *)((u8 *)common + 0xDC) = *(int *)((u8 *)common + 0x14C);
        swamp_beast_release_group_slot(object);
        swamp_beast_alert_group(object);
        if (object->behavior < 3) {
            common[0x7A] = 2;
            if (object->next_seq != 4) anim_start_blended(object,4,0,15);
            *(int *)((u8 *)common + 0x320) = 0;
            moby_set_state(object,1,1);
        }
    }
    if (object->in_view) {
        u8 *goal = state->target;
        angle = fast_arc_tan(*(float *)((u8 *)goal + 0x10)-object->position[0],*(float *)((u8 *)goal + 0x14)-object->position[1]);
        state->unk_2B8 = fast_subtract_rotations(angle,object->rot[2]);
        moby_update_eased_node(object,(u8 *)state+0x250,4,0.03f,0.3f);
        if (object->position[2] <= level_get_water_height()+0.3f && (object->behavior >= 2 || math_random_int_below(9) == 0))
            swamp_beast_spawn_bubbles(object);
    }
    if (object->group != 255 && *((int *)state->unk_368) != g_oozla_intro_stage) {
        if (*((int *)state->unk_36C) == -1 || *((int *)state->unk_368) < g_oozla_intro_stage-10) {
            *state->unk_36C = -1;
            *state->unk_370 = -1;
            best = 100000.0f;
            GetFirstMobyInGroup(&iterator,object->group,0,0);
            while (iterator) {
                if (iterator->oclass == object->oclass) {
                    distance = vec_distance_xy(iterator->position,(&g_hero.motion));
                    if (distance < best && iterator->behavior == 3 && iterator->state < 3) {
                        best = distance;
                        *state->unk_370 = *((int *)state->unk_36C);
                        *state->unk_36C = iterator->uid;
                    }
                }
                GetNextMobyInGroup(&iterator,iterator,0,0);
            }
            *state->unk_368 = g_oozla_intro_stage;
        }
    }
}
