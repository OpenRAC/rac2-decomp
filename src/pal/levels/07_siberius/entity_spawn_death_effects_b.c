#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SiberiusEntitySpawnVars {
    /* 0x00 */ u8 pad_00[0x1C0];
    /* 0x1C0 */ f32 unk_1C0[4];
    /* 0x1D0 */ u8 pad_1D0[0x144];
    /* 0x314 */ s32 owner_314;
    /* 0x318 */ u8 pad_318[0x20];
    /* 0x338 */ s32 owner_338;
} SiberiusEntitySpawnVars;

extern void matrix_mul_vec3(VecQuad *, VecQuad *, char *);
extern void SetDeathBits_pal(char *, int, int);
extern void matrix_mul_vec3(VecQuad *, VecQuad *, char *);
extern void FastVecAdd(VecQuad *, VecQuad *, char *);
extern char *SpawnExplosion_pal(VecQuad *, int, int, int, int, int, int, int, float, float, int, int, int,
                          int);
extern int PlayMobySound(int, int, char *);
extern void vec_scale_to_length(VecQuad *, VecQuad *, float);
extern void part_spawn_masked_debris_pal(char *, int, VecQuad *, float, float, float, float, int);

/* func_L07_003EB838 is in L07_003EB838.c. */

/* Blows up the entity when it dies: sets its death bits, spawns an explosion and throws debris pieces. */
void entity_spawn_death_effects_b_pal(Moby *moby)
{
    float position[4] __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    SiberiusEntitySpawnVars *vars = moby->pvars;
    moby->collision = 0;
    moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xefff;
    SetDeathBits_pal(moby, 0, 3);
    *(VecQuad *)position = 0;
    position[2] = 0.75f;
    matrix_mul_vec3((VecQuad *)position, (VecQuad *)position, moby->rot_rows);
    FastVecAdd((VecQuad *)position, (VecQuad *)position, moby->position);
    SpawnExplosion_pal((VecQuad *)position, 0, 25, 20, 20, 20, 45, 1, 0.6f, 20.0f,
                 1, 0, 0, vars->owner_314);
    PlayMobySound(9, 0, moby);
    vec_scale_to_length((VecQuad *)direction, (VecQuad *)vars->unk_1C0, 0.060000002f);
    part_spawn_masked_debris_pal(moby, 0x7f8, (VecQuad *)direction, 3.0f, 6.0f, 3.0f, 6.0f, 0xff);
}


extern void moby_set_state(int, int, int);
extern int math_random_int_range(int, int);
extern void *part_spawn_between_points_depth_push(char *, int, int, char *, int, int, int);
extern void moby_set_state(int, int, int);

/* Arm the object's mode ten and hand it to the shared launcher. */
void entity_launch_member_b_pal(Moby *moby, int from_pos, int to_pos, int owner, int flag)
{
    int life;

    moby_set_state(moby, 8, -1);
    moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
    moby->collision = moby->pclass->collision;
    life = ((s32)(math_random_int_range(0x2D, 0x4B)) * 5 + 2) / 6;
    part_spawn_between_points_depth_push(moby, from_pos, to_pos, moby->rot, life, owner, flag);
}



