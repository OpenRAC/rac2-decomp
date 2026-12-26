#include "include_asm.h"
#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "structs/hit_info.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ProjectileBounceVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk_1C;
} ProjectileBounceVars;

extern void FastVecAdd(void *, void *, void *);
extern void gravity_get_up_direction(char *, char *, int);
extern void FastVecScale(void *, void *, float);
extern void part_spawn_random_bubble(char *);
extern void vec_set_length_xy(void *, void *, float);
extern int CollLine(void *, void *, int, void *, void *);
extern void reflect_vector(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern int fast_dec_word_timer(s32 *);
extern void table_clear_entry_flag(int);
extern void part_spawn_big_explosion(void *, void *, void *);
extern void part_l00_spawn_impact_burst(void *, void *, void *);
extern unsigned char g_bouncing_weapon_index;
extern WeaponRow g_item_l15_slot_table[];
extern CollisionHit g_hit_l15_result;
extern void *g_bounce_model_ptr MACRO_ADDR;



/* Moves a projectile each frame and bounces it off surfaces, counting its hits. */
void projectile_bounce_count_update(Moby *object)
{
    float delta[4] __attribute__((aligned(16)));
    float normal[4] __attribute__((aligned(16)));
    char previous[16] __attribute__((aligned(16)));
    char temporary[16] __attribute__((aligned(16)));
    char collision[48] __attribute__((aligned(16)));
    char *position = object->position;
    ProjectileBounceVars *state;

    *(VecQuad *)delta = 0;
    state = object->pvars;
    *(VecQuad *)normal = 0;
    delta[2] = 0.03333333507180214f;
    normal[2] = 1.0f;
    qcopy(previous, position);
    FastVecAdd(position, position, state);
    gravity_get_up_direction(position, temporary, 0);
    FastVecScale(temporary, temporary, 0.0003055555862374604f);
    part_spawn_random_bubble((char *)object);
    *(void **)(collision + 0x10) = object;
    *(int *)(collision + 0x14) = 0x830000;
    if (state->timer < 0x122)
        *(int *)(collision + 0x14) = 0x830001;
    *(float *)(collision + 0x1c) = (&g_item_l15_slot_table[g_bouncing_weapon_index])->damage;
    *(int *)(collision + 0x20) = 1;
    qcopy(collision, state);
    vec_set_length_xy(collision, collision, 1.0f);
    collision[0x18] = 2;
    *(float *)(collision + 0xc) = HIT_PUSH_MARK;
    *(short *)(collision + 0x1a) = (u16)object->oclass;
    *(float *)(collision + 8) = 1.0f;
    collision[0x19] = 1;
    ++state->unk_14;
    if (CollLine(previous, position, 0x10, object, collision)) {
        if ((char *)g_hit_l15_result.moby) {
            if (((char *)g_hit_l15_result.moby == g_hero.moby || *(short *)((char *)g_hit_l15_result.moby + 0xaa) == MOBY_CLASS_BOMB_GLOVE) &&
                state->timer >= 0x122)
                goto finished;
            if (*(void **)((char *)g_hit_l15_result.moby + 0x64) == g_bounce_model_ptr && *(short *)((char *)g_hit_l15_result.moby + 0xaa) != 0x336 /* moby class 822 */)
                goto finished;
            object->unk_BC = 1;
            qcopy(object->position, &g_hit_l15_result.point.q);
            reflect_vector(delta, state, ((char *)g_hit_l15_result.normal.i));
            vec_scale_to_length(delta, delta, 0.03333333507180214f);
            vec_scale_to_length(normal, ((char *)g_hit_l15_result.normal.i), 1.0f);
        } else if (g_hit_l15_result.surface > 0) {
            object->unk_BC = 1;
            qcopy(position, &g_hit_l15_result.point.q);
            reflect_vector(delta, state, ((char *)g_hit_l15_result.normal.i));
            vec_scale_to_length(delta, delta, 0.03333333507180214f);
            vec_scale_to_length(normal, ((char *)g_hit_l15_result.normal.i), 1.0f);
        }
    } else if (fast_dec_word_timer((s32 *)&state->timer)) {
        object->unk_BC = 1;
        FastVecAdd(delta, delta, state);
    }
finished:
    if ((unsigned char)object->unk_BC) {
        table_clear_entry_flag(state->unk_1C);
        if (state->unk_14 < 20)
            part_spawn_big_explosion(object, delta, normal);
        else
            part_l00_spawn_impact_burst(object, delta, normal);
    }
}
