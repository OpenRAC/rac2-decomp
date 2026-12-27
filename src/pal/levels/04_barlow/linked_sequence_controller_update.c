#include "common.h"
#include "structs/cuboid.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/camera.h"
#include "game/gameplay.h"
#include "structs/camera.h"
/* linked_sequence_controller_update_pal, the PAL copy of linked_sequence_controller_update: the same C, where hero_reset_position_and_direction
   becomes hero_reset_position_and_direction_pal. */
#include "pvars/barlow_linked_sequence.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern Moby *g_moby_pool_start_l04 __attribute__((sda));
extern Cuboid *g_cuboids_l04[] __attribute__((sda));
extern CameraSystem g_camera_l04;
extern u8 g_moby_group_flags[];
extern int g_current_map_index __attribute__((sda));
extern void hero_reset_position_and_direction_pal(void *, void *, int, int);

/* Controls obj_a sequence of linked objects: waits for them to finish, plays obj_a camera move, then puts the player at obj_a saved spot (PAL build). */
void linked_sequence_controller_update_pal(Moby *moby)
{
    BarlowLinkedSequenceVars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        moby->state = 1;
        break;
    case 1: {
        int i, busy;

        busy = 0;
        for (i = 0; i < 4; i++)
            if (moby_count_group_not_in_state(*(int *)((char *)vars + 4 * i), -1))
                busy = 1;
        if (!busy) {
            if (vars->kind == 0) {
                Moby *part_a;
                Moby *part_b;

                part_a = &g_moby_pool_start_l04[vars->first_actor];
                part_b = &g_moby_pool_start_l04[vars->second_actor];
                if (part_a->state == 1)
                    snd_play_from_class_bank(0, 0, part_a, 0xCE6);
                part_a->state = 2;
                part_b->state = 2;
                if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index) &&
                    !(g_moby_group_flags[moby->mission + g_current_map_index * 16] & 128)) {
                    cam_lock_entry(vars->camera);
                    moby->state = 2;
                    part_a->state = 3;
                    part_b->state = 3;
                }
            } else if (vars->kind == 1) {
                Moby *part_a;
                Moby *part_b;

                if (!(g_moby_group_flags[moby->mission + g_current_map_index * 16] & 128)) {
                    cam_lock_entry(vars->camera);
                    moby->state = 4;
                    part_a = &g_moby_pool_start_l04[vars->first_actor];
                    part_b = &g_moby_pool_start_l04[vars->second_actor];
                    snd_play_from_class_bank(0, 0, part_a, 0xCE6);
                    part_a->state = 2;
                    part_b->state = 2;
                    if (!(g_moby_group_flags[moby->mission + g_current_map_index * 16] & 128)) {
                        moby_mark_table_entry_flagged(moby->mission);
                        level_capture_checkpoint_state(moby->position, moby->rot);
                    }
                }
            }
        } else if (vars->kind == 0 &&
                   IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index) &&
                   !(g_moby_group_flags[moby->mission + g_current_map_index * 16] & 128)) {
            cam_lock_entry(vars->camera);
            moby->state = 2;
        }
        break;
    }
    case 2: {
        if (cam_is_trigger_ready(vars->camera)) {
            moby->behavior = snd_start_in_slot(23, 4, g_hero.moby);
            {
                Moby *moby_table = g_moby_pool_start_l04;
                int i;

                for (i = 0; i < 14; i++) {
                    Moby *part_a;
                    char *part_vars;
                    int part_id = *(int *)(((char *)&vars->first_part) + i * 4);

                    if (part_id != -1) {
                        part_a = (char *)&moby_table->bsphere[part_id * 64];
                        if (part_a) {
                            part_vars = part_a->pvars;
                            *(int *)(part_vars + 0x260) = *(int *)(part_vars + 0x264);
                            *(int *)(part_vars + 0x250) = *(int *)(part_vars + 0x254);
                            part_a->collision = part_a->pclass->collision;
                            part_a->flags &= 0xFFBE;
                        }
                    }
                }
            }
            {
                Cuboid *part_a = &g_cuboids_l04[0][vars->cuboid];

                qcopy(g_hero.motion.pos, part_a->position);
                qcopy(g_hero.motion.rot, part_a->rotation);
                moby_set_flag_bit(moby, 1);
                moby->state_time = 0;
                moby->state = 5;
            }
        }
        break;
    }
    case 3: {
        Moby *part_a;
        Moby *part_b;

        if (cam_is_trigger_ready(vars->camera)) {
            {
                char *spot = &g_cuboids_l04[0][vars->cuboid];

                qcopy(g_hero.motion.pos, spot + 0x30);
                spot += 0x70;
                qcopy(g_hero.motion.rot, spot);
            }
            part_a = &g_moby_pool_start_l04[vars->first_part];
            part_b = &g_moby_pool_start_l04[vars->second_part];
            part_a->behavior = 4;
            part_a->state = 17;
            if (!g_camera_l04.follow.look_moby) {
                g_camera_l04.follow.look_moby = part_b;
                g_camera_l04.follow.look_frames = 0;
            }
            part_a->collision = part_a->pclass->collision;
            {
                char *part_b_vars = part_b->pvars;
                *(int *)(part_b_vars + 0x270) = *(int *)(part_b_vars + 0x274);
            }
            {
                char *part_a_vars = part_a->pvars;
                *(int *)(part_a_vars + 0x270) = *(int *)(part_a_vars + 0x274);
            }
            moby->state = 5;
        }
        break;
    }
    case 4: {
        Cuboid *part_a;

        if (cam_is_trigger_ready(vars->camera)) {
            part_a = &g_cuboids_l04[0][vars->cuboid];
            hero_reset_position_and_direction_pal(part_a->position, part_a->rotation, 111, 1);
            moby->state = 5;
            moby_set_flag_bit(moby, 1);
        }
        break;
    }
    case 5: {
        if (moby->state_time < 60)
            ++moby->state_time;
        else if (cam_is_trigger_ready(vars->camera)) {
            int i = (signed char)moby->behavior;

            if (i != -1) {
                VoicePoolRow *part_a = VOICE_ROW(i);
                if ((char *)part_a->voice.moby == g_hero.moby && part_a->voice.state)
                    snd_stop_voice(i);
            }
            i = -1;
            moby->behavior = i;
        }
        break;
    }
    }
}
