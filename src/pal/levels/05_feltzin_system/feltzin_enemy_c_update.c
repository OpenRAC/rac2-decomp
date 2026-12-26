#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FeltzinEnemyCVars {
    /* 0x00 */ u8 pad_00[0x180];
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ u8 pad_184[0xDC];
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ s32 unk_268;
} FeltzinEnemyCVars;

typedef unsigned int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vec;
extern void vec_clear_128(char *block);
extern float math_random_float_range(float a, float b);
extern char *moby_get_motion_data(char *object);
extern void *state_get_stored_pointer_value(char *object);
extern void level_append_object(char *object, int a1, int a2, int a3);
extern void anim_start_blended_pal(char *object, int a1, int a2, int a3);
extern void follower_l05_update_pal(char *object);
extern int moby_process_collision_hit(char *object, int a1, int a2, int a3);
extern void moby_check_player_in_view_and_range(char *object, int a1, float a2);
extern int moby_can_take_next_step(char *object);
extern void follower_start_wander_pal(char *object);
extern int fast_dec_word_timer(char *block);
extern int fast_bsphere_check(char *buf, float value);
extern void gfx_add_draw_callback_third(void *fn, char *object);
extern void blast_call_helper_no_args(void);
extern char g_beam_owned_records[];
extern char *g_feltzin_target_mobys __attribute__((sda));
extern void beam_fire_burst_pal(char *object);
typedef struct {
    char pad0[0x104];
    int x104, x108, pad10C, mode, pad114, pad118;
    int has_target;
    char *target;
} Target05;
extern void tail_trail_spawn_burst_pal(char *object);
extern void feltzin_enemy_init_position_fast_pal(char *obj);

/* Per-frame update. On the first frame it initializes the object and, if state+0x264 is set, clears
   the owners of the 128 interpolation records; afterwards it points the record at moby state+0x260
   and runs func_PAL_L05_00421BC0 unless func_00283DB8 returns -1 for the object's position. */
void feltzin_enemy_c_update_pal(Moby *object)
{
    FeltzinEnemyCVars *state = object->pvars;
    Target05 *motion;
    Vec buf;

    if (object->state == 0) {
        object->update_dist = 0xFF;
        if (state_get_stored_pointer_value(object) == 0)
            return;
        feltzin_enemy_init_position_fast_pal(object);
        anim_start_blended_pal(object, 1, 0, 0);
        vec_clear_128((char *)&buf);
        object->anim_speed = math_random_float_range(0.9f, 1.1f);
        if (state->unk_264 != 0) {
            char *base;
            int *rec_owner;
            int i;

            level_append_object(object, 0, 0, 0);
            base = g_beam_owned_records;
            rec_owner = (int *)(base + 0x27F0);
            i = 0x7F;
            do {
                *rec_owner = 0;
                rec_owner -= 0x14;
                i--;
            } while (i >= 0);
        }
        return;
    }
    motion = (Target05 *)moby_get_motion_data(object);
    if (motion->mode == 0)
        return;
    {
        int one = 1;

        follower_l05_update_pal(object);
        moby_process_collision_hit(object, 0, 0, 0);
        moby_check_player_in_view_and_range(object, one, 64.0f);
        if (motion->mode == one) {
            if (state->unk_260 != -1) {
                motion->has_target = 1;
                motion->target = g_feltzin_target_mobys + state->unk_260 * 256;
            }
            if (motion->x108 != 0 && motion->x104 != 0)
                beam_fire_burst_pal(object);
            if (moby_can_take_next_step(object) != 0)
                follower_start_wander_pal(object);
            fast_dec_word_timer(&state->unk_268);
            qcopy(&buf, object->position);
            buf.f[3] = object->bsphere[3] * 0.00097656f;
            if (fast_bsphere_check((char *)&buf, 100.0f) != -1)
                tail_trail_spawn_burst_pal(object);
        }
    }
    gfx_add_draw_callback_third(blast_call_helper_no_args, object);
}
