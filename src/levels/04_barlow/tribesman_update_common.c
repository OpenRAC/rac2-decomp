#include "common.h"
#include "pvars/barlow_tribesman.h"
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
    BarlowTribesmanVars *data = object->pvars;
    int result;

    u8 position[16] __attribute__((aligned(16)));
    if (object->state == 0) {
        data->blocks.move = ((u8 *)&data->move.radius);
        object->position[2] = coll_probe_ground_height_below(object->position,0,0.5f);
        if (data->is_rider) { object->flags |= 0x41; object->collision=0; }
        if (data->unk_548) {
            data->collision = path_build_route_nodes(object,data->route,data->route_nodes,16);
            STUB_printf(g_str_tribesman_debug_format,data->collision);
        }
        if (data->margin==0.0f) data->margin=0.01745329424738884f*math_random_signed_float_range(15.0f,25.0f);
        else data->margin*=0.01745329424738884f;
        if (data->unk_2B4) data->margin=math_random_signed_float_range(5.0f,30.0f)*0.01745329424738884f;
        if (math_random_int_below(2)==1) { object->flags|=0x8000; moby_set_flag_bit(object,1); }
        data->info.look_range=FloatToInt(20.0f);
        data->info.look_height=FloatToInt(14.0f);
        data->reaction.state=25; data->reaction.behavior=4;
        data->reaction.small_anim=21; data->reaction.big_anim=16; data->reaction.death_anim=18; data->reaction.tumble_anim=19;
        data->reaction.speed=0.20000001788139343f; data->reaction.rise_speed=0.125f;
        data->reaction.gravity=0.0055555556900799274f; data->reaction.fall_gravity=0.009722222574055195f; data->reaction.drag=0.004166666883975267f;
        data->reaction.small_top_time=5; data->reaction.small_land_time=10; data->reaction.big_top_time=8; data->reaction.big_land_time=15; data->reaction.death_top_time=6; data->reaction.death_land_time=11;
        data->reaction.special_damage=1.0f; data->reaction.small_hit=0.18000000715255737f; data->move.body_turns[0]=&data->joint_turn;
        data->reaction.radius=0.75f; data->reaction.height=0.75f; data->reaction.bounce=0.4f;
        data->move.radius=0.75f; data->move.clearance=0.75f; data->move.max_step_up=0.4f; data->move.max_step_down=0.4f;
        if (data->unk_2B4) { data->move.max_step_up=0.6f; data->move.max_step_down=0.6f; }
        if (data->area!=-1) data->move.area_path=data->area;
        data->move.max_slope=0.9599311947822571f; data->move.walk_angle=1.4835299849510193f;
        data->move.gravity=0.0013888889225199819f; data->move.arrive_distance=1.5f;
        moby_set_controller_speed_limits(object,0.0016666667060926557f,0.05000000447034836f,0.0011635529808693528f,0.10471977293491364f);
        if (data->is_rider) { data->move.max_step_up=0.7f; data->move.max_slope=1.3089970350265503f; data->move.max_step_down=0.7f; }
        data->info.weight=3; data->info.unk_09=1; data->info.aim_height=0.75f; data->touch_damage=data->info.damage; data->info.morph=1;
        if (data->can_attack) {
            moby_set_state(object,1,5);
            if (data->partner!=-1) {
                u8 *other=g_moby_l04_pool+(data->partner<<8);
                data->linked=other;
                qcopy(object->position,other+0x10); qcopy(object->rot,other+0xF0);
                object->collision=0; object->flags&=0xAFFF;
                *(u8 **)(*(u8 **)(data->linked + 0x68) + 0x2AC)=object;
                data->child_290=CreateMoby(0x911 /* moby class 2321 */);
                if (!(u8 *)data->child_290) return 1;
                ((u8 *)data->child_290)[0x30]=object->update_dist; ((u8 *)data->child_290)[0x31]=0;
                func_002A0F48((u8 *)data->child_290);
                { Moby *child=(u8 *)data->child_290; qcopy(child->position,object->position); child->position[2]+=0.75f; }
                data->child_288=CreateMoby(0xFF9 /* moby class 4089 */);
                if (!(u8 *)data->child_288) return 1;
                ((u8 *)data->child_288)[0x30]=object->update_dist; data->child_288->draw_dist=(u16)object->draw_dist;
                ((u8 *)data->child_288)[0x31]=1; data->child_288->light=object->light;
                func_002A0F48((u8 *)data->child_288); moby_copy_joint_transform_to_object(object,(u8 *)data->child_288,1,0);
                data->damage_taken=0;
            } else {
                STUB_printf(g_str_tribesman_update); data->can_attack=0; moby_set_state(object,4,0); return 1;
            }
        } else {
            moby_set_state(object,4,0);
            if (object->next_seq!=10) anim_start_blended(object,10,0,0);
            if (data->seat==1) {
                data->mount=g_moby_l04_pool+(data->mount_index<<8); moby_set_state(object,5,0);
                if (object->next_seq!=28) anim_start_blended(object,28,0,0);
            } else if (data->seat==2) {
                data->mount=g_moby_l04_pool+(data->mount_index<<8); moby_set_state(object,5,0);
                if (object->next_seq!=30) anim_start_blended(object,30,5,0);
            } else if (data->seat==3) {
                data->mount=g_moby_l04_pool+(data->mount_index<<8); moby_set_state(object,5,0);
                if (object->next_seq!=30) anim_start_blended(object,30,0,0);
            }
            data->child_2AC=CreateMoby(0x9AC /* moby class 2476 */);
            if (!(u8 *)data->child_2AC) return 1;
            ((u8 *)data->child_2AC)[0x30]=object->update_dist; data->child_2AC->draw_dist=(u16)object->draw_dist;
            ((u8 *)data->child_2AC)[0x31]=1; data->child_2AC->light=object->light;
            func_002A0F48((u8 *)data->child_2AC); data->child_2AC->collision=0;
            moby_copy_joint_transform_to_object(object,(u8 *)data->child_2AC,3,0);
        }
        qcopy(data->wander,object->position);
        data->body_scale=1.0f; data->effect_size=data->target_effect_size; data->effect_frames=10.0f;
        data->timer=math_random_int_range(120,700);
    }
        if (object->in_view && fast_vec_dist(object->position,g_camera_l04_position)<24.0f) { moby_update_ground_check(object); object->shadow_range=22; }
    if (data->info.morph==2) { linked_children_free(object); return 1; }
    if ((u8 *)data->child_2AC) moby_copy_joint_transform_to_object(object,(u8 *)data->child_2AC,3,0);
    if (data->info.health<=1.0f) {
        if ((u8 *)data->child_2AC) {
            part_spawn_explosion_with_sparks(object,data->child_2AC->position,-1,0.5f,3.0f);
            DeleteMoby((u8 *)data->child_2AC); data->child_2AC=0;
        }
        data->damage_taken=0;
    }
    if (data->move.blocked_frames>=16 && object->behavior==2) {
        data->margin=math_random_signed_float_range(15.0f,25.0f)*0.01745329424738884f; data->move.blocked_frames=0;
        if (object->next_seq!=11) anim_start_blended(object,11,0,10);
        moby_set_state(object,17,-1);
    }
    result=moby_apply_damage_to_object(object,&data->reaction.fade.timer,data->damage_taken);
    if (result) {

        if (object->anim_speed!=1.0f) object->anim_speed=1.0f;
        if (data->damage_taken) { moby_transform_joint_to_world(object,3,position); part_l04_spawn_spinning_pairs(position,8); }
        if (result==4) PlayMobySound(24,0,object);
        data->damage_taken=0; data->fade.color[0]=210; gfx_start_color_fade(object,(u8 *)data+0x50); tribesman_flag_group(object);
        if ((unsigned)(result-4)<2 && g_tribesman_group_limit>=object->group && moby_count_group_not_in_state(object->group,-1)>=2) {
            u16 *ids=g_moby_l04_group_lists[object->group];
            do {
                u8 *other=*(u8 **)((g_moby_l04_pool+((*ids&0x7FFF)<<8)) + 0x68);
                if (!*(int *)(other + 0x2A4)) { *(int *)(other + 0x2A4)=1; break; }
            } while ((s16)*ids++>=0);
        }
    }
    { Moby *oldTarget; u8 *stateTimer=&data->zone_target;
        data->zone=hero_check_distance_zones(object,stateTimer,data->zone_distance,data->zone_distance_2,0,data->near_distance,data->far_distance);
        data->sees_near=weapon_select_aim_target(object,data->near_target,data->near_distance,10.0f,0,0);
        oldTarget=(u8 *)data->aim.moby;
        data->sees_far=weapon_select_aim_target(object,data->far_target,data->far_distance,10.0f,0,0);
        if (oldTarget!=g_hero.moby && (u8 *)data->aim.moby==g_hero.moby) {
            data->aim.moby=oldTarget; *(VecQuad *)data->aim.position=*(VecQuad *)oldTarget->position;
        }
    }
    if (object->behavior!=4) {
        float floor=coll_probe_ground_height_below(object->position,0,0.5f);
        object->position[2]-=0.31333333253860474f;
        if (object->position[2]<floor) object->position[2]=floor;
    }
    if (object->position[2]<40.0f) {
        SetDeathBits(object,0,3);
        if ((u8 *)data->child_288) { DeleteMoby((u8 *)data->child_288); data->child_288=0; }
        if ((u8 *)data->child_2AC) {
            part_spawn_explosion_with_sparks(object,data->child_2AC->position,-1,0.5f,3.0f);
            DeleteMoby((u8 *)data->child_2AC); data->child_2AC=0;
        }
        return 1;
    }
    return 0;
}
