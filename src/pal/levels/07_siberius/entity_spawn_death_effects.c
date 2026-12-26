#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SiberiusEntitySpawnVars {
    /* 0x00 */ u8 pad_00[0x1C0];
    /* 0x1C0 */ f32 unk_1C0[4];
    /* 0x1D0 */ u8 pad_1D0[0x144];
    /* 0x314 */ s32 owner_314;
    /* 0x318 */ u8 pad_318[0x20];
    /* 0x338 */ s32 owner_338;
} SiberiusEntitySpawnVars;

typedef int Quad128 __attribute__((mode(TI)));
extern void matrix_mul_vec3(Quad128 *, Quad128 *, char *);
typedef int TI128 __attribute__((mode(TI)));
extern void group_destroy_attached_parts(char *, char *);
extern void SetDeathBits_pal(char *, int, int);
extern void matrix_mul_vec3(TI128 *, TI128 *, char *);
extern void FastVecAdd(TI128 *, TI128 *, char *);
extern char *SpawnExplosion_pal(TI128 *, int, int, int, int, int, int, int, float, float, int, int, int,
                          int);
extern int PlayMobySound(int, int, char *);
extern void vec_scale_to_length(TI128 *, TI128 *, float);
extern void part_spawn_masked_debris_pal(char *, int, TI128 *, float, float, float, float, int);

/* Arm the object's mode, then set up its position and hand it to the launcher.
   func_PAL_002B15D8's integer mask is its last parameter, and this compiler sets the
   arguments up in parameter order: the mask's store then comes after the four
   float copies, in the call's delay slot, as the retail has it. */
void entity_spawn_death_effects_pal(Moby *moby)
{
    SiberiusEntitySpawnVars *vars;
    TI128 local_pos[1];
    TI128 push_vel;

    vars = moby->pvars;
    moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
    moby->collision = 0;
    group_destroy_attached_parts(moby, (char *)vars + 0x330);
    SetDeathBits_pal(moby, 0, 3);
    local_pos[0] = 0;
    ((float *)local_pos)[2] = 0.75f;
    matrix_mul_vec3(local_pos, local_pos, moby->rot_rows);
    FastVecAdd(local_pos, local_pos, moby->position);
    SpawnExplosion_pal(local_pos, 0, 25, 20, 20, 20, 45, 1, 0.6f, 20.0f, 1, 0, 0, vars->owner_338);
    PlayMobySound(6, 0, moby);
    vec_scale_to_length(&push_vel, vars->unk_1C0, 0.060000002f);
    part_spawn_masked_debris_pal(moby, 1016, &push_vel, 3.0f, 6.0f, 3.0f, 6.0f, 255);
}


extern void moby_set_state(int, int, int);
extern int math_random_int_range(int, int);
extern void *part_spawn_between_points_depth_push(char *, int, int, char *, int, int, int);
extern void moby_set_state(int, int, int);

/* Arm the object's mode ten and hand it to the shared launcher. */
void entity_launch_member_a_pal(Moby *moby, int from_pos, int to_pos, int owner, int flag)
{
    int life;

    moby_set_state(moby, 10, -1);
    moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
    moby->collision = moby->pclass->collision;
    life = ((s32)(math_random_int_range(0x2D, 0x4B)) * 5 + 2) / 6;
    part_spawn_between_points_depth_push(moby, from_pos, to_pos, moby->rot, life, owner, flag);
}
