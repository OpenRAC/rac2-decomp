#include "include_asm.h"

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
extern void moby_set_state(void *,int,int), anim_start_blended_pal(void *,int,int,int);
extern void func_002A0F48(void *), moby_copy_joint_transform_to_object(void *,void *,int,int),DeleteMoby(void *);
extern float fast_vec_dist(void *,void *);
extern void moby_update_ground_check(void *),linked_children_free(void *),part_spawn_explosion_with_sparks_pal(void *,void *,int,float,float);
extern int moby_apply_damage_to_object_pal(void *,void *,int);
extern void part_l04_spawn_spinning_pairs_pal(void *,int);
extern int PlayMobySound(int,int,void *);
extern void gfx_start_color_fade_pal(void *,void *),tribesman_flag_group(void *),SetDeathBits_pal(void *,int,int);
extern int moby_count_group_not_in_state(int,int),hero_check_distance_zones(void *,void *,int,int,int,float,float);
extern int weapon_select_aim_target(void *,void *,float,float,int,int);

/* Shared enemy update for the Tribesman: sets up its stats and linked parts on the first frame, then handles hits, targeting and falling. Returns 1 when the moby should be removed (PAL). */
int tribesman_update_common_pal(Moby *moby) {
    BarlowTribesmanVars *vars = moby->pvars;
    int result;

    u8 position[16] __attribute__((aligned(16)));
    if (moby->state == 0) {
        vars->blocks.move = ((u8 *)&vars->move.radius);
        moby->position[2] = coll_probe_ground_height_below(moby->position,0,0.5f);
        if (vars->is_rider) { moby->flags |= 0x41; moby->collision=0; }
        if (vars->unk_548) {
            vars->collision = path_build_route_nodes(moby,vars->route,vars->route_nodes,16);
            STUB_printf(g_str_tribesman_debug_format,vars->collision);
        }
        if (vars->margin==0.0f) vars->margin=0.01745329424738884f*math_random_signed_float_range(15.0f,25.0f);
        else vars->margin*=0.01745329424738884f;
        if (vars->unk_2B4) vars->margin=math_random_signed_float_range(5.0f,30.0f)*0.01745329424738884f;
        if (math_random_int_below(2)==1) { moby->flags|=0x8000; moby_set_flag_bit(moby,1); }
        vars->info.look_range=FloatToInt(20.0f);
        vars->info.look_height=FloatToInt(14.0f);
        vars->reaction.state=25; vars->reaction.behavior=4;
        vars->reaction.small_anim=21; vars->reaction.big_anim=16; vars->reaction.death_anim=18; vars->reaction.tumble_anim=19;
        vars->reaction.speed=0.24000001f; vars->reaction.rise_speed=0.15f;
        vars->reaction.gravity=0.008f; vars->reaction.fall_gravity=0.014f; vars->reaction.drag=0.006f;
        vars->reaction.small_top_time=5; vars->reaction.small_land_time=10; vars->reaction.big_top_time=8; vars->reaction.big_land_time=15; vars->reaction.death_top_time=6; vars->reaction.death_land_time=11;
        vars->reaction.special_damage=1.0f; vars->reaction.small_hit=0.18000000715255737f; vars->move.body_turns[0]=&vars->joint_turn;
        vars->reaction.radius=0.75f; vars->reaction.height=0.75f; vars->reaction.bounce=0.4f;
        vars->move.radius=0.75f; vars->move.clearance=0.75f; vars->move.max_step_up=0.4f; vars->move.max_step_down=0.4f;
        if (vars->unk_2B4) { vars->move.max_step_up=0.6f; vars->move.max_step_down=0.6f; }
        if (vars->area!=-1) vars->move.area_path=vars->area;
        vars->move.max_slope=0.9599311947822571f; vars->move.walk_angle=1.4835299849510193f;
        vars->move.gravity=0.002f; vars->move.arrive_distance=1.5f;
        moby_set_controller_speed_limits(moby,0.0024f,0.060000002f,0.0016755164f,0.12566373f);
        if (vars->is_rider) { vars->move.max_step_up=0.7f; vars->move.max_slope=1.3089970350265503f; vars->move.max_step_down=0.7f; }
        vars->info.weight=3; vars->info.unk_09=1; vars->info.aim_height=0.75f; vars->touch_damage=vars->info.damage; vars->info.morph=1;
        if (vars->can_attack) {
            moby_set_state(moby,1,5);
            if (vars->partner!=-1) {
                u8 *other=g_moby_l04_pool+(vars->partner<<8);
                vars->linked=other;
                qcopy(moby->position,other+0x10); qcopy(moby->rot,other+0xF0);
                moby->collision=0; moby->flags&=0xAFFF;
                *(u8 **)(*(u8 **)(vars->linked + 0x68) + 0x2AC)=moby;
                vars->child_290=CreateMoby(0x911);
                if (!(u8 *)vars->child_290) return 1;
                ((u8 *)vars->child_290)[0x30]=moby->update_dist; ((u8 *)vars->child_290)[0x31]=0;
                func_002A0F48((u8 *)vars->child_290);
                { Moby *child=(u8 *)vars->child_290; qcopy(child->position,moby->position); child->position[2]+=0.75f; }
                vars->child_288=CreateMoby(0xFF9);
                if (!(u8 *)vars->child_288) return 1;
                ((u8 *)vars->child_288)[0x30]=moby->update_dist; vars->child_288->draw_dist=(u16)moby->draw_dist;
                ((u8 *)vars->child_288)[0x31]=1; vars->child_288->light=moby->light;
                func_002A0F48((u8 *)vars->child_288); moby_copy_joint_transform_to_object(moby,(u8 *)vars->child_288,1,0);
                vars->damage_taken=0;
            } else {
                STUB_printf(g_str_tribesman_update); vars->can_attack=0; moby_set_state(moby,4,0); return 1;
            }
        } else {
            moby_set_state(moby,4,0);
            if (moby->next_seq!=10) anim_start_blended_pal(moby,10,0,0);
            if (vars->seat==1) {
                vars->mount=g_moby_l04_pool+(vars->mount_index<<8); moby_set_state(moby,5,0);
                if (moby->next_seq!=28) anim_start_blended_pal(moby,28,0,0);
            } else if (vars->seat==2) {
                vars->mount=g_moby_l04_pool+(vars->mount_index<<8); moby_set_state(moby,5,0);
                if (moby->next_seq!=30) anim_start_blended_pal(moby,30,5,0);
            } else if (vars->seat==3) {
                vars->mount=g_moby_l04_pool+(vars->mount_index<<8); moby_set_state(moby,5,0);
                if (moby->next_seq!=30) anim_start_blended_pal(moby,30,0,0);
            }
            vars->child_2AC=CreateMoby(0x9AC);
            if (!(u8 *)vars->child_2AC) return 1;
            ((u8 *)vars->child_2AC)[0x30]=moby->update_dist; vars->child_2AC->draw_dist=(u16)moby->draw_dist;
            ((u8 *)vars->child_2AC)[0x31]=1; vars->child_2AC->light=moby->light;
            func_002A0F48((u8 *)vars->child_2AC); vars->child_2AC->collision=0;
            moby_copy_joint_transform_to_object(moby,(u8 *)vars->child_2AC,3,0);
        }
        qcopy(vars->wander,moby->position);
        vars->body_scale=1.0f; vars->effect_size=vars->target_effect_size; vars->effect_frames=10.0f;
        vars->timer=math_random_int_range(100,583);
    }
        if (moby->in_view && fast_vec_dist(moby->position,g_camera_l04_position)<24.0f) { moby_update_ground_check(moby); moby->shadow_range=22; }
    if (vars->info.morph==2) { linked_children_free(moby); return 1; }
    if ((u8 *)vars->child_2AC) moby_copy_joint_transform_to_object(moby,(u8 *)vars->child_2AC,3,0);
    if (vars->info.health<=1.0f) {
        if ((u8 *)vars->child_2AC) {
            part_spawn_explosion_with_sparks_pal(moby,vars->child_2AC->position,-1,0.5f,3.0f);
            DeleteMoby((u8 *)vars->child_2AC); vars->child_2AC=0;
        }
        vars->damage_taken=0;
    }
    if (vars->move.blocked_frames>=16 && moby->behavior==2) {
        vars->margin=math_random_signed_float_range(15.0f,25.0f)*0.01745329424738884f; vars->move.blocked_frames=0;
        if (moby->next_seq!=11) anim_start_blended_pal(moby,11,0,8);
        moby_set_state(moby,17,-1);
    }
    result=moby_apply_damage_to_object_pal(moby,&vars->reaction.fade.timer,vars->damage_taken);
    if (result) {

        if (moby->anim_speed!=1.0f) moby->anim_speed=1.0f;
        if (vars->damage_taken) { moby_transform_joint_to_world(moby,3,position); part_l04_spawn_spinning_pairs_pal(position,8); }
        if (result==4) PlayMobySound(24,0,moby);
        vars->damage_taken=0; vars->fade.color[0]=210; gfx_start_color_fade_pal(moby,(u8 *)vars+0x50); tribesman_flag_group(moby);
        if ((unsigned)(result-4)<2 && g_tribesman_group_limit>=moby->group && moby_count_group_not_in_state(moby->group,-1)>=2) {
            u16 *ids=g_moby_l04_group_lists[moby->group];
            do {
                u8 *other=*(u8 **)((g_moby_l04_pool+((*ids&0x7FFF)<<8)) + 0x68);
                if (!*(int *)(other + 0x2A4)) { *(int *)(other + 0x2A4)=1; break; }
            } while ((s16)*ids++>=0);
        }
    }
    { Moby *old_target; u8 *state_timer=&vars->zone_target;
        vars->zone=hero_check_distance_zones(moby,state_timer,vars->zone_distance,vars->zone_distance_2,0,vars->near_distance,vars->far_distance);
        vars->sees_near=weapon_select_aim_target(moby,vars->near_target,vars->near_distance,10.0f,0,0);
        old_target=(u8 *)vars->aim.moby;
        vars->sees_far=weapon_select_aim_target(moby,vars->far_target,vars->far_distance,10.0f,0,0);
        if (old_target!=g_hero.moby && (u8 *)vars->aim.moby==g_hero.moby) {
            vars->aim.moby=old_target; *(VecQuad *)vars->aim.position=*(VecQuad *)old_target->position;
        }
    }
    if (moby->behavior!=4) {
        float floor=coll_probe_ground_height_below(moby->position,0,0.5f);
        moby->position[2]-=0.37600002f;
        if (moby->position[2]<floor) moby->position[2]=floor;
    }
    if (moby->position[2]<40.0f) {
        SetDeathBits_pal(moby,0,3);
        if ((u8 *)vars->child_288) { DeleteMoby((u8 *)vars->child_288); vars->child_288=0; }
        if ((u8 *)vars->child_2AC) {
            part_spawn_explosion_with_sparks_pal(moby,vars->child_2AC->position,-1,0.5f,3.0f);
            DeleteMoby((u8 *)vars->child_2AC); vars->child_2AC=0;
        }
        return 1;
    }
    return 0;
}
