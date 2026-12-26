#include "common.h"
#include "game/moby.h"
#include "structs/moby_blocks.h"
#include "structs/hero.h"

#include "structs/vector.h"
extern Hero g_hero;
extern HeroEase g_hero_joint_eases[];
extern VecQuad g_hero_blink_quaternions[7];
extern VecQuad g_hero_blink_scales[7];
extern VecQuad g_hero_blink_translations[7];
extern int g_hero_blink_joints[7] SDATA(D_L00_001A7E40);
extern float g_hero_blink_blend_by_frame[12] SDATA(D_L00_001A7E10);
extern void hero_update_effect_delay_timer_pal(void);

/* Clamp control rotations and initialize, fade or retire the hero effects. */
void ClampHeroControlAndUpdateEffects_pal(void)
{
    g_hero_joint_eases[HERO_JOINT_BODY].rot_target.f[2] = g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[2] * 0.25f;
    if (g_hero_joint_eases[HERO_JOINT_BODY].rot_target.f[2] > 0.148353f)
        g_hero_joint_eases[HERO_JOINT_BODY].rot_target.f[2] = 0.148353f;
    else if (g_hero_joint_eases[HERO_JOINT_BODY].rot_target.f[2] < -0.148353f)
        g_hero_joint_eases[HERO_JOINT_BODY].rot_target.f[2] = -0.148353f;
    g_hero_joint_eases[HERO_JOINT_BODY].rot_target.f[1] = g_hero_joint_eases[HERO_JOINT_HEAD].rot_target.f[1] * 0.35714287f;
    if (g_hero_joint_eases[HERO_JOINT_BODY].rot_target.f[1] > 0.296706f)
        g_hero_joint_eases[HERO_JOINT_BODY].rot_target.f[1] = 0.296706f;
    if (g_hero_joint_eases[HERO_JOINT_BODY].rot_target.f[1] < -0.17453295f)
        g_hero_joint_eases[HERO_JOINT_BODY].rot_target.f[1] = -0.17453295f;
    if ((unsigned int)(*(unsigned char *)((char *)g_hero.moby + 0x43) - 1) < 2) {
        if (g_hero_joint_eases[HERO_JOINT_BODY].rot_target.f[2] > 0.03490659f)
            g_hero_joint_eases[HERO_JOINT_BODY].rot_target.f[2] = 0.03490659f;
        if (g_hero_joint_eases[HERO_JOINT_BODY].rot_target.f[2] < -0.03490659f)
            g_hero_joint_eases[HERO_JOINT_BODY].rot_target.f[2] = -0.03490659f;
        if (g_hero_joint_eases[HERO_JOINT_BODY].rot_target.f[1] > 0.122173056f)
            g_hero_joint_eases[HERO_JOINT_BODY].rot_target.f[1] = 0.122173056f;
        if (g_hero_joint_eases[HERO_JOINT_BODY].rot_target.f[1] < -0.122173056f)
            g_hero_joint_eases[HERO_JOINT_BODY].rot_target.f[1] = -0.122173056f;
    }
    hero_update_effect_delay_timer_pal();
    if (g_hero.blink_fired == 0)
        return;
    g_hero.blink_fired += 1;
    if (g_hero.blink_fired >= 12)
        g_hero.blink_fired = 0;
    if (g_hero.blink_fired == 0) {
        int i;
        for (i = 0; i < 7; i++) {
            if (g_hero.manipulators[i].attached)
                moby_detach_manipulator((char *)g_hero.moby, (char *)&g_hero.manipulators[i]);
        }
        return;
    }
    {
        int i;
        for (i = 0; i < 7; i++) {
            if (!g_hero.manipulators[i].attached) {
                AttachManipulator(g_hero.moby, g_hero_blink_joints[i],
                             (unsigned char *)&g_hero.manipulators[i]);
                g_hero.manipulators[i].absolute = 1;
                qcopy(&g_hero.manipulators[i].quat.q, g_hero_blink_quaternions + i);
                qcopy(&g_hero.manipulators[i].scale.q, g_hero_blink_scales + i);
                qcopy(&g_hero.manipulators[i].offset.q, g_hero_blink_translations + i);
            }
        }
    }
    {
        int i;
        for (i = 0; i < 7; i++)
            g_hero.manipulators[i].blend = g_hero_blink_blend_by_frame[g_hero.blink_fired];
    }
}
