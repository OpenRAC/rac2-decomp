#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern void hero_resolve_stick_direction(int, float);
/* The EE assigns the integer and floating arguments in separate register banks. */
extern char *SelectBestTargetInCone(void *, void *, int *, int, int, int, float, float, float, float, float, int, void *);
extern float fast_arc_tan(float, float);
extern void FastVecSub(void *, void *, void *);
extern void cam_set_view_space_height(void *, void *, float);


/* Finds what the hero is aiming at (the locked-on target or the best one in range) and stores the aim direction. */
void UpdateHeroAimTarget(float range, float angle, float elevation)
{
    VecQuad position;
    float heading;
    Moby *target;
    Moby *candidate;
    int count;
    if (g_hero.heading_locked != 0)
        return;
    heading = g_hero.motion.rot[2];
    qcopy(&position, g_hero.rot_matrix);
    if (g_hero.stick_magnitude > 0.5f && g_hero.locked_on == 0) {
        Moby *locked = g_hero.lock_target;
        if (locked == 0 || (u8)(locked->state) == 254 || (u8)(locked->state) == 253) {
            hero_resolve_stick_direction(0, 1.0f);
            heading = g_hero.motion.move_yaw;
            qcopy(&position, g_hero.motion.move_dir);
            *(s32 *)&g_hero.melee_target = 0;
            g_hero.heading_locked = 1;
        }
    }
    candidate = g_hero.lock_target;
    if (candidate == 0 || (u8)(candidate->state) == 254 || (u8)(candidate->state) == 253)
        target = SelectBestTargetInCone(&g_hero.motion, &position, &count, 0, 0, 0, angle, elevation, range, 0.0f, 0.0f, 1, 0);
    else
        target = candidate;
    if (target && ((s32)g_hero.melee_target == 0 || g_hero.heading_locked != 0)) {
        g_hero.attack_target_yaw = fast_arc_tan(target->position[0] - g_hero.motion.pos[0], target->position[1] - g_hero.motion.pos[1]);
        FastVecSub(g_hero.melee_target_dir, target->position, g_hero.motion.pos);
        g_hero.melee_target = target;
    } else {
        g_hero.attack_target_yaw = heading;
        qcopy(g_hero.melee_target_dir, &position);
    }
    cam_set_view_space_height(g_hero.melee_target_dir, g_hero.melee_target_dir, 0.0f);
}
