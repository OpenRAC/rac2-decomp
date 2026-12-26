#include "common.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/camera.h"
#include "game/gameplay.h"
/* linked_sequence_controller_update_pal, the PAL copy of linked_sequence_controller_update: the same C, where hero_reset_position_and_direction
   becomes hero_reset_position_and_direction_pal. */
#include "pvars/barlow_linked_sequence.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

typedef struct {
    char pad[0x284];
    char *target;
    int timer;
} HeroD740;

extern char *g_moby_l04_pool __attribute__((sda));
extern char *g_linked_record_table[] __attribute__((sda));
extern HeroD740 g_camera_l04_state;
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
                char *obj_a;
                Moby *obj_b;

                obj_a = g_moby_l04_pool + (vars->first_actor << 8);
                obj_b = g_moby_l04_pool + (vars->second_actor << 8);
                if (*(u8 *)(obj_a + 0x20) == 1)
                    snd_play_from_class_bank(0, 0, obj_a, 0xCE6);
                *(u8 *)(obj_a + 0x20) = 2;
                obj_b->state = 2;
                if (IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index) &&
                    !(g_moby_group_flags[moby->mission + g_current_map_index * 16] & 128)) {
                    cam_lock_entry(vars->camera);
                    moby->state = 2;
                    *(u8 *)(obj_a + 0x20) = 3;
                    obj_b->state = 3;
                }
            } else if (vars->kind == 1) {
                char *obj_a;
                Moby *obj_b;

                if (!(g_moby_group_flags[moby->mission + g_current_map_index * 16] & 128)) {
                    cam_lock_entry(vars->camera);
                    moby->state = 4;
                    obj_a = g_moby_l04_pool + (vars->first_actor << 8);
                    obj_b = g_moby_l04_pool + (vars->second_actor << 8);
                    snd_play_from_class_bank(0, 0, obj_a, 0xCE6);
                    *(u8 *)(obj_a + 0x20) = 2;
                    obj_b->state = 2;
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
                char *base = g_moby_l04_pool;
                int i;

                for (i = 0; i < 14; i++) {
                    Moby *obj_a;
                    char *obj_vars;
                    int id = *(int *)(((char *)&vars->first_part) + i * 4);

                    if (id != -1) {
                        obj_a = base + (id << 8);
                        if (obj_a) {
                            obj_vars = obj_a->pvars;
                            *(int *)(obj_vars + 0x260) = *(int *)(obj_vars + 0x264);
                            *(int *)(obj_vars + 0x250) = *(int *)(obj_vars + 0x254);
                            obj_a->collision = obj_a->pclass->collision;
                            obj_a->flags &= 0xFFBE;
                        }
                    }
                }
            }
            {
                char *obj_a = g_linked_record_table[0] + (vars->cuboid << 7);

                qcopy(g_hero.motion.pos, obj_a + 0x30);
                qcopy(g_hero.motion.rot, obj_a + 0x70);
                moby_set_flag_bit(moby, 1);
                moby->state_time = 0;
                moby->state = 5;
            }
        }
        break;
    }
    case 3: {
        Moby *obj_a;
        Moby *obj_b;

        if (cam_is_trigger_ready(vars->camera)) {
            {
                char *record = g_linked_record_table[0] + (vars->cuboid << 7);

                qcopy(g_hero.motion.pos, record + 0x30);
                record += 0x70;
                qcopy(g_hero.motion.rot, record);
            }
            obj_a = g_moby_l04_pool + (vars->first_part << 8);
            obj_b = g_moby_l04_pool + (vars->second_part << 8);
            obj_a->behavior = 4;
            obj_a->state = 17;
            if (!g_camera_l04_state.target) {
                g_camera_l04_state.target = obj_b;
                g_camera_l04_state.timer = 0;
            }
            obj_a->collision = obj_a->pclass->collision;
            {
                char *b_vars = obj_b->pvars;
                *(int *)(b_vars + 0x270) = *(int *)(b_vars + 0x274);
            }
            {
                char *a_vars = obj_a->pvars;
                *(int *)(a_vars + 0x270) = *(int *)(a_vars + 0x274);
            }
            moby->state = 5;
        }
        break;
    }
    case 4: {
        char *obj_a;

        if (cam_is_trigger_ready(vars->camera)) {
            obj_a = g_linked_record_table[0] + (vars->cuboid << 7);
            hero_reset_position_and_direction_pal(obj_a + 0x30, obj_a + 0x70, 111, 1);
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
                VoicePoolRow *obj_a = VOICE_ROW(i);
                if ((char *)obj_a->voice.moby == g_hero.moby && obj_a->voice.state)
                    snd_stop_voice(i);
            }
            i = -1;
            moby->behavior = i;
        }
        break;
    }
    }
}
