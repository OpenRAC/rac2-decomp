#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
extern u8 *g_moby_l04_pool;
extern u16 *g_moby_l04_group_lists[] NOT_SDA;
extern u8 g_str_tribesman_debug_format[] NOT_SDA, g_str_tribesman_update[] NOT_SDA, g_camera_l04_position[] NOT_SDA;
extern int g_tribesman_group_limit;
extern float coll_probe_ground_height_below(void *, int, float);
extern int path_build_route_nodes(void *, int, void *, int);
extern void STUB_printf(void *, ...);
extern float math_random_signed_float_range(float, float);
extern int math_random_int_below(int), FloatToInt(float), math_random_int_range(int,int);
extern void moby_set_flag_bit(void *, int), moby_set_controller_speed_limits(void *,float,float,float,float);
extern void moby_set_state(void *,int,int), anim_start_blended(void *,int,int,int);
extern void func_002A0F48(void *), moby_copy_joint_transform_to_object(void *,void *,int,int),DeleteMoby(void *);
extern float fast_vec_dist(void *,void *);
extern void moby_update_ground_check(void *),linked_children_free(void *),part_spawn_explosion_with_sparks(void *,void *,int,float,float);
extern int moby_apply_damage_to_object(void *,void *,int);
extern void part_l04_spawn_spinning_pairs(void *,int);
extern int PlayMobySound(int,int,void *);
extern void gfx_start_color_fade(void *,void *),tribesman_flag_group(void *),SetDeathBits(void *,int,int);
extern int moby_count_group_not_in_state(int,int),hero_check_distance_zones(void *,void *,int,int,int,float,float);
extern int weapon_select_aim_target(void *,void *,float,float,int,int);
/* Shared enemy update for the Tribesman: sets up its stats and linked parts on the first frame, then handles hits, targeting and falling. Returns 1 when the object should be removed. */
int tribesman_update_common(Moby *object) {
    u8 *data = object->pvars;
    int result;

    u8 position[16] __attribute__((aligned(16)));
    if (object->state == 0) {
        *(u8 **)(data + 0x18) = data+0x140;
        object->position[2] = coll_probe_ground_height_below(object->position,0,0.5f);
        if (*(int *)(data + 0x560)) { object->flags |= 0x41; object->collision=0; }
        if (*(int *)(data + 0x548)) {
            *(int *)(data + 0x540) = path_build_route_nodes(object,*(int *)(data + 0x544),data+0x340,16);
            STUB_printf(g_str_tribesman_debug_format,*(int *)(data + 0x540));
        }
        if (*(float *)(data + 0x2A8)==0.0f) *(float *)(data + 0x2A8)=0.01745329424738884f*math_random_signed_float_range(15.0f,25.0f);
        else *(float *)(data + 0x2A8)*=0.01745329424738884f;
        if (*(int *)(data + 0x2B4)) *(float *)(data + 0x2A8)=math_random_signed_float_range(5.0f,30.0f)*0.01745329424738884f;
        if (math_random_int_below(2)==1) { object->flags|=0x8000; moby_set_flag_bit(object,1); }
        data[0x48]=FloatToInt(20.0f);
        data[0x4A]=FloatToInt(14.0f);
        data[0x70]=25; *(int *)(data + 0xA8)=4;
        data[0x71]=21; data[0x72]=16; data[0x76]=18; data[0x77]=19;
        *(float *)(data + 0x7C)=0.20000001788139343f; *(float *)(data + 0x80)=0.125f;
        *(float *)(data + 0x84)=0.0055555556900799274f; *(float *)(data + 0x88)=0.009722222574055195f; *(float *)(data + 0x8C)=0.004166666883975267f;
        data[0xCC]=5; data[0xCD]=10; data[0xCE]=8; data[0xCF]=15; data[0xD2]=6; data[0xD3]=11;
        *(float *)(data + 0x10C)=1.0f; *(float *)(data + 0xB8)=0.18000000715255737f; *(u8 **)(data + 0x188)=data+0x2C0;
        *(float *)(data + 0x90)=0.75f; *(float *)(data + 0x94)=0.75f; *(float *)(data + 0x9C)=0.4f;
        *(float *)(data + 0x140)=0.75f; *(float *)(data + 0x144)=0.75f; *(float *)(data + 0x148)=0.4f; *(float *)(data + 0x14C)=0.4f;
        if (*(int *)(data + 0x2B4)) { *(float *)(data + 0x148)=0.6f; *(float *)(data + 0x14C)=0.6f; }
        if (*(int *)(data + 0x2B8)!=-1) *(int *)(data + 0x17C)=*(int *)(data + 0x2B8);
        *(float *)(data + 0x150)=0.9599311947822571f; *(float *)(data + 0x170)=1.4835299849510193f;
        *(float *)(data + 0x16C)=0.0013888889225199819f; *(float *)(data + 0x174)=1.5f;
        moby_set_controller_speed_limits(object,0.0016666667060926557f,0.05000000447034836f,0.0011635529808693528f,0.10471977293491364f);
        if (*(int *)(data + 0x560)) { *(float *)(data + 0x148)=0.7f; *(float *)(data + 0x150)=1.3089970350265503f; *(float *)(data + 0x14C)=0.7f; }
        data[0x28]=3; data[0x29]=1; *(float *)(data + 0x30)=0.75f; *(float *)(data + 0x2BC)=data[0x34]; data[0x2E]=1;
        if (*(int *)(data + 0x27C)) {
            moby_set_state(object,1,5);
            if (*(int *)(data + 0x280)!=-1) {
                u8 *other=g_moby_l04_pool+(*(int *)(data + 0x280)<<8);
                *(u8 **)(data + 0x284)=other;
                qcopy(object->position,other+0x10); qcopy(object->rot,other+0xF0);
                object->collision=0; object->flags&=0xAFFF;
                *(u8 **)(*(u8 **)(*(u8 **)(data + 0x284) + 0x68) + 0x2AC)=object;
                *(u8 **)(data + 0x290)=CreateMoby(0x911 /* moby class 2321 */);
                if (!*(u8 **)(data + 0x290)) return 1;
                (*(u8 **)(data + 0x290))[0x30]=object->update_dist; (*(u8 **)(data + 0x290))[0x31]=0;
                func_002A0F48(*(u8 **)(data + 0x290));
                { u8 *child=*(u8 **)(data + 0x290); qcopy(child+0x10,object->position); *(float *)(child + 0x18)+=0.75f; }
                *(u8 **)(data + 0x288)=CreateMoby(0xFF9 /* moby class 4089 */);
                if (!*(u8 **)(data + 0x288)) return 1;
                (*(u8 **)(data + 0x288))[0x30]=object->update_dist; *(u16 *)(*(u8 **)(data + 0x288) + 0x32)=(u16)object->draw_dist;
                (*(u8 **)(data + 0x288))[0x31]=1; *(u64 *)(*(u8 **)(data + 0x288)+0x38)=object->light;
                func_002A0F48(*(u8 **)(data + 0x288)); moby_copy_joint_transform_to_object(object,*(u8 **)(data + 0x288),1,0);
                *(int *)(data + 0x2A0)=0;
            } else {
                STUB_printf(g_str_tribesman_update); *(int *)(data + 0x27C)=0; moby_set_state(object,4,0); return 1;
            }
        } else {
            moby_set_state(object,4,0);
            if (object->next_seq!=10) anim_start_blended(object,10,0,0);
            if (*(int *)(data + 0x564)==1) {
                *(u8 **)(data + 0x56C)=g_moby_l04_pool+(*(int *)(data + 0x568)<<8); moby_set_state(object,5,0);
                if (object->next_seq!=28) anim_start_blended(object,28,0,0);
            } else if (*(int *)(data + 0x564)==2) {
                *(u8 **)(data + 0x56C)=g_moby_l04_pool+(*(int *)(data + 0x568)<<8); moby_set_state(object,5,0);
                if (object->next_seq!=30) anim_start_blended(object,30,5,0);
            } else if (*(int *)(data + 0x564)==3) {
                *(u8 **)(data + 0x56C)=g_moby_l04_pool+(*(int *)(data + 0x568)<<8); moby_set_state(object,5,0);
                if (object->next_seq!=30) anim_start_blended(object,30,0,0);
            }
            *(u8 **)(data + 0x2AC)=CreateMoby(0x9AC /* moby class 2476 */);
            if (!*(u8 **)(data + 0x2AC)) return 1;
            (*(u8 **)(data + 0x2AC))[0x30]=object->update_dist; *(u16 *)(*(u8 **)(data + 0x2AC) + 0x32)=(u16)object->draw_dist;
            (*(u8 **)(data + 0x2AC))[0x31]=1; *(u64 *)(*(u8 **)(data + 0x2AC)+0x38)=object->light;
            func_002A0F48(*(u8 **)(data + 0x2AC)); *(int *)(*(u8 **)(data + 0x2AC) + 0x98)=0;
            moby_copy_joint_transform_to_object(object,*(u8 **)(data + 0x2AC),3,0);
        }
        qcopy(data+0x110,object->position);
        *(float *)(data + 0x120)=1.0f; *(float *)(data + 0x12C)=*(float *)(data + 0x298); *(float *)(data + 0x130)=10.0f;
        *(int *)(data + 0x294)=math_random_int_range(120,700);
    }
        if (object->in_view && fast_vec_dist(object->position,g_camera_l04_position)<24.0f) { moby_update_ground_check(object); object->shadow_range=22; }
    if (data[0x2E]==2) { linked_children_free(object); return 1; }
    if (*(u8 **)(data + 0x2AC)) moby_copy_joint_transform_to_object(object,*(u8 **)(data + 0x2AC),3,0);
    if (*(float *)(data + 0x20)<=1.0f) {
        if (*(u8 **)(data + 0x2AC)) {
            part_spawn_explosion_with_sparks(object,*(u8 **)(data + 0x2AC)+0x10,-1,0.5f,3.0f);
            DeleteMoby(*(u8 **)(data + 0x2AC)); *(u8 **)(data + 0x2AC)=0;
        }
        *(int *)(data + 0x2A0)=0;
    }
    if (*(int *)(data + 0x1C0)>=16 && object->behavior==2) {
        *(float *)(data + 0x2A8)=math_random_signed_float_range(15.0f,25.0f)*0.01745329424738884f; *(int *)(data + 0x1C0)=0;
        if (object->next_seq!=11) anim_start_blended(object,11,0,10);
        moby_set_state(object,17,-1);
    }
    result=moby_apply_damage_to_object(object,data+0x60,*(int *)(data + 0x2A0));
    if (result) {

        if (object->anim_speed!=1.0f) object->anim_speed=1.0f;
        if (*(int *)(data + 0x2A0)) { moby_transform_joint_to_world(object,3,position); part_l04_spawn_spinning_pairs(position,8); }
        if (result==4) PlayMobySound(24,0,object);
        *(int *)(data + 0x2A0)=0; data[0x57]=210; gfx_start_color_fade(object,data+0x50); tribesman_flag_group(object);
        if ((unsigned)(result-4)<2 && g_tribesman_group_limit>=object->group && moby_count_group_not_in_state(object->group,-1)>=2) {
            u16 *ids=g_moby_l04_group_lists[object->group];
            do {
                u8 *other=*(u8 **)((g_moby_l04_pool+((*ids&0x7FFF)<<8)) + 0x68);
                if (!*(int *)(other + 0x2A4)) { *(int *)(other + 0x2A4)=1; break; }
            } while ((s16)*ids++>=0);
        }
    }
    { u8 *oldTarget; u8 *stateTimer=data+0x278;
        *(u16 *)(data + 0x274)=hero_check_distance_zones(object,stateTimer,*(int *)(data + 0x260),*(int *)(data + 0x264),0,*(float *)(data + 0x268),*(float *)(data + 0x26C));
        *(int *)(data + 0x258)=weapon_select_aim_target(object,*(u8 **)(data + 0x250),*(float *)(data + 0x268),10.0f,0,0);
        oldTarget=*(u8 **)(data + 0x240);
        *(int *)(data + 0x25C)=weapon_select_aim_target(object,*(u8 **)(data + 0x254),*(float *)(data + 0x26C),10.0f,0,0);
        if (oldTarget!=g_hero.moby && *(u8 **)(data + 0x240)==g_hero.moby) {
            *(u8 **)(data + 0x240)=oldTarget; *(VecQuad *)(data+0x230)=*(VecQuad *)(oldTarget+0x10);
        }
    }
    if (object->behavior!=4) {
        float floor=coll_probe_ground_height_below(object->position,0,0.5f);
        object->position[2]-=0.31333333253860474f;
        if (object->position[2]<floor) object->position[2]=floor;
    }
    if (object->position[2]<40.0f) {
        SetDeathBits(object,0,3);
        if (*(u8 **)(data + 0x288)) { DeleteMoby(*(u8 **)(data + 0x288)); *(u8 **)(data + 0x288)=0; }
        if (*(u8 **)(data + 0x2AC)) {
            part_spawn_explosion_with_sparks(object,*(u8 **)(data + 0x2AC)+0x10,-1,0.5f,3.0f);
            DeleteMoby(*(u8 **)(data + 0x2AC)); *(u8 **)(data + 0x2AC)=0;
        }
        return 1;
    }
    return 0;
}
