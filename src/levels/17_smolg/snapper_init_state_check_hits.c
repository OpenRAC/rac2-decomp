#include "names.h"
/* snapper_init_state_check_hits (964 bytes, Smolg). A FAKEMATCH unit (owner rulings, 13 November 2026;
 * config/fakematch.tsv): a `register` local and a no-code copy chain of the 1.0 stored to
 * info.aim_height, which local-alloc ties into one quantity that keeps $f2 busy as in retail. It
 * builds with tools/compiler/transformers/l17_rules.py and -frac2-keep-user-copies. */
#include "common.h"
#include "structs/camera.h"
#include "units.h"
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
extern int weapon_select_aim_target(void *, int, float, float, void *, int);
/* Sets up the snapper's pvars and starting state on its first run. On every run it then updates
   the ground check when near the tether, applies incoming damage and picks an aim target. */
void snapper_init_state_check_hits(Moby *moby)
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
        rise_speed=g_snapper_float_param_c*PER_SEC(1);
        radius=g_snapper_init_value;
        vars->reaction.death_land_time=12;
        vars->reaction.rise_speed=rise_speed;
        vars->reaction.gravity=PER_SEC_SQ(15);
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
        vars->reaction.speed=PER_SEC(20);
        vars->reaction.fall_gravity=PER_SEC_SQ(30);
        vars->reaction.drag=PER_SEC_SQ(5);
        vars->reaction.bounce=0.4f;
        vars->hit_damage=(float)vars->info.damage;
        vars->info.hit_timer=60;
        vars->reaction.small_hit=0.01f;
        vars->reaction.radius=radius;
        vars->move.area_path=vars->path;
        o5=o4; /* FAKEMATCH: chain copy */
        vars->reaction.min_height=40.0f;
        max_step=g_snapper_init_value_b;
        vars->move.max_step_down=max_step;
        o6=o5; /* FAKEMATCH: chain copy */
        vars->move.max_slope=DEG(75);
        vars->move.gravity=PER_SEC_SQ(40);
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
    vars->sees_target=weapon_select_aim_target(moby, vars->area, 0.0f, 0.0f, 0, 0);
    vars->target=vars->aim.moby;
}
