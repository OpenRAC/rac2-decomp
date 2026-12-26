#include "names.h"
/* func_PAL_L19_003ED868, the PAL copy of func_L19_003E9400: the same C, where rename func_00288E18 becomes func_PAL_00289730; scale D_001A7390[0]. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GrelbinLinkedObjectVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 cuboid_index_10;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 ratio;
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ s32 cuboid_index_38;
} GrelbinLinkedObjectVars;

extern u8 g_moby_group_flags[];
extern int g_current_map_index __attribute__((sda));
extern u8 g_mover_trigger_flag[1] __attribute__((sda));
extern unsigned int g_frame_counter[1] __attribute__((sda));
extern unsigned int g_linked_mover_start_time[1];
extern u8 *g_linked_object_table __attribute__((sda));
extern u8 *g_moby_l19_array __attribute__((sda));
extern float g_mover_current_value __attribute__((sda));
extern int g_mover_var_index;
extern int IsPointInCuboid(void *, int);
extern void moby_set_state(void *, int, int);
extern int subtitle_request_voice_line_pal(int,int);
extern int flag_set_first_pending(void *);
extern float fast_arc_tan(float,float);
extern float FastSin(float);
extern void FastVecSub(void *,void *,void *);
extern void FastVecScale(void *,void *,float);
extern void FastVecAdd(void *,void *,void *);
extern int fast_dec_word_timer(void *);
extern int MemcardSave(int,int);
/* Moves a linked object along an arc between two mobys when its trigger fires, and says a line if the player dawdles (PAL: 50 Hz timings). */
void linked_object_mover_update_pal(Moby *obj)
{
    float start[4] __attribute__((aligned(16)));
    float end[4] __attribute__((aligned(16)));
    GrelbinLinkedObjectVars *vars = obj->pvars;
    Moby *other;
    u8 *other_vars;
    if (vars->cuboid_index_38 > 0 && IsPointInCuboid(&g_hero.motion,vars->cuboid_index_38)) {
        g_mover_current_value = *(float *)(((u8 *)((vars->cuboid_index_38 << 7) + (int)g_linked_object_table)) + 0x38);
    } else {
        if (*(float *)((int)(u8 *)vars + (g_mover_var_index << 2)) > 0.0f)
            g_mover_current_value = *(float *)((int)(u8 *)vars + (g_mover_var_index << 2));
    }
    switch (obj->state) {
    case 0:
        obj->update_dist = 0xFF;
        vars->unk_24 = (g_moby_group_flags[vars->unk_20 + g_current_map_index * 16] >> 7) ^ 1;
        moby_set_state(obj,1,-1);
        break;
    case 1:
        if (!g_mover_trigger_flag[0] && IsPointInCuboid(&g_hero.motion,vars->cuboid_index_10) &&
            (((int)(g_frame_counter[0]) * 5 + 2) / 6) - g_linked_mover_start_time[0] > 3000)
            subtitle_request_voice_line_pal(0xA12,0x69);
        if (g_moby_group_flags[vars->unk_20 + g_current_map_index * 16] & 0x80) {
            if (vars->unk_24) moby_set_state(obj,2,-1);
        }
        break;
    case 2:
        other = g_moby_l19_array + (vars->unk_14 << 8);
        other_vars = 0;
        if (other) other_vars = other->pvars;
        if (flag_set_first_pending(obj)) {
            vars->unk_24 = 0;
            if (vars->unk_18 < 0 || vars->unk_1C < 0 || vars->unk_14 < 0) {
                moby_set_state(obj,1,-1);
                break;
            }
            other->unk_BC = 1;
            vars->unk_28 = vars->ratio = *(int *)(other_vars + 0x2C);
        }
        qcopy_nc(start,(u8 *)((vars->unk_18 << 8) + (int)g_moby_l19_array) + 0x10);
        start[2] += vars->unk_30;
        qcopy_nc(end,(u8 *)((vars->unk_1C << 8) + (int)g_moby_l19_array) + 0x10);
        end[2] += vars->unk_34;
        *(float *)(other_vars + 0x18) = fast_arc_tan(end[0]-start[0],end[1]-start[1]);
        FastVecSub(end,end,start);
        {
            float ratio = (float)vars->ratio / (float)vars->unk_28;
            float ease = FastSin((1.0f - ratio) * 3.1415927f + -1.5707964f);
            FastVecScale(end,end,ease * 0.45f + 0.45f);
        }
        FastVecAdd(other_vars,start,end);
        if (fast_dec_word_timer(&vars->ratio)) {
            MemcardSave(0,-1);
            moby_set_state(obj,1,-1);
        }
        break;
    }
}
