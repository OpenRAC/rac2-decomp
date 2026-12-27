#include "common.h"
#include "moby_classes.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/gameplay.h"


#include "pvars/barlow_tribesman.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
extern Moby *g_moby_pool_start_l04;
extern u16 *g_moby_group_lists_l04[] NOT_SDA;
extern u8 g_str_tribesman_debug_format[] NOT_SDA, g_str_tribesman_update[] NOT_SDA, g_camera_eye_l04[] NOT_SDA;
extern int g_moby_group_count_l04;
extern void STUB_printf(void *, ...);
extern void moby_switch(void *, int), moby_set_controller_speed_limits(void *,float,float,float,float);
extern void moby_set_state(void *,int,int), anim_start_blended_pal(void *,int,int,int);
extern void refresh_moby_spatial_bounds(void *), moby_copy_joint_transform_to_object(void *,void *,int,int),DeleteMoby(void *);
extern void moby_update_ground_check(void *),linked_children_free(void *),part_spawn_explosion_with_sparks_pal(void *,void *,int,float,float);
extern int moby_apply_damage_to_object_pal(void *,void *,int);
extern void part_spawn_spinning_pairs_l04_pal(void *,int);
extern void gfx_start_color_fade_pal(void *,void *),tribesman_flag_group(void *),SetDeathBits_pal(void *,int,int);
extern int moby_count_group_not_in_state(int,int),hero_check_distance_zones(void *,void *,int,int,int,float,float);
extern int weapon_select_aim_target(void *,void *,float,float,int,int);

