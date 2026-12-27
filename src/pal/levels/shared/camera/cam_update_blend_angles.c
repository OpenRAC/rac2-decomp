#include "enums/item_id.h"
#include "names.h"
/* cam_update_blend_angles_pal, the PAL copy of cam_update_blend_angles: the same C, where 0.05f becomes
   0.072000004f; 0.3f becomes 0.43200004f. */
#include "common.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/hero.h"
#include "globals/d_l000025be101.h"

#ifndef RAC2_T_RESIDENTSTATE_FD160FB9C
#endif

extern CollisionHit g_collision_hit_l00;

#ifndef RAC2_T_HEROBLOCK_2AB1D8
#endif

extern short g_coll_hit_position_l00[];

#ifndef RAC2_T_FLOATBLOCK_2AB1D8
#endif

extern DL000025be101 g_hero_joint_eases;

/* Blends the camera angle pair toward the hero's reach and writes the clamped angles into the level's float block (PAL: 50 Hz timings). */
void cam_update_blend_angles_pal(void)
{
    float surface_distance;
    float closeness, pitch_angle, yaw_angle, strength;
    int item_id;

    g_hero.item_near_wall = 0;

    if (g_hero.item_hands == 0)
        return;

    if (g_hero.gadget_hold_timer != 0)
        return;

    if (g_hero.hide_item != 0)
        return;

    if (hero_test_reach_blend(0, g_hero.item_anim_active != 0 ? 0.7f : 0.57f, 1.3f) == 0)
        return;

    if (g_hero.item_anim_active != 0 && (void *)g_collision_hit_l00.moby != 0) {
        if (moby_is_in_special_class_range((void *)g_collision_hit_l00.moby) != 0)
            return;
    }

    g_hero_joint_eases.f6_d4 = PAL_ACCEL(0.05f);
    g_hero_joint_eases.f6_d8 = PAL_ACCEL(0.3f);

    surface_distance = fast_vec_dist(((Hero *)g_hero.motion.pos), g_coll_hit_position_l00);
    closeness = 1.3f - (surface_distance - g_hero.capsule_radius);
    strength = closeness * 0.9615385f;
    pitch_angle = strength * (-70.0f * DEG(1));
    if (-30.0f * DEG(1) < pitch_angle)
        pitch_angle = -30.0f * DEG(1);
    if (pitch_angle < (-70.0f * DEG(1)))
        pitch_angle = -70.0f * DEG(1);

    yaw_angle = 0.0f;
    item_id = hero_slot_item_id(0);
    if (item_id == ITEM_MINIROCKET_TUBE || item_id == ITEM_RYNO_II) {
        float max_yaw = 40.0f * DEG(1);

        yaw_angle = strength * max_yaw;
        if (max_yaw < yaw_angle)
            yaw_angle = max_yaw;
    }

    g_hero_joint_eases.unk_694 = pitch_angle;
    g_hero_joint_eases.unk_690 = yaw_angle;

    if (g_hero.item_hands == 2) {
        g_hero_joint_eases.unk_624 = g_hero_joint_eases.f6_d4;
        g_hero_joint_eases.unk_628 = g_hero_joint_eases.f6_d8;
        g_hero_joint_eases.f5_e4 = pitch_angle;
        g_hero_joint_eases.f5_e0 = yaw_angle;
    }

    g_hero.item_near_wall = 1;
}
