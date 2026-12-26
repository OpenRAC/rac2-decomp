#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SiberiusTriggerUpdateVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 timer;
} SiberiusTriggerUpdateVars;

extern void moby_set_state(void *, s32, s32);
extern u8 *moby_get_hit(void *, s32, s32);
extern f32 fast_vec_dist(void *, void *);
extern s32 CollLine(void *, void *, s32, void *, s32);
extern int PlayMobySound(s32, s32, void *);
extern void part_explode_object_into_pieces_pal(void *, void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern void part_l07_spawn_spark_burst_pal(void *);
extern int snd_play_from_global_bank(s32, s32, s32);
extern void value_set_entry_by_index_pal(s32, s32);
extern s32 fast_dec_word_timer(void *);
extern void DeleteMoby(void *);
extern u8 g_trigger_explode_part_bytes_a[16] __attribute__((sda));
extern u8 g_trigger_explode_part_bytes_b[8] __attribute__((sda));
extern u8 g_trigger_explode_part_bytes_c[8] __attribute__((sda));
extern s32 g_trigger_explode_sound_slot __attribute__((sda));
extern u8 g_hero_event_flags __attribute__((nosda));
extern u8 D_001A7A70_read[] __asm__("D_001A7A70") __attribute__((sda));
extern s32 g_siberius_trigger_flags[] __attribute__((sda));
extern f32 g_spark_burst_saved_value __attribute__((sda));
extern f32 g_spark_burst_scale __attribute__((sda));

/* Updates a Siberius trigger object: waits for a touch, plays an effect and sound once, then removes itself after a timer (PAL). */
void siberius_trigger_update_pal(Moby *moby)
{
    f32 moby_pos[4], target_pos[4];
    SiberiusTriggerUpdateVars *vars = moby->pvars;
    u8 *target;
    s32 blocked;
    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (!*(s32 *)vars) {
            target = moby_get_hit(moby, 0x4010000, 0);
            if (target) {
                qcopy(moby_pos, moby->position);
                moby_pos[2] += 0.5f;
                blocked = 1;
                if (*(u8 **)(target + 0x20)) {
                    qcopy(target_pos, *(u8 **)(target + 0x20) + 0x10);
                    target_pos[2] += 0.5f;
                    if (fast_vec_dist(target_pos, moby_pos) < 64.0f) {
                        blocked = 0;
                        if (!CollLine(target_pos, moby_pos, 2, moby, 0)) blocked = 1;
                    }
                }
                if (blocked) moby_set_state(moby, 2, -1);
            }
        }
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        PlayMobySound(0, 0, moby);
        part_explode_object_into_pieces_pal(moby, g_trigger_explode_part_bytes_a, g_trigger_explode_part_bytes_b, g_trigger_explode_part_bytes_c, 0xFFF, -1, g_trigger_explode_sound_slot, 16, 0xFFFF, 0xFF, 0);
        part_l07_spawn_spark_burst_pal(moby);
        vars->timer = 400;
        if (!D_001A7A70_read[0]) {
            g_hero_event_flags = 1;
            snd_play_from_global_bank(1, 0, 0);
            value_set_entry_by_index_pal(0x1233, -1);
            g_siberius_trigger_flags[0] = 1;
        }
        if (g_trigger_explode_sound_slot >= 0) moby->parts_left = (1 << g_trigger_explode_sound_slot) | 0x8000;
        else moby->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        moby_set_state(moby, 3, -1);
        break;
    case 3:
        if (fast_dec_word_timer(&vars->timer)) {
            g_spark_burst_scale = g_spark_burst_saved_value;
            DeleteMoby(moby);
        }
        break;
    }
}
