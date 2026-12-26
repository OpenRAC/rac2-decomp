#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BeamFireVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 handle;
    /* 0x1C */ u8 pad_1C[0x14];
    /* 0x30 */ void *unk_30;
} BeamFireVars;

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
extern char *beam_spawn_moving_pal(void *, void *, int, int);
extern int coll_process_hit(void *, int, void *, void *, float);
extern int moby_is_in_special_class_range(char *);
extern int beam_test_segment_hit_pal(char *, void *);
extern char *part_spawn_ground_effect(void *, int, unsigned int, int, int, float, float, void *, float, int);

/* Aim and spawn a beam, then flash four layers around its muzzle. */
void beam_fire_with_muzzle_flash_pal(Moby *moby)
{
    Vector origin, velocity, target_position, delta, unit;
    BeamFireVars *state = moby->pvars;
    char *beam;
    float speed = (g_weapon_l00_table + g_item_slot_to_record[0x17])->speed * 0.020000001f;
    int mode;
    if (g_hero.item_near_wall == 1) {
        moby_transform_joint_to_world(moby, 0, (char *)origin);
        vec_scale_to_length(velocity, moby->rot_rows[1], -speed);
    } else {
        moby_transform_joint_to_world(moby, 0, (char *)origin);
        vec_scale_to_length(velocity, (g_hero.facing), speed);
    }
    state->unk_10 = gfx_add_point_light(origin, 15.0f, 0.0f, 0x7F608060);
    state->unk_14 = 25;
    mode = 0;
    if (g_hero.item_mode) {
        mode = 1;
        math_compute_aim_direction((char *)velocity, (char *)origin, speed, 128.0f, 0.34906590f);
    } else if (g_hero.unk_BF8) {
        vec_compute_object_to_target(g_hero.unk_BF8, (char *)origin, (char *)velocity, speed);
    }
    if (g_active_tether_object) {
        char *target = state->unk_30;
        if ((target && g_hero.item_mode) || (g_hero.unk_BF8 && !g_hero.item_mode)) {
            if (target)
                qcopy(target_position, (target + 0x10));
            else
                /* lq ignores the low four address bits: this reads the quadword holding +0xBF8. */
                qcopy(target_position, &g_hero.unk_BF8);
            FastVecSub(delta, target_position, origin);
            mode = 2;
            vec_scale_to_length(unit, velocity, 1.0f);
            FastVecScale(velocity, unit, FastVecDot(unit, delta) + 3.0f);
        }
    }
    beam = beam_spawn_moving_pal(origin, velocity, state->handle, mode);
    if (beam)
        *(char **)(beam + 0xB8) = moby;
    if (coll_process_hit(origin, 1, g_hero.moby, 0, 1.0f) && g_collision_result[6]) {
        char *model = *(char **)(g_collision_result[6] + 0x24);
        if ((model && *(short *)(model + 0x46) == 5) || moby_is_in_special_class_range(g_collision_result[6]))
            beam_test_segment_hit_pal(beam, g_collision_result[6] + 0x10);
    }
    *(VectorBits *)target_position = 0;
    part_spawn_ground_effect(origin, 8, 0x4010FF10, 2, 1, 7.0f, 0.1f, target_position, 0.0f, 1);
    part_spawn_ground_effect(origin, 8, 0x4010FF10, 2, -1, 5.0f, 0.1f, target_position, 0.0f, 1);
    part_spawn_ground_effect(origin, 8, 0xC0FFFFFF, 2, 1, 3.5f, 0.1f, target_position, 0.0f, 1);
    part_spawn_ground_effect(origin, 8, 0xB0FFFFFF, 2, -1, 2.5f, 0.1f, target_position, 0.0f, 1);
}
