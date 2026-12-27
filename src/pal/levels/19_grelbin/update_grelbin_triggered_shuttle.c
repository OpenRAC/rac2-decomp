#include "common.h"
#include "structs/vector.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/render.h"

extern void moby_set_state(struct Moby *moby, int new_state, int sub_state);

#include "pvars/grelbin_triggered_shuttle.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hit_info.h"
#include "game/moby.h"

extern s32 g_current_map_index __attribute__((sda));
extern u8 g_moby_group_flags[];
extern Moby *g_moby_pool_start_l19[] __attribute__((sda));
extern Vec4 g_zero_vector_l19 MACRO_ADDR;
extern void gfx_draw_beam_along_heading(void *);
extern Moby *g_moby_pool_start_l19[] __attribute__((sda));
extern s32 g_current_map_index __attribute__((sda));
extern u8 g_moby_group_flags[];
extern float g_group_release_speed_min_a[] SDATA(g_group_release_speed_min_a);
extern float g_group_release_speed_max_a[] SDATA(g_group_release_speed_max_a);
extern float g_group_release_speed_min_b[] SDATA(g_group_release_speed_min_b);
extern float g_group_release_speed_max_b[] SDATA(g_group_release_speed_max_b);
extern u8 g_group_release_glow_alpha[] SDATA(g_group_release_glow_alpha);
extern int g_group_release_particle_type_a[] SDATA(g_group_release_particle_type_a);
extern int g_group_release_particle_type_b[] SDATA(g_group_release_particle_type_b);
extern float g_group_release_particle_scale_a[] SDATA(g_group_release_particle_scale_a);
extern float g_group_release_particle_scale_b[] SDATA(g_group_release_particle_scale_b);
extern u32 g_group_release_color_start[] SDATA(g_group_release_color_start);
extern u32 g_group_release_color_end[] SDATA(g_group_release_color_end);
extern int g_group_release_fade_param_a[] SDATA(g_group_release_fade_param_a);
extern int g_group_release_fade_param_b[] SDATA(g_group_release_fade_param_b);

/* Moves the object between two points. State 0 records its home position and builds the far
   point (along the axis at 0xC0, raised by the first state word); state 1 waits for its trigger
   flag or for its linked entity to leave state 0; states 2 and 3 move it out and back, keeping
   its looping sound alive, and then cast a collision line along the axis at 0xE0. */
void UpdateGrelbinTriggeredShuttle_pal(Moby *moby)
{
    GrelbinTriggeredShuttleVars *vars = moby->pvars;
    float offset[4] __attribute__((aligned(16)));
    HitInfo query __attribute__((aligned(16)));
    VoicePoolRow *sound_slot;

    switch (moby->state) {
    case 0:
        vec_scale_to_length(offset, moby->rot_rows, vars->unk_04);
        FastVecAdd(vars->target_30, offset, moby->position);
        vars->target_30[2] += vars->unk_00;
        qcopy(vars->target_20, moby->position);
        vars->sound = -1;
    case 1:
        if ((moby->mission != MISSION_NONE && (g_moby_group_flags[moby->mission + (g_current_map_index << 4)] & 0x80)) ||
            (vars->unk_1C != -1 &&
             g_moby_pool_start_l19[0][vars->unk_1C].state != 0))
            moby_set_state(moby, 2, -1);
        break;
    case 2:
        vec_spring_to_target(moby->position, vars->target_30, &vars->pad_10[4], vars->unk_08 * PAL_ACCEL(PER_SEC_SQ(1)),
                      vars->unk_08 * PAL_ACCEL(PER_SEC_SQ(1)), vars->unk_08 * PAL_SPEED(PER_SEC(1)));
        sound_slot = VOICE_ROW(vars->sound);
        if ((char *)sound_slot->voice.moby != moby || !sound_slot->voice.state)
            vars->sound = PlayMobySound(0, 4, moby);
        if (fast_vec_dist(moby->position, vars->target_30) < vars->unk_08 * PAL_SPEED(PER_SEC(1)))
            moby_set_state(moby, 3, -1);
        break;
    case 3:
        sound_slot = VOICE_ROW(vars->sound);
        if ((char *)sound_slot->voice.moby != moby || !sound_slot->voice.state)
            vars->sound = PlayMobySound(0, 4, moby);
        vec_spring_to_target(moby->position, vars->target_20, &vars->pad_10[4], vars->unk_08 * PAL_ACCEL(PER_SEC_SQ(1)),
                      vars->unk_08 * PAL_ACCEL(PER_SEC_SQ(1)), vars->unk_08 * PAL_SPEED(PER_SEC(1)));
        if (fast_vec_dist(moby->position, vars->target_20) < vars->unk_08 * PAL_SPEED(PER_SEC(1)))
            moby_set_state(moby, 2, -1);
        break;
    }
    if (moby->state >= 2) {
        gfx_add_draw_callback_first(gfx_draw_beam_along_heading, moby);
        make_hit_descriptor(&query, moby, 1, &g_zero_vector_l19, 4.0f);
        query.source_class = (u16)moby->oclass;
        vec_scale_to_length(offset, moby->rot_rows[2], vars->unk_0C);
        FastVecAdd(offset, moby->position, offset);
        CollLine(moby->position, offset, 0, moby, &query);
    }
}
