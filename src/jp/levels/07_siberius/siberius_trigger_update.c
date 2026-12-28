#include "common.h"
#include "enums/text_id_kr.h"
#include "pvars/siberius_trigger.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/math.h"
#include "structs/impact.h"
#include "game/collision.h"

extern void msg_box_show_short_text_id_jp(int first, int second);

extern void part_spawn_spark_burst_l07(void *);
extern u8 g_trigger_explode_part_bytes_a[16] __attribute__((sda));
extern u8 g_trigger_explode_part_bytes_b[8] __attribute__((sda));
extern u8 g_trigger_explode_part_bytes_c[8] __attribute__((sda));
extern s32 g_trigger_explode_sound_slot __attribute__((sda));
/* The byte is read through an absolute macro and written through a split address. */
extern u8 g_skill_points_from_16 __attribute__((nosda));
extern u8 D_001A7A70_read[] __asm__("D_001A7A70") __attribute__((sda));
extern s32 g_scene_trigger_flag_l07[] __attribute__((sda));
extern f32 g_spark_burst_saved_value __attribute__((sda));
extern f32 g_spark_burst_scale __attribute__((sda));

/* Updates a Siberius trigger object (moby class 3943): waits for a touch, plays an effect and sound once, then removes itself after a timer. */
void siberius_trigger_update_jp(Moby *moby)
{
    f32 my_pos[4], target_pos[4];
    SiberiusTriggerVars *vars = moby->pvars;
    Impact *target;
    s32 blocked;
    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (!vars->was_triggered) {
            target = moby_get_hit(moby, 0x4010000, 0);
            if (target) {
                qcopy(my_pos, moby->position);
                my_pos[2] += 0.5f;
                blocked = 1;
                if (*(u8 **)(&target->source)) {
                    qcopy(target_pos, *(u8 **)(&target->source) + 0x10);
                    target_pos[2] += 0.5f;
                    if (fast_vec_dist(target_pos, my_pos) < 64.0f) {
                        blocked = 0;
                        if (!CollLine(target_pos, my_pos, 2, moby, 0)) blocked = 1;
                    }
                }
                if (blocked) moby_set_state(moby, 2, -1);
            }
        }
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        PlayMobySound(0, 0, moby);
        part_explode_object_into_pieces(moby, g_trigger_explode_part_bytes_a, g_trigger_explode_part_bytes_b, g_trigger_explode_part_bytes_c, 0xFFF, -1, g_trigger_explode_sound_slot, 16, 0xFFFF, 0xFF, 0);
        part_spawn_spark_burst_l07(moby);
        vars->timer = 480;
        if (!D_001A7A70_read[0]) {
            g_skill_points_from_16 = 1;
            snd_play_from_global_bank(1, 0, 0);
            msg_box_show_short_text_id_jp(TEXT_YOU_GOT_A_SKILL_POINT, -1);
            g_scene_trigger_flag_l07[0] = 1;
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
