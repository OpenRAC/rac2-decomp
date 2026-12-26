#include "common.h"
#include "enums/cheat.h"
#include "structs/hero.h"
#include "vector_math.h"

/* Prefix views; the owning storage keeps its unknown extent. */
typedef struct LeanMoby {
    char pad[0x2C];
    float scale;
} LeanMoby;

extern unsigned char g_cheats[] __attribute__((sda));

/* The level frame-time value is reached through $gp. */
extern float g_big_head_clank_scale __attribute__((sda));

extern HeroEase g_hero_joint_eases[];
extern float g_hero_l00_float_param[];

/* Updates mode-2 lean and sway using the hero turn and item moby scale. */
void UpdateHeroLeanAndSwayParameters(void)
{
    LeanMoby *live;
    Hero *st = &g_hero;
    float x;
    float y;
    float share;
    float len;
    float scale;

    if (st->items[3].moby2 == 0)
        return;
    if (g_cheats[CHEAT_BIG_HEAD_CLANK] != 0)
        g_hero_l00_float_param[0] = g_big_head_clank_scale;
    live = st->items[3].moby2;
    scale = 1024.0f / live->scale;
    if (st->state.current != HERO_STATE_RUN)
        return;

    x = st->motion.yaw_error;
    y = 0.02f;
    g_hero_joint_eases[HERO_JOINT_PACK].accel = y;
    g_hero_joint_eases[HERO_JOINT_PACK].max_speed = 0.35f;
    if (1.4f < x)
        x = 1.4f;
    else if (x < -1.4f)
        x = -1.4f;
    y = -x * 1.2f;
    if (75.0f * 3.14159274f / 180.0f < y)
        y = 75.0f * 3.14159274f / 180.0f;
    else if (y < -(75.0f * 3.14159274f / 180.0f))
        y = -(75.0f * 3.14159274f / 180.0f);
    g_hero_joint_eases[HERO_JOINT_PACK].rot_target.f[2] = y;

    share = 0.1f;
    len = math_fabs(x) * share;
    share = len + share;
    if (0.07f < share)
        share = 0.07f;
    g_hero_joint_eases[HERO_JOINT_PACK].pos_target.f[2] = share * scale;
}
