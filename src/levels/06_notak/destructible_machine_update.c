#include "common.h"
#include "pvars/destructible_machine.h"
#include "structs/moby.h"
#include "enums/item_id.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/particles.h"
#include "structs/camera.h"

extern void part_spawn_radial_emitters(char *);
extern void part_spawn_debris_pieces(char *);
extern void object_ring_spin_update(char *);
extern int g_machine_hit_counter;
extern int g_machine_hit_flag[] __attribute__((sda));
/* This word is written through GP in state 0 and absolutely in state 4. */
extern int g_machine_hit_flag_gp SDATA(D_L06_001B3758);
extern int g_machine_destroyed_flag;
/* 32-byte flag table, also scanned by save_count_nonzero_flags. */
extern unsigned char g_item_enabled_flags[ITEM_SPIDERBOT_GLOVE] __attribute__((sda));
extern CameraSystem g_camera_l06_state;

/* Runs a destructible machine: it waits until hit, then charges up and finally blows apart with a big effect. */
void destructible_machine_update(Moby *obj)
{
    DestructibleMachineVars *vars = obj->pvars;
    switch (obj->state) {
    case 0:
        part_spawn_radial_emitters((char *)obj);
        g_machine_hit_counter = 10;
        g_machine_hit_flag_gp = 0;
        moby_set_state((char *)obj, 1, -1);
        break;
    case 1:
        if (moby_get_hit((char *)obj, 0x4010000, 0) &&
            !moby_count_group_not_in_state(vars->second_group, -1) &&
            !moby_count_group_not_in_state(vars->third_group, -1) &&
            !moby_count_group_not_in_state(vars->fourth_group, -1) &&
            !moby_count_group_not_in_state(vars->first_group, -1))
            moby_set_state((char *)obj, 3, -1);
        obj->hit_slot = MOBY_NO_HIT;
        break;
    case 3:
        if (flag_set_first_pending((char *)obj)) {
            part_spawn_debris_pieces((char *)obj);
            obj->scale *= .9f;
            set_moby_color((char *)obj, 255, 127, 127);
            obj->flags |= 0x200;
            vars->timer = 180;
            g_camera_l06_state.shake[2].amplitude = .02f;
            g_camera_l06_state.shake[2].frames = 180;
            g_camera_l06_state.shake[0].amplitude = .4f;
            g_camera_l06_state.shake[0].frames = 120;
            g_camera_l06_state.shake[0].frames_max = 0;
            PlayMobySound(0, 0, (char *)obj);
        }
        object_ring_spin_update((char *)obj);
        if (g_machine_hit_counter < 127) ++g_machine_hit_counter;
        if (fast_dec_word_timer(&vars->timer)) moby_set_state((char *)obj, 4, -1);
        break;
    case 4:
        if (flag_set_first_pending((char *)obj)) {
            PlayMobySound(1, 0, (char *)obj);
            if (!g_item_enabled_flags[ITEM_DECOY_GLOVE]) {
                g_item_enabled_flags[ITEM_DECOY_GLOVE] = 1;
                snd_play_from_global_bank(1, 0, 0);
                msg_box_show_short_text_id(0x1233, -1);
                g_machine_destroyed_flag = 1;
            }
            part_spawn_shockwave_burst(obj->position, 1, 25, 20, 20, 20, 45, 1, 1, 1, 1, 7);
            part_spawn_scaled_bolts((char *)obj, 20, 0);
            g_machine_hit_flag[0] = 1;
            g_camera_l06_state.shake[2].amplitude = .05f;
            g_camera_l06_state.shake[2].frames = 180;
            g_camera_l06_state.shake[0].amplitude = .05f;
            g_camera_l06_state.shake[0].frames = 120;
            g_camera_l06_state.shake[0].frames_max = 0;
            DeleteMoby((char *)obj);
        }
    }
}
