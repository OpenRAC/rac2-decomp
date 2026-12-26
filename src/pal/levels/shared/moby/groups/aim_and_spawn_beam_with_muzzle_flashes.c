#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct AimAndSpawnBeamWithMuzzleFlashesVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 pad_1C[0x10];
    /* 0x2C */ void *unk_2C;
} AimAndSpawnBeamWithMuzzleFlashesVars;

typedef int HeroQ __attribute__((mode(TI)));
typedef int VectorBits __attribute__((mode(TI)));
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct { char prefix[0x50]; float speed; char tail[0x8C]; } WeaponEntry;
extern WeaponEntry g_weapon_l00_table[];
extern unsigned char g_item_slot_to_record[];
extern int g_active_tether_object;
extern char *g_collision_result[];
extern void vec_scale_to_length(void *, void *, float);
extern int gfx_add_point_light(void *, float, float, unsigned int);
extern void math_compute_aim_direction(char *, char *, float, float, float);
extern void vec_compute_object_to_target(char *, char *, char *, float);
extern void FastVecSub(void *, void *, void *);
extern float FastVecDot(void *, void *);
extern void FastVecScale(void *, void *, float);
extern char *vaporizer_bolt_spawn_pal(void *, void *, int, int);
extern void ApplyAreaHitOrEmitParticles_pal(char *, void *);
extern void FastVecAdd(void *, void *, void *);
extern int coll_process_hit(void *, int, void *, void *, float);
extern int moby_is_in_special_class_range(char *);
extern char *part_spawn_ground_effect(void *, int, unsigned int, int, int, float, float, void *, float, int);

/* Aim and spawn a beam, then flash four layers around its muzzle. */
void AimAndSpawnBeamWithMuzzleFlashes_pal(Moby *moby)
{
    Vector origin, velocity, targetPosition, delta, unit;
    AimAndSpawnBeamWithMuzzleFlashesVars *state = moby->pvars;

    char *beam;
    float speed = (g_weapon_l00_table + g_item_slot_to_record[0x17])->speed * 0.020000001f;
    int mode;
    char *model;
    char *collision;
    if (g_hero.item_near_wall == 1) {
        moby_transform_joint_to_world(moby, 0, (char *)origin);
        vec_scale_to_length(velocity, moby->rot_rows[1], -speed);
    } else {
        moby_transform_joint_to_world(moby, 0, (char *)origin);
        vec_scale_to_length(velocity, (g_hero.facing), speed);
    }
    state->unk_10 = gfx_add_point_light(origin, 10.0f, 0.0f, 0xFF0000FF);
    state->unk_14 = 25;
    mode = 0;
    if (g_hero.item_mode) {
        mode = 1;
        math_compute_aim_direction((char *)velocity, (char *)origin, speed, 128.0f, 0.34906590f);
    } else if (g_hero.unk_BF8) {
        vec_compute_object_to_target(g_hero.unk_BF8, (char *)origin, (char *)velocity, speed);
    }
    if (g_active_tether_object) {
        char *target = state->unk_2C;
        if ((target && g_hero.item_mode) || (g_hero.unk_BF8 && !g_hero.item_mode)) {
            if (target)
                qcopy(targetPosition, (target + 0x10));
            else
                /* lq ignores the low four address bits: this reads the quadword holding +0xBF8. */
                qcopy(targetPosition, &g_hero.unk_BF8);
            FastVecSub(delta, targetPosition, origin);
            vec_scale_to_length(unit, velocity, 1.0f);
            FastVecScale(velocity, unit, FastVecDot(unit, delta) + 3.0f);
            mode = 2;
        }
    }
    FastVecScale(targetPosition, moby->rot_rows[1], -1.5f);
    FastVecAdd(targetPosition, targetPosition, moby->position);
    FastVecScale(delta, moby->rot_rows, 0.275f);
    FastVecAdd(targetPosition, targetPosition, delta);
    if (coll_process_hit(targetPosition, 1, g_hero.moby, 0, 1.0f) &&
        (((collision = g_collision_result[6]) && (model = *(char **)(collision + 0x24)) && *(short *)(model + 0x46) == 5) ||
         moby_is_in_special_class_range(g_collision_result[6]))) {
        ApplyAreaHitOrEmitParticles_pal(moby, targetPosition);
    } else {
        beam = vaporizer_bolt_spawn_pal(origin, velocity, state->unk_18, mode);
        if (beam)
            *(char **)(beam + 0xB8) = moby;
    }
    *(VectorBits *)unit = 0;
    part_spawn_ground_effect(origin, 8, 0x401050FF, 2, 1, 7.0f, 0.1f, unit, 0.0f, 1);
    part_spawn_ground_effect(origin, 8, 0x401050FF, 2, -1, 5.0f, 0.1f, unit, 0.0f, 1);
    part_spawn_ground_effect(origin, 8, 0xC0FFFFFF, 2, 1, 3.5f, 0.1f, unit, 0.0f, 1);
    part_spawn_ground_effect(origin, 8, 0xB0FFFFFF, 2, -1, 2.5f, 0.1f, unit, 0.0f, 1);
}
