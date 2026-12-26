#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BarlowLinkedSequenceVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ u8 pad_28[0x48];
    /* 0x70 */ s32 cuboid_index;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 unk_78;
} BarlowLinkedSequenceVars;

typedef struct {
    char pad[0x284];
    char *target;
    int timer;
} HeroD740;

extern char *g_moby_l04_pool __attribute__((sda));
extern char *g_linked_record_table[] __attribute__((sda));
extern SoundVoices g_sound_state;
extern HeroD740 g_camera_l04_state;
extern u8 g_moby_group_flags[];
extern int g_current_map_index __attribute__((sda));
extern int moby_count_group_not_in_state(int, int);
extern int snd_play_from_class_bank(int, int, void *, int);
extern int IsPointInCuboid(void *, int);
extern void cam_lock_entry(int);
extern int cam_is_trigger_ready(int);
extern void moby_mark_table_entry_flagged(unsigned int);
extern void level_capture_checkpoint_state(void *, void *);
extern int snd_start_in_slot(int, int, void *);
extern void moby_set_flag_bit(void *, int);
extern void hero_reset_position_and_direction(void *, void *, int, int);
extern void snd_stop_voice(int);

/* Controls a sequence of linked objects: waits for them to finish, plays a camera move, then puts the player at a saved spot. */
void linked_sequence_controller_update(Moby *moby)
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
            if (vars->unk_18 == 0) {
                Moby *part_a;
                char *part_b;

                part_a = g_moby_l04_pool + (vars->unk_74 << 8);
                part_b = g_moby_l04_pool + (vars->unk_78 << 8);
                if (part_a->state == 1)
                    snd_play_from_class_bank(0, 0, part_a, 0xCE6);
                part_a->state = 2;
                *(u8 *)(part_b + 0x20) = 2;
                if (IsPointInCuboid(&g_hero.motion, vars->cuboid_index) &&
                    !(g_moby_group_flags[moby->mission + g_current_map_index * 16] & 128)) {
                    cam_lock_entry(vars->unk_10);
                    moby->state = 2;
                    part_a->state = 3;
                    *(u8 *)(part_b + 0x20) = 3;
                }
            } else if (vars->unk_18 == 1) {
                Moby *part_a;
                char *part_b;

                if (!(g_moby_group_flags[moby->mission + g_current_map_index * 16] & 128)) {
                    cam_lock_entry(vars->unk_10);
                    moby->state = 4;
                    part_a = g_moby_l04_pool + (vars->unk_74 << 8);
                    part_b = g_moby_l04_pool + (vars->unk_78 << 8);
                    snd_play_from_class_bank(0, 0, part_a, 0xCE6);
                    part_a->state = 2;
                    *(u8 *)(part_b + 0x20) = 2;
                    if (!(g_moby_group_flags[moby->mission + g_current_map_index * 16] & 128)) {
                        moby_mark_table_entry_flagged(moby->mission);
                        level_capture_checkpoint_state(moby->position, moby->rot);
                    }
                }
            }
        } else if (vars->unk_18 == 0 &&
                   IsPointInCuboid(&g_hero.motion, vars->cuboid_index) &&
                   !(g_moby_group_flags[moby->mission + g_current_map_index * 16] & 128)) {
            cam_lock_entry(vars->unk_10);
            moby->state = 2;
        }
        break;
    }
    case 2: {
        if (cam_is_trigger_ready(vars->unk_10)) {
            moby->behavior = snd_start_in_slot(23, 4, g_hero.moby);
            {
                char *moby_table = g_moby_l04_pool;
                int i;

                for (i = 0; i < 14; i++) {
                    Moby *part_a;
                    char *part_vars;
                    int part_id = *(int *)((char *)vars + 0x20 + i * 4);

                    if (part_id != -1) {
                        part_a = moby_table + (part_id << 8);
                        if (part_a) {
                            part_vars = part_a->pvars;
                            *(int *)(part_vars + 0x260) = *(int *)(part_vars + 0x264);
                            *(int *)(part_vars + 0x250) = *(int *)(part_vars + 0x254);
                            part_a->collision = part_a->pclass->collision;
                            part_a->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
                        }
                    }
                }
            }
            {
                Moby *part_a = g_linked_record_table[0] + (vars->unk_14 << 7);

                qcopy(g_hero.motion.pos, &part_a->update_dist);
                qcopy(((char *)&g_hero + 0x80) + 0x10, &part_a->height_min);
                moby_set_flag_bit(moby, 1);
                moby->state_time = 0;
                moby->state = 5;
            }
        }
        break;
    }
    case 3: {
        Moby *part_a;
        char *part_b;

        if (cam_is_trigger_ready(vars->unk_10)) {
            {
                char *spot = g_linked_record_table[0] + (vars->unk_14 << 7);

                qcopy(g_hero.motion.pos, spot + 0x30);
                spot += 0x70;
                qcopy(((char *)&g_hero + 0x80) + 0x10, spot);
            }
            part_a = g_moby_l04_pool + (vars->unk_20 << 8);
            part_b = g_moby_l04_pool + (vars->unk_24 << 8);
            part_a->behavior = 4;
            part_a->state = 17;
            if (!g_camera_l04_state.target) {
                g_camera_l04_state.target = part_b;
                g_camera_l04_state.timer = 0;
            }
            part_a->collision = part_a->pclass->collision;
            {
                char *part_b_vars = *(char **)(part_b + 0x68);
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
        Moby *part_a;

        if (cam_is_trigger_ready(vars->unk_10)) {
            part_a = g_linked_record_table[0] + (vars->unk_14 << 7);
            hero_reset_position_and_direction(&part_a->update_dist, &part_a->height_min, 111, 1);
            moby->state = 5;
            moby_set_flag_bit(moby, 1);
        }
        break;
    }
    case 5: {
        if (moby->state_time < 60)
            ++moby->state_time;
        else if (cam_is_trigger_ready(vars->unk_10)) {
            int i = (signed char)moby->behavior;

            if (i != -1) {
                Moby *part_a = VOICE_ROW(i);
                if (*(char * *)&part_a->unk_80[8] == g_hero.moby && *(u8 *)&part_a->height_max)
                    snd_stop_voice(i);
            }
            i = -1;
            moby->behavior = i;
        }
        break;
    }
    }
}
