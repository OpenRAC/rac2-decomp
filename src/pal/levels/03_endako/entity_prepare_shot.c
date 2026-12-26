#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct EndakoEntityPrepareVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x72];
    /* 0x98 */ u16 unk_98;
    /* 0x9A */ u8 pad_9A[0x96];
    /* 0x130 */ f32 move_speed_130;
    /* 0x134 */ f32 move_speed_134;
    /* 0x138 */ f32 turn_speed;
    /* 0x13C */ u8 pad_13C[0x148];
    /* 0x284 */ s32 unk_284;
    /* 0x288 */ u8 pad_288[0xB4];
    /* 0x33C */ f32 unk_33C;
} EndakoEntityPrepareVars;

extern u8 *g_moby_record_base __attribute__((sda));
extern s32 g_endako_boss_forced_behaviour __attribute__((sda));
extern u32 g_endako_boss_initial_timer __attribute__((sda));
extern u8 *SpawnSpinningSparkParticle(void *p, float f0, float f1, float f2, int z, void *local,
                         float f3, int v, int t);
extern f32 g_robot_speed_scale __attribute__((sda));
extern f32 g_robot_turn_scale __attribute__((sda));
extern void hero_copy_field_to_moby(u8 *a0);
extern s32 flag_is_third_pending_set();
extern void moby_set_flag_bit(unsigned char *entity, int enabled);
extern u8 *g_entity_id_lists[];
extern s32 g_hero_l03_mode __attribute__((sda));
extern s32 func_3240F0(u8 *a0);

/* Sets the entity up for a shot: the state's own counter, its two blend rates and the
 * frame the shot was prepared on. */
s32 entity_prepare_shot_pal(Moby *moby) {
    EndakoEntityPrepareVars *state = moby->pvars;
    f32 turn_scale;
    f32 speed_scale;
    s32 frame;

    if (state->unk_284 == -1) return 0;
    if (moby->state != 9) return 0;

    if (flag_is_third_pending_set() == 0) {
        moby->hit_slot = MOBY_NO_HIT;
        speed_scale = g_robot_speed_scale * 0.00040000002f;
        turn_scale = g_robot_turn_scale * 0.020000001f;
        frame = state->unk_24;
        state->unk_98 = 0;
        state->turn_speed = turn_scale;
        state->unk_33C = 6.0f;
        state->move_speed_134 = speed_scale;
        state->move_speed_130 = speed_scale;
        state->unk_20 = (f32)frame;
        moby->hit_slot = MOBY_NO_HIT;
        moby->collision = moby->pclass->collision;
        hero_copy_field_to_moby(moby);
        moby_set_flag_bit(moby, 1);
        return 1;
    }
    return 0;
}
