#include "common.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "pvars/extermibot.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/render.h"

extern void extermibot_beam_update_pal(void *);
extern void DrawPairedBranchingRibbonEffects(void *);
extern void extermibot_update_linked_parts(void *);
extern void part_spawn_glow_flash(void *);
extern void part_spawn_small_spark_smoke_pal(void *,int);
extern CameraSystem g_camera_l18;
extern void value_set_and_smooth_pal(void *, float *, int, int, float);

/* Updates the Extermibot every frame: counts time, keeps the torso and beam parts attached to the body, draws its electric beam, and puffs smoke when the torso is gone. */
void extermibot_update_parts_pal(Moby *object)
{
    float position[4] __attribute__((aligned(16)));
    ExtermibotVars *state=object->pvars;
    if(object->state_time<0xFFFF)
        ++object->state_time;
    if(state->cable_frames<0x7FFF)
        ++(unsigned short)state->cable_frames;
    if(state->target_7C0) {
        moby_transform_joint_to_world(object,0,position);
        {
            Moby *child=(void *)state->target_7C0;
            qcopy(child->position,position);
            child->anim_speed=object->anim_speed;
        }
        if(state->child_7C8)
            moby_copy_joint_transform_to_object(state->target_7C0,state->child_7C8,2,0);
        if(state->child_7C4) {
            state->child_7C4->anim_speed=object->anim_speed;
            moby_transform_joint_to_world(state->target_7C0,0,position);
            {
                Moby *child=state->child_7C4;
                qcopy(child->position,position);
                qcopy(child->rot,state->target_7C0->rot);
                func_PAL_002A0F68(child);
            }
            refresh_moby_spatial_bounds(state->child_7C4);
            {
                Moby *child=state->child_7C4;
                euler_rotation_basis(child->rot_rows[0],child->rot);
            }
            refresh_moby_spatial_bounds_from_basis(state->child_7C4);
        }
    }
    if(object && object->state!=MOBY_FREE && object->state!=MOBY_DELETED && object->state>=2) {
        if(state->cable_state==0 && state->child_7C8) {
            extermibot_beam_update_pal(object);
            gfx_add_draw_callback_third(DrawPairedBranchingRibbonEffects,object);
        }
        if(object->in_view)
            gfx_add_draw_callback_third(extermibot_update_linked_parts,object);
        if(!state->target_7C0) {
            moby_transform_joint_to_world(object,0,position);
            if(math_random_int_below(20)==0)
                part_spawn_small_spark_smoke_pal(position,math_random_int_range(10,15));
            gfx_add_draw_callback_third(part_spawn_glow_flash,object);
        }
    }
    if(object->in_view && fast_vec_dist(object->position,g_camera_l18.pos)<24.0f) {
        moby_update_ground_check(object);
        object->shadow_range=22;
    }
    {
        Moby *child=state->child_7C4;
        state->walk_mode=0;
        if(child)
            value_set_and_smooth_pal(child, (float *)(&state->child_turn), 5, 1, 2.5f);
    }
}
