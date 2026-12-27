#include "common.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/moby.h"
#include "vector_math.h"

#include "pvars/pulse_rifle.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "enums/item_id.h"

typedef float Vector[4] __attribute__((aligned(16)));
extern int g_turret_target_moby_l00;
extern CollisionHit g_collision_hit_l00;
extern int gfx_add_point_light(void *, float, float, unsigned int);
extern char *beam_spawn_moving_pal(void *, void *, int, int);
extern int coll_process_hit(void *, int, void *, void *, float);
extern int beam_test_segment_hit_pal(char *, void *);
extern char *part_spawn_ground_effect(void *, int, unsigned int, int, int, float, float, void *, float, int);

/* Aim and spawn a beam, then flash four layers around its muzzle. */
void beam_fire_with_muzzle_flash_pal(Moby *moby)
{
    Vector origin, velocity, target_position, delta, unit;
    PulseRifleVars *state = moby->pvars;
    Moby *beam;
    float speed = (&g_weapon_table_l00[g_item_slot_to_record[ITEM_PULSE_RIFLE]])->shot_speed * PAL_SPEED(PER_SEC(1));
    int mode;
    if (g_hero.item_near_wall == 1) {
        moby_transform_joint_to_world(moby, 0, origin);
        vec_scale_to_length(velocity, moby->rot_rows[1], -speed);
    } else {
        moby_transform_joint_to_world(moby, 0, origin);
        vec_scale_to_length(velocity, g_hero.facing, speed);
    }
    state->muzzle_light = gfx_add_point_light(origin, 15.0f, 0.0f, 0x7F608060);
    state->flash = 25;
    mode = 0;
    if (g_hero.item_mode) {
        mode = 1;
        math_compute_aim_direction(velocity, origin, speed, 128.0f, DEG(20));
    } else if (g_hero.aim_target) {
        vec_compute_object_to_target(g_hero.aim_target, origin, velocity, speed);
    }
    if (g_turret_target_moby_l00) {
        Moby *target = state->target;
        if ((target && g_hero.item_mode) || (g_hero.aim_target && !g_hero.item_mode)) {
            if (target)
                qcopy(target_position, ((char *)target->position));
            else
                /* lq ignores the low four address bits: this reads the quadword holding +0xBF8. */
                qcopy(target_position, &g_hero.aim_target);
            FastVecSub(delta, target_position, origin);
            mode = 2;
            vec_scale_to_length(unit, velocity, 1.0f);
            FastVecScale(velocity, unit, FastVecDot(unit, delta) + 3.0f);
        }
    }
    beam = beam_spawn_moving_pal(origin, velocity, state->handle, mode);
    if (beam)
        beam->parent = moby;
    if (coll_process_hit(origin, 1, g_hero.moby, 0, 1.0f) && (char *)g_collision_hit_l00.moby) {
        char *model = *(char **)((char *)g_collision_hit_l00.moby + 0x24);
        if ((model && *(short *)(model + 0x46) == 5) || moby_is_in_special_class_range((char *)g_collision_hit_l00.moby))
            beam_test_segment_hit_pal(beam, (char *)g_collision_hit_l00.moby + 0x10);
    }
    *(VecQuad *)target_position = 0;
    part_spawn_ground_effect(origin, 8, 0x4010FF10, 2, 1, 7.0f, 0.1f, target_position, 0.0f, 1);
    part_spawn_ground_effect(origin, 8, 0x4010FF10, 2, -1, 5.0f, 0.1f, target_position, 0.0f, 1);
    part_spawn_ground_effect(origin, 8, 0xC0FFFFFF, 2, 1, 3.5f, 0.1f, target_position, 0.0f, 1);
    part_spawn_ground_effect(origin, 8, 0xB0FFFFFF, 2, -1, 2.5f, 0.1f, target_position, 0.0f, 1);
}
