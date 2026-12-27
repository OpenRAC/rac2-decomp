#include "common.h"
#include "pvars/hrugis_cloud_boss.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/audio.h"
#include "vector_math.h"
#include "structs/flight_motion.h"

extern void space_enemy_spawn_pal(u8 *moby, s32 a1);

/* Sets the Hrugis boss up: its state, health, size and timers (PAL copy of hrugis_boss_init). */
void hrugis_boss_init_pal(Moby *moby) {
    HrugisCloudBossVars *vars = moby->pvars;

    moby_get_flight_motion(moby)->max_health = 0x1E;
    space_enemy_spawn_pal(moby, 1);
    vars->info.health = 30.0f;
    moby->state = 1;
    moby->update_dist = 0xFF;
    moby->draw_dist = 0x1FF;
    vars->bob_angle = math_random_angle();
    vars->home_height = moby->position[2];
    vars->list_2C0 = 0;
    vars->list_2C4 = 0;
    vars->childpos = 0;
    moby->scale = moby->pclass->scale * 6.4f;
    vars->fire_delay = 0x21C;
    vars->bob_rate = 0;
    vars->turn_rate = 0;
    moby->parts_left = 0xFF;
}
