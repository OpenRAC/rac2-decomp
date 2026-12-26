#include "names.h"
/* func_PAL_L01_003A9238, the PAL copy of func_L01_003A5BB8: the same C, where rename func_002A7470 becomes func_PAL_002A7E68; rename func_002B0A18 becomes func_PAL_002B1588; rename func_002AC728 becomes func_PAL_002AD288; rename func_L01_003A6028 becomes func_PAL_L01_003A96A8; rename func_L00_00326110 becomes func_PAL_L00_003281C0. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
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

extern void FastVecAdd(char *, char *, char *);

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
extern void anim_start_blended_pal(void *,int,int,int);
extern void *moby_get_hit(void *,int,int);
extern void matrix_mul_vec3(void *,void *,void *);
extern int snd_play_from_global_bank(int,int,int);
extern void value_set_entry_by_index_pal(int,int);
extern int flag_set_first_pending(void *);
extern void part_spawn_explosion_with_sparks_pal(void *,void *,int,float,float);
extern int PlayMobySound(int,int,void *);
extern float FastAddRotations(float,float);
extern float coll_probe_ground_height_below(void *,int,float);
extern void moby_set_state(void *,int,int);
extern void OozlaSpawnSplashParticles_pal(void *);
extern void part_spawn_scaled_bolts_pal(void *,int,float);
extern int fast_dec_word_timer(void *);
/* Flies a target along its path. When it is shot it falls into the water, makes a splash and disappears (PAL version). */
void path_flying_target_update_pal(Moby *moby)
{
    OozlaPathFlyingVars *state = moby->pvars;
    u8 *path = g_path_l01_table[state->unk_50];
    float first, last, old_height;
    int mode, count;
    switch (moby->state) {
    case 0:
        if (state->unk_50 == -1) { DeleteMoby(moby); return; }
        g_flying_target_tick_count = 0;
        first = fast_vec_dist(path + 0x10,path + 0x20);
        last = fast_vec_dist(path + 0x10,path + *(int *)((u8 *)path + 0)*16);
        state->unk_74 = (g_flying_target_speed_scale * 0.020000001f) / first;
        state->unk_70 = math_fabs(first-last) < 0.1f;
        state->unk_5C = state->unk_58 * *(int *)((u8 *)path + 0);
        moby->state = 1;
        moby->scale *= g_flying_target_damping;
        moby->update_dist = 255;
    case 1:
        old_height = moby->position[2];
        path_sample_position(state->unk_5C,path,state->unk_70,moby->position,moby->rot,0);
        moby->rot[1] *= 0.5f;
        moby->position[2] += state->unk_54;
        state->unk_5C += state->unk_74;
        if (state->unk_5C > *(int *)((u8 *)path + 0)) state->unk_5C -= *(int *)((u8 *)path + 0);
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (old_height < moby->position[2]) {
                if (moby->next_seq != 0) anim_start_blended_pal(moby,0,0,10);
            } else if (moby->next_seq != 1) anim_start_blended_pal(moby,1,0,10);
        }
        if (!moby_get_hit(moby,0x10000,0)) return;
        state->unk_60[0] = g_flying_target_speed_scale * 0.010000001f;
        matrix_mul_vec3(state->unk_60,state->unk_60,moby->rot_rows);
        count = g_flying_target_tick_count + 1;
        state->unk_60[2] = -0.060000002f;
        if ((g_flying_target_tick_count = count) > 3 && (mode = g_current_map_index) == 1 && !g_item_enabled_flags[ITEM_SWINGSHOT]) {
            g_item_enabled_flags[ITEM_SWINGSHOT] = 1;
            snd_play_from_global_bank(1,0,0);
            value_set_entry_by_index_pal(0x1233,-1);
            g_flying_path_mode = mode;
        }
        moby_set_state(moby,2,-1);
        break;
    case 2:
        if (flag_set_first_pending(moby)) {
            part_spawn_explosion_with_sparks_pal(moby,moby->position,-1,0.5f,13.0f);
            PlayMobySound(0,0,moby);
        }
        moby->anim_speed = 0.5f;
        FastVecAdd(moby->position,moby->position,state->unk_60);
        state->unk_60[2] -= 0.0043200003f;
        state->unk_60[0] *= 0.976f;
        state->unk_60[1] *= 0.976f;
        moby->rot[0] = FastAddRotations(-3.1415927f,(moby->rot[0]+3.1415927f)*0.94f);
        if (math_fabs(coll_probe_ground_height_below(moby->position,0,0.5f)-moby->position[2]) < 0.5f) {
            state->timer = 25;
            moby_set_state(moby,3,-1);
        }
        break;
    case 3:
        if (flag_set_first_pending(moby)) {
            OozlaSpawnSplashParticles_pal(moby);
            PlayMobySound(1,0,moby);
            part_spawn_scaled_bolts_pal(moby,1,0.0f);
        }
        moby->position[2] += state->unk_60[2];
        if (fast_dec_word_timer(&state->timer)) DeleteMoby(moby);
        return;
    default:
        return;
    }
}

extern int g_oozla_intro_stage MACRO_ADDR;
