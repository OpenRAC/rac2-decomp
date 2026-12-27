#include "common.h"
#include "structs/path.h"
#include "game/hero.h"
#include "game/animation.h"
#include "game/moby.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "pvars/swamp_monster_arm.h"
#include "pvars/swamp_monster.h"
typedef struct {
    u8 pad_0[0x28], field_28, field_29, field_2a, pad_2b[3], field_2e, pad_2f;
    float field_30;
    u8 pad_34[0x14], field_48, pad_49, field_4a, pad_4b[0x35];
    u8 field_80[16], pad_90[0x24];
    int field_b4, field_b8, field_bc;
    u8 pad_c0[8];
    int field_c8;
    u8 pad_cc[4];
    float field_d0, field_d4;
    int *field_d8;
    u8 field_dc, field_dd, pad_de[2];
    int field_e0;
    u8 pad_e4[4];
    int field_e8;
    u8 pad_ec[4];
    int field_f0;
} OozlaSpawnState;
extern int g_level_frame_count_l01[] __attribute__((sda));
extern LevelPath *g_paths_l01[];
extern Moby *g_moby_pool_start_l01 MACRO_ADDR;

/* Sets up the swamp monster arm when it appears, then starts its idle or attack animation (PAL). */
void swamp_monster_arm_init_pal(Moby *moby)
{
    OozlaSpawnState *vars = moby->pvars;

    vars->field_48 = FloatToInt(5.0f);
    vars->field_4a = FloatToInt(32.0f);
    vars->field_29 = 1;
    moby->scale = moby->pclass->scale * 2.5f;
    qcopy(vars->field_80, moby->position);
    if (!g_level_frame_count_l01[0] && moby->group != MOBY_NO_GROUP)
        *vars->field_d8 = 0;
    vars->field_30 = 2.0f;
    vars->field_2a = 8;
    vars->field_28 = 3;
    vars->field_2e = 3;
    vars->field_bc = 0;
    if (vars->field_b8 != -1)
        path_compute_segment_lengths_l01(g_paths_l01[vars->field_b8]);
    vars->field_f0 = vars->field_e8;
    if (vars->field_dd)
        moby->flags |= MOBY_MIRRORED;
    if (vars->field_b4 != -1) {
        vars->field_f0 = vars->field_e0;
        if (&g_moby_pool_start_l01[vars->field_b4] &&
            g_moby_pool_start_l01[vars->field_b4].state != 254 &&
            g_moby_pool_start_l01[vars->field_b4].state != 253) {
            moby->draw_dist = 0x3FF;
            moby->update_dist = 255;
            if (vars->field_d0 > 0.0f)
                moby->position[2] = vars->field_d0;
            if (vars->field_c8)
                anim_start_immediate(moby, 8, 0);
            else
                anim_start_immediate(moby, 5, 0);
            moby_set_state(moby, 0, SWAMP_ARM_SLEEPS);
        } else {
            vars->field_b4 = -1;
        }
    }
    if (vars->field_b4 == -1) {
        if (vars->field_d4 > 0.0f)
            moby->position[2] = vars->field_d4;
        vars->field_bc = 100;
        anim_start_immediate(moby, 0, 0);
        moby->anim_speed = 0.0f;
        moby->flags &= ~MOBY_IS_TARGET;
        moby_set_state(moby, 0, SWAMP_ARM_IS_UNDER_WATER);
    }
}
