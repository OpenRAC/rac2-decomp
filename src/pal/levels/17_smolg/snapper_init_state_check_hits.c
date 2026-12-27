#include "names.h"
/* snapper_init_state_check_hits_pal (964 bytes, Smolg): the PAL copy of snapper_init_state_check_hits
 * (src/levels/17_smolg/snapper_init_state_check_hits.c) with its rates for 50 Hz: the 60-frame count
 * is 50, the per-frame rates are scaled by 6/5 (1/60 -> 0.02, 1/120 -> 0.012) and the
 * per-frame-squared ones by 36/25 (1/240 -> 0.006, 1/720 -> 0.002, 1/90 -> 0.016, 1/3 -> 0.4).
 * A FAKEMATCH unit like its v1.01 copy (owner rulings of 13 November 2026, extended to the PAL
 * and USA v2.00 releases on 14 November 2026; config/fakematch.tsv), built with the same
 * flags (config/cflags.txt). */
#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/impact.h"
#include "structs/moby.h"
#include "pvars/snapper.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
extern Moby *g_moby_pool_start_l17;
extern float g_snapper_init_value __attribute__((sda)),g_snapper_float_param_c __attribute__((sda)),g_snapper_init_value_b __attribute__((sda));
extern CameraSystem g_camera_l17;
extern int weapon_select_aim_target(void *,int,void *,int,float,float);
/* Sets up the snapper's pvars and starting state on its first run. On every run it then updates
   the ground check when near the tether, applies incoming damage and picks an aim target. */
void snapper_init_state_check_hits_pal(Moby *moby)
{
    SnapperVars *vars=(SnapperVars *)moby->pvars;
    Impact *hit_record;
    int platform_index;
    float rise_speed;
    float radius;
    float max_step;
    if(!moby->state) {register float look_range;float o1, o2, o3, o4, o5, o6; /* FAKEMATCH: `register` keeps look_range live to the end of its scope (-frac2-register-scope, retail's $f20); no-code copy chain of the 1.0 for info.aim_height (tied in local-alloc, deleted by reload); its quantity holds $f2 over the init window like retail */int c1, c7, c20, c4;
        moby->scale=moby->pclass->scale*0.85f;
        platform_index=vars->platform_index;
        if((unsigned)(platform_index+1)>=2) moby->position[2]=g_moby_pool_start_l17[platform_index].position[2]+1.4f;
        vec_copy(vars->last_position, moby->position);
        vars->move.radius=g_snapper_init_value;
        vars->last_position[3]=moby->rot[2];
        vars->unk_6E8=0;
        vars->unk_6EC=0;
        look_range=15.0f;
        vars->info.look_range=FloatToInt(look_range);
        vars->info.look_height=FloatToInt(12.8f);
        o1=1.0f; /* FAKEMATCH: see o1..o6 */
        c1=1;
        c7=7;
        vars->reaction.state=14;
        c20=20;
        vars->reaction.small_anim=13;
        c4=4;
        vars->reaction.death_anim=8;
        vars->info.is_living=c1;
        vars->reaction.air_anim=c7;
        vars->reaction.tumble_anim=9;
        o2=o1; /* FAKEMATCH: chain copy */
        rise_speed=g_snapper_float_param_c*PAL_SPEED(PER_SEC(1));
        radius=g_snapper_init_value;
        vars->reaction.death_land_time=12;
        vars->reaction.rise_speed=rise_speed;
        vars->reaction.gravity=0.006f;
        vars->reaction.height=radius+0.1f;
        vars->reaction.small_top_time=c7;
        vars->reaction.big_land_time=9; /* FAKEMATCH: set before small_land_time and big_top_time; -frac2-sched2-qi-store-offset gives the original order */
        vars->reaction.small_land_time=c20;
        vars->reaction.big_top_time=c4;
        vars->reaction.death_top_time=6;
        vars->reaction.no_repeat=c1;
        o3=o2; /* FAKEMATCH: chain copy */
        vars->reaction.behavior=3;
        o4=o3; /* FAKEMATCH: chain copy */
        vars->reaction.speed=PAL_SPEED(PER_SEC(20));
        vars->reaction.fall_gravity=0.012f;
        vars->reaction.drag=PAL_ACCEL(PER_SEC_SQ(5));
        vars->reaction.bounce=0.4f;
        vars->hit_damage=(float)vars->info.damage;
        vars->info.hit_timer=50;
        vars->reaction.small_hit=0.01f;
        vars->reaction.radius=radius;
        vars->move.area_path=vars->path;
        o5=o4; /* FAKEMATCH: chain copy */
        vars->reaction.min_height=40.0f;
        max_step=g_snapper_init_value_b;
        vars->move.max_step_down=max_step;
        o6=o5; /* FAKEMATCH: chain copy */
        vars->move.max_slope=DEG(75);
        vars->move.gravity=PAL_ACCEL(PER_SEC_SQ(40));
        vars->move.flags|=16;
        vars->info.weight=3;
        vars->info.aim_height=o6; /* FAKEMATCH: end of the 1.0 chain */
        vars->move.max_step_up=max_step;
        vars->reaction.flags=0;
        if(vars->area==-1 || vars->path==-1) {DeleteMoby(moby);return;}
        if((unsigned)(vars->platform_index+1)<2) moby_set_state(moby,SNAPPER_STANDS,0);else moby_set_state(moby,1,5);
        vars->is_awake=1;vars->group_leader=vars->group_slot;
        if(vars->group_slot) *vars->group_slot=-1;
        vars->route_start=path_build_route_nodes(moby,vars->path,vars->route_nodes,32);
    }
    if(moby->in_view && fast_vec_dist(moby->position,(char *)g_camera_l17.pos)<24.0f) {moby_update_ground_check(moby);moby->shadow_range=22;}
    hit_record=moby_get_hit(moby,0x10000,1);
    if (!(hit_record && hit_record->source && (hit_record->source->oclass==MOBY_CLASS_LINK_WATCHER || hit_record->source->oclass==MOBY_CLASS_LINKED_MOBY_CONTROLLER || hit_record->source->oclass==MOBY_CLASS_LINKED_MOBY_GROUP))) {
        if(moby->state!=1) moby_apply_damage_to_object(moby,&vars->reaction,0);
    } else if(hit_record) moby->hit_slot=255;
    vars->sees_target=weapon_select_aim_target(moby, vars->area,0,0,0.0f,0.0f);
    vars->target=vars->aim.moby;
}
