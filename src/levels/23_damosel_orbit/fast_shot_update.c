#include "common.h"
#include "pvars/fast_shot.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/audio.h"
#include "game/render.h"

/* fast_shot_update is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give retail's grouped `lq`/`sq`
   with register addresses and keep the instructions around the copy on their own side of it;
   -frac2-no-annulled-wide-stores keeps its 16-byte clear out of a branch-likely's annulled slot. */


extern float g_fast_shot_spin_degrees __attribute__((sda));

extern u8 g_last_ray_hit[];


extern s32 coll_process_hit(void *, float, s32, u8 *, void *);


extern char *SpawnExplosion(void *, float, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, float);


extern void part_draw_sign_band_sparkles(u8 *);

/* Per-frame handler of a moving object: steps the state-0 object by its velocity, bounces or
   finishes on a hit, and in every other state rotates the two matrices and clamps the counter. */
/* Per-frame update of a fast flying shot. It moves, hits things, plays hit effects and
   removes itself after a short time. */
void fast_shot_update(Moby *moby) {
    FastShotVars *vars = moby->pvars;
    float move[4];
    HitInfo hit1;
    float vec[4];
    HitInfo hit2;
    s32 counter;

    if (moby->command == 0) {
        vars->frames = vars->frames + 1;
        if (vars->frames > 0xF0) {
            if (moby->command == 0) {
                moby_set_state(moby, 1, -1);
            }
        }
        switch (moby->state) {
        case 0:
            FastVecAdd(move, moby->position, vars);
            make_hit_descriptor(&hit1, moby, 0x80003, vars, vars->radius);
            hit1.source_class = (u16)moby->oclass;
            if (CollLine(moby->position, move, 0, moby, 0) != 0 || coll_test_point(moby->position, 0, moby, 0.3f) != 0) {
                u8 *base = g_last_ray_hit;

                if (*(u8 **)(base + 0x18) != 0) {
                    s16 hitClass = *(s16 *)(*(u8 **)(base + 0x18) + 0xAA);

                    if (hitClass != 0x7E5 /* moby class 2021 */ && hitClass != MOBY_CLASS_MOTHERSHIP_BOSS_PART && hitClass != 0xF7E /* moby class 3966 */) {
                        *(VecQuad *)vec = *(VecQuad *)vars->velocity;
                        FastVecScale(vec, vec, 1.5f);
                        vec[2] = 1.0f;
                        vec[3] = HIT_PUSH_MARK;
                        make_hit_descriptor(&hit2, moby, 0x90003, vec, vars->radius);
                        hit2.strength = 1;
                        hit2.source_class = (u16)moby->oclass;
                        hit2.kind = 0;
                        if (*(s32 *)(base + 0x18) == (s32)g_hero.moby) {
                            snd_start_in_slot(0x20, 0, 0);
                        }
                        coll_process_hit(moby->position, 0.6f, 0, moby, &hit2);
                        if (moby->command == 0) {
                            moby_set_state(moby, 1, -1);
                        }
                        return;
                    }
                } else {
                    *(VecQuad *)vec = *(VecQuad *)vars->velocity;
                    FastVecScale(vec, vec, 3.0f);
                    vec[2] = 1.0f;
                    vec[3] = HIT_PUSH_MARK;
                    make_hit_descriptor(&hit2, moby, 0x90003, vec, vars->radius);
                    hit2.strength = 1;
                    hit2.source_class = (u16)moby->oclass;
                    hit2.kind = 0;
                    if (moby->command == 0) {
                        moby_set_state(moby, 1, -1);
                    }
                    return;
                }
            }
            if (moby->command == 0) {
                *(VecQuad *)moby->position = *(VecQuad *)move;
            }
            FastVecScale(vec, vars, -0.5f);
            vec_clear_128(&hit2);
            break;
        case 1:
            SpawnExplosion(moby->position, 1.0f, 0, 25, 25, 25, 25, 0, 0, 1, 0, 0, 0, 20.0f);
            DeleteMoby(moby);
            return;
        }
    }
    math_apply_axis_rotation_to_quat(moby->rot_rows[2], moby->rot_rows[2], moby->rot_rows[1], g_fast_shot_spin_degrees * 0.017453294f);
    math_apply_axis_rotation_to_quat(moby->rot_rows, moby->rot_rows, moby->rot_rows[1], g_fast_shot_spin_degrees * 0.017453294f);
    gfx_add_draw_callback_third((void *)part_draw_sign_band_sparkles, moby);
    counter = vars->counter + 2;
    vars->counter = counter;
    if (counter > 0x40) {
        vars->counter = 0x40;
    } else if (counter < 0) {
        vars->counter = 0;
    }
}
