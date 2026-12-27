#include "common.h"
#include "moby_classes.h"
#include "structs/camera.h"
#include "structs/level_chunks.h"
#include "units.h"
#include "pal_frames.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/collision.h"
/* shooter_entity_base_update_b_pal, the PAL copy of shooter_entity_base_update_b: the same C, where 0x7C becomes 0.008f
   and the two timers at 0x132 and 0x134 are word values scaled to 50 Hz. */
#include "pvars/siberius_shooter_entity.h"
#include "structs/moby.h"
#include "structs/impact.h"
#include "structs/area.h"
extern void anim_start_blended_pal(void *,int,int,int);
extern int moby_apply_damage_to_object_pal(void *,void *,int);
extern int weapon_select_aim_target(void *,int,float,float,int,int);
extern void entity_set_group_alert_c(void *);
extern void entity_spawn_death_effects_b_pal(void *);
extern float g_shooter_alt_turn_rate __attribute__((sda));
extern int g_shooter_alt_timer_init __attribute__((sda));
extern int g_shooter_alt_timer_table[] __attribute__((sda));
extern LevelChunks g_level_chunks_l07 NOT_SDA;
extern AreaList *g_areas_l07[] __attribute__((sda));
extern CameraSystem g_camera_l07;

/* Initialize the entity, handle nearby collision targets, and update its animation. */
void shooter_entity_base_update_b_pal(Moby *moby)
{
    float from[4] __attribute__((aligned(16)));
    float to[4] __attribute__((aligned(16)));
    SiberiusShooterEntityVars *vars=moby->pvars;
    Impact *hit_record;
    float turn;
    if (!moby->state) {
        vars->info.look_range=FloatToInt(15.0f);
        vars->info.look_height=FloatToInt(9.6f);

        if (math_random_int_below(2)) moby->flags|=MOBY_MIRRORED;
        else moby->flags&=0x7FFF;
        vars->reaction.state=6;
        vars->reaction.behavior=3;
        vars->reaction.bounce=0.15f;
        vars->reaction.radius=1.0f;
        vars->reaction.height=1.0f;
        turn=g_shooter_alt_turn_rate;
        turn*=DEG(1);
        vars->reaction.min_height=moby->position[2]-3.0f;
        vars->move.flags|=0x201;
        vars->move.clearance=0.3f;
        vars->move.radius=1.0f;
        vars->move.max_slope=PI;
        if (math_random_int_below(2)) turn=-turn;
        *(float *)((unsigned char *)vars + 0x12C)=turn;
        vars->move.weave_min_frames=PAL_FRAMES(g_shooter_alt_timer_init);
        vars->move.weave_max_frames=PAL_FRAMES(g_shooter_alt_timer_table[0]);
        vars->move.gravity=0.008f;
        if (vars->area!=-1) {
            AreaList *entry = AREA_LIST_AT(g_areas_l07[0], vars->area);
            if (entry->areas[0].path_count) vars->move.area_path=entry->areas[0].paths[0];
            else vars->move.area_path=-1;
        }
        qcopy(vars->home,moby->position);
        if (moby->position[2]>g_level_chunks_l07.plane_points[0][2]) {
            moby->update_dist=255;
            vars->needed_cutscene=1;
        }
        moby->position[2]+=0.5f;
        coll_get_ground_distance_below(moby->position,moby,moby->position);
        if (vars->area!=-1) {
            AreaList *entry = AREA_LIST_AT(g_areas_l07[0], vars->area);
            if (entry->areas[0].path_count) vars->move.area_path=entry->areas[0].paths[0];
            else vars->move.area_path=-1;
        }
        if (!vars->unk_2BC) {
            moby->collision=0;
            moby->flags=(moby->flags|0x41)&0xEFFF;
            moby_set_state(moby,11,4);
            if (moby->next_seq) anim_start_blended_pal(moby,0,0,0);
        } else if (vars->watched_group==-1) {
            moby_set_state(moby,SIBERIUS_SHOOTER_STANDS,SIBERIUS_SHOOTER_IS_CALM);
            if (moby->next_seq!=2) anim_start_blended_pal(moby,2,0,0);
        } else {
            moby_set_state(moby,SIBERIUS_SHOOTER_WAITS_FOR_GROUP,4);
            if (moby->next_seq) anim_start_blended_pal(moby,0,0,0);
        }
    }
    if (moby->in_view && fast_vec_dist(moby->position,(char *)g_camera_l07.pos)<24.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range=22;
    }
    hit_record=moby_get_hit(moby,0x10000,0);
    if (hit_record && *(char **)(&hit_record->source)) {
        if (hit_record->source->oclass==MOBY_CLASS_SMALL_PROJECTILE) moby->hit_slot=MOBY_NO_HIT;
        else if (fast_vec_dist(*(char **)(&hit_record->source)+0x10,moby->position)<32.0f) {
            qcopy(from,*(char **)(&hit_record->source)+0x10);
            from[2]+=0.5f;
            qcopy(to,moby->position);
            to[2]+=0.5f;
            if (CollLine(from,to,2,moby,0)) moby->hit_slot=MOBY_NO_HIT;
        }
    }
    if (moby_apply_damage_to_object_pal(moby,&vars->reaction.fade.timer,0)) {
        entity_set_group_alert_c(moby);
        if (vars->info.health<=0) {
            entity_spawn_death_effects_b_pal(moby);
            DeleteMoby(moby);
            return;
        }
    }
    vars->mood=weapon_select_aim_target(moby,vars->area,vars->unk_2B4,0,0,0);
}