/* Shared enemy update for the Tribesman: sets up its stats and linked parts on the first frame, then handles hits, targeting and falling. Returns 1 when the moby should be removed (PAL). */
int tribesman_update_common_pal(Moby *object) {
    BarlowTribesmanVars *data = object->pvars;
    int result;

    u8 position[16] __attribute__((aligned(16)));
    if (object->state == 0) {
        data->blocks.move = ((u8 *)&data->move.radius);
        object->position[2] = coll_probe_ground_height_below(object->position,0,0.5f);
        if (data->is_rider) { object->flags |= MOBY_HIDDEN | MOBY_NO_ANIM; object->collision=0; }
        if (data->uses_route) {
            data->collision = path_build_route_nodes(object,data->route,data->route_nodes,16);
            STUB_printf(g_str_tribesman_debug_format,data->collision);
        }
        if (data->margin==0.0f) data->margin=DEG(1)*math_random_signed_float_range(15.0f,25.0f);
        else data->margin*=DEG(1);
        if (data->unk_2B4) data->margin=math_random_signed_float_range(5.0f,30.0f)*DEG(1);
        if (math_random_int_below(2)==1) { object->flags|=MOBY_MIRRORED; moby_switch(object,1); }
        data->info.look_range=FloatToInt(20.0f);
        data->info.look_height=FloatToInt(14.0f);
        data->reaction.state=25; data->reaction.behavior=4;
        data->reaction.small_anim=21; data->reaction.big_anim=16; data->reaction.death_anim=18; data->reaction.tumble_anim=19;
        data->reaction.speed=0.24000001f; data->reaction.rise_speed=0.15f;
        data->reaction.gravity=0.008f; data->reaction.fall_gravity=0.014f; data->reaction.drag=0.006f;
        data->reaction.small_top_time=5; data->reaction.small_land_time=10; data->reaction.big_top_time=8; data->reaction.big_land_time=15; data->reaction.death_top_time=6; data->reaction.death_land_time=11;
        data->reaction.special_damage=1.0f; data->reaction.small_hit=0.18f; data->move.body_turns[0]=&data->joint_turn;
        data->reaction.radius=0.75f; data->reaction.height=0.75f; data->reaction.bounce=0.4f;
        data->move.radius=0.75f; data->move.clearance=0.75f; data->move.max_step_up=0.4f; data->move.max_step_down=0.4f;
        if (data->unk_2B4) { data->move.max_step_up=0.6f; data->move.max_step_down=0.6f; }
        if (data->area!=-1) data->move.area_path=data->area;
        data->move.max_slope=DEG(55); data->move.walk_angle=DEG(85);
        data->move.gravity=0.002f; data->move.arrive_distance=1.5f;
        moby_set_controller_speed_limits(object,0.0024f,0.060000002f,PAL_ACCEL(DEG_PER_SEC(4)),PAL_SPEED(PER_SEC(DEG(360))));
        if (data->is_rider) { data->move.max_step_up=0.7f; data->move.max_slope=DEG(75); data->move.max_step_down=0.7f; }
        data->info.weight=3; data->info.is_living=1; data->info.aim_height=0.75f; data->touch_damage=data->info.damage; data->info.morph=1;
        if (data->can_attack) {
            moby_set_state(object,BARLOW_TRIBESMAN_SITS,BARLOW_TRIBESMAN_RIDES);
            if (data->partner!=-1) {
                Moby *other=&g_moby_pool_start_l04[data->partner];
                data->linked=(unsigned char *)other;
                qcopy(object->position,other->position); qcopy(object->rot,other->rot);
                object->collision=0; object->flags&=0xAFFF;
                ((BarlowTribesmanVars *)data->linked->pvars)->child_2AC=object;
                data->child_290=CreateMoby(MOBY_CLASS_TRIBESMAN_RIDER_OBJECT);
                if (!data->child_290) return 1;
                ((u8 *)data->child_290)[0x30]=object->update_dist; ((u8 *)data->child_290)[0x31]=0;
                refresh_moby_spatial_bounds(data->child_290);
                { Moby *child=(u8 *)data->child_290; qcopy(child->position,object->position); child->position[2]+=0.75f; }
                data->child_288=CreateMoby(MOBY_CLASS_TRIBESMAN_RIDER_PART);
                if (!data->child_288) return 1;
                ((u8 *)data->child_288)[0x30]=object->update_dist; data->child_288->draw_dist=(u16)object->draw_dist;
                ((u8 *)data->child_288)[0x31]=1; data->child_288->light=object->light;
                refresh_moby_spatial_bounds(data->child_288); moby_copy_joint_transform_to_object(object,data->child_288,1,0);
                data->damage_taken=0;
            } else {
                STUB_printf(g_str_tribesman_update); data->can_attack=0; moby_set_state(object,BARLOW_TRIBESMAN_ROAMS,BARLOW_TRIBESMAN_IS_CALM); return 1;
            }
        } else {
            moby_set_state(object,BARLOW_TRIBESMAN_ROAMS,BARLOW_TRIBESMAN_IS_CALM);
            if (object->next_seq!=10) anim_start_blended_pal(object,10,0,0);
            if (data->seat==1) {
                data->mount=&g_moby_pool_start_l04[data->mount_index]; moby_set_state(object,BARLOW_TRIBESMAN_TALKS,BARLOW_TRIBESMAN_IS_CALM);
                if (object->next_seq!=28) anim_start_blended_pal(object,28,0,0);
            } else if (data->seat==2) {
                data->mount=&g_moby_pool_start_l04[data->mount_index]; moby_set_state(object,BARLOW_TRIBESMAN_TALKS,BARLOW_TRIBESMAN_IS_CALM);
                if (object->next_seq!=30) anim_start_blended_pal(object,30,5,0);
            } else if (data->seat==3) {
                data->mount=&g_moby_pool_start_l04[data->mount_index]; moby_set_state(object,BARLOW_TRIBESMAN_TALKS,BARLOW_TRIBESMAN_IS_CALM);
                if (object->next_seq!=30) anim_start_blended_pal(object,30,0,0);
            }
            data->child_2AC=CreateMoby(MOBY_CLASS_TRIBESMAN_HELD_OBJECT);
            if (!data->child_2AC) return 1;
            ((u8 *)data->child_2AC)[0x30]=object->update_dist; data->child_2AC->draw_dist=(u16)object->draw_dist;
            ((u8 *)data->child_2AC)[0x31]=1; data->child_2AC->light=object->light;
            refresh_moby_spatial_bounds(data->child_2AC); data->child_2AC->collision=0;
            moby_copy_joint_transform_to_object(object,data->child_2AC,3,0);
        }
        qcopy(data->wander,object->position);
        data->body_scale=1.0f; data->effect_size=data->target_effect_size; data->effect_frames=10.0f;
        data->timer=math_random_int_range(100,583);
    }
        if (object->in_view && fast_vec_dist(object->position,g_camera_eye_l04)<24.0f) { moby_update_ground_check(object); object->shadow_range=22; }
    if (data->info.morph==2) { linked_children_free(object); return 1; }
    if (data->child_2AC) moby_copy_joint_transform_to_object(object,data->child_2AC,3,0);
    if (data->info.health<=1.0f) {
        if (data->child_2AC) {
            part_spawn_explosion_with_sparks_pal(object,data->child_2AC->position,-1,0.5f,3.0f);
            DeleteMoby(data->child_2AC); data->child_2AC=0;
        }
        data->damage_taken=0;
    }
    if (data->move.blocked_frames>=16 && object->behavior==BARLOW_TRIBESMAN_FIGHTS) {
        data->margin=math_random_signed_float_range(15.0f,25.0f)*DEG(1); data->move.blocked_frames=0;
        if (object->next_seq!=11) anim_start_blended_pal(object,11,0,8);
        moby_set_state(object,BARLOW_TRIBESMAN_TAUNTS,-1);
    }
    result=moby_apply_damage_to_object_pal(object,&data->reaction.fade.timer,data->damage_taken);
    if (result) {

        if (object->anim_speed!=1.0f) object->anim_speed=1.0f;
        if (data->damage_taken) { moby_transform_joint_to_world(object,3,position); part_spawn_spinning_pairs_l04_pal(position,8); }
        if (result==4) PlayMobySound(24,0,object);
        data->damage_taken=0; data->fade.color[0]=210; gfx_start_color_fade_pal(object,&data->fade); tribesman_flag_group(object);
        if ((unsigned)(result-4)<2 && g_moby_group_count_l04>=object->group && moby_count_group_not_in_state(object->group,-1)>=2) {
            u16 *ids=g_moby_group_lists_l04[object->group];
            do {
                u8 *other=*(u8 **)(((u8 *)g_moby_pool_start_l04+((*ids&0x7FFF)<<8)) + 0x68);
                if (!*(int *)(other + 0x2A4)) { *(int *)(other + 0x2A4)=1; break; }
            } while ((s16)*ids++>=0);
        }
    }
    { Moby *old_target; u8 *state_timer=&data->zone_target;
        data->zone=hero_check_distance_zones(object,state_timer,data->zone_distance,data->zone_distance_2,0,data->near_distance,data->far_distance);
        data->sees_near=weapon_select_aim_target(object,data->near_target,data->near_distance,10.0f,0,0);
        old_target=(u8 *)data->aim.moby;
        data->sees_far=weapon_select_aim_target(object,data->far_target,data->far_distance,10.0f,0,0);
        if (old_target!=g_hero.moby && (u8 *)data->aim.moby==g_hero.moby) {
            data->aim.moby=old_target; vec_copy(data->aim.position, old_target->position);
        }
    }
    if (object->behavior!=BARLOW_TRIBESMAN_WAS_HIT) {
        float floor=coll_probe_ground_height_below(object->position,0,0.5f);
        object->position[2]-=PAL_SPEED(0.31333333f);
        if (object->position[2]<floor) object->position[2]=floor;
    }
    if (object->position[2]<40.0f) {
        SetDeathBits_pal(object,0,3);
        if (data->child_288) { DeleteMoby(data->child_288); data->child_288=0; }
        if (data->child_2AC) {
            part_spawn_explosion_with_sparks_pal(object,data->child_2AC->position,-1,0.5f,3.0f);
            DeleteMoby(data->child_2AC); data->child_2AC=0;
        }
        return 1;
    }
    return 0;
}
