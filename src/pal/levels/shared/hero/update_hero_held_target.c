#include "common.h"
#include "units.h"
#include "pal_frames.h"
#include "structs/usage_stat.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "structs/pad.h"
#include "vector_math.h"

/* UpdateHeroHeldTarget_pal, the PAL copy of UpdateHeroHeldTarget. */

extern unsigned char g_weapon_mods_owned[] __attribute__((sda));
extern unsigned int g_frame_counter __attribute__((sda));
extern int g_current_map_index __attribute__((sda));
extern unsigned char g_camera_l00_state[];

extern UsageStat g_progress_statistics[];

/* Typed call shape: the EE assigns the GPR and FP banks independently of this order. */
extern char *SelectBestEligibleTarget(void *, float, float, float, float, int, int);

/* keeps the hero's held target (0x1450) while both low pad bits are set: clears it on an ineligible screen, beyond 30 units or on release, records a statistic when the target stops being eligible; with no target and both bits set plus either in the next pad word, picks one from the camera's view and then from the hero's */
void UpdateHeroHeldTarget_pal(void)
{
    Hero *hero = &g_hero;
    int screen = hero->items[0].item_id;
    char *object;

    if (screen < 0 || !(g_weapon_mods_owned[screen] & 0x20) || hero->state.current == HERO_STATE_RIDE) {
        hero->lock_target = 0;
        return;
    }
    object = (char *)hero->lock_target;
    if (object) {
        if (30.0f < fast_vec_dist(hero->motion.pos, object + 0x10))
            hero->lock_target = 0;
        if ((g_pad_state.held & (PAD_L2 | PAD_R2)) != 3)
            hero->lock_target = 0;
        if (!(char *)hero->lock_target || (hero->lock_target->flags & 0x1000))
            return;
        hero->lock_target = 0;
        if (g_progress_statistics[36].count < 0xFFFF)
            g_progress_statistics[36].count++;
        if (PAL_FRAMES(g_frame_counter) > g_progress_statistics[36].last_time)
            g_progress_statistics[36].last_time = PAL_FRAMES(g_frame_counter);
        g_progress_statistics[36].level_mask = (g_progress_statistics[36].level_mask | (1u << g_current_map_index)) | 0x80000000u;
        return;
    }
    {
        unsigned char *pad = (unsigned char *)&g_pad_state;
        if ((*(unsigned int *)(pad + 0x1A0) & 3) == 3 && (*(unsigned int *)(pad + 0x1A4) & 3) != 0) {
            float radius = 25.0f;
            CameraSystem *camera = g_camera_l00_state;
            float nearAngle = DEG(35);
            float farAngle = DEG(70);
            char *found = SelectBestEligibleTarget(camera->matrix, radius, camera->rot[2], nearAngle, farAngle, 5, 1);
            hero->lock_target = found;
            if (!found)
                hero->lock_target = SelectBestEligibleTarget(hero, radius, hero->motion.rot[2], nearAngle, farAngle, 5, 1);
        }
    }
}
