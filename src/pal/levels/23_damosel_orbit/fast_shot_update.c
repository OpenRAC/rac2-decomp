#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FastShotVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0xC];
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 pad_28[0x4];
    /* 0x2C */ s32 counter;
} FastShotVars;

typedef struct Hit {
    u8 pad00[0x18];
    u8 f18;
    u8 f19;
    u16 f1A;
    u8 pad1C[0x14];
} Hit;
extern float g_fast_shot_spin_degrees __attribute__((sda));
extern u8 g_last_ray_hit[];
extern void moby_set_state(u8 *, s32, s32);
extern void FastVecAdd(void *, void *, void *);
extern void make_hit_descriptor(void *, u8 *, s32, void *, float);
extern s32 CollLine(void *, void *, s32, u8 *, s32);
extern s32 coll_test_point(void *, s32, u8 *, float);
extern s32 coll_process_hit(float, void *, s32, u8 *, void *);
extern void FastVecScale(void *, void *, float);
extern void vec_clear_128(void *);
extern s32 snd_start_in_slot(s32, s32, s32);
extern char *SpawnExplosion(void *, s32, s32, s32, s32, s32, s32, s32, float, float, s32, s32, s32, s32);
extern void DeleteMoby(u8 *);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern void gfx_add_draw_callback_third(void *, u8 *);
extern void part_draw_sign_band_sparkles(u8 *);

/* Per-frame handler of a moving object: steps the state-0 object by its velocity, bounces or
   finishes on a hit, and in every other state rotates the two matrices and clamps the counter. */
void fast_shot_update_pal(Moby *moby) {
    FastShotVars *vars = moby->pvars;
    float move[4];
    Hit hit1;
    float shot_vec[4];
    Hit hit2;
    s32 frame_counter;

    if (moby->unk_BC == 0) {
        vars->unk_24 = vars->unk_24 + 1;
        if (vars->unk_24 > 0xF0) {
            if (moby->unk_BC == 0) {
                moby_set_state(moby, 1, -1);
            }
        }
        switch (moby->state) {
        case 0:
            FastVecAdd(move, moby->position, vars);
            make_hit_descriptor(&hit1, moby, 0x80003, vars, vars->unk_14);
            hit1.f1A = (u16)moby->oclass;
            if (CollLine(moby->position, move, 0, moby, 0) != 0 || coll_test_point(moby->position, 0, moby, 0.3f) != 0) {
                u8 *ray_hit = g_last_ray_hit;

                if (*(u8 **)(ray_hit + 0x18) != 0) {
                    s16 hit_class = *(s16 *)(*(u8 **)(ray_hit + 0x18) + 0xAA);

                    if (hit_class != 0x7E5 && hit_class != 0xF7F && hit_class != 0xF7E) {
                        *(VecQuad *)shot_vec = *(VecQuad *)vars;
                        FastVecScale(shot_vec, shot_vec, 1.5f);
                        shot_vec[2] = 1.0f;
                        shot_vec[3] = HIT_PUSH_MARK;
                        make_hit_descriptor(&hit2, moby, 0x90003, shot_vec, vars->unk_14);
                        hit2.f19 = 1;
                        hit2.f1A = (u16)moby->oclass;
                        hit2.f18 = 0;
                        if (*(s32 *)(ray_hit + 0x18) == (s32)g_hero.moby) {
                            snd_start_in_slot(0x20, 0, 0);
                        }
                        coll_process_hit(0.6f, moby->position, 0, moby, &hit2);
                        if (moby->unk_BC == 0) {
                            moby_set_state(moby, 1, -1);
                        }
                        return;
                    }
                } else {
                    *(VecQuad *)shot_vec = *(VecQuad *)vars;
                    FastVecScale(shot_vec, shot_vec, 3.0f);
                    shot_vec[2] = 1.0f;
                    shot_vec[3] = HIT_PUSH_MARK;
                    make_hit_descriptor(&hit2, moby, 0x90003, shot_vec, vars->unk_14);
                    hit2.f19 = 1;
                    hit2.f1A = (u16)moby->oclass;
                    hit2.f18 = 0;
                    if (moby->unk_BC == 0) {
                        moby_set_state(moby, 1, -1);
                    }
                    return;
                }
            }
            if (moby->unk_BC == 0) {
                *(VecQuad *)moby->position = *(VecQuad *)move;
            }
            FastVecScale(shot_vec, vars, -0.5f);
            vec_clear_128(&hit2);
            break;
        case 1:
            SpawnExplosion(moby->position, 0, 25, 25, 25, 25, 0, 0, 1.0f, 20.0f, 1, 0, 0, 0);
            DeleteMoby(moby);
            return;
        }
    }
    math_apply_axis_rotation_to_quat(moby->rot_rows[2], moby->rot_rows[2], moby->rot_rows[1], g_fast_shot_spin_degrees * 0.017453294f);
    math_apply_axis_rotation_to_quat(moby->rot_rows, moby->rot_rows, moby->rot_rows[1], g_fast_shot_spin_degrees * 0.017453294f);
    gfx_add_draw_callback_third((void *)part_draw_sign_band_sparkles, moby);
    frame_counter = vars->counter + 2;
    vars->counter = frame_counter;
    if (frame_counter > 0x40) {
        vars->counter = 0x40;
    } else if (frame_counter < 0) {
        vars->counter = 0;
    }
}
