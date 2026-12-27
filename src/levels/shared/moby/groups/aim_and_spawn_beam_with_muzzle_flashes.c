#include "common.h"
#include "structs/collision.h"
#include "units.h"
#include "pvars/vaporizer.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"

typedef float Vector[4] __attribute__((aligned(16)));

extern int g_turret_target_moby_l00;

extern CollisionHit g_collision_hit_l00;
extern int gfx_add_point_light(void *, float, float, unsigned int);
extern char *vaporizer_bolt_spawn(void *, void *, int, int);
extern void ApplyAreaHitOrEmitParticles(char *, void *);
extern int coll_process_hit(void *, float, int, void *, void *);
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, float, int);

/* Aim and spawn a beam, then flash four layers around its muzzle. */
void AimAndSpawnBeamWithMuzzleFlashes(Moby *moby)
{
    Vector origin, velocity, targetPosition, delta, unit;
    VaporizerVars *state = moby->pvars;

    char *beam;
    float speed = (&g_weapon_table_l00[g_item_slot_to_record[ITEM_PULSE_RIFLE]])->shot_speed * PER_SEC(1);
    int mode;
    char *model;
    char *collision;
    if (g_hero.item_near_wall == 1) {
        moby_transform_joint_to_world(moby, 0, origin);
        vec_scale_to_length(velocity, moby->rot_rows[1], -speed);
    } else {
        moby_transform_joint_to_world(moby, 0, origin);
        vec_scale_to_length(velocity, g_hero.facing, speed);
    }
    state->muzzle_light = gfx_add_point_light(origin, 10.0f, 0.0f, 0xFF0000FF);
    state->flash_timer = 30;
    mode = 0;
    if (g_hero.item_mode) {
        mode = 1;
        math_compute_aim_direction(velocity, origin, speed, 128.0f, DEG(20));
    } else if (g_hero.aim_target) {
        vec_compute_object_to_target(g_hero.aim_target, origin, velocity, speed);
    }
    if (g_turret_target_moby_l00) {
        Moby *target = (void *)state->target;
        if ((target && g_hero.item_mode) || (g_hero.aim_target && !g_hero.item_mode)) {
            if (target)
                qcopy(targetPosition, target->position);
            else
                /* lq ignores the low four address bits: this reads the quadword holding +0xBF8. */
                qcopy(targetPosition, &g_hero.aim_target);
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
    if (coll_process_hit(targetPosition, 1.0f, 1, g_hero.moby, 0) &&
        (((collision = (char *)g_collision_hit_l00.moby) && (model = *(char **)(collision + 0x24)) && *(short *)(model + 0x46) == 5) ||
         moby_is_in_special_class_range((char *)g_collision_hit_l00.moby))) {
        ApplyAreaHitOrEmitParticles(moby, targetPosition);
    } else {
        beam = vaporizer_bolt_spawn(origin, velocity, state->weapon_slot, mode);
        if (beam)
            *(char **)(beam + 0xB8) = moby;
    }
    *(VecQuad *)unit = 0;
    part_spawn_ground_effect(origin, 8, 7.0f, 0.1f, 0x401050FF, 2, 1, unit, 0.0f, 1);
    part_spawn_ground_effect(origin, 8, 5.0f, 0.1f, 0x401050FF, 2, -1, unit, 0.0f, 1);
    part_spawn_ground_effect(origin, 8, 3.5f, 0.1f, 0xC0FFFFFF, 2, 1, unit, 0.0f, 1);
    part_spawn_ground_effect(origin, 8, 2.5f, 0.1f, 0xB0FFFFFF, 2, -1, unit, 0.0f, 1);
}
