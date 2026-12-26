#include "common.h"

/* The fields this update uses in the object's own state and in the block func_002ED688 returns. */
typedef struct {
    char pad000[0x1B0];
    int target;                 /* 0x1B0: index of the object it aims at, or -1 */
    int hasCallback;            /* 0x1B4 */
    char block1B8[4];           /* 0x1B8 */
    int loopSound;              /* 0x1BC */
    int nearSound;              /* 0x1C0 */
} ObjVars;

typedef struct {
    char pad000[0x104];
    int target_in_view_cone;    /* 0x104 */
    int target_visible;         /* 0x108 */
    char pad10C[4];
    int state110;               /* 0x110 */
    char pad114[8];
    int hasTarget;              /* 0x11C */
    char *targetObject;         /* 0x120 */
} ObjCommon;

typedef struct {
    char pad00[0x74];
    unsigned char live;         /* 0x74 */
    char pad75[0x13];
    char *owner;                /* 0x88 */
    char pad8C[0x54];
} SoundSlot;

extern ObjCommon *moby_get_motion_data(char *);
extern void *state_get_stored_pointer_value(void);
extern void moby_init_reach_and_position(char *);
extern void vec_clear_128(void *);
extern void level_append_object(char *, void *, int, int);
extern void moby_activate_link_list(void);
extern void moby_update_movement_state(char *);
extern int moby_process_collision_hit(char *, int, int, int);
extern int snd_play_from_class_bank(int, int, char *, int);
extern void moby_check_player_in_view_and_range(char *, int, float);
extern int g_feltzin_target_mobys __attribute__((sda));
extern float fast_vec_dist(void *, void *);
extern int math_random_int_below(int);
extern void moby_spawn_effect_once(char *);
extern int moby_can_take_next_step(char *);
extern void moby_start_movement_state(char *);
extern int fast_dec_word_timer(void *);
extern int fast_bsphere_check(void *, float);
extern void space_draw_tail_trails(char *);
extern char g_sound_state[];

/* Update of a space enemy. State 0 initializes it; states 1 and 2 move it, handle hits, fire at
   the target and keep its looping sound playing. State 1 also takes its target from the moby
   table and now and then plays a sound when that target is within 10 units. */
void space_enemy_move_and_fire(char *moby)
{
    float scratch[4] __attribute__((aligned(16)));
    float bounds[4] __attribute__((aligned(16)));
    ObjVars *pvars = *(ObjVars **)(moby + 0x68);
    ObjCommon *motion = moby_get_motion_data(moby);
    switch (*(unsigned char *)(moby + 0x20)) {
    case 0:
        *(unsigned char *)(moby + 0x30) = 255;
        if (!state_get_stored_pointer_value()) return;
        moby_init_reach_and_position(moby);
        vec_clear_128(scratch);
        if (pvars->hasCallback) level_append_object(moby, moby_activate_link_list, 0, 0);
        return;
    case 1:
        moby_update_movement_state(moby);
        if (moby_process_collision_hit(moby, 0, 0, 0) == 1) snd_play_from_class_bank(1, 0, moby, 0x957);
        moby_check_player_in_view_and_range(moby, 0, 176.0f);
        if (motion->state110 == 1) {
            if (pvars->target != -1) {
                char *target;
                motion->hasTarget = 1;
                target = (char *)(g_feltzin_target_mobys + (pvars->target << 8));
                motion->targetObject = target;
                if (fast_vec_dist(target + 0x10, moby + 0x10) < 10.0f) {
                    SoundSlot *sound = (SoundSlot *)(g_sound_state + pvars->nearSound * 0x70);
                    if ((sound->owner != moby || sound->live == 0) && math_random_int_below(400) == 0)
                        pvars->nearSound = snd_play_from_class_bank(14, 0, moby, 0xFBF);
                }
            }
            if (motion->target_visible && motion->target_in_view_cone) moby_spawn_effect_once(moby);
            if (moby_can_take_next_step(moby)) moby_start_movement_state(moby);
            fast_dec_word_timer(pvars->block1B8);
            qcopy(bounds, moby + 0x10);
            bounds[3] = *(float *)(moby + 0xC) * 0.0009765599970705807f;
            if (fast_bsphere_check(bounds, 100.0f) != -1) space_draw_tail_trails(moby);
        }
        break;
    case 2:
        moby_update_movement_state(moby);
        if (moby_process_collision_hit(moby, 0, 0, 0) == 1) snd_play_from_class_bank(1, 0, moby, 0x957);
        moby_check_player_in_view_and_range(moby, 0, 176.0f);
        if (motion->state110 == 1) {
            if (motion->target_in_view_cone) moby_spawn_effect_once(moby);
            if (moby_can_take_next_step(moby)) moby_start_movement_state(moby);
            fast_dec_word_timer(pvars->block1B8);
            space_draw_tail_trails(moby);
        }
        break;
    }
    {
        SoundSlot *sound = (SoundSlot *)(g_sound_state + pvars->loopSound * 0x70);
        if (sound->owner != moby || sound->live == 0)
            pvars->loopSound = snd_play_from_class_bank(3, 6, moby, 0x957);
    }
}
