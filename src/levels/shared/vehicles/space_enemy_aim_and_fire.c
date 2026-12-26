#include "names.h"
/* func_L05_003D15E8, in a unit of its own (default flags), where its callees are external. The
   sub-object's fields are struct members, so its stores do not order the object table's load
   (retail loads the table pointer before the index). */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SpaceEnemyVars {
    /* 0x00 */ u8 pad_00[0x260];
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ u8 pad_268[0x18];
    /* 0x280 */ f32 unk_280[4];
    /* 0x290 */ u8 pad_290[0x30];
    /* 0x2C0 */ f32 unk_2C0[4];
    /* 0x2D0 */ u8 pad_2D0[0x20];
    /* 0x2F0 */ s32 sound_2F0;
    /* 0x2F4 */ s32 sound_2F4;
} SpaceEnemyVars;

/* The record func_002ED688 hands back for an object (func_L05_0037B948 sets 0x104 and 0x108
   from its tests on the target). */
typedef struct Sub {
    /* 0x000 */ char pad000[0x104];
    /* 0x104 */ int f104;
    /* 0x108 */ int f108;
    /* 0x10C */ int pad10C;
    /* 0x110 */ int mode;
    /* 0x114 */ int pad114[2];
    /* 0x11C */ int targetMode;
    /* 0x120 */ char *target;
} Sub;

/* The table of live objects, 0x100 bytes each. */
extern char *g_feltzin_target_mobys MACRO_ADDR;
/* The sound records, 0x70 bytes each. */
extern char g_sound_state[];

extern void *state_get_stored_pointer_value(char *);
extern Sub *moby_get_motion_data(char *);
extern void moby_init_state_and_position(char *);
extern void vec_clear_128(void *);
extern void level_append_object(char *, void *, int, int);
extern void blast_hook_empty(void);
extern void AttachManipulator(char *, int, void *);
extern void moby_update_movement_state(char *);
extern int moby_process_collision_hit(char *, int, int, int);
extern void moby_check_player_in_view_and_range(char *, int, float);
extern float fast_vec_dist(void *, void *);
extern int math_random_int_below(int);
extern int snd_play_from_class_bank(int, int, char *, int);
extern int follower_get_state(char *);
extern float FastSin(float);
extern float FastCos(float);
extern void moby_spawn_effect_after_guards(char *);
extern int moby_can_take_next_step(char *);
extern int list_count_objects_matching_value(char *, int);
extern void moby_l05_set_state_value(char *, int);
extern void moby_start_movement_state(char *);
extern int fast_dec_word_timer(void *);
extern void space_draw_exhaust_trails(char *);

/* The object's update: on its first frame it sets itself up; afterwards, while its record is
   active, it aims at the object its state names (with a chance of a sound when close), turns
   its two vectors, may take its next step, and keeps its looping sound playing. */
/* Runs the object each frame, aiming at its target, firing and keeping its looping sound alive. */
void space_enemy_aim_and_fire(Moby *obj)
{
    SpaceEnemyVars *state = obj->pvars;
    Sub *sub;
    float tmp[4];
    int one, mode;

    if (!obj->state) {
        obj->update_dist = 0xff;
        if (!state_get_stored_pointer_value(obj))
            return;
        moby_init_state_and_position(obj);
        vec_clear_128(tmp);
        if (state->unk_264)
            level_append_object(obj, blast_hook_empty, 0, 0);
        AttachManipulator(obj, 2, (char *)state + 0x270);
        AttachManipulator(obj, 3, (char *)state + 0x2b0);
        return;
    }
    sub = moby_get_motion_data(obj);
    if (!sub->mode)
        return;
    one = 1;
    moby_update_movement_state(obj);
    moby_process_collision_hit(obj, 0, 0, 0);
    moby_check_player_in_view_and_range(obj, 1, 32.0f);
    mode = sub->mode;
    if (mode == one) {
        if (state->unk_260 != -1) {
            sub->targetMode = mode;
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
            if (sub->f108)
                moby_spawn_effect_after_guards(obj);
        } else {
            state->unk_2C0[3] = state->unk_280[3] = 1.0f;
            if (sub->f108 && sub->f104)
                moby_spawn_effect_after_guards(obj);
        }
        if (moby_can_take_next_step(obj)) {
            if (list_count_objects_matching_value(obj, 5) <= 0)
                moby_l05_set_state_value(obj, 5);
            else
                moby_l05_set_state_value(obj, 1);
            moby_start_movement_state(obj);
        }
        fast_dec_word_timer((char *)state + 0x268);
        space_draw_exhaust_trails(obj);
    }
    {
        char *sound2 = g_sound_state + state->sound_2F0 * 0x70;

        if (*(char **)(sound2 + 0x88) != obj || !*(unsigned char *)(sound2 + 0x74))
            state->sound_2F0 = snd_play_from_class_bank(1, 6, obj, 0x97c);
    }
}
