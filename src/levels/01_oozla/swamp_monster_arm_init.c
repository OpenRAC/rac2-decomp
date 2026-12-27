#include "common.h"
#include "structs/path.h"
#include "structs/moby.h"
#include "pvars/swamp_monster_arm.h"
#include "pvars/swamp_monster.h"
#include "vector_math.h"
#include "game/hero.h"
#include "game/animation.h"
#include "game/moby.h"

typedef struct {
    u8 pad0[0x28], field28, field29, field2a, pad2b[3], field2e, pad2f;
    float field30;
    u8 pad34[0x14], field48, pad49, field4a, pad4b[0x35];
    u8 field80[16], pad90[0x24];
    int fieldb4, fieldb8, fieldbc;
    u8 padc0[8];
    int fieldc8;
    u8 padcc[4];
    float fieldd0, fieldd4;
    int *fieldd8;
    u8 fielddc, fielddd, padde[2];
    int fielde0;
    u8 pade4[4];
    int fielde8;
    u8 padec[4];
    int fieldf0;
} OozlaSpawnState;

extern int g_level_frame_count_l01[] __attribute__((sda));
extern LevelPath *g_paths_l01[];
extern Moby *g_moby_pool_start_l01 MACRO_ADDR;

/* Sets up the swamp monster arm when it appears, then starts its idle or attack animation. */
void swamp_monster_arm_init(Moby *moby)
{
    OozlaSpawnState *vars = moby->pvars;

    vars->field48 = FloatToInt(5.0f);
    vars->field4a = FloatToInt(32.0f);
    vars->field29 = 1;
    moby->scale = moby->pclass->scale * 2.5f;
    qcopy(vars->field80, moby->position);
    if (!g_level_frame_count_l01[0] && moby->group != MOBY_NO_GROUP)
        *vars->fieldd8 = 0;
    vars->field30 = 2.0f;
    vars->field2a = 8;
    vars->field28 = 3;
    vars->field2e = 3;
    vars->fieldbc = 0;
    if (vars->fieldb8 != -1)
        path_compute_segment_lengths_l01(g_paths_l01[vars->fieldb8]);
    vars->fieldf0 = vars->fielde8;
    if (vars->fielddd)
        moby->flags |= MOBY_MIRRORED;
    if (vars->fieldb4 != -1) {
        vars->fieldf0 = vars->fielde0;
        if (&g_moby_pool_start_l01[vars->fieldb4] &&
            g_moby_pool_start_l01[vars->fieldb4].state != 254 &&
            g_moby_pool_start_l01[vars->fieldb4].state != 253) {
            moby->draw_dist = 0x3FF;
            moby->update_dist = 255;
            if (vars->fieldd0 > 0.0f)
                moby->position[2] = vars->fieldd0;
            if (vars->fieldc8)
                anim_start_immediate(moby, 8, 0);
            else
                anim_start_immediate(moby, 5, 0);
            moby_set_state(moby, 0, SWAMP_ARM_SLEEPS);
        } else {
            vars->fieldb4 = -1;
        }
    }
    if (vars->fieldb4 == -1) {
        if (vars->fieldd4 > 0.0f)
            moby->position[2] = vars->fieldd4;
        vars->fieldbc = 120;
        anim_start_immediate(moby, 0, 0);
        moby->anim_speed = 0.0f;
        moby->flags &= ~MOBY_IS_TARGET;
        moby_set_state(moby, 0, SWAMP_ARM_IS_UNDER_WATER);
    }
}
