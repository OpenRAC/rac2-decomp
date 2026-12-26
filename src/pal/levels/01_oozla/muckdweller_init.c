#include "names.h"
/* func_PAL_L01_003E1648, the PAL copy of func_L01_003DCF40: the same C, where rename func_002A7470 becomes func_PAL_002A7E68. */
#include "common.h"
#include "structs/moby.h"
#include "pvars/muckdweller.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* Raises the measured flag on every record of the table the object's selector names. */
/* func_L01_00416A50 is defined in L01_003DA740.c (this unit has no $gp access for it). */


extern void moby_set_state(void *,s32,s32);
/* Tilting lift: initializes its height range, moves while the hero rides it,
 * and tilts toward the hero's offset projected on the object's axes. */
extern s32 FloatToInt(f32);
extern f32 math_random_signed_float_range(f32, f32);
extern float path_l01_compute_segment_lengths(void *);
extern void moby_set_controller_speed_limits(void *, f32, f32, f32, f32);
extern s32 math_random_int_range(s32, s32);
extern void anim_start_blended_pal(void *, s32, s32, s32);
extern u8 *g_path_l01_table[] NOT_SDA;
extern u8 g_muckdweller_init_data[] SDATA(D_L01_001B0900);

/* Sets up a Muckdweller's tuning values, paths and starting state (PAL copy). */
void muckdweller_init_pal(Moby *obj) {
    MuckdwellerVars *p = obj->pvars;
    s32 idx;

    p->blocks.move = ((u8 *)&p->move.radius);
    p->info.look_range = FloatToInt(10.0f);
    p->info.look_height = FloatToInt(9.6f);
    p->reaction.behavior = 5;
    p->reaction.tumble_anim = 11;
    p->reaction.speed = 0.24000001f;
    p->reaction.rise_speed = 0.120000005f;
    p->reaction.gravity = 0.0088f;
    p->reaction.fall_gravity = 0.014800001f;
    p->reaction.drag = 0.016f;
    p->reaction.bounce = 0.4f;
    p->reaction.state = 0;
    p->reaction.small_anim = 10;
    p->reaction.big_anim = 10;
    p->reaction.death_anim = 10;
    p->reaction.radius = 0.5f;
    p->reaction.height = 0.5f;
    p->reaction.small_top_time = 6;
    p->reaction.small_land_time = 10;
    p->reaction.big_top_time = 6;
    p->reaction.big_land_time = 10;
    p->reaction.flags = 0;
    p->info.weight = 0;
    p->reaction.death_top_time = 6;
    p->reaction.death_land_time = 10;
    p->info.unk_09 = 1;
    p->info.aim_height = 0.5f;
    *(VecQuad *)p->home = *(VecQuad *)obj->position;
    p->timer_3D8 = 0;
    if (p->chase_path != -1) {
        path_l01_compute_segment_lengths(g_path_l01_table[p->chase_path]);
    }
    idx = p->start_path;
    if (idx != -1) {
        path_l01_compute_segment_lengths(g_path_l01_table[idx]);
    }
    qcopy(p->target_2B0, obj->position);
    p->unk_2C0 = 0.3f;
    p->unk_2CC = 5.0f;
    p->move.max_step_up = 0.2f;
    p->move.clearance = 0.1f;
    p->unk_2D0 = 5.0f;
    p->move.radius = 0.3f;
    p->move.max_step_down = 0.2f;
    p->move.max_slope = 0.8726646900177002f;
    p->move.walk_angle = 0.523598849773407f;
    p->move.gravity = 0.008f;
    p->move.area_path = p->start_path;
    p->move.weave_angle = math_random_signed_float_range(25.0f, 35.0f) * 0.01745329424738884f;
    p->move.weave_min_frames = 100;
    p->move.weave_max_frames = 150;
    moby_set_controller_speed_limits(obj, 0.0032000002f, 0.080000006f, 0.00307178f, 0.2303835f);
    p->scale = obj->scale;
    p->aim_height = p->info.aim_height;
    p->unk_0C0 = g_muckdweller_init_data;
    *(s32 *)&obj->rot[1] = 0;
    *(s32 *)obj->rot = 0;
    qzero_nc(p->move.ground_normal);
    p->move.ground_normal[2] = 1.0f;
    if (obj->group != 255) {
        *(s32 *)p->group_stage = 0;
        *(s32 *)p->target_uid = -1;
    }
    if (!p->unk_3D0) {
        if (p->unk_3D1) {
            if (p->path_a != -1) p->aim_target = p->path_a;
            else if ((idx = p->path_b) != -1) p->aim_target = idx;
            else p->aim_target = p->path_c;
            if (p->unk_3D2) {
                moby_set_state(obj, 0, 1);
            } else {
                moby_set_state(obj, 1, 3);
            }
        } else {
            if (p->path_b != -1) p->aim_target = p->path_b;
            else if ((idx = p->path_a) != -1) p->aim_target = idx;
            else p->aim_target = p->path_c;
            moby_set_state(obj, 1, 3);
        }
        if (p->linked_moby != -1) {
            if (obj->next_seq != 7) anim_start_blended_pal(obj, 7, 0, math_random_int_range(2, 10));
        } else if (obj->next_seq != 0) {
            anim_start_blended_pal(obj, 0, 0, math_random_int_range(2, 10));
        }
    } else {
        if (p->path_a != -1) p->aim_target = p->path_a;
        else if ((idx = p->path_b) != -1) p->aim_target = idx;
        else p->aim_target = p->path_c;
        obj->collision = 0;
        obj->in_view = 0;
        obj->flags |= 1;
        obj->position[2] -= 2.0f;
        moby_set_state(obj, 0, 1);
        if (obj->next_seq != 0) anim_start_blended_pal(obj, 0, 0, math_random_int_range(2, 10));
    }
}
