#include "common.h"
#include "structs/hero.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/hero.h"

extern char *SelectBestEligibleTarget(float, float, float, float, float *, int, int);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
} HeroSelectAimTargetBestTarget;

/* Picks the best thing in front of the hero to aim at and turns the aim toward it. */
void hero_select_aim_target_l00(float range, float cone_angle, float pitch_limit)
{
    HeroSelectAimTargetBestTarget *best_target;
    float yaw;
    float search_origin[4];

    if (g_hero.items[0].item_id == ITEM_SPIDERBOT_GLOVE || g_hero.heading_locked != 0)
        return;
    yaw = g_hero.motion.rot[2];
    qcopy(search_origin, g_hero.rot_matrix);
    if (0.5f < g_hero.stick_magnitude) {
        hero_resolve_stick_direction(0, 1.0f);
        yaw = g_hero.motion.move_yaw;
        qcopy(search_origin, g_hero.motion.move_dir);
        g_hero.melee_target = 0;
        g_hero.heading_locked = 1;
    }
    best_target = SelectBestEligibleTarget(range, yaw, cone_angle, pitch_limit, search_origin, -1, 0);
    if (best_target != 0 && (g_hero.melee_target == 0 || g_hero.heading_locked != 0)) {
        g_hero.attack_target_yaw = fast_arc_tan(best_target->unk_10 - g_hero.motion.pos[0],
                                    best_target->unk_14 - g_hero.motion.pos[1]);
        FastVecSub(g_hero.melee_target_dir, &best_target->unk_10, (&g_hero.motion));
        g_hero.melee_target = best_target;
    } else {
        g_hero.attack_target_yaw = yaw;
        qcopy(g_hero.melee_target_dir, search_origin);
    }
    cam_set_view_space_height(g_hero.melee_target_dir, g_hero.melee_target_dir, 0.0f);
}
