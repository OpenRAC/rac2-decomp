#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "pvars/extermibot.h"
extern void moby_copy_joint_transform_to_object(void *,void *,int,int);
extern void func_PAL_002A0F68(void *);
extern void func_002A0F48(void *);
extern void euler_rotation_basis(void *,void *);
extern void func_002A10E8(void *);
extern void extermibot_beam_update_pal(void *);
extern void DrawPairedBranchingRibbonEffects(void *);
extern void extermibot_update_linked_parts(void *);
extern void part_spawn_glow_flash(void *);
extern void gfx_add_draw_callback_third(void (*)(void *),void *);
extern int math_random_int_below(int);
extern int math_random_int_range(int,int);
extern void part_spawn_small_spark_smoke_pal(void *,int);
extern float fast_vec_dist(void *,void *);
extern float g_camera_l18_position[];
extern void moby_update_ground_check(void *);
extern void value_set_and_smooth_pal(void *,float *,float,int,int);

/* Updates the Extermibot every frame: counts time, keeps the torso and beam parts attached to the body, draws its electric beam, and puffs smoke when the torso is gone. (PAL version) */
void extermibot_update_parts_pal(Moby *object)
{
    float position[4] __attribute__((aligned(16)));
    ExtermibotVars *state=object->pvars;
    if(object->state_time<0xFFFF)
        ++object->state_time;
    if(state->unk_804<0x7FFF)
        ++(unsigned short)state->unk_804;
    if((void *)state->target_7C0) {
        moby_transform_joint_to_world(object,0,position);
        {
            Moby *child=(void *)state->target_7C0;
            qcopy(child->position,position);
            child->anim_speed=object->anim_speed;
        }
        if((void *)state->child_7C8)
            moby_copy_joint_transform_to_object((void *)state->target_7C0,(void *)state->child_7C8,2,0);
        if((void *)state->child_7C4) {
            *(float *)(((unsigned char *)(void *)state->child_7C4)+0x48)=object->anim_speed;
            moby_transform_joint_to_world((void *)state->target_7C0,0,position);
            {
                unsigned char *child=(void *)state->child_7C4;
                qcopy(child+0x10,position);
                qcopy(child+0xF0,((unsigned char *)(void *)state->target_7C0)+0xF0);
                func_PAL_002A0F68(child);
            }
            func_002A0F48((void *)state->child_7C4);
            {
                unsigned char *child=(void *)state->child_7C4;
                euler_rotation_basis(child+0xC0,child+0xF0);
            }
            func_002A10E8((void *)state->child_7C4);
        }
    }
    if(object && object->state!=MOBY_FREE && object->state!=MOBY_DELETED && object->state>=2) {
        if(state->unk_7FC==0 && (void *)state->child_7C8) {
            extermibot_beam_update_pal(object);
            gfx_add_draw_callback_third(DrawPairedBranchingRibbonEffects,object);
        }
        if(object->in_view)
            gfx_add_draw_callback_third(extermibot_update_linked_parts,object);
        if(!(void *)state->target_7C0) {
            moby_transform_joint_to_world(object,0,position);
            if(math_random_int_below(20)==0)
                part_spawn_small_spark_smoke_pal(position,math_random_int_range(10,15));
            gfx_add_draw_callback_third(part_spawn_glow_flash,object);
        }
    }
    if(object->in_view && fast_vec_dist(object->position,g_camera_l18_position)<24.0f) {
        moby_update_ground_check(object);
        object->shadow_range=22;
    }
    {
        void *child=(void *)state->child_7C4;
        state->unk_808=0;
        if(child)
            value_set_and_smooth_pal(child,(float *)((unsigned char *)state+0x810),2.5f,5,1);
    }
}
