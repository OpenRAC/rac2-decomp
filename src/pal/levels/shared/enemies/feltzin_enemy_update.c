#include "include_asm.h"


#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FeltzinEnemyUpdateVars {
    /* 0x00 */ u8 pad_00[0x260];
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ s32 timer;
    /* 0x26C */ u8 pad_26C[0x14];
    /* 0x280 */ f32 unk_280[4];
    /* 0x290 */ u8 pad_290[0x30];
    /* 0x2C0 */ f32 unk_2C0[4];
    /* 0x2D0 */ u8 pad_2D0[0x20];
    /* 0x2F0 */ s32 sound_2F0;
    /* 0x2F4 */ s32 sound_2F4;
} FeltzinEnemyUpdateVars;

typedef struct Sub {
      char pad000[0x104];
      int unk_104;
      int unk_108;
      int pad10C;
      int mode;
      int pad114[2];
      int target_mode;
      char *target;
} Sub;
extern char *g_feltzin_target_mobys MACRO_ADDR;
extern char g_sound_state[];
extern void *state_get_stored_pointer_value(char *);
extern Sub *moby_get_motion_data(char *);
extern void moby_init_state_and_position_pal(char *);
extern void vec_clear_128(void *);
extern void level_append_object(char *, void *, int, int);
extern void moby_l00_update_empty_3(void);
extern void AttachManipulator(char *, int, void *);
extern void follower_l05_update_pal(char *);
extern int moby_process_collision_hit(char *, int, int, int);
extern void moby_check_player_in_view_and_range(char *, int, float);
extern float fast_vec_dist(void *, void *);
extern int math_random_int_below(int);
extern int snd_play_from_class_bank(int, int, char *, int);
extern int follower_get_state(char *);
extern float FastSin(float);
extern float FastCos(float);
extern void moby_spawn_effect_after_guards_pal(Moby *);
extern int moby_can_take_next_step(char *);
extern int list_count_objects_matching_value(char *, int);
extern void moby_l05_set_state_value(char *, int);
extern void follower_start_wander_pal(char *);
extern int fast_dec_word_timer(void *);
extern void feltzin_enemy_spawn_exhaust_pal(char *);

/* The object's update: on its first frame it sets itself up; afterwards, while its record is
   active, it aims at the object its state names (with a chance of a sound when close), turns
   its two vectors, may take its next step, and keeps its looping sound playing. */
void feltzin_enemy_update_pal(Moby *obj)
{
    FeltzinEnemyUpdateVars *state = obj->pvars;
    Sub *sub;
    float scratch_vec[4];
    int one, mode;

    if (!obj->state) {
        obj->update_dist = 0xff;
        if (!state_get_stored_pointer_value(obj))
            return;
        moby_init_state_and_position_pal(obj);
        vec_clear_128(scratch_vec);
        if (state->unk_264)
            level_append_object(obj, moby_l00_update_empty_3, 0, 0);
        AttachManipulator(obj, 2, (char *)state + 0x270);
        AttachManipulator(obj, 3, (char *)state + 0x2b0);
        return;
    }
    sub = moby_get_motion_data(obj);
    if (!sub->mode)
        return;
    one = 1;
    follower_l05_update_pal(obj);
    moby_process_collision_hit(obj, 0, 0, 0);
    moby_check_player_in_view_and_range(obj, 1, 32.0f);
    mode = sub->mode;
    if (mode == one) {
        if (state->unk_260 != -1) {
            sub->target_mode = mode;
            sub->target = g_feltzin_target_mobys + (state->unk_260 << 8);
            if (fast_vec_dist(sub->target + 0x10, obj->position) < 10.0f) {
                char *sound1 = g_sound_state + state->sound_2F4 * 0x70;

                if ((*(char **)(sound1 + 0x88) != obj || !*(unsigned char *)(sound1 + 0x74))
                    && !math_random_int_below(750))
                    state->sound_2F4 = snd_play_from_class_bank(14, 0, obj, 0xfbf);
            }
        }
        vec_clear_128(state->unk_280);
        vec_clear_128(state->unk_2C0);
        if (follower_get_state(obj) == 8) {
            state->unk_280[1] = FastSin(0.78539824f);
            state->unk_280[3] = FastCos(0.78539824f);
            state->unk_2C0[1] = FastSin(0.78539824f);
            state->unk_2C0[3] = FastCos(0.78539824f);
            if (sub->unk_108)
                moby_spawn_effect_after_guards_pal(obj);
        } else {
            state->unk_2C0[3] = state->unk_280[3] = 1.0f;
            if (sub->unk_108 && sub->unk_104)
                moby_spawn_effect_after_guards_pal(obj);
        }
        if (moby_can_take_next_step(obj)) {
            if (list_count_objects_matching_value(obj, 5) <= 0)
                moby_l05_set_state_value(obj, 5);
            else
                moby_l05_set_state_value(obj, 1);
            follower_start_wander_pal(obj);
        }
        fast_dec_word_timer(&state->timer);
        feltzin_enemy_spawn_exhaust_pal(obj);
    }
    {
        char *sound2 = g_sound_state + state->sound_2F0 * 0x70;

        if (*(char **)(sound2 + 0x88) != obj || !*(unsigned char *)(sound2 + 0x74))
            state->sound_2F0 = snd_play_from_class_bank(1, 6, obj, 0x97c);
    }
}



extern char *func_379CA0(char *);
extern void func_379FA0(char *, int, int, int, float, float, float, float, int, int, int);
extern int func_332AB8(int);
extern void func_3719A8(int, int, char *, int);

/* Spawns the object's effect after three guards, then runs the timer. */
void moby_spawn_effect_after_guards_pal(Moby *object)
{
    FeltzinEnemyUpdateVars *s1 = object->pvars;
    char *r;

    r = func_379CA0(object);
    if (r == 0)
        return;
    if (*(int *)(r + 0x120) == 0)
        return;
    if (s1->timer != 0)
        return;
    func_379FA0(object, 0x60000090, 1, 0, 0.6f, 2.0f, 1.0f, 1.3f, 0, -1, 0);
    if (func_332AB8(3) == 0)
        func_3719A8(0, 0, object, 0x97C);
    s1->timer = 0x32;
}

