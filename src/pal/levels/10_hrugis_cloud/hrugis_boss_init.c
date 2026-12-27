#include "common.h"
#include "pvars/hrugis_cloud_boss.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/audio.h"
#include "vector_math.h"
#include "structs/flight_motion.h"

extern void moby_init_spawned_sub_object_pal(u8 *arg0, s32 a1);

/* Sets the Hrugis boss up: its state, health, size and timers (PAL copy of hrugis_boss_init). */
void hrugis_boss_init_pal(Moby *moby) {
    HrugisCloudBossVars *vars = moby->pvars;

    moby_get_motion_data(moby)->max_health = 0x1E;
    moby_init_spawned_sub_object_pal(moby, 1);
    vars->info.health = 30.0f;
    moby->state = 1;
    moby->update_dist = 0xFF;
    moby->draw_dist = 0x1FF;
    vars->unk_2BC = math_random_angle();
    vars->unk_2B8 = moby->position[2];
    vars->list_2C0 = 0;
    vars->list_2C4 = 0;
    vars->childpos = 0;
    moby->scale = moby->pclass->scale * 6.4f;
    vars->fire_delay = 0x21C;
    vars->unk_2D0 = 0;
    vars->unk_2CC = 0;
    moby->parts_left = 0xFF;
}
