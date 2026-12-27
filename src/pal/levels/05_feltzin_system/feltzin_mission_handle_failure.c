#include "common.h"
#include "enums/text_id_pal.h"
#include "structs/cuboid.h"
#include "pvars/feltzin_challenge.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "game/text.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/hero.h"
#include "structs/space_mission.h"

extern int ui_show_help_short_l00_pal(s32 a0, s32 a1);
extern void feltzin_challenge_reset(u8 *a0);
extern s32 g_feltzin_failure_flag __attribute__((sda));

/* Either shuts the level's spawn state down and marks the reset flag, or asks the shared
   gadget lookup for one of the two fixed item strings and forwards it to the dispatcher. */
void feltzin_mission_handle_failure_pal(Moby *actor, s32 mission)
{
    FeltzinChallengeVars *vars = actor->pvars;

    if (fast_dec_word_timer(&vars->first) == 0) {
        if (mission == 1)
            ui_show_help_short_l00_pal(GetLocalizedString(TEXT_YOU_RAN_OUT_OF_TIME_MISSION_FAILED), -1);
        else if (mission == 3)
            ui_show_help_short_l00_pal(GetLocalizedString(TEXT_YOU_LOST_THE_RACE), -1);
    } else {
        /* The two stores are written against the retail order: 0x48 first. */
        vars->first = 0x7D;
        vars->delay = 0x1770;
        FadeToBlack(0x19);
        feltzin_challenge_reset(actor);
        space_reset_enemy_kinds();
        g_feltzin_failure_flag = 0;
    }
}

extern void space_spawn_enemy_group_pal(u8 *a0, s32 a1);
extern void feltzin_mission_reward_update_pal(u8 *a0, s32 a1);
extern void feltzin_mission_handle_failure_pal(Moby *a0, s32 a1);
extern s32 g_feltzin_challenge_active __attribute__((sda));
extern s32 g_level_frame_count_l05 __attribute__((sda));
extern SpaceMissionState g_space_mission_state_l05;
extern u8 g_feltzin_timer[] __attribute__((section(".sdata")));
extern Cuboid *g_spheres_l05;

/* Second Feltzin mission: on the first frame starts the timer and spawns the listed objects, then watches for success or running out of time. */
void feltzin_mission_two_update_pal(Moby *moby)
{
    FeltzinChallengeVars *vars = moby->pvars;
    u8 **objects;
    u32 count;
    s32 index;
    s32 objectCount;

    fast_dec_word_timer(g_feltzin_timer);
    if (g_feltzin_challenge_active == 0) {
        g_space_mission_state_l05.cease_fire = 0;
        *(s32 *)g_feltzin_timer = 0x1770;
        vars->delay = 0x1770;
        g_feltzin_challenge_active = 1;
        music_Unpause();
        space_reset_enemy_kinds();
        space_set_no_enemies(0);
        objects = space_get_enemy_kinds();
        objectCount = cam_is_look_skipped();
        if (objectCount > 0) {
            count = objectCount;
            do {
                Moby *object = *objects;

                if (object->oclass == MOBY_CLASS_FELTZIN_ENEMY_C) {
                    f32 scale = 64.0f;

                    space_spawn_enemy_group_pal(object, 1);
                    index = g_space_mission_state_l05.arena_sphere;
                    moby_scatter_group_on_radius(*objects, g_spheres_l05[index].position, scale);
                    index = g_space_mission_state_l05.arena_sphere;
                    moby_set_group_random_push(*objects, g_spheres_l05[index].position, scale);
                }
                count--;
                objects++;
            } while (count != 0);
        }
    }
    if (g_space_mission_state_l05.enemies == 0 && g_level_frame_count_l05 >= 6) {
        feltzin_mission_reward_update_pal(moby, 1);
        return;
    }
    if (fast_dec_word_timer(&vars->delay) != 0)
        feltzin_mission_handle_failure_pal(moby, 1);
}
