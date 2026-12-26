#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "pvars/smasher_robot.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaSmasherRobotVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x8];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x21];
    /* 0x50 */ s16 unk_50;
    /* 0x52 */ s16 unk_52;
    /* 0x54 */ u8 unk_54;
    /* 0x55 */ u8 unk_55;
    /* 0x56 */ u8 unk_56;
    /* 0x57 */ u8 pad_57[0x13];
    /* 0x6A */ u8 unk_6A;
    /* 0x6B */ u8 pad_6B[0x1D];
    /* 0x88 */ s16 unk_88;
    /* 0x8A */ u8 pad_8A[0x176];
    /* 0x200 */ s32 unk_200;
    /* 0x204 */ u8 pad_204[0x2C6];
    /* 0x4CA */ s16 unk_4CA;
    /* 0x4CC */ u8 pad_4CC[0x4];
    /* 0x4D0 */ s16 mode;
    /* 0x4D2 */ s16 active;
} JobaSmasherRobotVars;

extern void moby_set_controller_speed_limits(char *, float, float, float, float);
extern void anim_start_blended_pal(char *, int, int, int);
extern void moby_set_state(char *, int, int);
extern void func_PAL_002A0F68(char *);
extern void set_moby_color(char *, int, int, int);
extern int part_spawn_damage_debris_pal(char *, char *, char *);
extern int moby_spawn_linked(char *, int, float, float);
extern u16 *g_group_id_lists[];
extern u8 *g_moby_l11_table __attribute__((sda));

/*W23E*/


/* Resets the smasher robot to a fresh active state: health, speed limits, animation and
   child parts. */
void smasher_robot_init_pal(Moby *object, int mode, int active) {
    JobaSmasherRobotVars *state = object->pvars;
    char **slot;
    char *collision, *health;
    int i;

    state->unk_4CA = 0;
    state->unk_88 = 0;
    state->unk_2E = 1;
    state->unk_20 = state->unk_24;
    state->active = active;
    moby_set_controller_speed_limits(object, 0.0064000003f, 0.16000001f,
                  0.0016755164f, 0.12566373f);
    object->unk_7F = 0;
    object->flags = (object->flags | MOBY_IS_TARGET) & ~(MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM);
    object->collision = object->pclass->collision;
    if (state->active != 0) {
        moby_set_state(object, 4, 2);
        object->flags |= MOBY_OWN_MATRIX;
        anim_start_blended_pal(object, 2, 0, 0);
        func_PAL_002A0F68(object);
        moby_spawn_linked(object, 0, 2.0f, 2.0f);
    } else {
        moby_set_state(object, 3, 0);
        object->in_view = 1;
        object->flags &= ~(MOBY_HIDDEN | MOBY_OWN_MATRIX);
    }
    state->unk_6A = 0;
    collision = (char *)state + 0x1F0;
    health = &state->unk_20;
    for (i = 0; i < 2; i++) {
        slot = (char **)((char *)state + 0x4A0 + i * 4);
        if (*slot != 0) {
            *(u16 *)(*slot + 0x34) &= 0xFFFE;
            *(u8 *)(*slot + 0x31) = 1;
            *(int *)(*slot + 0x98) = *(int *)(*(char **)(*slot + 0x24) + 0x10);
        }
    }
    state->mode = mode;
    state->unk_200 = 0;
    part_spawn_damage_debris_pal(object, collision, health);
    if (state->unk_50 != 0) {
        state->unk_50 = 0;
        set_moby_color(object, state->unk_54, state->unk_55,
                      state->unk_56);
        state->unk_52 = 1;
    }
}


extern void arena_add_waiting_fighter(s32 a0, int a1);
extern s32 func_441868(s32 a0, s32 a1);
extern s32 func_33C800(char *a0, s32 a1, s32 a2, s32 a3, float f12, float f13);
extern s32 g_tribe_group_limit[] __attribute__((sda));
extern f32 vec_distance_xy(u8 *, u8 *);
extern s32 arena_consume_waiting_fighter(u8 *, s32);
extern s32 weapon_select_aim_target(u8 *, s32, f32, f32, s32, s32);
extern void vec_random_direction(void *a0, float f12, float f13);
extern void part_spawn_masked_debris_pal(char *a0, int a1, void *a2, float f12, float f13, float f14,
                        float f15, int a3);
extern void arena_add_waiting_fighter(int, int);
extern char *SpawnExplosion_pal(char *, int, int, int, int, int, int, int,
                         float, float, int, int, int, int);
extern int snd_play_from_class_bank(int, int, char *, int);
extern void vec_random_direction(void *, float, float);
extern void FastVecAdd(void *, void *, void *);
extern void part_spawn_masked_debris_pal(char *, int, void *, float, float, float, float, int);

/* Turns the smasher robot off: drops its children and spawns the explosion and debris. */
void smasher_robot_deactivate_pal(Moby *object) {
    SmasherRobotVars *state = object->pvars;
    float direction[4];
    char **slot;
    int i;

    if (state->alert_kind == 1)
        arena_add_waiting_fighter((int)object->parent, 0xDCF);
    state->alert_kind = 0;
    state->target_moby = 0;
    if (object->in_view != 0) {
        SpawnExplosion_pal(object->position, 0, 0x1E, 5, 5, 5, 0x2D, 1,
                     0.5f, 0.0f, 1, 0, 0, 0);
        snd_play_from_class_bank(0, 0, object, 0xDF7);
        vec_random_direction(direction, 0.040000003f, 0.10000001f);
        FastVecAdd(direction, direction, state->reaction.velocity);
        part_spawn_masked_debris_pal(object, 0x7F0, direction, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
    }
    slot = (char **)(state->child_parts);
    for (i = 1; i >= 0; i--) {
        if (*slot != 0) {
            *(u16 *)(*slot + 0x34) |= 1;
            *(u8 *)(*slot + 0x31) = 0;
            *(int *)(*slot + 0x98) = 0;
        }
        slot++;
    }
    anim_start_blended_pal(object, 0, 0, 3);
    func_PAL_002A0F68(object);
    moby_set_state(object, 1, 0);
    object->in_view = 0;
    object->collision = 0;
    object->flags = (object->flags & ~MOBY_IS_TARGET) | MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM;
}

