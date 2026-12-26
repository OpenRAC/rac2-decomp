#include "common.h"
#include "pvars/grelbin_linked_object.h"
#include "structs/moby.h"
#include "structs/hero.h"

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
extern int subtitle_request_voice_line(int,int);
extern int flag_set_first_pending(void *);
extern float fast_arc_tan(float,float);
extern float FastSin(float);
extern void FastVecSub(void *,void *,void *);
extern void FastVecScale(void *,void *,float);
extern void FastVecAdd(void *,void *,void *);
extern int fast_dec_word_timer(void *);
extern int MemcardSave(int,int);
/* Per-frame update for a moby of class 3125. It moves a linked object along a smooth arc between two other objects until it arrives. */
void linked_object_mover_update(Moby *moby)
{
    float start[4] __attribute__((aligned(16)));
    float end[4] __attribute__((aligned(16)));
    GrelbinLinkedObjectVars *vars = moby->pvars;
    u8 *linked_moby, *linked_vars;
    if (vars->cuboid_index_38 > 0 && IsPointInCuboid(&g_hero.motion,vars->cuboid_index_38)) {
        g_mover_current_value = *(float *)(((u8 *)((vars->cuboid_index_38 << 7) + (int)g_linked_object_table)) + 0x38);
    } else {
        if (*(float *)((int)(u8 *)vars + (g_mover_var_index << 2)) > 0.0f)
            g_mover_current_value = *(float *)((int)(u8 *)vars + (g_mover_var_index << 2));
    }
    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        vars->is_flag_changed = (g_moby_group_flags[vars->group_flag + g_current_map_index * 16] >> 7) ^ 1;
        moby_set_state(moby,1,-1);
        break;
    case 1:
        if (!g_mover_trigger_flag[0] && IsPointInCuboid(&g_hero.motion,vars->cuboid_index_10) &&
            g_frame_counter[0] - g_linked_mover_start_time[0] > 3600U)
            subtitle_request_voice_line(0xA12,0x69);
        if (g_moby_group_flags[vars->group_flag + g_current_map_index * 16] & 0x80) {
            if (vars->is_flag_changed) moby_set_state(moby,2,-1);
        }
        break;
    case 2:
        linked_moby = g_moby_l19_array + (vars->linked_moby << 8);
        linked_vars = 0;
        if (linked_moby) linked_vars = *(u8 **)(linked_moby + 0x68);
        if (flag_set_first_pending(moby)) {
            vars->is_flag_changed = 0;
            if (vars->start_moby < 0 || vars->end_moby < 0 || vars->linked_moby < 0) {
                moby_set_state(moby,1,-1);
                break;
            }
            linked_moby[0xBC] = 1;
            vars->duration = vars->ratio = *(int *)(linked_vars + 0x2C);
        }
        qcopy_nc(start,(u8 *)((vars->start_moby << 8) + (int)g_moby_l19_array) + 0x10);
        start[2] += vars->start_height;
        qcopy_nc(end,(u8 *)((vars->end_moby << 8) + (int)g_moby_l19_array) + 0x10);
        end[2] += vars->end_height;
        *(float *)(linked_vars + 0x18) = fast_arc_tan(end[0]-start[0],end[1]-start[1]);
        FastVecSub(end,end,start);
        {
            float ratio = (float)vars->ratio / (float)vars->duration;
            float swing = FastSin((1.0f - ratio) * 3.1415927f + -1.5707964f);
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
