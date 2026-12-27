#include "common.h"
#include "missions.h"
#include "structs/cuboid.h"
#include "structs/level_chunks.h"
#include "units.h"
#include "pvars/grelbin_linked_object.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/text.h"
#include "game/gameplay.h"
#include "game/save.h"

extern u8 g_saved_mission_flags[];
extern int g_current_map_index __attribute__((sda));
extern u8 g_has_hypnomatic[1] __attribute__((sda));
extern unsigned int g_frame_counter[1] __attribute__((sda));
extern unsigned int g_linked_mover_start_time[1];
extern Cuboid *g_cuboids_l19 __attribute__((sda));
extern Moby *g_moby_pool_start_l19 __attribute__((sda));
extern float g_death_height_l19 __attribute__((sda));
extern LevelChunks g_level_chunks_l19;
typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 pad_1C[0x10];
    /* 0x2C */ s32 ratio;
} LinkedObjectMoverVars;

/* Per-frame update for a moby of class 3125. It moves a linked object along a smooth arc between two other objects until it arrives. */
void linked_object_mover_update(Moby *moby)
{
    float start[4] __attribute__((aligned(16)));
    float end[4] __attribute__((aligned(16)));
    GrelbinLinkedObjectVars *vars = moby->pvars;
    Moby *linked_moby;
    LinkedObjectMoverVars *linked_vars;
    if (vars->cuboid_index_38 > 0 && IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_38)) {
        g_death_height_l19 = g_cuboids_l19[vars->cuboid_index_38].position[2];
    } else {
        if (*(float *)((int)(u8 *)vars + (g_level_chunks_l19.current << 2)) > 0.0f)
            g_death_height_l19 = *(float *)((int)(u8 *)vars + (g_level_chunks_l19.current << 2));
    }
    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        vars->is_flag_changed = (g_saved_mission_flags[vars->group_flag + g_current_map_index * 16] >> 7) ^ 1;
        moby_set_state(moby,1,-1);
        break;
    case 1:
        if (!g_has_hypnomatic[0] && IsPointInCuboid(g_hero.motion.pos,vars->cuboid_index_10) &&
            g_frame_counter[0] - g_linked_mover_start_time[0] > 3600)
            subtitle_request_voice_line(0xA12,0x69);
        if (MISSION_IS_DONE(vars->group_flag)) {
            if (vars->is_flag_changed) moby_set_state(moby,2,-1);
        }
        break;
    case 2:
        linked_moby = &g_moby_pool_start_l19[vars->linked_moby];
        linked_vars = 0;
        if (linked_moby) linked_vars = linked_moby->pvars;
        if (moby_enters_state(moby)) {
            vars->is_flag_changed = 0;
            if (vars->start_moby < 0 || vars->end_moby < 0 || vars->linked_moby < 0) {
                moby_set_state(moby,1,-1);
                break;
            }
            linked_moby->command = 1;
            vars->duration = vars->ratio = linked_vars->ratio;
        }
        qcopy_nc(start,g_moby_pool_start_l19[vars->start_moby].position);
        start[2] += vars->start_height;
        qcopy_nc(end,g_moby_pool_start_l19[vars->end_moby].position);
        end[2] += vars->end_height;
        linked_vars->unk_18 = fast_arc_tan(end[0]-start[0],end[1]-start[1]);
        FastVecSub(end,end,start);
        {
            float ratio = (float)vars->ratio / (float)vars->duration;
            float swing = FastSin((1.0f - ratio) * PI + -(PI / 2));
            FastVecScale(end,end,swing * 0.45f + 0.45f);
        }
        FastVecAdd(linked_vars,start,end);
        if (fast_dec_word_timer(&vars->ratio)) {
            MemcardSave(0,-1);
            moby_set_state(moby,1,-1);
        }
        break;
    }
}
